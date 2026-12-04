// Pure unit test for PromptProfileStore: profile CRUD, glob matching,
// resolution layering, persistence round-trip, and built-in seeding.
//
// QSettings sandboxing: via the AppPaths settings seam, and ONLY via it.
// initTestCase() calls AppPaths::setSettingsScopeForTests() before the first
// store or QSettings is constructed, so both PromptProfileStore (which routes
// every read/write through AppPaths::settings()) and this test's own helpers
// land in the throwaway scope MidiEditorTest/PromptProfilesTest.
//
// This file previously claimed QStandardPaths::setTestModeEnabled(true) was
// the sandbox. That claim was FALSE: on Windows, NativeFormat (registry)
// QSettings ignores test mode entirely - no sandbox key is ever created. The
// helper below then wiped the *real* HKCU\Software\MidiEditor\NONE\
// AI\prompt_profiles group, so every ctest run destroyed the user's actual
// prompt profiles (order list, builtins_seeded/_version, and every field of
// the shipped "GPT-5.5 Decisive" built-in). setTestModeEnabled is still
// called - it is harmless and covers file-backed paths - but it protects
// nothing here; the seam does. settingsSeamIsActive() pins that.
//
// Test-created profile ids keep a per-process suffix so a parallel Release +
// Debug run, which shares the one sandbox scope name, cannot collide.
#include <QCoreApplication>
#include <QSettings>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QString>
#include <QTest>
#include <QUuid>

#include "../src/AppPaths.h"
#include "../src/ai/PromptProfile.h"
#include "../src/ai/PromptProfileStore.h"
#include "../src/ai/TaskInstructions.h"

namespace {
constexpr const char *kBuiltinId = "builtin.gpt55_decisive";
constexpr const char *kOctetId = "builtin.ffxiv_octet";
constexpr const char *kChosenTaskKey = "AI/task_profile";
constexpr const char *kRootGroup = "AI/prompt_profiles";
constexpr const char *kBuiltinVersionKey = "AI/prompt_profiles/builtins_version";

// Sandbox scope installed in initTestCase(); also read back directly in
// settingsSeamIsActive() to prove the seam is what the store writes through.
constexpr const char *kTestOrg = "MidiEditorTest";
constexpr const char *kTestApp = "PromptProfilesTest";

void wipeAllProfilesFromSettings()
{
    // AppPaths::settings() - NEVER QSettings("MidiEditor","NONE"). This
    // helper clears a whole group; against the real scope it deletes the
    // user's profiles (see the file header).
    auto s = AppPaths::settings();
    s->beginGroup(QString::fromLatin1(kRootGroup));
    s->remove(QString()); // clear the whole group
    s->endGroup();
    s->remove(QString::fromLatin1(kChosenTaskKey));
    s->sync();
}
} // namespace

class TestPromptProfiles : public QObject {
    Q_OBJECT

private:
    QString _suffix;

    QString tag(const QString &base) const
    {
        return base + QStringLiteral("__test_") + _suffix;
    }

    PromptProfile makeProfile(const QString &nameTag,
                              const QStringList &models,
                              const QString &body,
                              bool append) const
    {
        PromptProfile p;
        p.id = QStringLiteral("test-") + _suffix + QStringLiteral("-")
               + QUuid::createUuid().toString(QUuid::WithoutBraces);
        p.name = nameTag;
        p.system = body;
        p.appendToDefault = append;
        p.builtin = false;
        p.enabled = true;
        p.models = models;
        return p;
    }

    PromptProfile makeTask(const QString &name, const QString &body) const
    {
        PromptProfile p = makeProfile(name, {}, body, /*append=*/true);
        p.task = true;
        return p;
    }

private slots:
    void initTestCase()
    {
        // FIRST - before any PromptProfileStore or QSettings exists, so no
        // read and no write can reach the real scope.
        AppPaths::setSettingsScopeForTests(QString::fromLatin1(kTestOrg),
                                           QString::fromLatin1(kTestApp));
        // Harmless, and covers file-backed paths; it does NOT sandbox the
        // Windows registry, so it is not what protects the user's profiles.
        QStandardPaths::setTestModeEnabled(true);
        _suffix = QString::number(QCoreApplication::applicationPid());
        wipeAllProfilesFromSettings();
    }

    void cleanupTestCase()
    {
        QSettings(QString::fromLatin1(kTestOrg),
                  QString::fromLatin1(kTestApp)).clear();
        AppPaths::setSettingsScopeForTests(QString(), QString());
    }

    void cleanup()
    {
        // Each test creates a fresh sandbox.
        wipeAllProfilesFromSettings();
    }

    // --------------------------------------------------------------- seam --
    // Guards the whole file: proves that what the store writes through
    // (AppPaths::settings()) lands in the sandbox scope. If the seam were
    // ever unset, this probe would go to the real HKCU\Software\MidiEditor\
    // NONE instead and the sandbox read-back would come up empty - which is
    // exactly the failure that let ctest eat the user's prompt profiles.
    void settingsSeamIsActive()
    {
        const QString key = QStringLiteral("AI/prompt_profiles_seam_probe/")
                            + _suffix;
        const QString value = QStringLiteral("sandboxed-") + _suffix;
        {
            auto s = AppPaths::settings();
            s->setValue(key, value);
            s->sync();
        }

        QSettings sandbox(QString::fromLatin1(kTestOrg),
                          QString::fromLatin1(kTestApp));
        sandbox.sync();
        QCOMPARE(sandbox.value(key).toString(), value);

        sandbox.remove(key);
        sandbox.sync();
    }

    // ----------------------------------------------------------- patterns --
    void patternMatches_basic()
    {
        QVERIFY(PromptProfileStore::patternMatches(
            QStringLiteral("openai:gpt-5.5"),
            QStringLiteral("openai:gpt-5.5")));
        QVERIFY(!PromptProfileStore::patternMatches(
            QStringLiteral("openai:gpt-5.5"),
            QStringLiteral("openai:gpt-5.4")));
        QVERIFY(PromptProfileStore::patternMatches(
            QStringLiteral("openai:GPT-5.5"),
            QStringLiteral("openai:gpt-5.5")) /*case-insensitive*/);
    }

    void patternMatches_globSuffix()
    {
        QVERIFY(PromptProfileStore::patternMatches(
            QStringLiteral("openai:gpt-5.5*"),
            QStringLiteral("openai:gpt-5.5-pro-2026-04-23")));
        QVERIFY(PromptProfileStore::patternMatches(
            QStringLiteral("openrouter:openai/gpt-5.5*"),
            QStringLiteral("openrouter:openai/gpt-5.5-mini")));
        QVERIFY(!PromptProfileStore::patternMatches(
            QStringLiteral("openai:gpt-5.5*"),
            QStringLiteral("openai:gpt-5.4-mini")));
    }

    // ------------------------------------------------------------ resolve --
    void resolve_returnsDefaultWhenNoProfileMatches()
    {
        PromptProfileStore store;
        // Wipe everything (including the just-seeded built-in) so we are
        // guaranteed to hit the no-match branch.
        wipeAllProfilesFromSettings();

        const QString got = store.resolvePromptForModel(
            QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"),
            QStringLiteral("DEFAULT"), QString());
        QCOMPARE(got, QStringLiteral("DEFAULT"));
    }

    void resolve_returnsProfileBodyWhenMatching_replaceMode()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;

        PromptProfile p = makeProfile(
            tag(QStringLiteral("Replace")),
            {QStringLiteral("openai:gpt-4o*")},
            QStringLiteral("BODY-ONLY"),
            /*append=*/false);
        store.upsert(p);

        const QString got = store.resolvePromptForModel(
            QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"),
            QStringLiteral("DEFAULT"), QString());
        QCOMPARE(got, QStringLiteral("BODY-ONLY"));
    }

    void resolve_appendsToDefaultWhenAppendFlagSet()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;

        PromptProfile p = makeProfile(
            tag(QStringLiteral("Append")),
            {QStringLiteral("openai:gpt-4o*")},
            QStringLiteral("EXTRA-RULES"),
            /*append=*/true);
        store.upsert(p);

        const QString got = store.resolvePromptForModel(
            QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"),
            QStringLiteral("DEFAULT"), QString());
        QCOMPARE(got, QStringLiteral("DEFAULT\n\nEXTRA-RULES"));
    }

    void resolve_globMatch_gpt55StarMatchesGpt55ProDated()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;
        store.ensureBuiltinsSeeded(/*force=*/true);

        const PromptProfile resolved = store.resolveForModel(
            QStringLiteral("openai"),
            QStringLiteral("gpt-5.5-pro-2026-04-23"));
        QCOMPARE(resolved.id, QString::fromLatin1(kBuiltinId));
        QVERIFY(resolved.appendToDefault);
        QVERIFY(resolved.builtin);
    }

    // The ChatGPT plan ("chatgpt") runs OpenAI's own models: the built-in bound
    // to "openai:gpt-5.5*" applies to the same model on the plan, a profile
    // that names "chatgpt:" itself wins, and other providers get no fallback.
    void resolve_chatGptPlanFallsBackToOpenAiBindings()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;
        store.ensureBuiltinsSeeded(/*force=*/true);

        QCOMPARE(store.resolveForModel(QStringLiteral("chatgpt"), QStringLiteral("gpt-5.5")).id,
                 QString::fromLatin1(kBuiltinId));
        QVERIFY(store.resolveForModel(QStringLiteral("chatgpt"), QStringLiteral("gpt-4o")).id.isEmpty());
        QVERIFY(store.resolveForModel(QStringLiteral("custom"), QStringLiteral("gpt-5.5")).id.isEmpty());

        PromptProfile own = makeProfile(tag(QStringLiteral("Plan")),
                                        {QStringLiteral("chatgpt:gpt-5.5*")},
                                        QStringLiteral("PLAN-RULES"), /*append=*/false);
        store.upsert(own);
        QCOMPARE(store.resolveForModel(QStringLiteral("chatgpt"), QStringLiteral("gpt-5.5")).id, own.id);
        // The API-key entry is unaffected by a plan-only profile.
        QCOMPARE(store.resolveForModel(QStringLiteral("openai"), QStringLiteral("gpt-5.5")).id,
                 QString::fromLatin1(kBuiltinId));
    }

    void resolve_disabledProfileIsIgnored()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;

        PromptProfile p = makeProfile(
            tag(QStringLiteral("Off")),
            {QStringLiteral("openai:gpt-4o*")},
            QStringLiteral("UNUSED"),
            /*append=*/false);
        p.enabled = false;
        store.upsert(p);

        const QString got = store.resolvePromptForModel(
            QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"),
            QStringLiteral("DEFAULT"), QString());
        QCOMPARE(got, QStringLiteral("DEFAULT"));
    }

    void resolve_userCustomTakesPrecedenceOverDefault_butNotOverProfile()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;

        // No profile for this model: userCustom wins over default.
        QCOMPARE(store.resolvePromptForModel(
                     QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"),
                     QStringLiteral("DEFAULT"), QStringLiteral("USER")),
                 QStringLiteral("USER"));

        // Replace-mode profile beats userCustom outright.
        PromptProfile p = makeProfile(
            tag(QStringLiteral("Replace2")),
            {QStringLiteral("openai:gpt-4o*")},
            QStringLiteral("BODY"),
            /*append=*/false);
        store.upsert(p);
        QCOMPARE(store.resolvePromptForModel(
                     QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"),
                     QStringLiteral("DEFAULT"), QStringLiteral("USER")),
                 QStringLiteral("BODY"));

        // Append-mode profile uses userCustom as the base if non-empty.
        wipeAllProfilesFromSettings();
        PromptProfileStore store2;
        PromptProfile p2 = makeProfile(
            tag(QStringLiteral("Append2")),
            {QStringLiteral("openai:gpt-4o*")},
            QStringLiteral("ADD"),
            /*append=*/true);
        store2.upsert(p2);
        QCOMPARE(store2.resolvePromptForModel(
                     QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"),
                     QStringLiteral("DEFAULT"), QStringLiteral("USER")),
                 QStringLiteral("USER\n\nADD"));
    }

    // -------------------------------------------------------- persistence --
    void persist_roundTripsAcrossStoreInstances()
    {
        wipeAllProfilesFromSettings();
        const QString sysText =
            QStringLiteral("Hello\nProfile\nWith newlines & specials: %!@#");
        QString id;
        {
            PromptProfileStore store;
            PromptProfile p = makeProfile(
                tag(QStringLiteral("Roundtrip")),
                {QStringLiteral("openrouter:openai/gpt-5.5*"),
                 QStringLiteral("openai:gpt-5.5-pro")},
                sysText,
                /*append=*/true);
            id = p.id;
            store.upsert(p);
        }

        PromptProfileStore store2;
        const QList<PromptProfile> all = store2.profiles();
        const PromptProfile *found = nullptr;
        for (const PromptProfile &x : all) {
            if (x.id == id) { found = &x; break; }
        }
        QVERIFY(found != nullptr);
        QCOMPARE(found->system, sysText);
        QCOMPARE(found->models.size(), 2);
        QVERIFY(found->appendToDefault);
        QVERIFY(found->enabled);
        QVERIFY(!found->builtin);
    }

    // Phase 47: the per-model "no pitch_bend in the tool schema" opt-in must
    // survive a store round-trip, and must default to false for every profile
    // written before the flag existed (a missing key must not read as true).
    void disallowPitchBend_roundTripsThroughStore()
    {
        wipeAllProfilesFromSettings();

        QString onId;
        QString offId;
        {
            PromptProfileStore store;

            PromptProfile on = makeProfile(
                tag(QStringLiteral("NoBend")),
                {QStringLiteral("ollama:qwen3*")},
                QStringLiteral("LOCAL RULES"),
                /*append=*/true);
            on.disallowPitchBend = true;
            onId = on.id;
            store.upsert(on);

            // Same profile shape, flag left at its default.
            PromptProfile off = makeProfile(
                tag(QStringLiteral("BendOk")),
                {QStringLiteral("openai:gpt-4o*")},
                QStringLiteral("CLOUD RULES"),
                /*append=*/true);
            QVERIFY2(!off.disallowPitchBend, "default must be false");
            offId = off.id;
            store.upsert(off);
        }

        PromptProfileStore store2;
        const QList<PromptProfile> all = store2.profiles();
        const PromptProfile *loadedOn = nullptr;
        const PromptProfile *loadedOff = nullptr;
        for (const PromptProfile &x : all) {
            if (x.id == onId) loadedOn = &x;
            if (x.id == offId) loadedOff = &x;
        }
        QVERIFY(loadedOn != nullptr);
        QVERIFY(loadedOff != nullptr);
        QVERIFY2(loadedOn->disallowPitchBend, "flag=true did not round-trip");
        QVERIFY2(!loadedOff->disallowPitchBend, "flag=false did not round-trip");

        // resolveForModel must carry the flag too — that is the path
        // MidiPilotWidget reads before every agent run.
        QVERIFY(store2.resolveForModel(QStringLiteral("ollama"),
                                        QStringLiteral("qwen3-14b")).disallowPitchBend);
        QVERIFY(!store2.resolveForModel(QStringLiteral("openai"),
                                         QStringLiteral("gpt-4o-mini")).disallowPitchBend);
    }

    // A profile persisted before Phase 47 has no `disallowPitchBend` key at
    // all; loading it must yield false, never a stray true.
    void disallowPitchBend_defaultsToFalseForLegacyProfiles()
    {
        wipeAllProfilesFromSettings();

        const QString id = QStringLiteral("legacy-") + _suffix;
        {
            auto s = AppPaths::settings();
            const QString root = QStringLiteral("AI/prompt_profiles/") + id;
            s->setValue(root + QStringLiteral("/name"), tag(QStringLiteral("Legacy")));
            s->setValue(root + QStringLiteral("/system"), QStringLiteral("OLD"));
            s->setValue(root + QStringLiteral("/append_to_default"), true);
            s->setValue(root + QStringLiteral("/enabled"), true);
            s->setValue(root + QStringLiteral("/models"),
                        QStringList{QStringLiteral("openai:gpt-4o*")});
            s->sync();
        }

        PromptProfileStore store;
        const PromptProfile p = store.resolveForModel(
            QStringLiteral("openai"), QStringLiteral("gpt-4o-mini"));
        QCOMPARE(p.id, id);
        QVERIFY(!p.disallowPitchBend);
    }

    // ----------------------------------------------------------- built-in --
    void builtin_isSeededOnFirstConstruction()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;
        const QList<PromptProfile> all = store.profiles();
        bool found = false;
        for (const PromptProfile &p : all) {
            if (p.id == QString::fromLatin1(kBuiltinId)) {
                QVERIFY(p.builtin);
                QVERIFY(p.appendToDefault);
                QVERIFY(p.enabled);
                QVERIFY(p.models.contains(QStringLiteral("openai:gpt-5.5*")));
                QVERIFY(p.models.contains(QStringLiteral("openrouter:openai/gpt-5.5*")));
                found = true;
                break;
            }
        }
        QVERIFY2(found, "GPT-5.5 Decisive built-in not seeded");
    }

    void builtin_cannotBeDeleted()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;
        const bool removed = store.remove(QString::fromLatin1(kBuiltinId));
        QVERIFY2(!removed, "remove() on built-in must return false");
        QVERIFY(!store.resolveForModel(QStringLiteral("openai"),
                                       QStringLiteral("gpt-5.5-pro")).id.isEmpty());
    }

    void builtin_bodyAndModelsAreImmutable()
    {
        wipeAllProfilesFromSettings();
        PromptProfileStore store;

        PromptProfile evil;
        evil.id = QString::fromLatin1(kBuiltinId);
        evil.name = QStringLiteral("Hijacked");
        evil.system = QStringLiteral("HIJACK");
        evil.appendToDefault = false;
        evil.builtin = false;
        evil.enabled = false;
        evil.models = {QStringLiteral("anthropic:claude-3.5*")};
        store.upsert(evil);

        // Body, name, models, append, builtin all preserved. Only `enabled`
        // is honoured (so the user can disable a built-in).
        const QList<PromptProfile> all = store.profiles();
        const PromptProfile *found = nullptr;
        for (const PromptProfile &p : all) {
            if (p.id == QString::fromLatin1(kBuiltinId)) {
                found = &p; break;
            }
        }
        QVERIFY(found != nullptr);
        QCOMPARE(found->name, QStringLiteral("GPT-5.5 Decisive"));
        QVERIFY(found->system.contains(QStringLiteral("MIDI TOOL MODE")));
        QVERIFY(found->appendToDefault);
        QVERIFY(found->builtin);
        QVERIFY(!found->enabled);
        QVERIFY(found->models.contains(QStringLiteral("openai:gpt-5.5*")));
    }

    void builtin_versionRefreshesBodyButPreservesEnabledState()
    {
        wipeAllProfilesFromSettings();

        auto s = AppPaths::settings();
        const QString root = QStringLiteral("AI/prompt_profiles/") + QString::fromLatin1(kBuiltinId);
        s->setValue(root + QStringLiteral("/name"), QStringLiteral("Old GPT-5.5"));
        s->setValue(root + QStringLiteral("/system"), QStringLiteral("OLD BODY"));
        s->setValue(root + QStringLiteral("/append_to_default"), false);
        s->setValue(root + QStringLiteral("/builtin"), true);
        s->setValue(root + QStringLiteral("/enabled"), false);
        s->setValue(root + QStringLiteral("/models"), QStringList{QStringLiteral("openai:old")});
        s->setValue(QStringLiteral("AI/prompt_profiles/order"), QStringList{QString::fromLatin1(kBuiltinId)});
        s->setValue(QStringLiteral("AI/prompt_profiles/builtins_seeded"), true);
        s->remove(QString::fromLatin1(kBuiltinVersionKey));
        s->sync();

        PromptProfileStore refreshed;
        const QList<PromptProfile> all = refreshed.profiles();
        const PromptProfile *found = nullptr;
        for (const PromptProfile &p : all) {
            if (p.id == QString::fromLatin1(kBuiltinId)) {
                found = &p; break;
            }
        }
        QVERIFY(found != nullptr);
        QCOMPARE(found->name, QStringLiteral("GPT-5.5 Decisive"));
        QVERIFY(found->system.contains(QStringLiteral("channel\":null")));
        QVERIFY(found->appendToDefault);
        QVERIFY(found->builtin);
        QVERIFY(!found->enabled);
        QVERIFY(found->models.contains(QStringLiteral("openai:gpt-5.5*")));
    }

    // -------------------------------------------------------------- tasks --
    // Phase 56. A task profile belongs to a job, not to a model.

    // Profiles written before tasks existed have neither key: they stay model
    // profiles, and nothing is chosen.
    void task_olderProfilesStayModelProfiles()
    {
        const QString root = QStringLiteral("AI/prompt_profiles/legacy-") + _suffix;
        auto s = AppPaths::settings();
        s->setValue(root + QStringLiteral("/name"), tag(QStringLiteral("Legacy")));
        s->setValue(root + QStringLiteral("/system"), QStringLiteral("OLD"));
        s->setValue(root + QStringLiteral("/models"), QStringList{QStringLiteral("openai:gpt-4o*")});
        s->sync();

        PromptProfileStore store;
        const PromptProfile p = store.resolveForModel(QStringLiteral("openai"), QStringLiteral("gpt-4o"));
        QCOMPARE(p.system, QStringLiteral("OLD"));
        QVERIFY(!p.task);
        QVERIFY(!p.taskFfxivMode);
        QVERIFY(store.chosenTask().id.isEmpty());
        store.setChosenTask(p.id); // not a task: cannot be chosen
        QVERIFY(store.chosenTask().id.isEmpty());
    }

    void task_isNeverMatchedByModel()
    {
        PromptProfileStore store;
        PromptProfile task = makeTask(tag(QStringLiteral("Job")), QStringLiteral("TASK"));
        // a binding from the time it was a model profile
        task.models = {QStringLiteral("openai:gpt-4o*")};
        store.upsert(task);
        store.setChosenTask(task.id);

        QVERIFY(store.resolveForModel(QStringLiteral("openai"), QStringLiteral("gpt-4o")).id.isEmpty());
        PromptProfile model = makeProfile(tag(QStringLiteral("Model")), task.models,
                                          QStringLiteral("MODEL"), /*append=*/true);
        store.upsert(model);
        QCOMPARE(store.resolveForModel(QStringLiteral("openai"), QStringLiteral("gpt-4o")).id, model.id);
        QCOMPARE(store.chosenTask().id, task.id);
    }

    void task_choiceIsStoredAndAnnounced()
    {
        QSignalSpy spy(PromptProfileNotifier::instance(), &PromptProfileNotifier::taskChosen);
        PromptProfile task = makeTask(tag(QStringLiteral("Job")), QStringLiteral("TASK"));
        task.taskFfxivMode = true;
        {
            PromptProfileStore store;
            store.upsert(task);
            QVERIFY(store.chosenTask().id.isEmpty());
            store.setChosenTask(task.id);
        }
        PromptProfileStore other;
        const PromptProfile chosen = other.chosenTask();
        QCOMPARE(chosen.id, task.id);
        QCOMPARE(chosen.system, QStringLiteral("TASK"));
        QVERIFY(chosen.task);
        QVERIFY(chosen.taskFfxivMode);

        other.setChosenTask(QString());
        QVERIFY(other.chosenTask().id.isEmpty());
        QCOMPARE(spy.size(), 2);
        QCOMPARE(spy.at(0).at(0).toString(), task.id);
        QCOMPARE(spy.at(1).at(0).toString(), QString());
    }

    void task_deletedOrDisabledMeansNone()
    {
        PromptProfileStore store;
        PromptProfile task = makeTask(tag(QStringLiteral("Job")), QStringLiteral("TASK"));
        store.upsert(task);
        store.setChosenTask(task.id);

        task.enabled = false;
        store.upsert(task);
        QVERIFY(store.chosenTask().id.isEmpty());
        for (const PromptProfile &p : store.tasks())
            QVERIFY(p.id != task.id);
        // enabling it again offers it, but nobody chose it
        task.enabled = true;
        store.upsert(task);
        QVERIFY(store.chosenTask().id.isEmpty());

        store.setChosenTask(task.id);
        QVERIFY(store.remove(task.id));
        QVERIFY(store.chosenTask().id.isEmpty());

        // a choice whose profile is gone without the store knowing
        AppPaths::settings()->setValue(QString::fromLatin1(kChosenTaskKey), QStringLiteral("gone"));
        QVERIFY(store.chosenTask().id.isEmpty());
    }

    // The example is offered, read-only and not chosen. An editor that already
    // had the other built-in gets it too, and keeps what the user switched off.
    void task_octetExampleIsSeeded()
    {
        auto s = AppPaths::settings();
        s->setValue(QStringLiteral("AI/prompt_profiles/%1/enabled").arg(QString::fromLatin1(kBuiltinId)), false);
        s->setValue(QStringLiteral("AI/prompt_profiles/order"),
                    QStringList{QStringLiteral("mine"), QString::fromLatin1(kBuiltinId)});
        s->setValue(QStringLiteral("AI/prompt_profiles/builtins_seeded"), true);
        s->setValue(QString::fromLatin1(kBuiltinVersionKey), QStringLiteral("2026-04-25.gpt55-toolargs-v3"));
        s->sync();

        PromptProfileStore store;
        const QList<PromptProfile> tasks = store.tasks();
        QCOMPARE(tasks.size(), 1);
        QCOMPARE(tasks.first().id, QString::fromLatin1(kOctetId));
        QVERIFY(tasks.first().builtin);
        QVERIFY(tasks.first().taskFfxivMode);
        QVERIFY(tasks.first().models.isEmpty());
        QVERIFY(store.chosenTask().id.isEmpty());
        QVERIFY(!store.remove(QString::fromLatin1(kOctetId)));
        QCOMPARE(AppPaths::settings()->value(QStringLiteral("AI/prompt_profiles/order")).toStringList(),
                 (QStringList{QStringLiteral("mine"), QString::fromLatin1(kBuiltinId),
                              QString::fromLatin1(kOctetId)}));
        for (const PromptProfile &p : store.profiles()) {
            if (p.id == QString::fromLatin1(kBuiltinId))
                QVERIFY(!p.enabled);
        }

        // switched off by the user: an update leaves it off
        PromptProfile octet = tasks.first();
        octet.enabled = false;
        octet.task = false; // read-only like the text
        store.upsert(octet);
        store.ensureBuiltinsSeeded(/*force=*/true);
        QVERIFY(store.tasks().isEmpty());
        for (const PromptProfile &p : store.profiles()) {
            if (p.id == QString::fromLatin1(kOctetId))
                QVERIFY(p.task && !p.enabled);
        }
    }

    // -------------------------------------------------------- composition --
    void compose_withoutTaskIsThePromptAsBefore()
    {
        TaskInstructions::PromptParts parts;
        parts.base = QStringLiteral("BASE");
        QCOMPARE(TaskInstructions::composePrompt(parts), QStringLiteral("BASE"));

        parts.modelProfile = makeProfile(QStringLiteral("m"), {}, QStringLiteral("MODEL"), /*append=*/true);
        parts.modeRules = QStringLiteral("\nRULES");
        parts.fileInstructions = QStringLiteral("FILE");
        QCOMPARE(TaskInstructions::composePrompt(parts),
                 QStringLiteral("BASE\n\nMODEL\nRULES\n\n## Per-File Instructions\nFILE"));
        parts.modelProfile.appendToDefault = false;
        QCOMPARE(TaskInstructions::composePrompt(parts),
                 QStringLiteral("MODEL\nRULES\n\n## Per-File Instructions\nFILE"));
    }

    void compose_taskComesOnTopOfEverything()
    {
        TaskInstructions::PromptParts parts;
        parts.base = QStringLiteral("BASE");
        // also when the model's profile replaces the default prompt
        parts.modelProfile = makeProfile(QStringLiteral("m"), {}, QStringLiteral("MODEL"), /*append=*/false);
        parts.modeRules = QStringLiteral("\nRULES");
        parts.fileInstructions = QStringLiteral("FILE");
        // the user's text is nobody's format string
        const QString body = QStringLiteral("Ask for %1 first.\n\tKeep  spaces & \"quotes\".");
        parts.task = makeTask(QStringLiteral("My %1 job\nline 2"), body);

        const QString prompt = TaskInstructions::composePrompt(parts);
        const qsizetype heading = prompt.indexOf(QStringLiteral("## The User's Standing Instructions"));
        QVERIFY(prompt.startsWith(QStringLiteral("MODEL\nRULES\n\n")));
        QVERIFY(heading > 0);
        QVERIFY(prompt.indexOf(QStringLiteral("\"My %1 job line 2\"")) > heading);
        QVERIFY(prompt.indexOf(body) > heading);
        QVERIFY(prompt.endsWith(body + QStringLiteral("\n\n## Per-File Instructions\nFILE")));
        // asking first beats the rule of the base prompt
        QVERIFY(prompt.contains(QStringLiteral("do not ask for follow-up")));
        QVERIFY(prompt.contains(QStringLiteral("without any tool call")));
        QVERIFY(!prompt.contains(QStringLiteral("\"action\"")));

        // Simple mode answers with JSON, so a question is the info action
        parts.answerForm = TaskInstructions::AnswerForm::SimpleJson;
        const QString simple = TaskInstructions::composePrompt(parts);
        QVERIFY(simple.contains(QStringLiteral("{\"actions\": [{\"action\": \"info\"")));
        QVERIFY(!simple.contains(QStringLiteral("without any tool call")));

        // a task without a text adds nothing
        parts.task.system = QStringLiteral(" \n");
        QVERIFY(!TaskInstructions::isActive(parts.task));
        QVERIFY(!TaskInstructions::composePrompt(parts).contains(QStringLiteral("Standing Instructions")));
    }

    // ---------------------------------------------------------------- MCP --
    void mcp_withoutTask()
    {
        const PromptProfile none;
        QVERIFY(TaskInstructions::mcpInitializeInstructions(none).isEmpty());
        const QJsonObject result = TaskInstructions::mcpToolResult(none);
        QVERIFY(result.value(QStringLiteral("success")).toBool());
        QCOMPARE(result.value(QStringLiteral("taskChosen")), QJsonValue(false));
        QVERIFY(!result.contains(QStringLiteral("instructions")));
        const QJsonObject state{{QStringLiteral("cursorTick"), 5}};
        QCOMPARE(TaskInstructions::withTaskInState(state, none), state);
    }

    void mcp_withTask()
    {
        const QString body = QStringLiteral("Ask for %1 first.\nThen work.");
        const PromptProfile task = makeTask(QStringLiteral("Octet ") + QString(500, QLatin1Char('x')), body);

        const QString instructions = TaskInstructions::mcpInitializeInstructions(task);
        QVERIFY(instructions.contains(QStringLiteral("Octet x")));
        QVERIFY(instructions.contains(TaskInstructions::mcpToolName()));
        QVERIFY2(instructions.size() < 600, "clients cut long instructions");
        QVERIFY2(!instructions.contains(QStringLiteral("Then work.")), "the text comes with the tool");

        const QJsonObject result = TaskInstructions::mcpToolResult(task);
        QCOMPARE(result.value(QStringLiteral("taskChosen")), QJsonValue(true));
        QCOMPARE(result.value(QStringLiteral("name")).toString(), task.name);
        QCOMPARE(result.value(QStringLiteral("instructions")).toString(), body);

        const QJsonObject state = TaskInstructions::withTaskInState(
            QJsonObject{{QStringLiteral("cursorTick"), 5}}, task);
        QCOMPARE(state.value(QStringLiteral("cursorTick")).toInt(), 5);
        const QJsonObject named = state.value(QStringLiteral("task")).toObject();
        QVERIFY(named.value(QStringLiteral("name")).toString().startsWith(QStringLiteral("Octet x")));
        QVERIFY(named.value(QStringLiteral("hint")).toString().contains(TaskInstructions::mcpToolName()));
    }

    void mcp_toolSchema()
    {
        const QJsonObject tool = TaskInstructions::mcpToolSchema();
        QCOMPARE(tool.value(QStringLiteral("name")).toString(), QStringLiteral("get_task_instructions"));
        QVERIFY(!tool.value(QStringLiteral("description")).toString().isEmpty());
        QCOMPARE(tool.value(QStringLiteral("inputSchema")).toObject().value(QStringLiteral("type")).toString(),
                 QStringLiteral("object"));
    }
};

QTEST_MAIN(TestPromptProfiles)
#include "test_prompt_profiles.moc"
