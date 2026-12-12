/*
 * test_generator_tools
 *
 * MidiCreator: the tool layer that lets MidiPilot's
 * agent and MCP clients steer the generator - everything without network.
 *
 *  1. normalizeKey(): "Bb" / "F#m" / "Eb major" -> the Space's spelling.
 *  2. requestFromArgs(): compose and continue arguments -> request + prompt
 *     spec (defaults, clamping, de-duplicated programs) and the errors.
 *  3. The schemas are strict (every key required, no extra keys).
 *  4. MidiComposerBackend::resolveRequest(): GM programs -> the Space's
 *     names; unknown model / drum kit refused with the accepted values.
 *  5. GeneratorService::buildPrompt(): bars before a position, a range with
 *     a track filter, and the errors (no selection, invalid track).
 *  6. jobSummary() / variantNotes(): compose variant (meter, instruments,
 *     polyphony, truncation) and continue variant (new notes only, document
 *     ticks, bars and channels).
 *  7. insertVariant(): into the track that plays the channel (or, asked for,
 *     new tracks) at the document ticks, one undo step with the actor in its
 *     label, never two notes on one key at one onset (re-pitch too); the
 *     refusals (compose job, unknown job/variant, closed document, no main
 *     window). Who may start when (a build's reservation, work on this PC
 *     only against work on this PC) and the jobs kept per caller.
 *  8. GeneratorAccount: the token comes from the Settings' provider profiles
 *     (only the profile ticked there gives its token; none ticked = anonymous).
 *  9. accessRefusal(): who may reach which tool - the generator's only with
 *     the opt-in, the Creator's only in a Creator run, MCP clients never.
 * 10. The agent's primer, the notes for a result in another tab, and the
 *     selection summary a Creator message carries instead of the notes.
 * 11. Each model's density, learned from its runs: the settings key per
 *     model, the moving average, plausible samples only.
 * 12. The shared planner: a plan request that cannot go out sends no signal
 *     (the caller gets the reason; plan_song as its result).
 * 13. The check against a recording (TranscribeCheck): limited readings leave
 *     the drums unjudged, a small document nothing of which is heard is not
 *     edited, the undo of a removal brings the selection back, an added note
 *     ends a held one of its pitch and is not added next to one, a steel
 *     guitar's track takes acoustic_guitar notes, an unclear shift refuses
 *     edits, the unheard notes come in time order, a snapped file widens the
 *     tolerance and snaps what it adds.
 *
 * Harness: the REAL MidiFile/MidiChannel/MidiTrack/Protocol/MidiEvent stack;
 * GUI periphery ODR-shimmed (Appearance, EventWidget, two MainWindow methods).
 */

#include <QtTest/QtTest>
#include <QColor>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QEventLoop>
#include <QFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTimer>
#include <QObject>

#include <algorithm>

#include "support/ScramblingTranslator.h"

#include "../src/AppPaths.h"
#include "../src/ai/AiClient.h"
#include "../src/ai/ProviderProfileStore.h"
#include "../src/generator/ComposeFrame.h"
#include "../src/generator/ModelChoice.h"
#include "../src/generator/NativeBackend.h"
#include "../src/generator/NativeModels.h"
#include "../src/generator/GeneratedSplice.h"
#include "../src/generator/GeneratorAccount.h"
#include "../src/generator/GeneratorService.h"
#include "../src/generator/GeneratorTools.h"
#include "../src/generator/SongBuilder.h"
#include "../src/generator/SongPlan.h"
#include "../src/generator/TranscribeCheck.h"
#include "../src/generator/TranscribeMidi.h"
#include "../src/generator/TranscribeTools.h"
#include "../src/MidiEvent/ProgChangeEvent.h"
#include "../src/MidiEvent/TextEvent.h"
#include "../src/tool/Selection.h"
#include "../src/generator/MidiComposerBackend.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/protocol/Protocol.h"
#include "../src/protocol/ProtocolStep.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/MidiEvent/OffEvent.h"

#include "../src/gui/Appearance.h"
QColor Appearance::borderColor() { return QColor(); }
QColor *Appearance::channelColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}
QColor *Appearance::trackColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}

#include "../src/gui/EventWidget.h"
void EventWidget::setEvents(QList<MidiEvent *>) {}
void EventWidget::reload() {}
QList<MidiEvent *> EventWidget::events() { return {}; }

#include "../src/gui/MainWindow.h"
MidiFile *MainWindow::openGeneratedDocument(const QByteArray &, const QString &, UiText *error, const QString &) {
    if (error) *error = UiText::verbatim(QStringLiteral("stub"));
    return nullptr;
}
int MainWindow::documentListIndexOf(MidiFile *) const { return -1; }
QString MainWindow::documentShownTitle(MidiFile *) const { return QString(); }
MidiFile *MainWindow::getFile() { return nullptr; }
void MainWindow::stop(bool, bool, bool) {}

#include "../src/midi/MidiPlayer.h"
bool MidiPlayer::isPlaying() { return false; }

using MidiSnippet::RawEvent;
using Mode = MidiComposerBackend::Mode;

class TestGeneratorTools : public QObject {
    Q_OBJECT

private:
    static QString flat(const char *letter, const char *suffix = "") {
        return QLatin1String(letter) + QChar(0x266D) + QLatin1String(suffix);
    }
    static QString sharp(const char *letter, const char *suffix = "") {
        return QLatin1String(letter) + QChar(0x266F) + QLatin1String(suffix);
    }
    static QByteArray note(int ch, int pitch, bool on) {
        QByteArray b;
        b.append(char((on ? 0x90 : 0x80) | ch)).append(char(pitch)).append(char(on ? 80 : 0));
        return b;
    }
    // 192 tpq, 4/4; track 1 "Melody" ch 0: a note on every beat of bars 1-4;
    // track 2 "Strings" ch 3: one whole note per bar.
    static MidiFile *makeSong() {
        MidiFile *f = new MidiFile();
        MidiTrack *melody = f->track(1);
        melody->setName(QStringLiteral("Melody"));
        melody->assignChannel(0);
        f->addTrack();
        MidiTrack *strings = f->tracks()->last();
        strings->setName(QStringLiteral("Strings"));
        strings->assignChannel(3);
        for (int beat = 0; beat < 16; ++beat) {
            f->channel(0)->insertNote(60 + beat % 12, beat * 192, beat * 192 + 180, 90, melody, false);
        }
        for (int bar = 0; bar < 4; ++bar) {
            f->channel(3)->insertNote(48 + bar, bar * 768, bar * 768 + 760, 70, strings, false);
        }
        return f;
    }
    static QList<NoteOnEvent *> notesOn(MidiFile *f, int ch) {
        QList<NoteOnEvent *> out;
        QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *on = dynamic_cast<NoteOnEvent *>(it.value())) out << on;
        }
        return out;
    }

private slots:

    void initTestCase() {
        AppPaths::setSettingsScopeForTests(QStringLiteral("MidiEditorTests"),
                                           QStringLiteral("generator_tools"));
    }

    void releaseModels_nothingHeldAtFirst() {
        // the Monitor tab's "Free Model Memory": nothing loaded yet, nothing to let go of -
        // and asking for it anyway changes nothing and does not load anything
        GeneratorService *service = GeneratorService::instance();
        QVERIFY(!service->holdsModels());
        service->releaseModels();
        QVERIFY(!service->holdsModels());
        QVERIFY(!service->native()->holdsModel());
        QVERIFY(!service->orpheus()->holdsModel());
    }

    // The generator's token comes from the Settings (provider profiles), never
    // from a field of its own: only a huggingface.co profile can share it, and
    // only the one ticked in the Settings gives its token. Nothing ticked, a
    // profile that cannot share or a vanished choice = anonymous.
    void account_tokenFromTheSettings() {
        auto s = AppPaths::settings();
        s->clear();
        QVERIFY(GeneratorAccount::canShare(QStringLiteral("https://router.huggingface.co/v1")));
        QVERIFY(GeneratorAccount::canShare(QStringLiteral("https://skytnt-midi-composer.hf.space")));
        QVERIFY(!GeneratorAccount::canShare(QStringLiteral("https://openrouter.ai/api/v1")));
        QVERIFY(!GeneratorAccount::canShare(QString()));
        QString source = QStringLiteral("x");
        QVERIFY(GeneratorAccount::token(&source).isEmpty()); // nothing stored: anonymous

        auto profile = [](const QString &name, const QString &provider, const QString &url) {
            ProviderProfileStore::Profile p;
            p.name = name;
            p.provider = provider;
            p.baseUrl = url;
            return p;
        };
        QVERIFY(ProviderProfileStore::save(profile("OpenRouter", "openrouter", "https://openrouter.ai/api/v1"),
                                           QStringLiteral("sk-or-1")));
        QVERIFY(GeneratorAccount::token().isEmpty()); // not a Hugging Face host
        QVERIFY(ProviderProfileStore::save(profile("hf a", "custom", "https://router.huggingface.co/v1"),
                                           QStringLiteral("hf_aaa")));
        QVERIFY(ProviderProfileStore::save(profile("hf b", "custom", "https://router.huggingface.co/v1"),
                                           QStringLiteral("hf_bbb")));
        QCOMPARE(GeneratorAccount::candidateProfiles(), QStringList({"hf a", "hf b"}));
        // profiles alone share nothing: only the ticked one gives its token
        source = QStringLiteral("x");
        QVERIFY(GeneratorAccount::token(&source).isEmpty());
        QCOMPARE(source, QStringLiteral("x"));

        // MidiPilot's active connection on the router is not taken either
        s->setValue(QStringLiteral("AI/provider"), QStringLiteral("custom"));
        s->setValue(QStringLiteral("AI/api_base_url"), QStringLiteral("https://router.huggingface.co/v1"));
        s->setValue(QStringLiteral("AI/api_key"), QStringLiteral("hf_active"));
        QVERIFY(GeneratorAccount::token().isEmpty());

        // the profile shared in the Settings gives its token
        GeneratorAccount::setSharedProfile(QStringLiteral("hf b"));
        QCOMPARE(GeneratorAccount::token(&source), QStringLiteral("hf_bbb"));
        QVERIFY(source.contains("hf b"));
        // a profile that cannot share is not taken, a deleted one leaves the runs anonymous
        GeneratorAccount::setSharedProfile(QStringLiteral("OpenRouter"));
        QVERIFY(GeneratorAccount::token().isEmpty());
        GeneratorAccount::setSharedProfile(QStringLiteral("hf b"));
        QVERIFY(ProviderProfileStore::remove(QStringLiteral("hf b")));
        QVERIFY(GeneratorAccount::token().isEmpty());
        GeneratorAccount::setSharedProfile(QString());
        QVERIFY(GeneratorAccount::sharedProfile().isEmpty());
        s->clear();
    }

    // The token of MidiPilot's "Hugging Face" provider is one more choice for
    // the runs - and only a choice: entering it hands it to nobody.
    void account_providerTokenOnlyWhenChosen() {
        auto s = AppPaths::settings();
        s->clear();
        QVERIFY(!GeneratorAccount::hasProviderToken());
        s->setValue(QStringLiteral("AI/provider"), QStringLiteral("huggingface"));
        s->setValue(QStringLiteral("AI/api_key"), QStringLiteral("hf_pilot"));
        s->setValue(QStringLiteral("AI/api_key/huggingface"), QStringLiteral("hf_pilot"));
        QVERIFY(GeneratorAccount::hasProviderToken());
        QVERIFY(!GeneratorAccount::providerShared());
        QString source = QStringLiteral("x");
        QVERIFY(GeneratorAccount::token(&source).isEmpty());
        QCOMPARE(source, QStringLiteral("x"));

        GeneratorAccount::shareProvider();
        QVERIFY(GeneratorAccount::providerShared());
        QCOMPARE(GeneratorAccount::token(&source), QStringLiteral("hf_pilot"));
        QCOMPARE(source, QStringLiteral("Hugging Face"));
        // not a Hugging Face token: nothing is sent, the choice stays
        s->setValue(QStringLiteral("AI/api_key/huggingface"), QStringLiteral("sk-other"));
        QVERIFY(!GeneratorAccount::hasProviderToken());
        QVERIFY(GeneratorAccount::token().isEmpty());
        QVERIFY(GeneratorAccount::providerShared());
        s->setValue(QStringLiteral("AI/api_key/huggingface"), QStringLiteral("hf_pilot"));

        // one choice at a time: a profile replaces the provider and back
        ProviderProfileStore::Profile p;
        p.name = QStringLiteral("hf a");
        p.provider = QStringLiteral("custom");
        p.baseUrl = QStringLiteral("https://router.huggingface.co/v1");
        QVERIFY(ProviderProfileStore::save(p, QStringLiteral("hf_aaa")));
        GeneratorAccount::setSharedProfile(QStringLiteral("hf a"));
        QVERIFY(!GeneratorAccount::providerShared());
        QCOMPARE(GeneratorAccount::token(), QStringLiteral("hf_aaa"));
        GeneratorAccount::shareProvider();
        QVERIFY(GeneratorAccount::sharedProfile().isEmpty());
        QCOMPARE(GeneratorAccount::token(), QStringLiteral("hf_pilot"));
        // "Nobody" ends either choice
        GeneratorAccount::setSharedProfile(QString());
        QVERIFY(!GeneratorAccount::providerShared());
        QVERIFY(GeneratorAccount::token().isEmpty());
        s->clear();
    }

    void normalizeKey() {
        QCOMPARE(GeneratorTools::normalizeKey("Bb"), flat("B"));
        QCOMPARE(GeneratorTools::normalizeKey("bb"), flat("B"));
        QCOMPARE(GeneratorTools::normalizeKey("F#m"), sharp("F", "m"));
        QCOMPARE(GeneratorTools::normalizeKey("C"), QStringLiteral("C"));
        QCOMPARE(GeneratorTools::normalizeKey("am"), QStringLiteral("Am"));
        QCOMPARE(GeneratorTools::normalizeKey("Eb major"), flat("E"));
        QCOMPARE(GeneratorTools::normalizeKey("C# minor"), sharp("C", "m"));
        QCOMPARE(GeneratorTools::normalizeKey(flat("B", "m")), flat("B", "m"));
        QCOMPARE(GeneratorTools::normalizeKey("auto"), QStringLiteral("auto"));
        QCOMPARE(GeneratorTools::normalizeKey(""), QStringLiteral("auto"));
        QCOMPARE(GeneratorTools::normalizeKey("H"), QStringLiteral("H")); // left alone
    }

    void passageRange_argsSelectionCursor() {
        // MidiPilot's Creator mode: write_passage's bars
        int first = 0, bars = 0;
        // nothing given, nothing selected: the cursor's bar, 8 bars
        GeneratorTools::passageRange(QJsonObject{{"fromBar", QJsonValue()}, {"bars", QJsonValue()}}, 0, 0, 5,
                                     &first, &bars);
        QCOMPARE(first, 5);
        QCOMPARE(bars, 8);
        // selected notes in bars 9-12: those bars
        GeneratorTools::passageRange(QJsonObject(), 9, 12, 3, &first, &bars);
        QCOMPARE(first, 9);
        QCOMPARE(bars, 4);
        // the arguments win
        GeneratorTools::passageRange(QJsonObject{{"fromBar", 17}, {"bars", 2}}, 9, 12, 3, &first, &bars);
        QCOMPARE(first, 17);
        QCOMPARE(bars, 2);
        // only the length given: from the selection's first bar
        GeneratorTools::passageRange(QJsonObject{{"bars", 6}}, 9, 12, 3, &first, &bars);
        QCOMPARE(first, 9);
        QCOMPARE(bars, 6);
        // limits: at most 32 bars, bar 1 at least (cursor before the first bar line)
        GeneratorTools::passageRange(QJsonObject{{"bars", 500}, {"fromBar", 0}}, 0, 0, 0, &first, &bars);
        QCOMPARE(first, 1);
        QCOMPARE(bars, 32);
        // a start no piece reaches is refused (not walked to bar by bar, not read as the cursor)
        QVERIFY(GeneratorTools::passageRange(QJsonObject{{"fromBar", 17}}, 0, 0, 3, &first, &bars).isEmpty());
        QVERIFY(GeneratorTools::passageRange(QJsonObject{{"fromBar", GeneratorTools::kLastPassageBar}}, 0, 0, 3, &first,
                                             &bars).isEmpty());
        for (double huge : {double(GeneratorTools::kLastPassageBar) + 1.0, 2147483647.0, 1.0e12}) {
            const QString refused = GeneratorTools::passageRange(QJsonObject{{"fromBar", huge}}, 0, 0, 3, &first, &bars);
            QVERIFY2(refused.contains(QStringLiteral("fromBar")), qPrintable(QString::number(huge)));
        }
    }

    // What a Creator message carries about the selection instead of every
    // selected and surrounding event: the agent only decides bars and
    // channels, the MIDI model reads the notes itself.
    void selectionSummary_barsChannelsTracksNotNotes() {
        MidiFile *song = makeSong(); // ch 0: a note per beat of bars 1-4; ch 3: one note per bar
        Selection::setFile(song);
        Selection *selection = Selection::forFile(song);
        selection->setSelection({});
        QVERIFY(GeneratorTools::selectionSummary(song).isEmpty()); // nothing selected: nothing said
        QVERIFY(GeneratorTools::selectionSummary(nullptr).isEmpty());

        // the melody of bars 2-3 and the strings' note of bar 3
        QList<MidiEvent *> picked;
        const QList<NoteOnEvent *> melody = notesOn(song, 0);
        for (int beat = 4; beat < 12; ++beat) picked << melody.at(beat);
        picked << notesOn(song, 3).at(2);
        selection->setSelection(picked);
        const QJsonObject summary = GeneratorTools::selectionSummary(song);
        QCOMPARE(summary.value("notes").toInt(), 9);
        QCOMPARE(summary.value("firstBar").toInt(), 2);
        QCOMPARE(summary.value("lastBar").toInt(), 3);
        QCOMPARE(summary.value("channels").toArray(), QJsonArray({0, 3}));
        QCOMPARE(summary.value("tracks").toArray(), QJsonArray({1, 2}));
        // a handful of numbers, whatever the size of the selection - no event list
        QCOMPARE(summary.size(), 5);
        QVERIFY(QJsonDocument(summary).toJson(QJsonDocument::Compact).size() < 120);

        selection->setSelection({});
        Selection::forgetFile(song);
        delete song;
    }

    void requestFromArgs_compose() {
        const QJsonObject args{{"mode", "compose"},
                               {"instruments", QJsonArray{0, 73, 0}},
                               {"drumKit", "Jazz"},
                               {"bpm", 400},
                               {"timeSignature", "3/4"},
                               {"key", "Bb"},
                               {"model", QJsonValue()},
                               {"length", 5000},
                               {"temperature", 3.0},
                               {"topP", QJsonValue()},
                               {"topK", QJsonValue()},
                               {"seed", 42}};
        MidiComposerBackend::Request r;
        GeneratorService::PromptSpec spec;
        QCOMPARE(GeneratorTools::requestFromArgs(args, &r, &spec), QString());
        QCOMPARE(r.mode, Mode::Compose);
        QCOMPARE(r.instrumentPrograms, QList<int>({0, 73}));
        QCOMPARE(r.drumKit, QStringLiteral("Jazz"));
        QCOMPARE(r.bpm, 255);
        QCOMPARE(r.timeSignature, QStringLiteral("3/4"));
        QCOMPARE(r.keySignature, flat("B"));
        QVERIFY(r.model.isEmpty());
        QCOMPARE(r.generateEvents, 1024);
        QCOMPARE(r.temperature, 1.2);
        QCOMPARE(r.topP, 0.95);
        QCOMPARE(r.topK, 20);
        QCOMPARE(r.seed, qint64(42));
        QVERIFY(!r.allowControllers);

        // defaults
        MidiComposerBackend::Request d;
        QCOMPARE(GeneratorTools::requestFromArgs(QJsonObject{{"mode", "compose"}}, &d, &spec), QString());
        QCOMPARE(d.drumKit, QStringLiteral("None"));
        QCOMPARE(d.timeSignature, QStringLiteral("auto"));
        QCOMPARE(d.keySignature, QStringLiteral("auto"));
        QCOMPARE(d.generateEvents, 256);
        QCOMPARE(d.seed, qint64(-1));
        QVERIFY(d.instrumentPrograms.isEmpty());
    }

    void requestFromArgs_continueAndErrors() {
        MidiComposerBackend::Request r;
        GeneratorService::PromptSpec spec;
        const QJsonObject range{{"mode", "continue"}, {"promptSource", "range"},
                                {"startTick", 0}, {"endTick", 768},
                                {"trackIndexes", QJsonArray{1, 2}}};
        QCOMPARE(GeneratorTools::requestFromArgs(range, &r, &spec), QString());
        QCOMPARE(r.mode, Mode::Continue);
        QCOMPARE(spec.source, GeneratorService::PromptSpec::Source::Range);
        QCOMPARE(spec.startTick, 0);
        QCOMPARE(spec.endTick, 768);
        QCOMPARE(spec.trackIndexes, QList<int>({1, 2}));

        const QJsonObject before{{"mode", "continue"}, {"bars", 4}, {"atTick", 3072}};
        QCOMPARE(GeneratorTools::requestFromArgs(before, &r, &spec), QString());
        QCOMPARE(spec.source, GeneratorService::PromptSpec::Source::BarsBefore);
        QCOMPARE(spec.bars, 4);
        QCOMPARE(spec.atTick, 3072);

        QVERIFY(!GeneratorTools::requestFromArgs(QJsonObject{{"mode", "remix"}}, &r, &spec).isEmpty());
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "continue"}, {"promptSource", "range"}}, &r, &spec).isEmpty());
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "continue"}, {"promptSource", "middle"}}, &r, &spec).isEmpty());
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "compose"}, {"instruments", QJsonArray{200}}}, &r, &spec).isEmpty());
        QJsonArray sixteen;
        for (int i = 0; i < 16; ++i) sixteen.append(i);
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "compose"}, {"instruments", sixteen}}, &r, &spec).isEmpty());
    }

    void schemas_areStrict() {
        const QJsonArray tools = GeneratorTools::schemas();
        QStringList names;
        for (const QJsonValue &t : tools) {
            const QJsonObject fn = t.toObject().value("function").toObject();
            names << fn.value("name").toString();
            QVERIFY(fn.value("strict").toBool());
            const QJsonObject params = fn.value("parameters").toObject();
            QCOMPARE(params.value("additionalProperties").toBool(true), false);
            QStringList keys = params.value("properties").toObject().keys();
            QStringList required;
            for (const QJsonValue &r : params.value("required").toArray()) required << r.toString();
            keys.sort();
            required.sort();
            QCOMPARE(required, keys);
            QVERIFY(GeneratorTools::handles(fn.value("name").toString()));
        }
        QCOMPARE(names, QStringList({"generate_midi", "get_generated_variant", "apply_generated_variant",
                                     "plan_song", "change_song_plan", "build_song"}));
        QVERIFY(GeneratorTools::isAsync("generate_midi"));
        QVERIFY(GeneratorTools::isAsync("build_song"));
        QVERIFY(GeneratorTools::isAsync("plan_song"));
        QVERIFY(GeneratorTools::isAsync("change_song_plan"));
        QVERIFY(!GeneratorTools::isAsync("apply_generated_variant"));
        QVERIFY(!GeneratorTools::handles("insert_events"));
    }

    // Who may reach which tool - decided where a call is dispatched, not by
    // the list that was sent. The generator's tools need the opt-in (a run
    // can upload bars and spend quota); the Creator's two tools belong to a
    // Creator run alone, and the opt-in does not open them to an MCP client
    // or an Agent run.
    void access_optInAndCallers() {
        auto s = AppPaths::settings();
        const QStringList generator{QStringLiteral("generate_midi"), QStringLiteral("get_generated_variant"),
                                    QStringLiteral("apply_generated_variant"), QStringLiteral("plan_song"),
                                    QStringLiteral("change_song_plan"), QStringLiteral("build_song")};
        const QStringList creator{QStringLiteral("write_passage"), QStringLiteral("add_instrument_track")};
        for (const QString &tool : creator) {
            QVERIFY(GeneratorTools::isCreatorTool(tool));
            QVERIFY(!GeneratorTools::handles(tool));
        }
        QVERIFY(!GeneratorTools::isCreatorTool(QStringLiteral("generate_midi")));

        // the opt-in is off (as installed): nothing of the generator for an
        // Agent run or an MCP client ...
        s->remove(QStringLiteral("Generator/ai_tools"));
        QVERIFY(!GeneratorTools::enabled());
        for (const QString &tool : generator) {
            for (ToolCaller caller : {ToolCaller::Agent, ToolCaller::Mcp}) {
                const QString refusal = GeneratorTools::accessRefusal(tool, caller);
                QVERIFY2(refusal.contains(QStringLiteral("switched off")), qPrintable(tool + ": " + refusal));
            }
        }
        // ... and the Creator's tools only for a Creator run, which needs no opt-in
        for (const QString &tool : creator) {
            QVERIFY2(GeneratorTools::accessRefusal(tool, ToolCaller::Mcp)
                         .contains(QStringLiteral("not offered to MCP clients")), qPrintable(tool));
            QVERIFY2(GeneratorTools::accessRefusal(tool, ToolCaller::Agent)
                         .contains(QStringLiteral("Creator mode")), qPrintable(tool));
            QVERIFY2(GeneratorTools::accessRefusal(tool, ToolCaller::Creator).isEmpty(), qPrintable(tool));
        }

        // the opt-in is on: the generator's tools open for Agent and MCP -
        // the Creator's stay closed to both, and a Creator run gets none of
        // the generator's
        s->setValue(QStringLiteral("Generator/ai_tools"), true);
        QVERIFY(GeneratorTools::enabled());
        for (const QString &tool : generator) {
            QVERIFY2(GeneratorTools::accessRefusal(tool, ToolCaller::Agent).isEmpty(), qPrintable(tool));
            QVERIFY2(GeneratorTools::accessRefusal(tool, ToolCaller::Mcp).isEmpty(), qPrintable(tool));
            QVERIFY2(GeneratorTools::accessRefusal(tool, ToolCaller::Creator)
                         .contains(QStringLiteral("not part of Creator mode")), qPrintable(tool));
        }
        for (const QString &tool : creator) {
            QVERIFY2(!GeneratorTools::accessRefusal(tool, ToolCaller::Mcp).isEmpty(), qPrintable(tool));
            QVERIFY2(!GeneratorTools::accessRefusal(tool, ToolCaller::Agent).isEmpty(), qPrintable(tool));
            QVERIFY2(GeneratorTools::accessRefusal(tool, ToolCaller::Creator).isEmpty(), qPrintable(tool));
        }
        // a tool that is neither's is not this rule's business
        QVERIFY(GeneratorTools::accessRefusal(QStringLiteral("insert_events"), ToolCaller::Mcp).isEmpty());
        s->remove(QStringLiteral("Generator/ai_tools"));
    }

    // The planner is shared by the Song Plan tab, MidiPilot and MCP clients. A
    // plan request that cannot go out sends no signal - the tab would show
    // another caller's refusal as its own planner failure, in the middle of a
    // build - and the caller gets the reason: plan_song as its result.
    void planRequests_refusedWithoutTheSharedSignal() {
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy failed(builder, &SongBuilder::planFailed);
        QSignalSpy requested(builder, &SongBuilder::planRequested);
        UiText error;
        QCOMPARE(builder->requestPlan(SongPlan::Brief(), QStringLiteral("a test client"), &error), 0);
        QVERIFY2(error.english().contains(QStringLiteral("Describe the style or the song first")),
                 qPrintable(error.english()));
        error = UiText();
        QCOMPARE(builder->refinePlan(QStringLiteral("{}"), QString(), QStringLiteral("a test client"), &error), 0);
        QVERIFY2(error.english().contains(QStringLiteral("Say what should change")), qPrintable(error.english()));
        QVERIFY(!builder->isPlanning());
        QCOMPARE(builder->planRequestId(), 0);
        QVERIFY(!builder->cancelPlan());   // nothing runs: nothing to cancel, no signal
        // through the tool: the refusal is the call's own result, delivered after the call
        QJsonObject result;
        bool got = false;
        const QJsonObject args{{QStringLiteral("style"), QString()}, {QStringLiteral("song"), QString()}};
        const std::function<void()> cancel = GeneratorTools::executeAsync(
            QStringLiteral("plan_song"), args, nullptr, nullptr, QStringLiteral("a test client"),
            [&result, &got](const QJsonObject &r) {
                result = r;
                got = true;
            });
        QVERIFY(!got);
        QTRY_VERIFY(got);
        QCOMPARE(result.value(QStringLiteral("success")).toBool(true), false);
        QVERIFY2(result.value(QStringLiteral("error")).toString().contains(QStringLiteral("Describe the style")),
                 qPrintable(result.value(QStringLiteral("error")).toString()));
        QCOMPARE(failed.count(), 0);
        QCOMPARE(requested.count(), 0);
        cancel(); // after the end: nothing happens
        QVERIFY(!builder->isPlanning());
    }

    // What an Agent run's system prompt carries instead of the whole guide:
    // short, constant, with the rule on who writes notes, the way to the
    // guide, and what a new tab means - and nothing only an MCP client has.
    void primer_isShortAndSaysTheRules() {
        const QString primer = GeneratorTools::primer();
        QVERIFY2(primer.size() < 1800, qPrintable(QString::number(primer.size())));
        QCOMPARE(GeneratorTools::primer(), primer); // constant: a stable end of a cached prompt
        QVERIFY(primer.contains(QStringLiteral("the MIDI model writes every note")));
        QVERIFY(primer.contains(QStringLiteral("Never write a motif")));
        QVERIFY(primer.contains(GeneratorTools::guideToolName()));
        QCOMPARE(GeneratorTools::guideToolName(), QStringLiteral("get_midicreator_guide"));
        QVERIFY(primer.contains(QStringLiteral("switch_document")));
        QVERIFY(primer.contains(QStringLiteral("at most 2 generate_midi calls")));
        for (const QString &tool : {QStringLiteral("generate_midi"), QStringLiteral("build_song"),
                                    QStringLiteral("transcribe_audio")}) {
            QVERIFY2(primer.contains(tool), qPrintable(tool));
        }
        // it does not tell the language model how to write notes, and names
        // neither the Creator's tools nor the MCP-only job status tool
        for (const QString &foreign : {QStringLiteral("insert_events"), QStringLiteral("write_passage"),
                                       QStringLiteral("get_job_status")}) {
            QVERIFY2(!primer.contains(foreign), qPrintable(foreign));
        }
        // the guide reader is no generator tool: MCP clients, whose list is
        // schemas(), read the guide as a resource
        QVERIFY(!GeneratorTools::handles(GeneratorTools::guideToolName()));
    }

    // A result in another tab says how each kind of caller gets there:
    // switch_document re-binds a MidiPilot run, but only activates a tab for
    // an MCP session - that one binds with get_editor_state.
    void bindingNotes_nameTheWayForBothCallers() {
        const QString opened = GeneratorTools::bindingNote(3);
        QVERIFY2(opened.contains(QStringLiteral("document 3")), qPrintable(opened));
        QVERIFY2(opened.contains(QStringLiteral("still bound")), qPrintable(opened));
        QVERIFY2(opened.contains(QStringLiteral("MidiPilot: call switch_document with index 3")),
                 qPrintable(opened));
        QVERIFY2(opened.contains(QStringLiteral("MCP: call get_editor_state")), qPrintable(opened));
        const QString elsewhere = GeneratorTools::otherDocumentNote(2);
        QVERIFY2(elsewhere.contains(QStringLiteral("document 2")), qPrintable(elsewhere));
        QVERIFY2(elsewhere.contains(QStringLiteral("switch_document")), qPrintable(elsewhere));
        QVERIFY2(elsewhere.contains(QStringLiteral("get_editor_state")), qPrintable(elsewhere));
    }

    // An insert goes into the document the job was started on, whichever
    // document the caller is bound to - and the answer says so, or the caller
    // looks for the new tracks in its own document.
    void applyInsert_saysWhenItWroteIntoAnotherDocument() {
        MidiFile *origin = new MidiFile(); // 192 tpq, 4/4
        MidiFile *bound = new MidiFile();  // the document the caller works on
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 1536;
        prompt.endTick = 1920;
        prompt.channels = {3};
        prompt.trackNames = {{3, QStringLiteral("Strings")}};
        prompt.notes = {{0, 3, 60}, {192, 3, 64}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {480, 2, note(0, 64, true)}, {900, 1, note(0, 64, false)},
                       {960, 2, note(0, 67, true)}, {1400, 1, note(0, 67, false)},
                       {1440, 2, note(0, 72, true)}, {1900, 1, note(0, 72, false)}});
        GeneratorService::Job job;
        job.mode = Mode::Continue;
        job.origin = origin;
        job.prompt = prompt;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        const int id = GeneratorService::instance()->addJobForTests(job);
        const QJsonObject args{{"jobId", id}, {"variant", 1}, {"mode", "insert"}};

        // bound to another document: the notes still land in the job's own
        const int boundTracks = bound->numTracks();
        QJsonObject r = GeneratorTools::execute(QStringLiteral("apply_generated_variant"), args, bound, nullptr,
                                                QStringLiteral("MidiPilot"));
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(notesOn(origin, 3).size(), 2);
        QVERIFY(notesOn(bound, 3).isEmpty());
        QCOMPARE(bound->numTracks(), boundTracks);
        QCOMPARE(r.value("otherDocument").toBool(), true);
        const QString next = r.value("next").toString();
        QVERIFY2(next.contains(QStringLiteral("not the document you are bound to")), qPrintable(next));
        QVERIFY2(next.contains(QStringLiteral("switch_document")), qPrintable(next));
        QVERIFY2(next.contains(QStringLiteral("get_editor_state")), qPrintable(next));
        origin->protocol()->undo(false); // one step, in the document that was written
        QVERIFY(notesOn(origin, 3).isEmpty());

        // bound to the job's document: nothing to move to, nothing said
        r = GeneratorTools::execute(QStringLiteral("apply_generated_variant"), args, origin, nullptr,
                                    QStringLiteral("MidiPilot"));
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QVERIFY(!r.contains("otherDocument"));
        QVERIFY(!r.contains("next"));
        delete bound;
        delete origin;
    }

    void resolveRequest_mapsProgramsAndRejectsUnknowns() {
        MidiComposerBackend::Schema s;
        s.valid = true;
        s.models = {"m1", "m2"};
        for (int i = 0; i < 128; ++i) s.instruments << QStringLiteral("I%1").arg(i);
        s.drumKits = {"None", "Jazz"};
        s.timeSignatures = {"auto", "3/4"};
        s.keySignatures = {"auto", flat("B")};

        MidiComposerBackend::Request r;
        r.mode = Mode::Compose;
        r.instrumentPrograms = {0, 5};
        r.drumKit = "Jazz";
        r.timeSignature = "3/4";
        r.keySignature = flat("B");
        QVERIFY(MidiComposerBackend::resolveRequest(r, s).isEmpty());
        QCOMPARE(r.instruments, QStringList({"I0", "I5"}));
        QVERIFY(r.instrumentPrograms.isEmpty());

        MidiComposerBackend::Request kit = r;
        kit.drumKit = "Rock";
        QVERIFY(MidiComposerBackend::resolveRequest(kit, s).english().contains("Jazz"));
        MidiComposerBackend::Request model = r;
        model.model = "nope";
        QVERIFY(MidiComposerBackend::resolveRequest(model, s).english().contains("m1"));
        MidiComposerBackend::Request key = r;
        key.keySignature = "Q";
        QVERIFY(!MidiComposerBackend::resolveRequest(key, s).isEmpty());
        // continue: only the model matters
        MidiComposerBackend::Request cont;
        cont.mode = Mode::Continue;
        cont.drumKit = "whatever";
        QVERIFY(MidiComposerBackend::resolveRequest(cont, s).isEmpty());
    }

    // ---- which model a run uses, and the compose frame ----

    // A run that names no model takes the one the tab shows: what the tab
    // reported in this process counts, not a value another editor window
    // stored meanwhile; the stored value only starts a session.
    void modelChoice_resolvesTheTabsChoice() {
        using ModelChoice::Purpose;
        auto s = AppPaths::settings();
        ModelChoice::forgetChosenForTests();
        s->setValue(QStringLiteral("Generator/model"), QStringLiteral("stored model"));
        s->remove(QStringLiteral("Generator/song_midi_model"));
        QCOMPARE(ModelChoice::resolve(Purpose::Generate, QString()), QStringLiteral("stored model"));
        QCOMPARE(ModelChoice::resolve(Purpose::Build, QString()), QString());

        ModelChoice::setChosen(Purpose::Generate, QStringLiteral("Ghost (native)"));
        QCOMPARE(s->value(QStringLiteral("Generator/model")).toString(), QStringLiteral("Ghost (native)"));
        s->setValue(QStringLiteral("Generator/model"), QStringLiteral("another window's model"));
        QCOMPARE(ModelChoice::resolve(Purpose::Generate, QString()), QStringLiteral("Ghost (native)"));
        QCOMPARE(ModelChoice::resolve(Purpose::Generate, QStringLiteral("  ")), QStringLiteral("Ghost (native)"));
        QCOMPARE(ModelChoice::resolve(Purpose::Generate, QStringLiteral(" Orpheus Large Base Model ")),
                 QStringLiteral("Orpheus Large Base Model"));
        // the two tabs hold two choices
        QCOMPARE(ModelChoice::resolve(Purpose::Build, QString()), QString());
        ModelChoice::setChosen(Purpose::Build, QStringLiteral("Builder (native)"));
        QCOMPARE(ModelChoice::resolve(Purpose::Build, QString()), QStringLiteral("Builder (native)"));
        QCOMPARE(s->value(QStringLiteral("Generator/song_midi_model")).toString(), QStringLiteral("Builder (native)"));
        QCOMPARE(ModelChoice::resolve(Purpose::Generate, QString()), QStringLiteral("Ghost (native)"));
        // the list's first entry (the Space's default) is a choice too
        ModelChoice::setChosen(Purpose::Generate, QString());
        QCOMPARE(ModelChoice::resolve(Purpose::Generate, QString()), QString());

        ModelChoice::forgetChosenForTests();
        s->remove(QStringLiteral("Generator/model"));
        s->remove(QStringLiteral("Generator/song_midi_model"));
    }

    // Orpheus only continues from pitched notes: new material and drums-only
    // bars are written by midi-composer. With Orpheus chosen to run on this
    // PC that is a midi-composer model on this PC - without one the run is
    // refused, never handed to the Space.
    void modelChoice_orpheusOnThisPcNeverFallsBackToTheSpace() {
        NativeModels::Model orpheus;
        orpheus.name = QStringLiteral("Orpheus medium (native)");
        orpheus.family = NativeModels::Family::Orpheus;
        NativeModels::Model composer;
        composer.name = QStringLiteral("midi-composer tv2o-medium (native)");
        composer.family = NativeModels::Family::MidiComposer;
        NativeModels::Model transcriber;
        transcriber.name = QStringLiteral("MuScriptor small (native)");
        transcriber.family = NativeModels::Family::MuScriptor;

        ModelChoice::Companion c = ModelChoice::companionFor(orpheus.name, {orpheus, transcriber});
        QVERIFY(!c.ok());
        QVERIFY2(c.refusal.english().contains(QStringLiteral("Models...")), qPrintable(c.refusal.english()));
        QVERIFY2(c.refusal.english().contains(QStringLiteral("Space model")), qPrintable(c.refusal.english()));
        QVERIFY(c.model.isEmpty());

        c = ModelChoice::companionFor(orpheus.name, {orpheus, transcriber, composer});
        QVERIFY(c.ok());
        QCOMPARE(c.model, composer.name);
        QVERIFY(ModelChoice::runsOnThisPc(c.model));

        // Orpheus on its Space: midi-composer on its Space (the user chose a Space)
        c = ModelChoice::companionFor(QStringLiteral("Orpheus Large Base Model"), {orpheus});
        QVERIFY(c.ok());
        QVERIFY(c.model.isEmpty());
        // a model that composes itself: itself
        c = ModelChoice::companionFor(composer.name, {composer});
        QVERIFY(c.ok());
        QCOMPARE(c.model, composer.name);
        c = ModelChoice::companionFor(QStringLiteral("generator-tv2o-medium"), {});
        QCOMPARE(c.model, QStringLiteral("generator-tv2o-medium"));
        QVERIFY(!ModelChoice::runsOnThisPc(c.model));
    }

    // generate_midi without a model runs the MidiCreator tab's choice - a
    // model chosen for this PC is not swapped for the Space's default - and
    // the answer names the model and where it runs. A model on this PC that
    // cannot run (here: not installed) is refused, not sent anywhere.
    void generateMidi_withoutModelRunsTheTabsChoice() {
        auto s = AppPaths::settings();
        // a server nobody answers on: a run that went to a Space ends here,
        // never on the network
        s->setValue(QStringLiteral("Generator/space_url"), QStringLiteral("http://127.0.0.1:9"));
        ModelChoice::forgetChosenForTests();
        const QString chosen = QStringLiteral("Not installed here (native)");
        ModelChoice::setChosen(ModelChoice::Purpose::Generate, chosen);

        bool called = false;
        QJsonObject got;
        const QJsonObject args{{"mode", "compose"}, {"instruments", QJsonArray{0}}};
        GeneratorTools::executeAsync(QStringLiteral("generate_midi"), args, nullptr, nullptr,
                                     QStringLiteral("MidiPilot"), [&](const QJsonObject &r) {
                                         called = true;
                                         got = r;
                                     });
        QVERIFY(!called);
        QTRY_VERIFY(called);
        QCOMPARE(got.value(QStringLiteral("success")).toBool(true), false);
        QCOMPARE(got.value(QStringLiteral("model")).toString(), chosen);
        QCOMPARE(got.value(QStringLiteral("backend")).toString(), QStringLiteral("this PC"));
        QVERIFY(!GeneratorService::instance()->isBusy());

        ModelChoice::forgetChosenForTests();
        s->remove(QStringLiteral("Generator/model"));
        s->remove(QStringLiteral("Generator/space_url"));
        GeneratorService::instance()->reloadSettings();
    }

    // Instruments, drum kits, meters and keys are the editor's own - there
    // without any server - and an instrument is its General MIDI program.
    void composeFrame_isBuiltInAndMapsByGeneralMidi() {
        const QStringList names = ComposeFrame::instruments();
        QCOMPARE(names.size(), 128);
        // English (matching, stored names, the AI); the shown list is the translated one
        QCOMPARE(names.at(0), MidiFile::gmInstrumentNameEnglish(0));
        QCOMPARE(names.at(127), MidiFile::gmInstrumentNameEnglish(127));
        QCOMPARE(ComposeFrame::instrumentsDisplay().size(), 128);
        QCOMPARE(ComposeFrame::instrumentsDisplay().at(40), MidiFile::gmInstrumentName(40));
        const QStringList kits = ComposeFrame::drumKits();
        QCOMPARE(kits.first(), QStringLiteral("None"));
        QVERIFY(kits.size() > 1);
        for (const QString &kit : kits.mid(1)) {
            QVERIFY2(NativeBackend::drumKitProgram(kit) >= 0, qPrintable(kit)); // a model on this PC knows it
        }
        const QStringList meters = ComposeFrame::meters();
        QCOMPARE(meters.first(), QStringLiteral("auto"));
        QVERIFY(meters.contains(QStringLiteral("4/4")));
        QVERIFY(meters.contains(QStringLiteral("6/8")));
        const QStringList keys = ComposeFrame::keys();
        QCOMPARE(keys.size(), 31);
        QCOMPARE(keys.first(), QStringLiteral("auto"));
        QVERIFY(keys.contains(QStringLiteral("C")));
        QVERIFY(keys.contains(QStringLiteral("Am")));
        QVERIFY(keys.contains(flat("B")));
        QVERIFY(keys.contains(sharp("F", "m")));

        // names to programs without a server
        QCOMPARE(ComposeFrame::programOf(MidiFile::gmInstrumentNameEnglish(33)), 33);
        QCOMPARE(ComposeFrame::programOf(MidiFile::gmInstrumentNameEnglish(0).toUpper()), 0);
        QCOMPARE(ComposeFrame::programOf(QStringLiteral("Acoustic Grand")), 0); // a shorter spelling of one
        QCOMPARE(ComposeFrame::programOf(QStringLiteral("Acoustic")), -1);      // of several: not told apart
        QCOMPARE(ComposeFrame::programOf(QStringLiteral("nothing like it")), -1);
        QCOMPARE(ComposeFrame::programOf(QString()), -1);
        // a server's own list in GM order: its row is the program
        QStringList server;
        for (int i = 0; i < 128; ++i) server << QStringLiteral("I%1").arg(i);
        QCOMPARE(ComposeFrame::programOf(QStringLiteral("I40"), server), 40);
        QStringList unknown;
        QCOMPARE(ComposeFrame::programsOf({MidiFile::gmInstrumentNameEnglish(0), QStringLiteral("bogus"),
                                           MidiFile::gmInstrumentNameEnglish(0), MidiFile::gmInstrumentNameEnglish(40)},
                                          QStringList(), &unknown),
                 QList<int>({0, 40}));
        QCOMPARE(unknown, QStringList({QStringLiteral("bogus")}));
    }

    // A model that takes programs gets the checked instruments by their GM
    // names, whatever server list is loaded - and a name that stands for no
    // instrument is refused instead of being left out without a word.
    void start_refusesAnInstrumentNameItCannotMap() {
        auto s = AppPaths::settings();
        // nobody answers there: a run that did start would end here
        s->setValue(QStringLiteral("Generator/orpheus_url"), QStringLiteral("http://127.0.0.1:9"));
        GeneratorService *service = GeneratorService::instance();
        MidiComposerBackend::Request request;
        request.mode = Mode::Compose;
        request.model = QStringLiteral("Orpheus Medium Base Model");
        request.instruments = {MidiFile::gmInstrumentNameEnglish(0), QStringLiteral("No Such Instrument")};
        UiText error;
        QCOMPARE(service->start(request, MidiSnippet::Result(), nullptr, QStringLiteral("test"), nullptr, &error), 0);
        QVERIFY2(error.english().contains(QStringLiteral("No Such Instrument")), qPrintable(error.english()));
        QVERIFY(!service->isBusy());
        s->remove(QStringLiteral("Generator/orpheus_url"));
        service->reloadSettings();
    }

    // A backend that ends the run while its own start() is still running (a
    // model that cannot load, a prompt it refuses) is heard only after
    // GeneratorService::start() returned: the caller has its job id first, and
    // done() is never called inside the call - once, with the backend's error.
    void start_aBackendThatFailsInsideStartIsHeardAfterwards() {
        auto s = AppPaths::settings();
        // nobody answers there: what the backend asks after its refusal ends quietly
        s->setValue(QStringLiteral("Generator/space_url"), QStringLiteral("http://127.0.0.1:9"));
        GeneratorService *service = GeneratorService::instance();
        service->reloadSettings();
        QVERIFY(!service->isBusy());
        MidiComposerBackend *backend = service->backend();
        // the backend's first status line comes from inside its start(): it
        // refuses right there, as its own fail() does
        const UiText refusal = UiText::verbatim(QStringLiteral("refused inside start"));
        QMetaObject::Connection refuse =
            connect(backend, &MidiComposerBackend::statusChanged, this, [backend, refusal]() {
                backend->cancel();
                emit backend->failed(refusal);
            });
        MidiComposerBackend::Request request;
        request.mode = Mode::Compose;
        bool insideStart = true;
        bool calledInside = false;
        int calls = 0;
        GeneratorService::Job got;
        UiText error;
        const int id = service->start(request, MidiSnippet::Result(), nullptr, QStringLiteral("test"),
                                      [&](const GeneratorService::Job &job) {
                                          if (insideStart) calledInside = true;
                                          ++calls;
                                          got = job;
                                      },
                                      &error);
        insideStart = false;
        disconnect(refuse);
        QVERIFY2(id != 0, qPrintable(error.english()));
        QVERIFY(!calledInside);
        QCOMPARE(calls, 0);
        QTRY_COMPARE(calls, 1);
        QCOMPARE(got.id, id);
        QCOMPARE(got.error.english(), refusal.english());
        QCOMPARE(got.error.kind(), UiErrorKind::Other);  // a backend that names no kind failed for a reason of its own
        QVERIFY(!got.running);
        QVERIFY(!service->isBusy());
        // told once: nothing arrives for it later
        QTest::qWait(50);
        QCOMPARE(calls, 1);
        s->remove(QStringLiteral("Generator/space_url"));
        service->reloadSettings();
    }

    // A finished job is described several times (the tab's list, a tool's
    // summary, the score, the language model's pick): its variants are
    // analysed once and the analysis is kept with the job - and made anew
    // for variants that are not the ones it was made from.
    void analysis_isMadeOncePerJobAndVariant() {
        MidiFile *origin = new MidiFile();
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 1536;
        prompt.endTick = 1920;
        prompt.channels = {3};
        prompt.notes = {{0, 3, 60}, {192, 3, 64}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {480, 2, note(0, 64, true)}, {900, 1, note(0, 64, false)},
                       {960, 2, note(0, 67, true)}, {1400, 1, note(0, 67, false)}});
        GeneratorService::Job job;
        job.mode = Mode::Continue;
        job.origin = origin;
        job.prompt = prompt;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const GeneratorService::Job *stored = service->job(id);
        QVERIFY(stored);
        QVERIFY(stored->analyses);
        QCOMPARE(stored->analyses->computed, 0);

        const QJsonObject first = GeneratorService::jobSummary(*stored);
        GeneratorService::jobSummary(*stored);
        QVERIFY(GeneratorService::variantNotes(*stored, 0, 50).value("success").toBool());
        const GeneratorService::Job copy = *stored; // a done callback's snapshot
        const GeneratedSplice::Analysis a = GeneratorService::analysis(copy, 0);
        QVERIFY(a.ok);
        QCOMPARE(a.promptNotesFound, 2);
        QCOMPARE(stored->analyses->computed, 1);
        QVERIFY(!GeneratorService::analysis(*stored, 3).ok); // no such variant
        QCOMPARE(stored->analyses->computed, 1);
        QVERIFY(GeneratorService::jobSummary(*stored) == first);

        // other variants under the same job: analysed anew
        GeneratorService::Job replaced = copy;
        tracks[1] << RawEvent{1440, 2, note(0, 72, true)} << RawEvent{1900, 1, note(0, 72, false)};
        replaced.variants = {MidiSnippet::writeSmf(480, tracks)};
        const GeneratedSplice::Analysis b = GeneratorService::analysis(replaced, 0);
        QVERIFY(b.ok);
        QCOMPARE(stored->analyses->computed, 2);
        QVERIFY(b.notes.size() > a.notes.size());
        delete origin;
    }

    // The Song Builder's picks run without thinking and with low effort on
    // every provider path, plans without a pick's cap - for that client only:
    // nothing is stored, and reloadSettings() returns to the stored values.
    void aiClient_transientRequestSettingsAreNotStored() {
        auto s = AppPaths::settings();
        s->setValue(QStringLiteral("AI/thinking_enabled"), true);
        s->setValue(QStringLiteral("AI/reasoning_effort"), QStringLiteral("high"));
        s->setValue(QStringLiteral("AI/max_token_enabled"), true);
        s->setValue(QStringLiteral("AI/max_token_limit"), 2000);
        AiClient client;
        client.reloadSettings();
        client.useTransientRequestSettings(false, QStringLiteral("low"), 4096);
        QVERIFY(!client.thinkingEnabled());
        QCOMPARE(client.reasoningEffort(), QStringLiteral("low"));
        QVERIFY(client.maxTokensEnabled());
        QCOMPARE(client.maxTokensLimit(), 4096);
        QCOMPARE(s->value(QStringLiteral("AI/thinking_enabled")).toBool(), true);
        QCOMPARE(s->value(QStringLiteral("AI/reasoning_effort")).toString(), QStringLiteral("high"));
        QCOMPARE(s->value(QStringLiteral("AI/max_token_limit")).toInt(), 2000);
        // 0 = no output limit; an empty effort keeps the one set
        client.useTransientRequestSettings(true, QString(), 0);
        QVERIFY(client.thinkingEnabled());
        QCOMPARE(client.reasoningEffort(), QStringLiteral("low"));
        QVERIFY(!client.maxTokensEnabled());
        client.reloadSettings();
        QVERIFY(client.thinkingEnabled());
        QCOMPARE(client.reasoningEffort(), QStringLiteral("high"));
        QVERIFY(client.maxTokensEnabled());
        QCOMPARE(client.maxTokensLimit(), 2000);
        for (const char *key : {"AI/thinking_enabled", "AI/reasoning_effort", "AI/max_token_enabled",
                                "AI/max_token_limit"}) {
            s->remove(QLatin1String(key));
        }
    }

    void buildPrompt_sources() {
        MidiFile *f = makeSong();
        GeneratorService::PromptSpec before;
        before.source = GeneratorService::PromptSpec::Source::BarsBefore;
        before.atTick = 4 * 768;
        before.bars = 2;
        const MidiSnippet::Result a = GeneratorService::buildPrompt(f, before);
        QVERIFY2(a.ok, qPrintable(a.error.english()));
        QCOMPARE(a.startTick, 2 * 768);
        QCOMPARE(a.notes.size(), 8 + 2);

        GeneratorService::PromptSpec range;
        range.source = GeneratorService::PromptSpec::Source::Range;
        range.startTick = 0;
        range.endTick = 768;
        range.trackIndexes = {1};
        const MidiSnippet::Result b = GeneratorService::buildPrompt(f, range);
        QVERIFY2(b.ok, qPrintable(b.error.english()));
        QCOMPARE(b.channels, QList<int>({0}));
        QCOMPARE(b.notes.size(), 4);

        GeneratorService::PromptSpec badTrack = range;
        badTrack.trackIndexes = {9};
        QVERIFY(!GeneratorService::buildPrompt(f, badTrack).ok);
        GeneratorService::PromptSpec selection;
        selection.source = GeneratorService::PromptSpec::Source::Selection;
        QVERIFY(!GeneratorService::buildPrompt(f, selection).ok);
        QVERIFY(!GeneratorService::buildPrompt(nullptr, before).ok);
    }

    void jobSummary_composeVariant() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, QByteArray("\xFF\x58\x04\x03\x02\x18\x08", 7)}});
        tracks.append({{0, 0, QByteArray("\xC0\x49", 2)},
                       {0, 2, note(0, 72, true)}, {240, 1, note(0, 72, false)},
                       {480, 2, note(0, 74, true)}, {700, 1, note(0, 74, false)}});
        tracks.append({{0, 2, note(9, 36, true)}, {30, 1, note(9, 36, false)},
                       {1440, 2, note(9, 38, true)}, {1470, 1, note(9, 38, false)}});
        GeneratorService::Job job;
        job.mode = Mode::Compose;
        job.seed = 7;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const GeneratorService::Job *stored = service->job(id);
        QVERIFY(stored);

        const QJsonObject summary = GeneratorService::jobSummary(*stored);
        QCOMPARE(summary.value("jobId").toInt(), id);
        QCOMPARE(summary.value("mode").toString(), QStringLiteral("compose"));
        QCOMPARE(summary.value("seed").toInt(), 7);
        const QJsonObject v = summary.value("variants").toArray().at(0).toObject();
        QCOMPARE(v.value("notes").toInt(), 4);
        QCOMPARE(v.value("firstBar").toInt(), 1);
        QCOMPARE(v.value("lastBar").toInt(), 2); // tick 1440 = bar 2 of 3/4 at 480 tpq
        const QJsonArray channels = v.value("channels").toArray();
        QCOMPARE(channels.size(), 2);
        QCOMPARE(channels.at(0).toObject().value("instrument").toString(), MidiFile::gmInstrumentNameEnglish(73));
        QCOMPARE(channels.at(0).toObject().value("lowest").toString(), QStringLiteral("C5"));
        QCOMPARE(channels.at(0).toObject().value("highest").toString(), QStringLiteral("D5"));
        QCOMPARE(channels.at(0).toObject().value("maxPolyphony").toInt(), 1);
        QCOMPARE(channels.at(1).toObject().value("instrument").toString(), QStringLiteral("Drums"));

        const QJsonObject notes = GeneratorService::variantNotes(*stored, 0, 3);
        QVERIFY(notes.value("success").toBool());
        QCOMPARE(notes.value("totalNotes").toInt(), 4);
        QVERIFY(notes.value("truncated").toBool());
        QCOMPARE(notes.value("meter").toString(), QStringLiteral("3/4"));
        const QJsonArray list = notes.value("notes").toArray();
        QCOMPARE(list.size(), 3);
        QCOMPARE(list.at(0).toObject().value("name").toString(), QStringLiteral("C2")); // drum 36 first
        QCOMPARE(list.at(1).toObject().value("pitch").toInt(), 72);
        QCOMPARE(list.at(1).toObject().value("duration").toInt(), 240);
        QVERIFY(!GeneratorService::variantNotes(*stored, 5, 10).value("success").toBool());
    }

    void continueJob_summaryNotesAndInsert() {
        MidiFile *origin = new MidiFile(); // 192 tpq, 4/4
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 1536;
        prompt.endTick = 1920;
        prompt.channels = {3};
        prompt.trackNames = {{3, QStringLiteral("Strings")}};
        prompt.notes = {{0, 3, 60}, {192, 3, 64}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {480, 2, note(0, 64, true)}, {900, 1, note(0, 64, false)},
                       {960, 2, note(0, 67, true)}, {1400, 1, note(0, 67, false)},
                       {1440, 2, note(0, 72, true)}, {1900, 1, note(0, 72, false)}});
        GeneratorService::Job job;
        job.mode = Mode::Continue;
        job.origin = origin;
        job.prompt = prompt;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const GeneratorService::Job *stored = service->job(id);

        const QJsonObject v = GeneratorService::jobSummary(*stored).value("variants").toArray().at(0).toObject();
        QCOMPARE(v.value("newNotes").toInt(), 2);
        QCOMPARE(v.value("firstBar").toInt(), 3); // document tick 1920
        QCOMPARE(v.value("lastBar").toInt(), 3);  // document tick 2112
        const QJsonObject ch = v.value("channels").toArray().at(0).toObject();
        QCOMPARE(ch.value("channel").toInt(), 3);
        QCOMPARE(ch.value("track").toString(), QStringLiteral("Strings"));
        QCOMPARE(ch.value("lowest").toString(), QStringLiteral("G4"));
        QCOMPARE(ch.value("highest").toString(), QStringLiteral("C5"));

        const QJsonObject notes = GeneratorService::variantNotes(*stored, 0, 50);
        QCOMPARE(notes.value("ticksPerQuarter").toInt(), 192);
        const QJsonArray list = notes.value("notes").toArray();
        QCOMPARE(list.size(), 2);
        QCOMPARE(list.at(0).toObject().value("tick").toInt(), 1920);
        QCOMPARE(list.at(0).toObject().value("channel").toInt(), 3);
        QCOMPARE(list.at(1).toObject().value("tick").toInt(), 2112);

        const int tracksBefore = origin->numTracks();
        const int stepsBefore = origin->protocol()->stepsBack();
        const QJsonObject r = service->insertVariant(id, 0, QStringLiteral("MidiPilot"));
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("insertedNotes").toInt(), 2);
        QCOMPARE(r.value("tracksCreated").toInt(), 1);
        QCOMPARE(r.value("firstBar").toInt(), 3);
        QCOMPARE(r.value("trackNames").toArray().at(0).toString(), QStringLiteral("Strings - gen v1"));
        QCOMPARE(origin->numTracks(), tracksBefore + 1);
        const QList<NoteOnEvent *> inserted = notesOn(origin, 3);
        QCOMPARE(inserted.size(), 2);
        QCOMPARE(inserted.at(0)->midiTime(), 1920);
        QCOMPARE(inserted.at(1)->midiTime(), 2112);
        QCOMPARE(origin->protocol()->stepsBack(), stepsBefore + 1);
        QCOMPARE(origin->protocol()->undoStep(origin->protocol()->stepsBack() - 1)->description(),
                 QStringLiteral("MidiPilot: MidiCreator insert v1 (2 notes)"));
        origin->protocol()->undo(false);
        QCOMPARE(origin->numTracks(), tracksBefore);
        QVERIFY(notesOn(origin, 3).isEmpty());

        // refusals
        QVERIFY(!service->insertVariant(id, 7, QString()).value("success").toBool());
        QVERIFY(!service->insertVariant(987654, 0, QString()).value("success").toBool());
        QVERIFY(!service->openVariant(id, 0, nullptr).value("success").toBool());
        delete origin; // the job's QPointer goes null
        const QJsonObject closed = service->insertVariant(id, 0, QString());
        QVERIFY(!closed.value("success").toBool());
        QVERIFY(closed.value("error").toString().contains("closed"));
    }

    void repitchJob_summaryNotesAndApply() {
        MidiFile *origin = makeSong();  // ch 0: beats 60, 61, 62, ... from tick 0
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 768;  // bar 2: beats 4..7 = pitches 64..67
        GeneratorService::Job job;
        job.mode = Mode::Inpaint;
        job.origin = origin;
        job.prompt = prompt;
        job.request.mode = Mode::Inpaint;
        job.request.model = QStringLiteral("orpheus-medium (native, own)");
        job.request.repitch = {{0, 0, 64}, {192, 0, 65}, {384, 0, 66}, {576, 0, 67}};
        job.pitches = {{70, -1, 66, 55}};  // changed, not reached, same, changed
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 2, note(0, 70, true)}, {180, 1, note(0, 70, false)}});
        job.variants = {MidiSnippet::writeSmf(192, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const GeneratorService::Job *stored = service->job(id);

        const QJsonObject summary = GeneratorService::jobSummary(*stored);
        QCOMPARE(summary.value("mode").toString(), QStringLiteral("repitch"));
        const QJsonObject v = summary.value("variants").toArray().at(0).toObject();
        QCOMPARE(v.value("notes").toInt(), 4);
        QCOMPARE(v.value("reached").toInt(), 3);
        QCOMPARE(v.value("changedPitches").toInt(), 2);
        const QJsonArray list = GeneratorService::variantNotes(*stored, 0, 50).value("notes").toArray();
        QCOMPARE(list.size(), 4);
        QCOMPARE(list.at(0).toObject().value("tick").toInt(), 768);
        QCOMPARE(list.at(0).toObject().value("newPitch").toInt(), 70);
        QCOMPARE(list.at(1).toObject().value("newPitch").toInt(), -1);

        // the user changed the last note meanwhile: it is left alone
        origin->protocol()->startNewAction(QStringLiteral("edit"));
        notesOn(origin, 0).at(7)->setNote(40);
        origin->protocol()->endAction();
        const int stepsBefore = origin->protocol()->stepsBack();
        const QJsonObject r = service->insertVariant(id, 0, QStringLiteral("MidiPilot"));  // = applyRepitch
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("changedNotes").toInt(), 1);
        QCOMPARE(r.value("missingNotes").toInt(), 1);
        QList<NoteOnEvent *> notes = notesOn(origin, 0);
        QCOMPARE(notes.at(4)->note(), 70);
        QCOMPARE(notes.at(5)->note(), 65);
        QCOMPARE(notes.at(6)->note(), 66);
        QCOMPARE(notes.at(7)->note(), 40);
        QCOMPARE(notes.at(4)->offEvent()->midiTime(), 768 + 180);  // only the pitch changed
        QCOMPARE(origin->protocol()->stepsBack(), stepsBefore + 1);
        QCOMPARE(origin->protocol()->undoStep(origin->protocol()->stepsBack() - 1)->description(),
                 QStringLiteral("MidiPilot: MidiCreator re-pitch v1 (1 note)"));
        origin->protocol()->undo(false);
        QCOMPARE(notesOn(origin, 0).at(4)->note(), 64);

        // refusals: no pitches for that variant, a closed document
        QVERIFY(!service->applyRepitch(id, 3, QString()).value("success").toBool());
        delete origin;
        QVERIFY(service->applyRepitch(id, 0, QString()).value("error").toString().contains("closed"));
    }

    // Re-pitched notes never stack on a key: a new pitch the chord already has
    // at that onset is left out, and a note of the new pitch that still sounds
    // there ends at it - inside the one undo step.
    void repitch_oneNotePerKeyAndOnset() {
        MidiFile *origin = makeSong();  // ch 0: beats 60, 61, 62, ...
        origin->channel(0)->insertNote(60, 768, 948, 90, origin->track(1), false);  // beat 4: a chord 64 + 60
        origin->channel(0)->insertNote(72, 0, 2000, 90, origin->track(1), false);   // a 72 held over beat 5
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 768;
        GeneratorService::Job job;
        job.mode = Mode::Inpaint;
        job.origin = origin;
        job.prompt = prompt;
        job.request.mode = Mode::Inpaint;
        job.request.model = QStringLiteral("orpheus-medium (native, own)");
        job.request.repitch = {{0, 0, 64}, {192, 0, 65}};
        job.pitches = {{60, 72}};  // 64 -> 60 (the chord has it), 65 -> 72 (held there)
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const QJsonObject r = service->applyRepitch(id, 0, QStringLiteral("MidiPilot"));
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("changedNotes").toInt(), 1);
        QCOMPARE(r.value("duplicatesLeftOut").toInt(), 1);
        int sixties = 0;
        NoteOnEvent *held = nullptr, *repitched = nullptr;
        for (NoteOnEvent *on : notesOn(origin, 0)) {
            if (on->midiTime() == 768 && on->note() == 60) ++sixties;
            if (on->midiTime() == 0 && on->note() == 72) held = on;
            if (on->midiTime() == 960) repitched = on;
        }
        QCOMPARE(sixties, 1);  // the 64 stayed a 64
        QVERIFY(held && repitched);
        QCOMPARE(repitched->note(), 72);
        QCOMPARE(held->offEvent()->midiTime(), 960);
        origin->protocol()->undo(false);
        QCOMPARE(held->offEvent()->midiTime(), 2000);
        QCOMPARE(repitched->note(), 65);
        delete origin;
    }

    // A note left out keeps its old pitch - which may be the new pitch of a
    // note accepted before it: 60 -> 64 looks free while the 64 goes to 67,
    // but that 64 stays (the chord has a 67), so the 60 must stay a 60 too.
    void repitch_aNoteLeftOutKeepsItsKeyFree() {
        MidiFile *origin = makeSong();
        MidiTrack *track = origin->track(1);
        origin->channel(5)->insertNote(60, 3072, 3200, 90, track, false);
        origin->channel(5)->insertNote(64, 3072, 3200, 90, track, false);
        origin->channel(5)->insertNote(67, 3072, 3200, 90, track, false); // not selected
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 3072;
        GeneratorService::Job job;
        job.mode = Mode::Inpaint;
        job.origin = origin;
        job.prompt = prompt;
        job.request.mode = Mode::Inpaint;
        job.request.model = QStringLiteral("orpheus-medium (native, own)");
        job.request.repitch = {{0, 5, 60}, {0, 5, 64}};
        job.pitches = {{64, 67}};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const int steps = origin->protocol()->stepsBack();
        const QJsonObject r = service->applyRepitch(id, 0, QStringLiteral("MidiPilot"));
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("changedNotes").toInt(), 0);
        QCOMPARE(r.value("duplicatesLeftOut").toInt(), 2);
        QList<int> pitches;
        for (NoteOnEvent *on : notesOn(origin, 5)) {
            if (on->midiTime() == 3072) pitches << on->note();
        }
        std::sort(pitches.begin(), pitches.end());
        QCOMPARE(pitches, (QList<int>{60, 64, 67})); // never two notes on one key
        QCOMPARE(origin->protocol()->stepsBack(), steps); // nothing changed, no undo step
        delete origin;
    }

    // A job the Song Plan or the Creator placed itself is not inserted again
    // by a tool, and during a live session nothing is inserted or opened.
    void insertVariant_refusedForOwnedJobsAndLiveSessions() {
        MidiFile *origin = makeSong();
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 768;
        GeneratorService::Job job;
        job.mode = Mode::Inpaint;
        job.origin = origin;
        job.prompt = prompt;
        job.request.mode = Mode::Inpaint;
        job.request.model = QStringLiteral("orpheus-medium (native, own)");
        job.request.repitch = {{0, 0, 64}};
        job.pitches = {{70}};
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 2, note(0, 70, true)}, {180, 1, note(0, 70, false)}});
        job.variants = {MidiSnippet::writeSmf(192, tracks)};
        GeneratorService *service = GeneratorService::instance();
        QObject owner;
        GeneratorService::Job owned = job;
        owned.owner = &owner;
        const int ownedId = service->addJobForTests(owned);
        const int steps = origin->protocol()->stepsBack();
        QVERIFY(!service->insertVariant(ownedId, 0, QStringLiteral("MidiPilot")).value("success").toBool());
        QVERIFY(!service->applyRepitch(ownedId, 0, QStringLiteral("MidiPilot")).value("success").toBool());
        QCOMPARE(origin->protocol()->stepsBack(), steps);

        const int id = service->addJobForTests(job);
        service->setLiveSessionCheck([]() { return true; });
        const QJsonObject live = service->insertVariant(id, 0, QStringLiteral("MidiPilot"));
        const QJsonObject opened = service->openVariant(id, 0, nullptr);
        service->setLiveSessionCheck(nullptr);
        QVERIFY(!live.value("success").toBool());
        QVERIFY(live.value("error").toString().contains(QStringLiteral("live collaboration session")));
        QCOMPARE(origin->protocol()->stepsBack(), steps);
        QVERIFY(!opened.value("success").toBool());
        // after the session the same insert works
        QVERIFY(service->insertVariant(id, 0, QStringLiteral("MidiPilot")).value("success").toBool());
        delete origin;
    }

    // Phase 54, the display bridge: under a translator that alters every
    // sentence, what goes to the AI (a tool result's "error" and "backend",
    // the job summary) stays English, the out-parameter a widget shows is the
    // translated text, and every decision is the one made without it.
    void displayBridge_toolTextsStayEnglishUnderATranslator() {
        MidiFile *origin = makeSong();
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 768;
        GeneratorService::Job job;
        job.mode = Mode::Inpaint;
        job.origin = origin;
        job.prompt = prompt;
        job.request.mode = Mode::Inpaint;
        job.request.model = QStringLiteral("orpheus-medium (native, own)");
        job.request.repitch = {{0, 0, 64}};
        job.pitches = {{70}};
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 2, note(0, 70, true)}, {180, 1, note(0, 70, false)}});
        job.variants = {MidiSnippet::writeSmf(192, tracks)};
        job.backend = GeneratorService::instance()->backendName(job.request.model);
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const int steps = origin->protocol()->stepsBack();

        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        service->setLiveSessionCheck([]() { return true; });
        UiText shown;
        const QJsonObject live = service->insertVariant(id, 0, QStringLiteral("MidiPilot"), false, &shown);
        const UiText refusal = service->liveSessionRefusal();
        service->setLiveSessionCheck(nullptr);
        QVERIFY(!live.value("success").toBool());  // the same decision as without the translator
        QCOMPARE(origin->protocol()->stepsBack(), steps);
        const QString english = live.value("error").toString();
        QVERIFY2(english.contains(QStringLiteral("live collaboration session")), qPrintable(english));
        QCOMPARE(shown.english(), english);
        QCOMPARE(refusal.english(), english);
        QCOMPARE(shown.display(), ScramblingTranslator::scramble(english));  // the widget's text is translated
        QVERIFY(!shown.display().contains(QStringLiteral("live collaboration")));

        // I18N-039: the "backend" the AI reads is English, the tab's text is not
        const QJsonObject summary = GeneratorService::jobSummary(*service->job(id));
        QCOMPARE(summary.value("backend").toString(), QStringLiteral("this PC"));
        QCOMPARE(service->backendName(job.request.model).display(), ScramblingTranslator::scramble(QStringLiteral("this PC")));

        // a refusal of start(): English for the tool, translated for the tab, no run either way
        MidiComposerBackend::Request request;
        request.mode = Mode::Compose;
        request.model = QStringLiteral("Orpheus Medium Base Model");
        request.instruments = {QStringLiteral("No Such Instrument")};
        AppPaths::settings()->setValue(QStringLiteral("Generator/orpheus_url"), QStringLiteral("http://127.0.0.1:9"));
        UiText error;
        QCOMPARE(service->start(request, MidiSnippet::Result(), nullptr, QStringLiteral("test"), nullptr, &error), 0);
        AppPaths::settings()->remove(QStringLiteral("Generator/orpheus_url"));
        service->reloadSettings();
        QVERIFY2(error.english().contains(QStringLiteral("No Such Instrument")), qPrintable(error.english()));
        QVERIFY2(error.display().contains(QStringLiteral("No Such Instrument")), qPrintable(error.display()));  // a name stays
        QVERIFY(error.display() != error.english());
        QVERIFY(!service->isBusy());

        // after the session the same insert works
        QVERIFY(service->insertVariant(id, 0, QStringLiteral("MidiPilot")).value("success").toBool());
        delete origin;
    }

    // A continuation goes into the track that plays its channel in the
    // prompt's bars - growing a piece step by step adds no track per step -
    // or, asked for, into a new one; never two notes on one key at one onset.
    void insertVariant_intoTheChannelsTrack() {
        MidiFile *origin = makeSong();  // "Strings" on ch 3: one whole note per bar
        MidiTrack *strings = origin->track(2);
        QCOMPARE(strings->name(), QStringLiteral("Strings"));
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 1536;
        prompt.endTick = 3072;
        prompt.channels = {3};
        prompt.trackNames = {{3, QStringLiteral("Strings")}};
        prompt.notes = {{0, 3, 50}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 50, true)}, {400, 1, note(0, 50, false)},          // the prompt note
                       {960, 2, note(0, 67, true)}, {1400, 1, note(0, 67, false)},
                       {1440, 2, note(0, 72, true)}, {1900, 1, note(0, 72, false)},
                       {1920, 2, note(0, 51, true)}, {2200, 1, note(0, 51, false)}});    // bar 4 has this 51
        GeneratorService::Job job;
        job.mode = Mode::Continue;
        job.origin = origin;
        job.prompt = prompt;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const int tracksBefore = origin->numTracks();
        QJsonObject r = service->insertVariant(id, 0, QStringLiteral("MidiPilot"));
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("tracksCreated").toInt(), 0);
        QCOMPARE(r.value("intoTracks").toArray().at(0).toString(), QStringLiteral("Strings"));
        QCOMPARE(r.value("insertedNotes").toInt(), 2);
        QCOMPARE(r.value("duplicatesLeftOut").toInt(), 1);
        QCOMPARE(origin->numTracks(), tracksBefore);
        QList<NoteOnEvent *> notes = notesOn(origin, 3);
        QCOMPARE(int(notes.size()), 6);
        for (NoteOnEvent *on : notes) QCOMPARE(on->track(), strings);
        origin->protocol()->undo(false);
        QCOMPARE(int(notesOn(origin, 3).size()), 4);
        // asked for: new tracks, named without stacking marks
        r = service->insertVariant(id, 0, QStringLiteral("MidiPilot"), true);
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("tracksCreated").toInt(), 1);
        QCOMPARE(r.value("trackNames").toArray().at(0).toString(), QStringLiteral("Strings - gen v1"));
        QCOMPARE(origin->numTracks(), tracksBefore + 1);
        delete origin;
    }

    // Who may start when: a song build holds the generator between its
    // sections; only work on this PC shuts other work on this PC out, and a
    // build waiting for the user's pick uses no device.
    void reservation_onlyTheHolderStarts() {
        GeneratorService *service = GeneratorService::instance();
        QObject builder, other;
        const UiText held = UiText::verbatim(QStringLiteral("A song is being built."));
        QVERIFY(service->refusalFor(QString(), &other).isEmpty());
        QVERIFY(service->reserve(&builder, held, false));
        QVERIFY(!service->reserve(&other, UiText::verbatim(QStringLiteral("mine")), false));  // nobody takes it over
        QCOMPARE(service->refusalFor(QString(), &other), held);
        QCOMPARE(service->refusalFor(QStringLiteral("Some Model (native)")), held);
        QCOMPARE(service->blockedReason(), held);
        QVERIFY(service->refusalFor(QString(), &builder).isEmpty());
        MidiComposerBackend::Request request;
        request.mode = Mode::Compose;
        UiText error;
        QCOMPARE(service->start(request, MidiSnippet::Result(), nullptr, QStringLiteral("test"), nullptr, &error, &other), 0);
        QCOMPARE(error, held);
        // a build on a Space keeps no transcription out; one on this PC does,
        // except while it waits for the user's pick
        QVERIFY(service->localWorkRefusal().isEmpty());
        QVERIFY(service->reserve(&builder, held, true));
        QVERIFY(!service->localWorkRefusal().isEmpty());
        service->setReservationWaiting(&builder, true);
        QVERIFY(service->localWorkRefusal().isEmpty());
        service->setReservationWaiting(&builder, false);
        service->release(&other);  // not the holder: changes nothing
        QCOMPARE(service->refusalFor(QString(), &other), held);
        service->release(&builder);
        QVERIFY(service->refusalFor(QString(), &other).isEmpty());
        QVERIFY(service->localWorkRefusal().isEmpty());

        // the other work on this PC (a transcription) refuses runs on this PC only
        service->setBlocker([]() { return UiText::verbatim(QStringLiteral("A transcription is running.")); });
        QCOMPARE(service->refusalFor(QStringLiteral("Some Model (native)")).english(),
                 QStringLiteral("A transcription is running."));
        QCOMPARE(service->deviceRefusal(QStringLiteral("orpheus-medium (native, own)")).english(),
                 QStringLiteral("A transcription is running."));
        QVERIFY(service->refusalFor(QString()).isEmpty());                                       // the Space's default
        QVERIFY(service->refusalFor(QStringLiteral("Orpheus Medium Base Model")).isEmpty());   // the Orpheus Space
        service->setBlocker({});
        QVERIFY(service->refusalFor(QStringLiteral("Some Model (native)")).isEmpty());
    }

    // The jobs are kept per caller: a build's sections do not push an agent's
    // variants out before they are used.
    void jobs_keptPerCaller() {
        GeneratorService *service = GeneratorService::instance();
        GeneratorService::Job agent;
        agent.source = QStringLiteral("MidiPilot (kept per caller)");
        agent.modelNote = UiText::verbatim(QStringLiteral("The model cannot be given 7/8 - it chooses that itself."));
        const int agentJob = service->addJobForTests(agent);
        QCOMPARE(GeneratorService::jobSummary(*service->job(agentJob)).value("modelNote").toString(),
                 agent.modelNote.english());
        QObject build;
        GeneratorService::Job section;
        section.source = QStringLiteral("the Song Builder");
        section.owner = &build;
        for (int i = 0; i < 10; ++i) service->addJobForTests(section);
        QVERIFY(service->job(agentJob));
        int buildJobs = 0;
        for (int id : service->jobIds()) {
            const GeneratorService::Job *j = service->job(id);
            if (j && j->owner == &build) ++buildJobs;
        }
        QCOMPARE(buildJobs, 2);  // a build keeps its own copy: few of its jobs stay
        // the caller's own newer jobs do push it out: six per caller
        for (int i = 0; i < 6; ++i) service->addJobForTests(agent);
        QVERIFY(!service->job(agentJob));
    }

    void repitch_needsANativeOrpheusModel() {
        GeneratorService *service = GeneratorService::instance();
        MidiComposerBackend::Request request;
        request.mode = Mode::Inpaint;
        request.model = QStringLiteral("Orpheus Medium Base Model");  // the Space: no inpainting
        request.repitch = {{0, 0, 60}};
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.smf = QByteArray("MThd");
        UiText error;
        QCOMPARE(service->start(request, prompt, nullptr, QStringLiteral("test"), nullptr, &error), 0);
        QVERIFY(error.english().contains("native Orpheus"));
    }

    // What one run reads and writes, and what a summary says when the request
    // was more than that - no variant that is silently shorter than asked.
    void runBudget_perBackendAndLengthCuts() {
        const GeneratorService::RunBudget space = GeneratorService::runBudget(QString());
        QCOMPARE(space.promptEvents, 480);
        QCOMPARE(space.generateEvents, 1024);
        QCOMPARE(GeneratorService::promptBudget(QString()), 480);
        // the Orpheus Space writes tokens: its 1024 are about 465 notes
        const GeneratorService::RunBudget orpheus =
            GeneratorService::runBudget(QStringLiteral("Orpheus Large Base Model"));
        QCOMPARE(orpheus.promptEvents, 2000);
        QCOMPARE(orpheus.generateEvents, 465);

        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 2, note(0, 60, true)}, {100, 1, note(0, 60, false)}});
        GeneratorService::Job job;
        job.mode = Mode::Compose;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        job.request.generateEvents = 256;
        QVERIFY(!GeneratorService::jobSummary(job).contains("lengthPerRunMaximum"));
        job.request.model = QStringLiteral("Orpheus Large Base Model");
        job.request.generateEvents = 1000;
        const QJsonObject cut = GeneratorService::jobSummary(job);
        QCOMPARE(cut.value("lengthAsked").toInt(), 1000);
        QCOMPARE(cut.value("lengthPerRunMaximum").toInt(), 465);
    }

    // How densely each model writes is learned from its runs: a moving average
    // per model in the settings (where it runs is no part of the name), only
    // from plausible runs - and the budgets ask with it.
    void density_learnedPerModelFromItsRuns() {
        auto s = AppPaths::settings();
        s->remove(QStringLiteral("Generator/density"));
        const QString large = QStringLiteral("generic pretrain model (tv2o-large) by skytnt");
        QCOMPARE(GeneratorService::densityKey(large), QStringLiteral("tv2o-large"));
        QCOMPARE(GeneratorService::densityKey(QStringLiteral("generic pretrain model (tv2o-medium) by skytnt with jpop lora")),
                 QStringLiteral("tv2o-medium-jpop"));
        QCOMPARE(GeneratorService::densityKey(QStringLiteral("Orpheus Large Base Model")),
                 QStringLiteral("orpheus-large-base"));
        QCOMPARE(GeneratorService::densityKey(QStringLiteral("Music-Llama-Medium (native)")),
                 QStringLiteral("music-llama-medium"));
        QCOMPARE(GeneratorService::densityKey(QString()), QStringLiteral("default"));

        QCOMPARE(GeneratorService::learnedDensity(large), 0.0); // nothing learned yet: the defaults
        QCOMPARE(SongPlan::budgetDensity(GeneratorService::learnedDensity(large)), SongPlan::kBudgetPerVoiceQuarter);
        GeneratorService::recordDensity(large, 5.0);
        QCOMPARE(GeneratorService::learnedDensity(large), 5.0);
        GeneratorService::recordDensity(large, 3.0);
        QCOMPARE(GeneratorService::learnedDensity(large), 4.4); // 5 + 0.3 x (3 - 5)
        GeneratorService::recordDensity(large, -1.0);           // an implausible run changes nothing
        QCOMPARE(GeneratorService::learnedDensity(large), 4.4);
        QCOMPARE(s->value(QStringLiteral("Generator/density/tv2o-large")).toDouble(), 4.4);
        QCOMPARE(SongPlan::budgetDensity(GeneratorService::learnedDensity(large)), 4.4 * 1.2);
        // another model learns its own
        QCOMPARE(GeneratorService::learnedDensity(QStringLiteral("generic pretrain model (tv2o-medium) by skytnt")), 0.0);

        // one finished run, measured: two voices, an eighth note each all the
        // way through 8 bars of 4/4 - 128 notes
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        for (int ch = 0; ch < 2; ++ch) {
            QList<RawEvent> t;
            t.append({0, 0, QByteArray(1, char(0xC0 | ch)) + char(ch == 0 ? 73 : 32)});
            for (int i = 0; i < 64; ++i) {
                const int pitch = 60 + ch * 12 + i % 5;
                t.append({i * 240, 2, note(ch, pitch, true)});
                t.append({i * 240 + 200, 1, note(ch, pitch, false)});
            }
            tracks.append(t);
        }
        GeneratorService::Job job;
        job.mode = Mode::Compose;
        job.request.model = QStringLiteral("Music-Llama-Medium (native)");
        job.request.generateEvents = 256;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        const QString sameModel = QStringLiteral("Music-Llama-Medium"); // on another backend
        QCOMPARE(GeneratorService::recordRunDensity(job, 0, 0, 8, 4.0, 2), 2.0); // 128 / (8 x 4 x 2)
        QCOMPARE(GeneratorService::learnedDensity(sameModel), 2.0);
        // a window it covers less than half of, with room left in its budget: no sample
        QCOMPARE(GeneratorService::recordRunDensity(job, 0, 0, 20, 4.0, 2), -1.0);
        QCOMPARE(GeneratorService::learnedDensity(sameModel), 2.0);
        // ... a run that used up its budget is one: the bars it covered are the measure
        job.request.generateEvents = 160;
        QCOMPARE(GeneratorService::recordRunDensity(job, 0, 0, 20, 4.0, 2), 2.0);
        QCOMPARE(GeneratorService::recordRunDensity(job, 7, 0, 8, 4.0, 2), -1.0); // no such variant
        s->remove(QStringLiteral("Generator/density"));
    }

    // A summary made from the metrics of the placed part describes that part:
    // the channels that are kept, inside the window - the numbers the variant
    // score was made from, not the whole file.
    void variantSummary_fromTheMetricsOfThePlacedPart() {
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.channels = {1, 2};
        prompt.programs = {{1, 73}, {2, 48}};
        prompt.trackNames = {{1, QStringLiteral("Flute")}, {2, QStringLiteral("Strings")}};
        prompt.notes = {{0, 1, 72}, {0, 2, 48}};
        // the model numbers its channels anew: document channels 1 and 2 come back as 0 and 1
        QList<RawEvent> flute = {{0, 0, QByteArray("\xC0\x49", 2)},
                                 {0, 2, note(0, 72, true)}, {400, 1, note(0, 72, false)}};
        QList<RawEvent> strings = {{0, 0, QByteArray("\xC1\x30", 2)},
                                   {0, 2, note(1, 48, true)}, {400, 1, note(1, 48, false)}};
        for (int i = 0; i < 8; ++i) {
            const int at = 1920 + i * 480;
            flute.append({at, 2, note(0, 74 + i, true)});
            flute.append({at + 400, 1, note(0, 74 + i, false)});
        }
        for (int i = 0; i < 4; ++i) {
            const int at = 1920 + i * 960;
            strings.append({at, 2, note(1, 50 + i, true)});
            strings.append({at + 900, 1, note(1, 50 + i, false)});
        }
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append(flute);
        tracks.append(strings);
        GeneratorService::Job job;
        job.mode = Mode::Continue;
        job.prompt = prompt;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};

        const GeneratedSplice::Analysis a = GeneratedSplice::analyze(job.variants.at(0), &job.prompt);
        QVERIFY(a.ok);
        // the instruments are keyed like the notes: by document channel
        QCOMPARE(a.programs.value(1, -1), 73);
        QCOMPARE(a.programs.value(2, -1), 48);

        // the whole variant: both instruments
        const QJsonObject whole = GeneratorService::jobSummary(job).value("variants").toArray().at(0).toObject();
        QCOMPARE(whole.value("newNotes").toInt(), 12);
        QCOMPARE(whole.value("channels").toArray().size(), 2);

        // only the strings are kept, and only the first bar counts
        GeneratedSplice::MetricsScope scope;
        scope.startTick = 1920;
        scope.endTick = 1920 + 1920;
        scope.placedOnly = true;
        scope.channels = {2};
        const QJsonObject kept = GeneratorService::variantSummary(job, 0, GeneratedSplice::metrics(a, scope));
        QCOMPARE(kept.value("variant").toInt(), 1);
        QCOMPARE(kept.value("newNotes").toInt(), 2);
        const QJsonArray channels = kept.value("channels").toArray();
        QCOMPARE(channels.size(), 1);
        QCOMPARE(channels.at(0).toObject().value("channel").toInt(), 2);
        QCOMPARE(channels.at(0).toObject().value("track").toString(), QStringLiteral("Strings"));
        QCOMPARE(channels.at(0).toObject().value("notes").toInt(), 2);
    }

    // Re-pitch: how much of the selection reached the model is in the summary,
    // and the model's reading budget cuts the context before the selection by
    // whole bars - not the selection itself.
    void repitch_saysWhatReachedTheModel() {
        GeneratorService::Job job;
        job.mode = Mode::Inpaint;
        job.request.mode = Mode::Inpaint;
        job.request.repitch = {{0, 0, 64}, {192, 0, 65}, {384, 0, 66}, {576, 0, 67}};
        job.repitchSelected = 6; // two more were selected, in bars dropped from the prompt
        job.prompt.barsDropped = 1;
        job.pitches = {{70, 71, 72, 73}};
        job.variants = {QByteArray("MThd")};
        const QJsonObject summary = GeneratorService::jobSummary(job);
        const QJsonObject sent = summary.value("prompt").toObject();
        QCOMPARE(sent.value("selectedNotes").toInt(), 6);
        QCOMPARE(sent.value("notesSent").toInt(), 4);
        QCOMPARE(sent.value("barsDroppedToFit").toInt(), 1);
        const QJsonObject v = summary.value("variants").toArray().at(0).toObject();
        QCOMPARE(v.value("selected").toInt(), 6);
        QCOMPARE(v.value("notes").toInt(), 4);

        // bars 3-4 of the melody selected, two bars of context wanted, a model
        // that reads only a few events: the first context bar goes, every
        // selected note stays
        MidiFile *song = makeSong();
        Selection::setFile(song);
        Selection *selection = Selection::forFile(song);
        QList<MidiEvent *> picked;
        for (NoteOnEvent *on : notesOn(song, 0)) {
            if (on->midiTime() >= 2 * 768) picked << on;
        }
        QCOMPARE(picked.size(), 8);
        selection->setSelection(picked);
        QList<MidiComposerBackend::NoteRef> notes;
        const MidiSnippet::Result r = GeneratorService::buildRepitchPrompt(song, 2, 6, &notes);
        QVERIFY2(r.ok, qPrintable(r.error.english()));
        QCOMPARE(notes.size(), 8);
        QCOMPARE(r.barsDropped, 1);
        QCOMPARE(r.startTick, 768);
        selection->setSelection({});
        Selection::forgetFile(song);
        delete song;
    }

    void insert_refusesComposeJobs() {
        GeneratorService::Job job;
        job.mode = Mode::Compose;
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 2, note(0, 60, true)}, {100, 1, note(0, 60, false)}});
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        QVERIFY(!service->insertVariant(id, 0, QString()).value("success").toBool());
    }

    void pitchNames() {
        QCOMPARE(GeneratorService::pitchName(60), QStringLiteral("C4"));
        QCOMPARE(GeneratorService::pitchName(61), QStringLiteral("C#4"));
        QCOMPARE(GeneratorService::pitchName(0), QStringLiteral("C-1"));
        QCOMPARE(GeneratorService::pitchName(127), QStringLiteral("G9"));
    }

    // ---- the transcriber's tools (TranscribeTools): schemas, transcribe_audio's
    // ---- arguments as a request, a finished job as the report a language model
    // ---- reads, and the hook into these tools. LAST: the hook stays installed.

private:
    static QJsonObject transcribeArgs(std::initializer_list<QPair<QString, QJsonValue>> pairs) {
        QJsonObject o;
        for (const auto &p : pairs) o.insert(p.first, p.second);
        return o;
    }

private slots:
    void transcribe_schemas() {
        const QJsonArray tools = TranscribeTools::schemas();
        QCOMPARE(int(tools.size()), 3);
        QStringList names;
        for (const QJsonValue &t : tools) {
            const QJsonObject fn = t.toObject().value(QStringLiteral("function")).toObject();
            names << fn.value(QStringLiteral("name")).toString();
            QVERIFY(fn.value(QStringLiteral("strict")).toBool());
            const QJsonObject params = fn.value(QStringLiteral("parameters")).toObject();
            QCOMPARE(params.value(QStringLiteral("additionalProperties")).toBool(true), false);
            // strict mode: every property is required (optional ones allow null)
            QCOMPARE(int(params.value(QStringLiteral("required")).toArray().size()),
                     int(params.value(QStringLiteral("properties")).toObject().size()));
        }
        QCOMPARE(names, (QStringList{QStringLiteral("get_transcription_options"), QStringLiteral("transcribe_audio"),
                                     QStringLiteral("compare_with_recording")}));
        QVERIFY(TranscribeTools::handles(QStringLiteral("transcribe_audio")));
        QVERIFY(TranscribeTools::isAsync(QStringLiteral("transcribe_audio")));
        QVERIFY(TranscribeTools::handles(QStringLiteral("compare_with_recording")));
        QVERIFY(TranscribeTools::isAsync(QStringLiteral("compare_with_recording")));
        QVERIFY(!TranscribeTools::isAsync(QStringLiteral("get_transcription_options")));
        QVERIFY(!TranscribeTools::handles(QStringLiteral("generate_midi")));
        // the instrument names an argument may carry are the model's 35
        const QJsonObject props = tools.at(1).toObject().value(QStringLiteral("function")).toObject()
                                      .value(QStringLiteral("parameters")).toObject().value(QStringLiteral("properties")).toObject();
        const QJsonArray instrumentEnum = props.value(QStringLiteral("instruments")).toObject().value(QStringLiteral("anyOf"))
                                              .toArray().at(0).toObject().value(QStringLiteral("items")).toObject()
                                              .value(QStringLiteral("enum")).toArray();
        QCOMPARE(int(instrumentEnum.size()), 35);
        QVERIFY(instrumentEnum.contains(QStringLiteral("acoustic_guitar")));
        QVERIFY(instrumentEnum.contains(QStringLiteral("drums")));
    }

    void transcribe_requestDefaults() {
        TranscribeService::Request r;
        bool open = false;
        QCOMPARE(TranscribeTools::requestFromArgs(transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("C:/music/song.mp3")}}), &r, &open),
                 QString());
        QCOMPARE(r.audioPath, QStringLiteral("C:/music/song.mp3"));
        QVERIFY(r.model.isEmpty());
        QVERIFY(r.instruments.isEmpty());
        QCOMPARE(r.tempo, TranscribeService::Request::Tempo::Detect);
        QCOMPARE(r.bpm, 120.0);
        QCOMPARE(r.tempoMap, -1);
        QCOMPARE(r.beatsPerBar, 0);
        QVERIFY(!r.quantize);
        QCOMPARE(r.readings, 1);
        QCOMPARE(r.agreement, 0);
        QVERIFY(r.markUnsure);
        QVERIFY(r.findInstruments);
        QVERIFY(open);
        // nulls are the defaults too (strict mode sends every key)
        QCOMPARE(TranscribeTools::requestFromArgs(
                     transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("C:/a.wav")}, {QStringLiteral("model"), QJsonValue()},
                           {QStringLiteral("instruments"), QJsonValue()}, {QStringLiteral("tempo"), QJsonValue()},
                           {QStringLiteral("bpm"), QJsonValue()}, {QStringLiteral("tempoChanges"), QJsonValue()},
                           {QStringLiteral("beatsPerBar"), QJsonValue()}, {QStringLiteral("quantize"), QJsonValue()},
                           {QStringLiteral("readings"), QJsonValue()}, {QStringLiteral("agreement"), QJsonValue()},
                           {QStringLiteral("markUnsure"), QJsonValue()}, {QStringLiteral("findInstruments"), QJsonValue()},
                           {QStringLiteral("openAsTab"), QJsonValue()}}),
                     &r, &open),
                 QString());
        QCOMPARE(r.tempo, TranscribeService::Request::Tempo::Detect);
        QCOMPARE(r.readings, 1);
        QCOMPARE(r.agreement, 0);
        QVERIFY(r.markUnsure);
        QVERIFY(open);
    }

    void transcribe_requestEveryLever() {
        TranscribeService::Request r;
        bool open = true;
        const QJsonObject a = transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("D:/take 3.wav")},
                                    {QStringLiteral("model"), QStringLiteral("muscriptor-medium (native, own)")},
                                    {QStringLiteral("instruments"), QJsonArray{QStringLiteral("Acoustic Guitar"), QStringLiteral("drums"),
                                                                              QStringLiteral("acoustic_guitar")}},
                                    {QStringLiteral("tempo"), QStringLiteral("fixed")},
                                    {QStringLiteral("bpm"), 96.5},
                                    {QStringLiteral("tempoChanges"), QStringLiteral("one")},
                                    {QStringLiteral("beatsPerBar"), 3},
                                    {QStringLiteral("quantize"), true},
                                    {QStringLiteral("readings"), 4},
                                    {QStringLiteral("agreement"), 3},
                                    {QStringLiteral("markUnsure"), false},
                                    {QStringLiteral("findInstruments"), false},
                                    {QStringLiteral("openAsTab"), false}});
        QCOMPARE(TranscribeTools::requestFromArgs(a, &r, &open), QString());
        QCOMPARE(r.model, QStringLiteral("muscriptor-medium (native, own)"));
        // a label is understood as its name; no instrument twice; the caller's order
        QCOMPARE(r.instruments, (QStringList{QStringLiteral("acoustic_guitar"), QStringLiteral("drums")}));
        QCOMPARE(r.tempo, TranscribeService::Request::Tempo::Fixed);
        QCOMPARE(r.bpm, 96.5);
        QCOMPARE(r.tempoMap, 0);
        QCOMPARE(r.beatsPerBar, 3);
        QVERIFY(r.quantize);
        QCOMPARE(r.readings, 4);
        QCOMPARE(r.agreement, 3);
        QVERIFY(!r.markUnsure);
        QVERIFY(!r.findInstruments);
        QVERIFY(!open);
        QJsonObject follow = a;
        follow[QStringLiteral("tempoChanges")] = QStringLiteral("follow");
        QCOMPARE(TranscribeTools::requestFromArgs(follow, &r, &open), QString());
        QCOMPARE(r.tempoMap, 1);
    }

    void transcribe_requestRefusals_data() {
        QTest::addColumn<QJsonObject>("arguments");
        QTest::addColumn<QString>("mentions");
        const QPair<QString, QJsonValue> path{QStringLiteral("audioPath"), QStringLiteral("C:/a.wav")};
        QTest::newRow("no path") << transcribeArgs({}) << QStringLiteral("audioPath");
        QTest::newRow("relative path") << transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("song.wav")}}) << QStringLiteral("absolute");
        QTest::newRow("unknown instrument") << transcribeArgs({path, {QStringLiteral("instruments"), QJsonArray{QStringLiteral("drums"), QStringLiteral("kazoo")}}})
                                            << QStringLiteral("kazoo");
        QTest::newRow("instruments not a list") << transcribeArgs({path, {QStringLiteral("instruments"), QStringLiteral("drums")}}) << QStringLiteral("list");
        QTest::newRow("tempo") << transcribeArgs({path, {QStringLiteral("tempo"), QStringLiteral("fast")}}) << QStringLiteral("tempo");
        QTest::newRow("bpm low") << transcribeArgs({path, {QStringLiteral("bpm"), 5}}) << QStringLiteral("bpm");
        QTest::newRow("bpm text") << transcribeArgs({path, {QStringLiteral("bpm"), QStringLiteral("120")}}) << QStringLiteral("bpm");
        QTest::newRow("tempo changes") << transcribeArgs({path, {QStringLiteral("tempoChanges"), QStringLiteral("many")}}) << QStringLiteral("tempoChanges");
        QTest::newRow("meter") << transcribeArgs({path, {QStringLiteral("beatsPerBar"), 12}}) << QStringLiteral("beatsPerBar");
        QTest::newRow("no reading") << transcribeArgs({path, {QStringLiteral("readings"), 0}}) << QStringLiteral("readings");
        QTest::newRow("too many readings") << transcribeArgs({path, {QStringLiteral("readings"), 5}}) << QStringLiteral("readings");
        QTest::newRow("readings text") << transcribeArgs({path, {QStringLiteral("readings"), QStringLiteral("3")}}) << QStringLiteral("readings");
        // more readings asked to agree than there are (one reading unless said otherwise)
        QTest::newRow("agreement alone") << transcribeArgs({path, {QStringLiteral("agreement"), 2}}) << QStringLiteral("agreement");
        QTest::newRow("agreement above readings") << transcribeArgs({path, {QStringLiteral("readings"), 3}, {QStringLiteral("agreement"), 4}})
                                                  << QStringLiteral("agreement");
        QTest::newRow("agreement zero") << transcribeArgs({path, {QStringLiteral("readings"), 3}, {QStringLiteral("agreement"), 0}})
                                        << QStringLiteral("agreement");
    }

    void transcribe_requestRefusals() {
        QFETCH(QJsonObject, arguments);
        QFETCH(QString, mentions);
        TranscribeService::Request r;
        r.audioPath = QStringLiteral("untouched");
        bool open = true;
        const QString error = TranscribeTools::requestFromArgs(arguments, &r, &open);
        QVERIFY2(error.contains(mentions), qPrintable(error));
        QCOMPARE(r.audioPath, QStringLiteral("untouched"));   // a refused request leaves the caller's alone
    }

    void transcribe_report() {
        TranscribeService::Result result;
        result.midi = QByteArray("MThd");
        result.title = QStringLiteral("Song");
        result.notes = 120;
        result.tracks = {{QStringLiteral("Acoustic piano"), 0, 0, false, 120}};
        result.audioSeconds = 61.26;
        result.elapsedSeconds = 9.04;
        result.gpu = true;
        result.tempoDetected = true;
        result.bpm = 128.437;
        result.beatsPerBar = 4;
        result.meterSure = false;
        result.meterAgreement = 0.898;
        result.steady = false;
        result.tempoChanges = 36;
        result.barOffset = 0.94712;
        result.onsetDelay = 0.0086;
        result.subdivision = 2;
        result.unfinishedChunks = 2;
        QJsonObject r = TranscribeTools::resultJson(result);
        QCOMPARE(r.value(QStringLiteral("success")).toBool(), true);
        QCOMPARE(r.value(QStringLiteral("notes")).toInt(), 120);
        QCOMPARE(r.value(QStringLiteral("device")).toString(), QStringLiteral("graphics card"));
        QCOMPARE(r.value(QStringLiteral("audioSeconds")).toDouble(), 61.3);
        const QJsonObject track = r.value(QStringLiteral("tracks")).toArray().at(0).toObject();
        QCOMPARE(track.value(QStringLiteral("name")).toString(), QStringLiteral("Acoustic piano"));
        QCOMPARE(track.value(QStringLiteral("program")).toInt(-1), 0);
        const QJsonObject tempo = r.value(QStringLiteral("tempo")).toObject();
        QCOMPARE(tempo.value(QStringLiteral("detected")).toBool(), true);
        QCOMPARE(tempo.value(QStringLiteral("bpm")).toDouble(), 128.44);
        QCOMPARE(tempo.value(QStringLiteral("timeSignature")).toString(), QStringLiteral("4/4"));
        QCOMPARE(tempo.value(QStringLiteral("timeSignatureSure")).toBool(true), false);
        QCOMPARE(tempo.value(QStringLiteral("barsThatAgree")).toDouble(), 0.9);
        QCOMPARE(tempo.value(QStringLiteral("steady")).toBool(true), false);
        QCOMPARE(tempo.value(QStringLiteral("tempoChanges")).toInt(), 36);
        QCOMPARE(tempo.value(QStringLiteral("musicStartsLaterBySeconds")).toDouble(), 0.947);
        QCOMPARE(tempo.value(QStringLiteral("notesMovedBackMs")).toDouble(), 8.6);
        QCOMPARE(tempo.value(QStringLiteral("notesSitOnBeatDividedBy")).toInt(), 2);
        // the hints: everything piano with a free choice, a meter that is only likely, dense passages
        QString hints;
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString() + QLatin1Char('\n');
        QVERIFY(hints.contains(QStringLiteral("piano")));
        QVERIFY(hints.contains(QStringLiteral("beatsPerBar")));
        QVERIFY(hints.contains(QStringLiteral("2 passage")));
        QVERIFY(hints.contains(QStringLiteral("All velocities are 100")));
        // one reading: nothing about readings but the advice to take more
        QVERIFY(!r.contains(QStringLiteral("readings")));
        QVERIFY(hints.contains(QStringLiteral("readings = 2")));

        // three readings, two had to agree: who heard what, and what the velocities mean
        result.readings = 3;
        result.mergedReadings = 3;
        result.agreement = 2;
        result.drumAgreement = 2;
        result.notesByVotes = {0, 30, 90};
        r = TranscribeTools::resultJson(result);
        const QJsonObject readings = r.value(QStringLiteral("readings")).toObject();
        QCOMPARE(readings.value(QStringLiteral("count")).toInt(), 3);
        QCOMPARE(readings.value(QStringLiteral("notesComeFrom")).toInt(), 3);
        QVERIFY(!readings.contains(QStringLiteral("instrumentsTheFirstReadingFound")));
        QCOMPARE(readings.value(QStringLiteral("keptWhenHeardByAtLeast")).toInt(), 2);
        QCOMPARE(readings.value(QStringLiteral("drumHitsKeptWhenHeardByAtLeast")).toInt(), 2);
        const QJsonObject by = readings.value(QStringLiteral("notesByReadingsThatHeardThem")).toObject();
        QCOMPARE(by.keys(), (QStringList{QStringLiteral("2"), QStringLiteral("3")}));
        QCOMPARE(by.value(QStringLiteral("3")).toObject().value(QStringLiteral("notes")).toInt(), 90);
        QCOMPARE(by.value(QStringLiteral("3")).toObject().value(QStringLiteral("velocity")).toInt(), 100);
        QCOMPARE(by.value(QStringLiteral("2")).toObject().value(QStringLiteral("notes")).toInt(), 30);
        QCOMPARE(by.value(QStringLiteral("2")).toObject().value(QStringLiteral("velocity")).toInt(), 70);
        hints.clear();
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString() + QLatin1Char('\n');
        QVERIFY(hints.contains(QStringLiteral("how many readings heard it")));
        QVERIFY(!hints.contains(QStringLiteral("All velocities are 100")));
        QVERIFY(!hints.contains(QStringLiteral("readings = 2")));
        // not marked: the counts stay, the velocities are 100 again
        result.request.markUnsure = false;
        r = TranscribeTools::resultJson(result);
        QVERIFY(!r.value(QStringLiteral("readings")).toObject().value(QStringLiteral("notesByReadingsThatHeardThem")).toObject()
                     .value(QStringLiteral("2")).toObject().contains(QStringLiteral("velocity")));
        hints.clear();
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString() + QLatin1Char('\n');
        QVERIFY(hints.contains(QStringLiteral("All velocities are 100")));
        QVERIFY(!hints.contains(QStringLiteral("how many readings heard it")));
        // every reading had to agree: nothing is unsure, nothing marked
        result.request.markUnsure = true;
        result.agreement = 3;
        result.drumAgreement = 3;
        result.notesByVotes = {0, 0, 90};
        r = TranscribeTools::resultJson(result);
        QVERIFY(!r.value(QStringLiteral("readings")).toObject().value(QStringLiteral("notesByReadingsThatHeardThem")).toObject()
                     .value(QStringLiteral("3")).toObject().contains(QStringLiteral("velocity")));
        // ... but a drum hit one reading heard is, when hits are asked less
        result.drumAgreement = 1;
        result.notesByVotes = {4, 0, 90};
        r = TranscribeTools::resultJson(result);
        QCOMPARE(r.value(QStringLiteral("readings")).toObject().value(QStringLiteral("notesByReadingsThatHeardThem")).toObject()
                     .value(QStringLiteral("1")).toObject().value(QStringLiteral("velocity")).toInt(), 40);
        // the first of three readings found the instruments and votes along: what it found is named
        result.mergedReadings = 3;
        result.agreement = 2;
        result.drumAgreement = 1;
        result.instrumentsFound = QStringList{QStringLiteral("acoustic_piano"), QStringLiteral("drums")};
        result.notesByVotes = {5, 25, 70};
        r = TranscribeTools::resultJson(result);
        const QJsonObject scouted = r.value(QStringLiteral("readings")).toObject();
        QCOMPARE(scouted.value(QStringLiteral("count")).toInt(), 3);
        QCOMPARE(scouted.value(QStringLiteral("notesComeFrom")).toInt(), 3);
        QCOMPARE(int(scouted.value(QStringLiteral("instrumentsTheFirstReadingFound")).toArray().size()), 2);
        const QJsonObject scoutedBy = scouted.value(QStringLiteral("notesByReadingsThatHeardThem")).toObject();
        QCOMPARE(scoutedBy.keys(), (QStringList{QStringLiteral("1"), QStringLiteral("2"), QStringLiteral("3")}));
        QCOMPARE(scoutedBy.value(QStringLiteral("3")).toObject().value(QStringLiteral("velocity")).toInt(), 100);
        QCOMPARE(scoutedBy.value(QStringLiteral("1")).toObject().value(QStringLiteral("velocity")).toInt(), 40);
        // two readings, one of them the scout: one reading's notes, nothing to mark
        result.readings = 2;
        result.mergedReadings = 1;
        result.notesByVotes.clear();
        r = TranscribeTools::resultJson(result);
        QCOMPARE(r.value(QStringLiteral("readings")).toObject().value(QStringLiteral("notesComeFrom")).toInt(), 1);
        hints.clear();
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString() + QLatin1Char('\n');
        QVERIFY(hints.contains(QStringLiteral("All velocities are 100")));
        result.instrumentsFound.clear();
        result.readings = 1;
        result.mergedReadings = 1;
        result.agreement = 1;
        result.drumAgreement = 1;
        result.notesByVotes.clear();

        // a fixed tempo: no bars to report, and no piano hint when instruments were named
        result.tempoDetected = false;
        result.tempoNote = UiText::verbatim(QStringLiteral("No beat was found. Written at 120.0 BPM in the recording's own time."));
        result.request.instruments = QStringList{QStringLiteral("acoustic_piano")};
        result.unfinishedChunks = 0;
        r = TranscribeTools::resultJson(result);
        QCOMPARE(r.value(QStringLiteral("tempo")).toObject().value(QStringLiteral("detected")).toBool(true), false);
        QVERIFY(r.value(QStringLiteral("tempo")).toObject().value(QStringLiteral("note")).toString().contains(QStringLiteral("No beat")));
        QVERIFY(!r.value(QStringLiteral("tempo")).toObject().contains(QStringLiteral("timeSignature")));
        hints.clear();
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString() + QLatin1Char('\n');
        QVERIFY(!hints.contains(QStringLiteral("came out as piano")));
        QVERIFY(!hints.contains(QStringLiteral("passage")));
    }

    void transcribe_hookedIntoTheGeneratorTools() {
        // without the hook the generator tools know nothing of the transcriber's
        QVERIFY(!GeneratorTools::handles(QStringLiteral("transcribe_audio")));
        const int before = int(GeneratorTools::schemas().size());
        TranscribeTools::install();
        QVERIFY(GeneratorTools::handles(QStringLiteral("transcribe_audio")));
        QVERIFY(GeneratorTools::handles(QStringLiteral("get_transcription_options")));
        QVERIFY(GeneratorTools::isAsync(QStringLiteral("transcribe_audio")));
        QVERIFY(!GeneratorTools::isAsync(QStringLiteral("get_transcription_options")));
        QVERIFY(GeneratorTools::handles(QStringLiteral("generate_midi")));   // its own stay
        QCOMPARE(int(GeneratorTools::schemas().size()), before + 3);
        QVERIFY(GeneratorTools::handles(QStringLiteral("compare_with_recording")));
        QVERIFY(GeneratorTools::isAsync(QStringLiteral("compare_with_recording")));

        // the hooked-in tools stand behind the same opt-in as the generator's own
        AppPaths::settings()->remove(QStringLiteral("Generator/ai_tools"));
        for (const QString &tool : {QStringLiteral("transcribe_audio"),
                                    QStringLiteral("get_transcription_options"),
                                    QStringLiteral("compare_with_recording")}) {
            QVERIFY2(!GeneratorTools::accessRefusal(tool, ToolCaller::Mcp).isEmpty(), qPrintable(tool));
            QVERIFY2(!GeneratorTools::accessRefusal(tool, ToolCaller::Agent).isEmpty(), qPrintable(tool));
        }
        AppPaths::settings()->setValue(QStringLiteral("Generator/ai_tools"), true);
        QVERIFY(GeneratorTools::accessRefusal(QStringLiteral("transcribe_audio"), ToolCaller::Mcp).isEmpty());
        AppPaths::settings()->remove(QStringLiteral("Generator/ai_tools"));

        // the synchronous one through the generator tools' door
        const QJsonObject options =
            GeneratorTools::execute(QStringLiteral("get_transcription_options"), QJsonObject(), nullptr, nullptr, QString());
        QCOMPARE(options.value(QStringLiteral("success")).toBool(), true);
        QCOMPARE(int(options.value(QStringLiteral("instruments")).toArray().size()), 35);
        QVERIFY(options.contains(QStringLiteral("models")));
        QVERIFY(options.contains(QStringLiteral("beatTrackerInstalled")));
        QCOMPARE(options.value(QStringLiteral("busy")).toBool(true), false);

        // the asynchronous one: a refusal arrives later, never inside the call
        bool called = false;
        QJsonObject got;
        const std::function<void()> cancel = GeneratorTools::executeAsync(
            QStringLiteral("transcribe_audio"), transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("relative.wav")}}), nullptr, nullptr,
            QStringLiteral("MidiPilot"), [&](const QJsonObject &r) { called = true; got = r; });
        QVERIFY(!called);
        QTRY_VERIFY(called);
        QCOMPARE(got.value(QStringLiteral("success")).toBool(true), false);
        QVERIFY(got.value(QStringLiteral("error")).toString().contains(QStringLiteral("absolute")));
        cancel();   // after the answer: nothing happens

        // compare_with_recording: no document, then a document but no recording named or heard yet
        called = false;
        GeneratorTools::executeAsync(QStringLiteral("compare_with_recording"), QJsonObject(), nullptr, nullptr,
                                     QStringLiteral("MidiPilot"), [&](const QJsonObject &r) { called = true; got = r; });
        QVERIFY(!called);
        QTRY_VERIFY(called);
        QVERIFY(got.value(QStringLiteral("error")).toString().contains(QStringLiteral("No document")));
        MidiFile *song = makeSong();
        called = false;
        GeneratorTools::executeAsync(QStringLiteral("compare_with_recording"), QJsonObject(), song, nullptr,
                                     QStringLiteral("MidiPilot"), [&](const QJsonObject &r) { called = true; got = r; });
        QTRY_VERIFY(called);
        QVERIFY(got.value(QStringLiteral("error")).toString().contains(QStringLiteral("audioPath")));
        called = false;
        GeneratorTools::executeAsync(QStringLiteral("compare_with_recording"),
                                     transcribeArgs({{QStringLiteral("readings"), 9}}), song, nullptr,
                                     QStringLiteral("MidiPilot"), [&](const QJsonObject &r) { called = true; got = r; });
        QTRY_VERIFY(called);
        QVERIFY(got.value(QStringLiteral("error")).toString().contains(QStringLiteral("readings")));
        delete song;
    }

    // ---- compare_with_recording: its arguments, and the check on a real document ----

    void compare_arguments() {
        TranscribeTools::Comparison c;
        QCOMPARE(TranscribeTools::comparisonFromArgs(QJsonObject(), &c), QString());
        QVERIFY(c.audioPath.isEmpty());
        QCOMPARE(c.readings, 3);
        QCOMPARE(c.options.fromMeasure, 0);
        QCOMPARE(c.options.toMeasure, 0);
        QCOMPARE(c.options.trackIndex, -1);
        QCOMPARE(c.options.toleranceSeconds, 0.08);
        QVERIFY(!c.options.anyOctave);
        QVERIFY(!c.options.hasOffset);
        QCOMPARE(c.options.listNotes, 40);
        QCOMPARE(c.options.removeHeardByFewerThan, 0);
        QCOMPARE(c.options.addHeardByAtLeast, 0);

        const QJsonObject all = transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("C:/music/song.mp3")},
                                                {QStringLiteral("readings"), 4},
                                                {QStringLiteral("model"), QStringLiteral("muscriptor-medium")},
                                                {QStringLiteral("fromMeasure"), 5},
                                                {QStringLiteral("toMeasure"), 8},
                                                {QStringLiteral("trackIndex"), 2},
                                                {QStringLiteral("toleranceMs"), 120},
                                                {QStringLiteral("anyOctave"), true},
                                                {QStringLiteral("documentLaterBySeconds"), 0.0},
                                                {QStringLiteral("listNotes"), 0},
                                                {QStringLiteral("removeHeardByFewerThan"), 1},
                                                {QStringLiteral("addHeardByAtLeast"), 3}});
        QCOMPARE(TranscribeTools::comparisonFromArgs(all, &c), QString());
        QCOMPARE(c.audioPath, QStringLiteral("C:/music/song.mp3"));
        QCOMPARE(c.model, QStringLiteral("muscriptor-medium"));
        QCOMPARE(c.readings, 4);
        QCOMPARE(c.options.fromMeasure, 5);
        QCOMPARE(c.options.toMeasure, 8);
        QCOMPARE(c.options.trackIndex, 2);
        QCOMPARE(c.options.toleranceSeconds, 0.12);
        QVERIFY(c.options.anyOctave);
        QVERIFY(c.options.hasOffset);          // 0 given is "no shift", not "find it"
        QCOMPARE(c.options.offsetSeconds, 0.0);
        QCOMPARE(c.options.listNotes, 0);
        QCOMPARE(c.options.removeHeardByFewerThan, 1);
        QCOMPARE(c.options.addHeardByAtLeast, 3);

        const auto refused = [](std::initializer_list<QPair<QString, QJsonValue>> pairs) {
            TranscribeTools::Comparison untouched;
            untouched.readings = 77;
            const QString error = TranscribeTools::comparisonFromArgs(transcribeArgs(pairs), &untouched);
            return untouched.readings == 77 ? error : QStringLiteral("(the caller's was changed)");
        };
        QVERIFY(refused({{QStringLiteral("audioPath"), QStringLiteral("song.mp3")}}).contains(QStringLiteral("absolute")));
        QVERIFY(refused({{QStringLiteral("readings"), 5}}).contains(QStringLiteral("readings")));
        QVERIFY(refused({{QStringLiteral("readings"), 2.5}}).contains(QStringLiteral("readings")));
        QVERIFY(refused({{QStringLiteral("fromMeasure"), 0}}).contains(QStringLiteral("fromMeasure")));
        QVERIFY(refused({{QStringLiteral("fromMeasure"), 9}, {QStringLiteral("toMeasure"), 8}}).contains(QStringLiteral("before")));
        QVERIFY(refused({{QStringLiteral("toleranceMs"), 5}}).contains(QStringLiteral("toleranceMs")));
        QVERIFY(refused({{QStringLiteral("listNotes"), 500}}).contains(QStringLiteral("listNotes")));
        // more readings asked for than there are: one would remove everything, the other add nothing
        QVERIFY(refused({{QStringLiteral("removeHeardByFewerThan"), 4}}).contains(QStringLiteral("every note")));
        QVERIFY(refused({{QStringLiteral("readings"), 2}, {QStringLiteral("addHeardByAtLeast"), 3}}).contains(QStringLiteral("that many")));
        QVERIFY(refused({{QStringLiteral("documentLaterBySeconds"), QStringLiteral("1")}}).contains(QStringLiteral("documentLaterBySeconds")));
    }

    /** Three readings of makeSong() as a recording would give them: everything heard by
     *  all three, but the melody's note on beat 5 by one reading only and the one on beat
     *  9 by none; and two notes the document lacks - a C5 at 3.25 s (two readings, piano)
     *  and a violin G5 at 6.1 s (all three). \a earlier: the recording has it all that
     *  many seconds sooner than the document. */
    static QList<QList<MuScriptorTokens::Note>> readingsOf(MidiFile *f, double earlier = 0.0) {
        QList<QList<MuScriptorTokens::Note>> readings(3);
        const auto add = [&](int reading, int program, int pitch, double on, double length) {
            readings[reading].append({false, program, pitch, on - earlier, on - earlier + length});
        };
        for (int beat = 0; beat < 16; ++beat) {
            const double on = f->msOfTick(beat * 192) / 1000.0;
            for (int reading = 0; reading < 3; ++reading) {
                if (beat == 9 || (beat == 5 && reading != 1)) continue;
                add(reading, 0, 60 + beat % 12, on + 0.01 * reading, 0.4);
            }
        }
        for (int bar = 0; bar < 4; ++bar)
            for (int reading = 0; reading < 3; ++reading) add(reading, 0, 48 + bar, f->msOfTick(bar * 768) / 1000.0, 1.9);
        add(0, 0, 72, 3.25, 0.25);
        add(2, 0, 72, 3.26, 0.25);
        for (int reading = 0; reading < 3; ++reading) add(reading, 40, 79, 6.1, 0.5);
        return readings;
    }

    void compare_reportOfADocument() {
        MidiFile *song = makeSong();
        QCOMPARE(song->msOfTick(192), 500);   // 120 BPM: the times below rest on it
        const QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song);
        const int steps = song->protocol()->stepsBack();
        TranscribeCheck::Options options;
        QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("success")).toBool(), true);
        QCOMPARE(r.value(QStringLiteral("readings")).toInt(), 3);
        QCOMPARE(r.value(QStringLiteral("documentName")).toString(), QStringLiteral("(untitled)"));
        QCOMPARE(r.value(QStringLiteral("toleranceMs")).toDouble(), 80.0);
        QCOMPARE(r.value(QStringLiteral("documentLaterBySeconds")).toDouble(), 0.0);
        QCOMPARE(r.value(QStringLiteral("documentLaterFrom")).toString(), QStringLiteral("none"));
        const QJsonObject doc = r.value(QStringLiteral("document")).toObject();
        QCOMPARE(doc.value(QStringLiteral("notes")).toInt(), 20);
        QCOMPARE(doc.value(QStringLiteral("heardByAllReadings")).toInt(), 18);
        QCOMPARE(doc.value(QStringLiteral("heardByNoReading")).toInt(), 1);
        const QJsonObject by = doc.value(QStringLiteral("byReadingsThatHaveThem")).toObject();
        QCOMPARE(by.value(QStringLiteral("3")).toInt(), 18);
        QCOMPARE(by.value(QStringLiteral("2")).toInt(), 0);
        QCOMPARE(by.value(QStringLiteral("1")).toInt(), 1);
        QCOMPARE(by.value(QStringLiteral("0")).toInt(), 1);
        const QJsonObject missing = r.value(QStringLiteral("missing")).toObject();
        QCOMPARE(missing.value(QStringLiteral("notes")).toInt(), 2);
        QCOMPARE(missing.value(QStringLiteral("byReadingsThatHeardThem")).toObject().value(QStringLiteral("3")).toInt(), 1);
        QCOMPARE(missing.value(QStringLiteral("byReadingsThatHeardThem")).toObject().value(QStringLiteral("2")).toInt(), 1);
        // per track
        const QJsonArray tracks = r.value(QStringLiteral("tracks")).toArray();
        QCOMPARE(int(tracks.size()), 2);
        QCOMPARE(tracks.at(0).toObject().value(QStringLiteral("name")).toString(), QStringLiteral("Melody"));
        QCOMPARE(tracks.at(0).toObject().value(QStringLiteral("notes")).toInt(), 16);
        QCOMPARE(tracks.at(0).toObject().value(QStringLiteral("heardByNoReading")).toInt(), 1);
        QCOMPARE(tracks.at(0).toObject().value(QStringLiteral("heardByAllReadings")).toInt(), 14);
        QCOMPARE(tracks.at(1).toObject().value(QStringLiteral("name")).toString(), QStringLiteral("Strings"));
        QCOMPARE(tracks.at(1).toObject().value(QStringLiteral("heardByAllReadings")).toInt(), 4);
        // the measures that fit worst: 3 (the note no reading has) and 2 / 4 (a missing note each)
        const QJsonArray worst = r.value(QStringLiteral("measuresThatFitWorst")).toArray();
        QCOMPARE(int(worst.size()), 3);
        QStringList measures;
        for (const QJsonValue &m : worst) {
            const QJsonObject o = m.toObject();
            measures << QStringLiteral("%1:%2/%3").arg(o.value(QStringLiteral("measure")).toInt())
                                                  .arg(o.value(QStringLiteral("heardByNoReading")).toInt())
                                                  .arg(o.value(QStringLiteral("missing")).toInt());
        }
        measures.sort();
        QCOMPARE(measures, (QStringList{QStringLiteral("2:0/1"), QStringLiteral("3:1/0"), QStringLiteral("4:0/1")}));
        // the notes by name
        const QJsonArray unheard = r.value(QStringLiteral("notesNoReadingHas")).toArray();
        QCOMPARE(int(unheard.size()), 1);
        QCOMPARE(unheard.at(0).toObject().value(QStringLiteral("tick")).toInt(), 9 * 192);
        QCOMPARE(unheard.at(0).toObject().value(QStringLiteral("measure")).toInt(), 3);
        QCOMPARE(unheard.at(0).toObject().value(QStringLiteral("pitch")).toInt(), 69);
        QCOMPARE(unheard.at(0).toObject().value(QStringLiteral("note")).toString(), QStringLiteral("A4"));
        QCOMPARE(unheard.at(0).toObject().value(QStringLiteral("trackIndex")).toInt(), 1);
        const QJsonArray lacking = r.value(QStringLiteral("notesMissing")).toArray();
        QCOMPARE(int(lacking.size()), 2);
        const QJsonObject violin = lacking.at(0).toObject();   // what most readings heard comes first
        QCOMPARE(violin.value(QStringLiteral("heardBy")).toInt(), 3);
        QCOMPARE(violin.value(QStringLiteral("note")).toString(), QStringLiteral("G5"));
        QCOMPARE(violin.value(QStringLiteral("instrument")).toString(), QStringLiteral("violin"));
        QVERIFY(violin.value(QStringLiteral("trackIndex")).isNull());   // no track plays a violin
        const QJsonObject piano = lacking.at(1).toObject();
        QCOMPARE(piano.value(QStringLiteral("heardBy")).toInt(), 2);
        QCOMPARE(piano.value(QStringLiteral("pitch")).toInt(), 72);
        // 3.255 s (the two readings' middle) at 120 BPM and 192 ticks a quarter, to the millisecond
        QVERIFY(qAbs(piano.value(QStringLiteral("tick")).toInt() - 1250) <= 1);
        QCOMPARE(piano.value(QStringLiteral("trackIndex")).toInt(), 1);  // the track with most piano notes
        QCOMPARE(piano.value(QStringLiteral("measure")).toInt(), 2);
        // nothing was touched
        QCOMPARE(song->protocol()->stepsBack(), steps);
        QCOMPARE(int(notesOn(song, 0).size()), 16);
        QVERIFY(!r.contains(QStringLiteral("removed")));

        // the scope: one measure, one track
        options.fromMeasure = 3;
        options.toMeasure = 3;
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("notes")).toInt(), 5);
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByNoReading")).toInt(), 1);
        QCOMPARE(r.value(QStringLiteral("missing")).toObject().value(QStringLiteral("notes")).toInt(), 0);
        options.trackIndex = 2;
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("notes")).toInt(), 1);
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByNoReading")).toInt(), 0);
        // numbers only
        options = TranscribeCheck::Options();
        options.listNotes = 0;
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QVERIFY(!r.contains(QStringLiteral("notesNoReadingHas")));
        QVERIFY(!r.contains(QStringLiteral("notesMissing")));
        // a list that is cut says how much it leaves out
        options.listNotes = 1;
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(int(r.value(QStringLiteral("notesMissing")).toArray().size()), 1);
        QCOMPARE(r.value(QStringLiteral("notesMissingNotListed")).toInt(), 1);

        // nothing to compare with, nothing to compare
        QCOMPARE(TranscribeCheck::run(song, {}, TranscribeCheck::Options(), QString()).value(QStringLiteral("success")).toBool(true), false);
        QCOMPARE(TranscribeCheck::run(nullptr, readings, TranscribeCheck::Options(), QString()).value(QStringLiteral("success")).toBool(true), false);
        MidiFile empty;
        QVERIFY(TranscribeCheck::run(&empty, readings, TranscribeCheck::Options(), QString())
                    .value(QStringLiteral("error")).toString().contains(QStringLiteral("no notes")));
        QCOMPARE(TranscribeCheck::noteName(60), QStringLiteral("C4"));
        QCOMPARE(TranscribeCheck::noteName(42), QStringLiteral("F#2"));
        delete song;
    }

    // The recording starts later than the document (a negative shift): a note
    // heard before the point the document begins at has no place in it - it is
    // neither counted as missing at the first tick nor added there.
    void compare_notesBeforeTheDocumentAreLeftOut() {
        MidiFile *song = makeSong();
        QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song, -0.5); // all of it 0.5 s later
        for (int reading = 0; reading < 3; ++reading) {
            readings[reading].append({false, 0, 90, 0.2, 0.4}); // 0.3 s before the document's start
        }
        TranscribeCheck::Options options;
        options.hasOffset = true;
        options.offsetSeconds = -0.5;
        options.addHeardByAtLeast = 1;
        const QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("success")).toBool(), true);
        // the two notes the document lacks (readingsOf), not the one before its start
        QCOMPARE(r.value(QStringLiteral("missing")).toObject().value(QStringLiteral("notes")).toInt(), 2);
        for (const QJsonValue &v : r.value(QStringLiteral("notesMissing")).toArray()) {
            QVERIFY(v.toObject().value(QStringLiteral("pitch")).toInt() != 90);
        }
        for (int ch = 0; ch < 16; ++ch) {
            for (NoteOnEvent *on : notesOn(song, ch)) {
                QVERIFY2(on->note() != 90, "a note heard before the document's start was added");
            }
        }
        delete song;
    }

    void compare_editsAreOneUndoStep() {
        MidiFile *song = makeSong();
        const QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song);
        const int steps = song->protocol()->stepsBack();

        // the note no reading has goes - out of a selection as well
        NoteOnEvent *doomed = nullptr, *staying = nullptr;
        for (NoteOnEvent *on : notesOn(song, 0)) {
            if (on->midiTime() == 9 * 192) doomed = on;
            if (on->midiTime() == 2 * 192) staying = on;
        }
        QVERIFY(doomed && staying);
        Selection::setFile(song);
        Selection *selection = Selection::forFile(song);
        QVERIFY(selection);
        selection->setSelection({doomed, staying});
        TranscribeCheck::Options options;
        options.removeHeardByFewerThan = 1;
        QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 1);
        QCOMPARE(selection->selectedEvents(), (QList<MidiEvent *>{staying}));
        selection->setSelection({});
        QVERIFY(!r.contains(QStringLiteral("added")));
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        QList<NoteOnEvent *> melody = notesOn(song, 0);
        QCOMPARE(int(melody.size()), 15);
        for (NoteOnEvent *on : melody) QVERIFY(on->midiTime() != 9 * 192);
        QCOMPARE(int(song->channel(0)->eventMap()->size()), 30);   // its note-off went with it
        QCOMPARE(int(notesOn(song, 3).size()), 4);
        song->protocol()->undo(false);
        QCOMPARE(int(notesOn(song, 0).size()), 16);
        QCOMPARE(int(song->channel(0)->eventMap()->size()), 32);
        // a check that edits nothing leaves the undo history alone: the removal can still be redone
        const int forward = song->protocol()->stepsForward();
        QVERIFY(forward >= 1);
        TranscribeCheck::run(song, readings, TranscribeCheck::Options(), QStringLiteral("MidiPilot"));
        QCOMPARE(song->protocol()->stepsForward(), forward);
        QCOMPARE(song->protocol()->stepsBack(), steps);

        // stricter, and what two readings heard comes in: quieter, in the piano's track
        options.removeHeardByFewerThan = 2;
        options.addHeardByAtLeast = 2;
        const int before = song->protocol()->stepsBack();
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilotMCP"));
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 2);
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 1);
        QCOMPARE(r.value(QStringLiteral("notAddedNoTrackForTheirInstrument")).toInt(), 1);   // the violin
        QCOMPARE(song->protocol()->stepsBack(), before + 1);
        melody = notesOn(song, 0);
        QCOMPARE(int(melody.size()), 15);   // 16 - 2 + 1
        NoteOnEvent *added = nullptr;
        for (NoteOnEvent *on : melody) {
            QVERIFY(on->midiTime() != 9 * 192 && on->midiTime() != 5 * 192);
            if (on->note() == 72 && qAbs(on->midiTime() - 1250) <= 1) added = on;
        }
        QVERIFY(added);
        QCOMPARE(added->velocity(), 70);                      // two of three readings
        QCOMPARE(added->track(), song->track(1));
        QVERIFY(added->offEvent());
        QVERIFY(qAbs(added->offEvent()->midiTime() - added->midiTime() - 96) <= 1);   // a quarter of a second
        // the document now fits: nothing unheard is left and the piano note is no longer missing -
        // the violin still is, and so is the removed note that one reading had heard
        r = TranscribeCheck::run(song, readings, TranscribeCheck::Options(), QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByNoReading")).toInt(), 0);
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("byReadingsThatHaveThem")).toObject()
                     .value(QStringLiteral("2")).toInt(), 1);
        const QJsonObject left = r.value(QStringLiteral("missing")).toObject().value(QStringLiteral("byReadingsThatHeardThem")).toObject();
        QCOMPARE(left.value(QStringLiteral("3")).toInt(), 1);
        QCOMPARE(left.value(QStringLiteral("2")).toInt(), 0);
        QCOMPARE(left.value(QStringLiteral("1")).toInt(), 1);
        // a measure is not "bad" for a note a single reading heard: only the violin's counts
        const QJsonArray stillWorst = r.value(QStringLiteral("measuresThatFitWorst")).toArray();
        QCOMPARE(int(stillWorst.size()), 1);
        QCOMPARE(stillWorst.at(0).toObject().value(QStringLiteral("measure")).toInt(), 4);
        QCOMPARE(stillWorst.at(0).toObject().value(QStringLiteral("missing")).toInt(), 1);
        song->protocol()->undo(false);
        QCOMPARE(int(notesOn(song, 0).size()), 16);

        Selection::forgetFile(song);
        // the scope limits the edit: the strings' track has nothing to remove
        options = TranscribeCheck::Options();
        options.removeHeardByFewerThan = 3;
        options.trackIndex = 2;
        const int untouched = song->protocol()->stepsBack();
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 0);
        QCOMPARE(song->protocol()->stepsBack(), untouched);   // no empty undo step
        // more readings asked for than there are: as many as there are
        options.trackIndex = 1;
        options.removeHeardByFewerThan = 9;
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 2);
        delete song;
    }

    void compare_drumHits() {
        // a kick on every beat of bar 1 on channel 10; the readings also heard one on beat 5
        MidiFile *song = makeSong();
        song->addTrack();
        MidiTrack *drums = song->tracks()->last();
        drums->setName(QStringLiteral("Drums"));
        drums->assignChannel(9);
        for (int beat = 0; beat < 4; ++beat) song->channel(9)->insertNote(36, beat * 192, beat * 192 + 24, 100, drums, false);
        QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song);
        for (int reading = 0; reading < 3; ++reading) {
            for (int beat = 0; beat < 5; ++beat) {
                const double at = song->msOfTick(beat * 192) / 1000.0;
                readings[reading].append({true, MuScriptorTokens::kDrumProgram, 36, at, at + 0.01});
            }
            // a pitched C2 at the place of a kick is not a kick
            readings[reading].append({false, 0, 36, 7.0, 7.2});
        }
        TranscribeCheck::Options options;
        options.addHeardByAtLeast = 3;
        const QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("notes")).toInt(), 24);
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByAllReadings")).toInt(), 22);
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 2);   // the kick, and the C2 into the piano's track
        const QList<NoteOnEvent *> kicks = notesOn(song, 9);
        QCOMPARE(int(kicks.size()), 5);
        NoteOnEvent *added = nullptr;
        for (NoteOnEvent *on : kicks)
            if (on->midiTime() == 4 * 192) added = on;
        QVERIFY(added);
        QCOMPARE(added->track(), drums);
        QCOMPARE(added->velocity(), 100);   // every reading had it
        // as long as a transcription writes a hit (a 32nd), not the 10 ms a reading gives it
        QCOMPARE(added->offEvent()->midiTime() - added->midiTime(), 24);
        delete song;
    }

    /** Three equal readings of \a notes (program, pitch, onset seconds, length). */
    static QList<QList<MuScriptorTokens::Note>> threeReadings(const QList<MuScriptorTokens::Note> &notes) {
        return {notes, notes, notes};
    }

    // Readings limited to a list cannot have a drum hit: the drums are neither
    // counted as unheard nor removed.
    void compare_limitedReadingsLeaveTheDrumsAlone() {
        MidiFile *song = makeSong();
        song->addTrack();
        MidiTrack *drums = song->tracks()->last();
        drums->assignChannel(9);
        for (int beat = 0; beat < 4; ++beat) song->channel(9)->insertNote(36, beat * 192, beat * 192 + 24, 100, drums, false);
        TranscribeCheck::Options options;
        options.readingLimits = {{QStringLiteral("acoustic_piano")}, {QStringLiteral("acoustic_piano")},
                                 {QStringLiteral("acoustic_piano")}};
        options.removeHeardByFewerThan = 1;
        const QJsonObject r = TranscribeCheck::run(song, readingsOf(song), options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("notJudged")).toInt(), 4);
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByNoReading")).toInt(), 1);
        QCOMPARE(r.value(QStringLiteral("readingsLimitedTo")).toArray().at(0).toString(), QStringLiteral("acoustic_piano"));
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 1);   // the melody's unheard note, no drum hit
        QCOMPARE(int(notesOn(song, 9).size()), 4);
        delete song;
    }

    // A small document none of whose notes any reading has is not this
    // recording's: it is not edited (more than half unheard is enough there).
    void compare_smallDocumentAllUnheardIsRefused() {
        MidiFile *song = new MidiFile();
        MidiTrack *piano = song->track(1);
        piano->assignChannel(0);
        for (int beat = 0; beat < 15; ++beat) song->channel(0)->insertNote(60 + beat % 7, beat * 192, beat * 192 + 150, 90, piano, false);
        QList<MuScriptorTokens::Note> heard;
        for (int i = 0; i < 15; ++i) heard.append({false, 0, 100, 0.25 + 0.5 * i, 0.45 + 0.5 * i});
        TranscribeCheck::Options options;
        options.hasOffset = true;
        options.offsetSeconds = 0.0;
        options.removeHeardByFewerThan = 1;
        options.addHeardByAtLeast = 3;
        const int steps = song->protocol()->stepsBack();
        const QJsonObject r = TranscribeCheck::run(song, threeReadings(heard), options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByNoReading")).toInt(), 15);
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 0);
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 0);
        QVERIFY(r.value(QStringLiteral("notEdited")).toString().contains(QStringLiteral("15 of this document's 15")));
        QCOMPARE(int(notesOn(song, 0).size()), 15);
        QCOMPARE(song->protocol()->stepsBack(), steps);
        delete song;
    }

    // The removed notes leave the selection inside the edit's undo step: the
    // undo brings them back selected.
    void compare_undoBringsTheSelectionBack() {
        MidiFile *song = makeSong();
        NoteOnEvent *doomed = nullptr, *staying = nullptr;
        for (NoteOnEvent *on : notesOn(song, 0)) {
            if (on->midiTime() == 9 * 192) doomed = on;
            if (on->midiTime() == 2 * 192) staying = on;
        }
        QVERIFY(doomed && staying);
        Selection::setFile(song);
        Selection *selection = Selection::forFile(song);
        QVERIFY(selection);
        selection->setSelection({doomed, staying});
        TranscribeCheck::Options options;
        options.removeHeardByFewerThan = 1;
        const QJsonObject r = TranscribeCheck::run(song, readingsOf(song), options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 1);
        QCOMPARE(selection->selectedEvents(), (QList<MidiEvent *>{staying}));
        song->protocol()->undo(false);
        QVERIFY(selection->selectedEvents().contains(doomed));
        QVERIFY(selection->selectedEvents().contains(staying));
        selection->setSelection({});
        Selection::forgetFile(song);
        delete song;
    }

    // An added note where its pitch is still held on the channel: the held
    // note ends there - two notes on one key would cut each other.
    void compare_addedNoteEndsAHeldOne() {
        MidiFile *song = makeSong();
        song->channel(0)->insertNote(40, 0, 768, 90, song->track(1), false);   // held for two seconds
        QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song);
        for (int reading = 0; reading < 3; ++reading) {
            readings[reading].append({false, 0, 40, 0.0, 0.9});   // the held note is heard ...
            readings[reading].append({false, 0, 40, 1.0, 1.4});   // ... and struck again at 1 s
        }
        TranscribeCheck::Options options;
        options.addHeardByAtLeast = 3;
        const QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 1);   // the 40 (the violin has no track)
        QCOMPARE(r.value(QStringLiteral("heldNotesEndedAtAnAddedOne")).toInt(), 1);
        NoteOnEvent *held = nullptr, *added = nullptr;
        for (NoteOnEvent *on : notesOn(song, 0)) {
            if (on->note() != 40) continue;
            if (on->midiTime() == 0) held = on;
            else added = on;
        }
        QVERIFY(held && added);
        QVERIFY(qAbs(added->midiTime() - 384) <= 1);   // 1 s at 120 BPM
        QCOMPARE(held->offEvent()->midiTime(), added->midiTime());
        QVERIFY(added->offEvent()->midiTime() > added->midiTime());
        song->protocol()->undo(false);
        QCOMPARE(int(notesOn(song, 0).size()), 17);   // the added note is gone again
        delete song;
    }

    // A missing note within 50 ms of a written note of its pitch is that note
    // heard twice: nothing is added.
    void compare_noAddNextToTheSamePitch() {
        MidiFile *song = makeSong();
        QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song);
        for (int reading = 0; reading < 3; ++reading) readings[reading].append({false, 0, 62, 1.03, 1.3});
        TranscribeCheck::Options options;
        options.addHeardByAtLeast = 3;
        const QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 0);
        QCOMPARE(r.value(QStringLiteral("notAddedSamePitchStartsThere")).toInt(), 1);
        QCOMPARE(int(notesOn(song, 0).size()), 16);
        delete song;
    }

    // A track on another sound of an instrument group (a steel guitar, program
    // 25) takes the notes the readings name with the group (acoustic_guitar).
    void compare_guitarNotesFindTheSteelGuitar() {
        MidiFile *song = makeSong();
        song->addTrack();
        MidiTrack *guitar = song->tracks()->last();
        guitar->assignChannel(2);
        auto *program = new ProgChangeEvent(2, 25, guitar);
        program->setFile(song);
        song->channel(2)->insertEvent(program, 0, false);
        for (int beat = 0; beat < 8; ++beat) song->channel(2)->insertNote(52, beat * 192, beat * 192 + 150, 90, guitar, false);
        QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song);
        for (int reading = 0; reading < 3; ++reading) {
            for (int beat = 0; beat < 8; ++beat) readings[reading].append({false, 24, 52, 0.5 * beat, 0.5 * beat + 0.35});
            readings[reading].append({false, 24, 55, 4.5, 4.8});   // a guitar note the document lacks
        }
        TranscribeCheck::Options options;
        options.addHeardByAtLeast = 3;
        const QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 1);
        bool found = false;
        for (NoteOnEvent *on : notesOn(song, 2)) found = found || (on->note() == 55 && on->track() == guitar);
        QVERIFY(found);
        delete song;
    }

    // Music that repeats every beat fits a shift by one beat nearly as well as
    // the right one: such a guess is "unclear", used for nothing, and no edit
    // is made by it.
    void compare_unclearShiftRefusesEdits() {
        MidiFile *song = new MidiFile();
        MidiTrack *piano = song->track(1);
        piano->assignChannel(0);
        for (int beat = 0; beat < 16; ++beat) song->channel(0)->insertNote(60, beat * 192, beat * 192 + 150, 90, piano, false);
        QList<MuScriptorTokens::Note> heard;
        // a quarter of a second later than the document - or three quarters earlier, one beat on
        for (int beat = 0; beat < 16; ++beat) heard.append({false, 0, 60, 0.5 * beat + 0.25, 0.5 * beat + 0.45});
        TranscribeCheck::Options options;
        options.removeHeardByFewerThan = 1;
        const int steps = song->protocol()->stepsBack();
        const QJsonObject r = TranscribeCheck::run(song, threeReadings(heard), options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("documentLaterFrom")).toString(), QStringLiteral("unclear"));
        QCOMPARE(r.value(QStringLiteral("documentLaterBySeconds")).toDouble(), 0.0);
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 0);
        QVERIFY(r.value(QStringLiteral("notEdited")).toString().contains(QStringLiteral("no marker of its shift")));
        QCOMPARE(song->protocol()->stepsBack(), steps);

        // Phase 54 (I18N-106): the answer names the tool's parameter for the AI,
        // in English under any translator; the check dialog's person gets the
        // reason without it, translated - and nothing is edited either way
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        UiText shown;
        const QJsonObject again = TranscribeCheck::run(song, threeReadings(heard), options, QStringLiteral("MidiPilot"), &shown);
        QCOMPARE(again.value(QStringLiteral("notEdited")).toString(), r.value(QStringLiteral("notEdited")).toString());
        QVERIFY(again.value(QStringLiteral("notEdited")).toString().contains(QStringLiteral("documentLaterBySeconds")));
        QVERIFY(!shown.english().contains(QStringLiteral("documentLaterBySeconds")));
        QVERIFY2(shown.english().contains(QStringLiteral("no marker of its shift")), qPrintable(shown.english()));
        QVERIFY(!shown.display().contains(QStringLiteral("no marker of its shift")));
        QCOMPARE(again.value(QStringLiteral("removed")).toInt(), 0);
        QCOMPARE(song->protocol()->stepsBack(), steps);
        // a refusal: English in the answer, translated for the person
        UiText refusal;
        const QJsonObject none = TranscribeCheck::run(song, {}, TranscribeCheck::Options(), QString(), &refusal);
        QCOMPARE(none.value(QStringLiteral("error")).toString(), refusal.english());
        QCOMPARE(refusal.display(), ScramblingTranslator::scramble(refusal.english()));
        delete song;
    }

    // The notes no reading has are listed by time, whichever track they are on.
    void compare_unheardListInTickOrder() {
        MidiFile *song = makeSong();
        QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song);
        // the strings' bar-2 note (tick 768, channel 3) heard by no reading, before the melody's beat 9
        for (QList<MuScriptorTokens::Note> &reading : readings) {
            for (int i = int(reading.size()) - 1; i >= 0; --i)
                if (reading[i].pitch == 49 && qAbs(reading[i].onset - 2.0) < 0.001) reading.removeAt(i);
        }
        const QJsonObject r = TranscribeCheck::run(song, readings, TranscribeCheck::Options(), QStringLiteral("MidiPilot"));
        const QJsonArray unheard = r.value(QStringLiteral("notesNoReadingHas")).toArray();
        QCOMPARE(int(unheard.size()), 2);
        QCOMPARE(unheard.at(0).toObject().value(QStringLiteral("tick")).toInt(), 768);
        QCOMPARE(unheard.at(0).toObject().value(QStringLiteral("channel")).toInt(), 3);
        QCOMPARE(unheard.at(1).toObject().value(QStringLiteral("tick")).toInt(), 9 * 192);
        delete song;
    }

    // A snapped transcription (its marker): its notes may sit up to half a grid
    // step from where they were heard, and the notes the check adds go onto
    // the same grid.
    void compare_snappedTranscription() {
        MidiFile *song = new MidiFile();
        MidiTrack *piano = song->track(1);
        piano->assignChannel(0);
        for (int beat = 0; beat < 16; ++beat) song->channel(0)->insertNote(60 + beat % 12, beat * 192, beat * 192 + 150, 90, piano, false);
        TextEvent *marker = new TextEvent(16, song->track(0));
        marker->setType(TextEvent::MARKER);
        marker->setText(TranscribeMidi::snapMarker(4, 1.0));
        song->channel(16)->insertEvent(marker, 0, false);
        QList<MuScriptorTokens::Note> heard;
        // every note heard 110 ms late: more than the 80 ms tolerance, less than it plus half a sixteenth
        for (int beat = 0; beat < 16; ++beat) heard.append({false, 0, 60 + beat % 12, 0.5 * beat + 0.11, 0.5 * beat + 0.4});
        heard.append({false, 0, 90, 3.27, 3.5});   // missing: 1255.7 ticks, on the grid 1248
        TranscribeCheck::Options options;
        options.hasOffset = true;
        options.offsetSeconds = 0.0;
        options.addHeardByAtLeast = 3;
        const QJsonObject r = TranscribeCheck::run(song, threeReadings(heard), options, QStringLiteral("MidiPilot"));
        const QJsonObject snap = r.value(QStringLiteral("snappedTranscription")).toObject();
        QCOMPARE(snap.value(QStringLiteral("stepsPerBeat")).toInt(), 4);
        QCOMPARE(snap.value(QStringLiteral("notesWithWiderTolerance")).toInt(), 16);
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByAllReadings")).toInt(), 16);
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 1);
        bool onGrid = false;
        for (NoteOnEvent *on : notesOn(song, 0)) onGrid = onGrid || (on->note() == 90 && on->midiTime() == 1248);
        QVERIFY(onGrid);
        delete song;
    }

    void compare_theDocumentCanBeLater() {
        MidiFile *song = makeSong();
        // the recording has everything one second sooner than the document
        const QList<QList<MuScriptorTokens::Note>> readings = readingsOf(song, 1.0);
        TranscribeCheck::Options options;
        // nobody says so: the shift that fits is found
        QJsonObject r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        // (to the 10 ms it is searched in: the readings' starts are up to 20 ms apart)
        QVERIFY(qAbs(r.value(QStringLiteral("documentLaterBySeconds")).toDouble() - 1.0) < 0.011);
        QCOMPARE(r.value(QStringLiteral("documentLaterFrom")).toString(), QStringLiteral("estimated from the notes"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByAllReadings")).toInt(), 18);
        // a missing note lands on the document's time
        QVERIFY(qAbs(r.value(QStringLiteral("notesMissing")).toArray().at(1).toObject().value(QStringLiteral("tick")).toInt() - 1250) <= 5);
        // said wrongly: nothing fits, and the report says what that looks like
        options.hasOffset = true;
        options.offsetSeconds = 0.0;
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("documentLaterFrom")).toString(), QStringLiteral("argument"));
        QVERIFY(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByNoReading")).toInt() >= 16);
        QString hints;
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString();
        QVERIFY(hints.contains(QStringLiteral("does not line up")));
        QVERIFY(hints.contains(QStringLiteral("switch_document")));
        // ... and such a document is not edited, whatever was asked: this is what a caller bound
        // to another tab than the transcription's looks like
        options.removeHeardByFewerThan = 1;
        options.addHeardByAtLeast = 2;
        const int stepsBefore = song->protocol()->stepsBack();
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("removed")).toInt(), 0);
        QCOMPARE(r.value(QStringLiteral("added")).toInt(), 0);
        QVERIFY(r.value(QStringLiteral("notEdited")).toString().contains(QStringLiteral("Nothing was changed")));
        QCOMPARE(int(notesOn(song, 0).size()), 16);
        QCOMPARE(song->protocol()->stepsBack(), stepsBefore);
        options = TranscribeCheck::Options();
        r = TranscribeCheck::run(song, readingsOf(song), options, QStringLiteral("MidiPilot"));
        QVERIFY(!r.contains(QStringLiteral("notEdited")));   // nothing asked, nothing refused
        // the file's own note of it (a transcription written with bar lines on the downbeats)
        bool found = true;
        QCOMPARE(TranscribeCheck::markedOffset(song, &found), 0.0);
        QVERIFY(!found);
        TextEvent *marker = new TextEvent(16, song->track(0));
        marker->setType(TextEvent::MARKER);
        marker->setText(QStringLiteral("muscriptor:bar_offset=1.0000"));
        song->channel(16)->insertEvent(marker, 0, false);
        QCOMPARE(TranscribeCheck::markedOffset(song, &found), 1.0);
        QVERIFY(found);
        options = TranscribeCheck::Options();
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("documentLaterFrom")).toString(), QStringLiteral("the file's marker"));
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByAllReadings")).toInt(), 18);
        // the notes were also moved back onto the beats by their lag: the file says that too,
        // and the document is later by the one less the other
        TextEvent *lag = new TextEvent(16, song->track(0));
        lag->setType(TextEvent::MARKER);
        lag->setText(QStringLiteral("muscriptor:onset_delay=0.0300"));
        song->channel(16)->insertEvent(lag, 0, false);
        QVERIFY(qAbs(TranscribeCheck::markedOffset(song, &found) - 0.97) < 1e-9);
        // (a file can have the lag alone: bar lines needed no delay)
        marker->setText(QStringLiteral("something else"));
        found = false;
        QVERIFY(qAbs(TranscribeCheck::markedOffset(song, &found) + 0.03) < 1e-9);
        QVERIFY(found);
        marker->setText(QStringLiteral("muscriptor:bar_offset=1.0300"));
        QVERIFY(qAbs(TranscribeCheck::markedOffset(song, &found) - 1.0) < 1e-9);
        options.toleranceSeconds = 0.025;   // tight: 30 ms off would lose every note
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("documentLaterBySeconds")).toDouble(), 1.0);
        QCOMPARE(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByAllReadings")).toInt(), 18);
        options = TranscribeCheck::Options();
        // ... which an argument overrides
        options.hasOffset = true;
        options.offsetSeconds = 0.5;
        r = TranscribeCheck::run(song, readings, options, QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("documentLaterBySeconds")).toDouble(), 0.5);
        QVERIFY(r.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByAllReadings")).toInt() < 5);

        // one reading only is said to be weak
        r = TranscribeCheck::run(song, {readings[0]}, TranscribeCheck::Options(), QStringLiteral("MidiPilot"));
        QCOMPARE(r.value(QStringLiteral("readings")).toInt(), 1);
        hints.clear();
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString();
        QVERIFY(hints.contains(QStringLiteral("One reading only")));
        delete song;
    }

    /** Opt-in, with a real model: a recording is transcribed with three readings, the file
     *  is opened as a document and checked against the very readings it was made from.
     *  Every note of it must then be one that at least two readings have, and no note two
     *  readings agree on may be missing - whatever tempo map and delay the file was written
     *  with. Set MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_AUDIO_FILE (MUSCRIPTOR_BEAT_DIR for
     *  tempo and bars); QTEST_FUNCTION_TIMEOUT must allow the run. */
    void compare_aTranscriptionAgainstItsOwnReadings() {
        const QString modelDir = qEnvironmentVariable("MUSCRIPTOR_MODEL_DIR");
        const QString audio = qEnvironmentVariable("MUSCRIPTOR_AUDIO_FILE");
        if (modelDir.isEmpty() || audio.isEmpty()) QSKIP("set MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_AUDIO_FILE");
        TranscribeService *service = TranscribeService::instance();
        TranscribeService::Request request;
        request.audioPath = audio;
        request.modelFolder = modelDir;
        request.beatFolder = qEnvironmentVariable("MUSCRIPTOR_BEAT_DIR");
        request.tempo = request.beatFolder.isEmpty() ? TranscribeService::Request::Tempo::Fixed
                                                     : TranscribeService::Request::Tempo::Detect;
        request.readings = 3;
        request.findInstruments = false;   // three free readings, all of them merged
        UiText error;
        QSignalSpy failed(service, &TranscribeService::failed);
        QVERIFY2(service->start(request, &error), qPrintable(error.english()));
        {
            QEventLoop loop;
            connect(service, &TranscribeService::finished, &loop, &QEventLoop::quit);
            connect(service, &TranscribeService::failed, &loop, &QEventLoop::quit);
            QTimer::singleShot(1800000, &loop, &QEventLoop::quit);
            loop.exec();
        }
        QVERIFY2(failed.isEmpty(),
                 failed.isEmpty() ? "" : qPrintable(failed.first().first().value<UiText>().english()));
        const TranscribeService::Result &result = service->lastResult();
        QCOMPARE(result.readings, 3);
        QCOMPARE(int(service->evidence().readings.size()), 3);
        QVERIFY(service->hasEvidenceFor(audio, QString(), 3));
        QVERIFY(service->hasEvidenceFor(audio, QString(), 2));
        QVERIFY(!service->hasEvidenceFor(audio, QString(), 4));
        QVERIFY(!service->hasEvidenceFor(audio + QStringLiteral(".other"), QString(), 1));

        QTemporaryDir dir;
        const QString path = dir.filePath(QStringLiteral("transcription.mid"));
        {
            QFile out(path);
            QVERIFY(out.open(QIODevice::WriteOnly));
            out.write(result.midi);
        }
        bool ok = false;
        MidiFile *document = new MidiFile(path, &ok);
        QVERIFY(ok);
        TranscribeCheck::Options options;
        options.listNotes = 5;
        const QJsonObject r = TranscribeCheck::run(document, service->evidence().readings, options, QStringLiteral("test"));
        QVERIFY2(r.value(QStringLiteral("success")).toBool(), qPrintable(r.value(QStringLiteral("error")).toString()));
        const QJsonObject doc = r.value(QStringLiteral("document")).toObject();
        const QJsonObject by = doc.value(QStringLiteral("byReadingsThatHaveThem")).toObject();
        const QJsonObject missing = r.value(QStringLiteral("missing")).toObject().value(QStringLiteral("byReadingsThatHeardThem")).toObject();
        qInfo("%s: %d notes written (%d in three readings, %d in two); checked: 3: %d, 2: %d, 1: %d, 0: %d; missing 3: %d, 2: %d, "
              "1: %d; the document is %.3f s later (%s), written with %.3f s",
              qPrintable(result.title), result.notes, result.notesByVotes.value(2), result.notesByVotes.value(1),
              by.value(QStringLiteral("3")).toInt(), by.value(QStringLiteral("2")).toInt(), by.value(QStringLiteral("1")).toInt(),
              by.value(QStringLiteral("0")).toInt(), missing.value(QStringLiteral("3")).toInt(),
              missing.value(QStringLiteral("2")).toInt(), missing.value(QStringLiteral("1")).toInt(),
              r.value(QStringLiteral("documentLaterBySeconds")).toDouble(),
              qPrintable(r.value(QStringLiteral("documentLaterFrom")).toString()), result.barOffset);
        QCOMPARE(doc.value(QStringLiteral("notes")).toInt(), result.notes);
        if (result.barOffset > 0.0005 || qAbs(result.onsetDelay) > 0.0005) {
            // later by the bar delay, less the lag the notes were moved back by
            QCOMPARE(r.value(QStringLiteral("documentLaterFrom")).toString(), QStringLiteral("the file's marker"));
            QVERIFY(qAbs(r.value(QStringLiteral("documentLaterBySeconds")).toDouble() - (result.barOffset - result.onsetDelay)) < 0.0011);
        }
        // the same with a tolerance as tight as the tool allows: the two markers must be right for that
        TranscribeCheck::Options tight;
        tight.toleranceSeconds = 0.02;
        tight.listNotes = 0;
        const QJsonObject strict = TranscribeCheck::run(document, service->evidence().readings, tight, QStringLiteral("test"));
        const int unheardStrict = strict.value(QStringLiteral("document")).toObject().value(QStringLiteral("heardByNoReading")).toInt();
        qInfo("with 20 ms tolerance: %d of %d notes in no reading (onset delay %.1f ms)", unheardStrict, result.notes,
              1000.0 * result.onsetDelay);
        QVERIFY(unheardStrict * 50 <= result.notes);
        // every written note is one two readings have - or a drum hit, which one reading is enough for
        QCOMPARE(by.value(QStringLiteral("0")).toInt(), 0);
        QVERIFY(qAbs(by.value(QStringLiteral("1")).toInt() - result.notesByVotes.value(0)) * 100 <= result.notes);
        // ... and nothing two readings agree on is missing; what one reading heard alone is
        QCOMPARE(missing.value(QStringLiteral("3")).toInt(), 0);
        QVERIFY(missing.value(QStringLiteral("2")).toInt() * 100 <= result.notes);
        QVERIFY(missing.value(QStringLiteral("1")).toInt() > 0);
        delete document;
    }
};

QTEST_GUILESS_MAIN(TestGeneratorTools)
#include "test_generator_tools.moc"
