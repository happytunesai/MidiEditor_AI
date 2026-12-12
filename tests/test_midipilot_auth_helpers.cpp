/*
 * test_midipilot_auth_helpers
 *
 * The rules behind the MidiPilot panel's OpenAI auth switch
 * (src/gui/MidiPilotAuthHelpers.h):
 *   - a connection change is deferred while a request, an agent run or a
 *     pending retry is in flight;
 *   - the one OpenAI entry resolves to the auth mode chosen last;
 *   - file presets store the provider family only and never change the auth
 *     mode (no billing switch through a shared file);
 *   - picking a mode that cannot work yet opens Settings instead of switching;
 *   - the billing indicator for every state, with Manage usage where it applies;
 *   - the limit banner offers the API key only when one is stored;
 *   - the status bar animates only while work is in flight: an orange notice
 *     on an idle panel stays static (MidiPilotStatus).
 * The texts are UiText: the checks read english() (the wording), and one
 * check shows display() goes through the installed translator.
 * Pure Qt Core.
 */

#include <QtTest/QtTest>

#include <QSettings>
#include <QTemporaryDir>

#include "../src/gui/MidiPilotAuthHelpers.h"
#include "support/ScramblingTranslator.h"

using namespace MidiPilotAuth;

class TestMidiPilotAuthHelpers : public QObject {
    Q_OBJECT

private slots:
    void deferReload_data();
    void deferReload();
    void entryResolvesToLastMode();
    void presetsNeverCarryTheAuthMode();
    void presetsNeverLeaveThePlan();
    void openAiKeyStoredFollowsTheActiveMode();
    void authPick_data();
    void authPick();
    void billing_data();
    void billing();
    void billingTextLinks();
    void bannerActions();
    void bannerTexts();
    void textsDisplayTranslated();
    void statusKinds();
    void statusAnimation_data();
    void statusAnimation();
};

void TestMidiPilotAuthHelpers::deferReload_data()
{
    QTest::addColumn<bool>("busy");
    QTest::addColumn<bool>("running");
    QTest::addColumn<bool>("retry");
    QTest::addColumn<bool>("defer");
    QTest::newRow("idle") << false << false << false << false;
    QTest::newRow("client busy") << true << false << false << true;
    QTest::newRow("agent between steps") << false << true << false << true;
    QTest::newRow("retry backoff") << false << false << true << true;
    QTest::newRow("all") << true << true << true << true;
}

void TestMidiPilotAuthHelpers::deferReload()
{
    QFETCH(bool, busy);
    QFETCH(bool, running);
    QFETCH(bool, retry);
    QFETCH(bool, defer);
    QCOMPARE(shouldDeferConnectionReload(busy, running, retry), defer);
}

void TestMidiPilotAuthHelpers::entryResolvesToLastMode()
{
    QCOMPARE(providerIdForEntry(QStringLiteral("openai"), AiProviderIds::planMode()),
             QStringLiteral("chatgpt"));
    QCOMPARE(providerIdForEntry(QStringLiteral("openai"), AiProviderIds::apiKeyMode()),
             QStringLiteral("openai"));
    // Unknown or empty mode falls back to the API key (the behaviour before the plan).
    QCOMPARE(providerIdForEntry(QStringLiteral("openai"), QString()), QStringLiteral("openai"));
    // Other entries are untouched by the mode.
    QCOMPARE(providerIdForEntry(QStringLiteral("anthropic"), AiProviderIds::planMode()),
             QStringLiteral("anthropic"));
    QCOMPARE(providerIdForEntry(QStringLiteral("custom"), AiProviderIds::planMode()),
             QStringLiteral("custom"));
}

void TestMidiPilotAuthHelpers::presetsNeverCarryTheAuthMode()
{
    // Saving on the plan writes the family, never "chatgpt".
    QCOMPARE(presetProviderToStore(QStringLiteral("chatgpt")), QStringLiteral("openai"));
    QCOMPARE(presetProviderToStore(QStringLiteral("openai")), QStringLiteral("openai"));
    QCOMPARE(presetProviderToStore(QStringLiteral("gemini")), QStringLiteral("gemini"));
    // Loading: both ids select the OpenAI entry, which keeps the current mode.
    QCOMPARE(presetEntryFor(QStringLiteral("chatgpt")), QStringLiteral("openai"));
    QCOMPARE(presetEntryFor(QStringLiteral("openai")), QStringLiteral("openai"));
    QCOMPARE(presetEntryFor(QStringLiteral(" chatgpt ")), QStringLiteral("openai"));
    QCOMPARE(presetEntryFor(QStringLiteral("ollama")), QStringLiteral("ollama"));
    // Whatever the preset says, the resolved provider depends only on the user's mode.
    for (const QString &stored : {QStringLiteral("openai"), QStringLiteral("chatgpt")}) {
        QCOMPARE(providerIdForEntry(presetEntryFor(stored), AiProviderIds::planMode()),
                 QStringLiteral("chatgpt"));
        QCOMPARE(providerIdForEntry(presetEntryFor(stored), AiProviderIds::apiKeyMode()),
                 QStringLiteral("openai"));
    }
}

void TestMidiPilotAuthHelpers::presetsNeverLeaveThePlan()
{
    // On the plan a preset may not re-point the provider at all.
    QVERIFY(!presetMayChangeProvider(QStringLiteral("chatgpt")));
    QVERIFY(presetMayChangeProvider(QStringLiteral("openai")));
    QVERIFY(presetMayChangeProvider(QStringLiteral("anthropic")));
    QVERIFY(presetMayChangeProvider(QStringLiteral("custom")));

    // A provider profile (endpoint + key) or another provider family is refused on the
    // plan, and the panel says so.
    QVERIFY(presetSwitchRefusedOnPlan(QStringLiteral("chatgpt"), QStringLiteral("Work proxy"), QString()));
    QVERIFY(presetSwitchRefusedOnPlan(QStringLiteral("chatgpt"), QStringLiteral("Work proxy"),
                                      QStringLiteral("openai")));
    QVERIFY(presetSwitchRefusedOnPlan(QStringLiteral("chatgpt"), QString(), QStringLiteral("anthropic")));
    QVERIFY(presetSwitchRefusedOnPlan(QStringLiteral("chatgpt"), QString(), QStringLiteral("custom")));
    // The OpenAI family keeps the plan anyway - nothing to report.
    QVERIFY(!presetSwitchRefusedOnPlan(QStringLiteral("chatgpt"), QString(), QStringLiteral("openai")));
    QVERIFY(!presetSwitchRefusedOnPlan(QStringLiteral("chatgpt"), QString(), QStringLiteral("chatgpt")));
    QVERIFY(!presetSwitchRefusedOnPlan(QStringLiteral("chatgpt"), QStringLiteral("  "), QString()));
    // Off the plan presets work as before.
    QVERIFY(!presetSwitchRefusedOnPlan(QStringLiteral("openai"), QStringLiteral("Work proxy"),
                                       QStringLiteral("anthropic")));
}

void TestMidiPilotAuthHelpers::openAiKeyStoredFollowsTheActiveMode()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QSettings s(dir.filePath(QStringLiteral("auth.ini")), QSettings::IniFormat);

    QVERIFY(!openAiKeyStored(nullptr, QStringLiteral("openai")));
    QVERIFY(!openAiKeyStored(&s, QStringLiteral("chatgpt")));

    // On the key: the live key counts.
    s.setValue(QStringLiteral("AI/api_key"), QStringLiteral("sk-live"));
    QVERIFY(openAiKeyStored(&s, QStringLiteral("openai")));
    // On the plan the live key is empty; only the remembered OpenAI key counts.
    QVERIFY(!openAiKeyStored(&s, QStringLiteral("chatgpt")));
    s.setValue(QStringLiteral("AI/api_key/openai"), QStringLiteral("sk-remembered"));
    QVERIFY(openAiKeyStored(&s, QStringLiteral("chatgpt")));
    QVERIFY(openAiKeyStored(&s, QStringLiteral("anthropic")));
    // Whitespace is not a key.
    s.setValue(QStringLiteral("AI/api_key/openai"), QStringLiteral("   "));
    QVERIFY(!openAiKeyStored(&s, QStringLiteral("chatgpt")));
}

void TestMidiPilotAuthHelpers::authPick_data()
{
    QTest::addColumn<QString>("current");
    QTest::addColumn<bool>("wantPlan");
    QTest::addColumn<bool>("planReady");
    QTest::addColumn<bool>("hasKey");
    QTest::addColumn<int>("expected");

    const int noChange = int(AuthPick::NoChange);
    const int sw = int(AuthPick::Switch);
    const int account = int(AuthPick::OpenAccountSettings);
    const int key = int(AuthPick::OpenKeySettings);

    QTest::newRow("plan, already on plan") << "chatgpt" << true << true << true << noChange;
    QTest::newRow("key, already on key") << "openai" << false << false << false << noChange;
    QTest::newRow("plan ready") << "openai" << true << true << false << sw;
    QTest::newRow("plan signed out") << "openai" << true << false << true << account;
    QTest::newRow("key stored") << "chatgpt" << false << true << true << sw;
    QTest::newRow("no key") << "chatgpt" << false << true << false << key;
    // From another provider the same rules hold (the combo is hidden there, but
    // the decision must not switch silently either).
    QTest::newRow("plan from claude, signed out") << "anthropic" << true << false << false << account;
}

void TestMidiPilotAuthHelpers::authPick()
{
    QFETCH(QString, current);
    QFETCH(bool, wantPlan);
    QFETCH(bool, planReady);
    QFETCH(bool, hasKey);
    QFETCH(int, expected);
    QCOMPARE(int(authPickAction(current, wantPlan, planReady, hasKey)), expected);
}

void TestMidiPilotAuthHelpers::billing_data()
{
    QTest::addColumn<QString>("provider");
    QTest::addColumn<bool>("keyRequired");
    QTest::addColumn<bool>("planReady");
    QTest::addColumn<bool>("paused");
    QTest::addColumn<bool>("notEligible");
    QTest::addColumn<int>("expected");

    QTest::newRow("plan") << "chatgpt" << false << true << false << false << int(Billing::Plan);
    QTest::newRow("plan paused") << "chatgpt" << false << true << true << false << int(Billing::PlanPaused);
    QTest::newRow("plan signed out") << "chatgpt" << false << false << false << false << int(Billing::PlanSignIn);
    QTest::newRow("signed out wins over paused") << "chatgpt" << false << false << true << false << int(Billing::PlanSignIn);
    QTest::newRow("not eligible") << "chatgpt" << false << false << false << true << int(Billing::NotEligible);
    QTest::newRow("openai key") << "openai" << true << true << true << false << int(Billing::ApiKey);
    QTest::newRow("claude") << "anthropic" << true << false << false << false << int(Billing::ApiKey);
    QTest::newRow("ollama") << "ollama" << false << false << false << false << int(Billing::Local);
    QTest::newRow("loopback custom") << "custom" << false << false << false << false << int(Billing::Local);
}

void TestMidiPilotAuthHelpers::billing()
{
    QFETCH(QString, provider);
    QFETCH(bool, keyRequired);
    QFETCH(bool, planReady);
    QFETCH(bool, paused);
    QFETCH(bool, notEligible);
    QFETCH(int, expected);
    QCOMPARE(int(billingFor(provider, keyRequired, planReady, paused, notEligible)), expected);
}

void TestMidiPilotAuthHelpers::billingTextLinks()
{
    const QString plan = billingText(Billing::Plan).english();
    QVERIFY(plan.startsWith(QStringLiteral("Using ChatGPT plan")));
    QVERIFY(plan.contains(manageUsageLink()));
    QVERIFY(billingText(Billing::PlanPaused).english().contains(manageUsageLink()));
    QVERIFY(billingText(Billing::PlanSignIn).english().contains(signInLink()));
    QVERIFY(billingText(Billing::NotEligible).english().contains(signInLink()));
    QCOMPARE(billingText(Billing::ApiKey).english(), QStringLiteral("Using API key"));
    QCOMPARE(billingText(Billing::Local).english(), QStringLiteral("Local endpoint"));
    // The shown text keeps the link target too (it is a value, not translated).
    QVERIFY(billingText(Billing::Plan).display().contains(manageUsageLink()));
    QVERIFY(billingText(Billing::PlanSignIn).display().contains(signInLink()));
    // The links are internal: the panel maps them, nothing is opened as given.
    QVERIFY(manageUsageLink().startsWith(QStringLiteral("midipilot:")));
    QVERIFY(signInLink().startsWith(QStringLiteral("midipilot:")));
    // No invented figures: the indicator never carries a number.
    for (Billing b : {Billing::Plan, Billing::PlanPaused, Billing::PlanSignIn,
                      Billing::NotEligible, Billing::ApiKey, Billing::Local}) {
        const QString t = billingText(b).english();
        for (const QChar c : t)
            QVERIFY2(!c.isDigit(), qPrintable(t));
    }
}

void TestMidiPilotAuthHelpers::bannerActions()
{
    BannerActions a = bannerActionsFor(ChatGpt::PlanEvent::LimitReached, true);
    QVERIFY(a.show);
    QVERIFY(a.manageUsage);
    QVERIFY(a.useApiKey);
    QVERIFY(!a.addApiKey);
    QVERIFY(a.tryPlanAgain);
    QVERIFY(!a.signInAgain);

    // No key: never offered as a switch - only as "add one" in Settings.
    a = bannerActionsFor(ChatGpt::PlanEvent::LimitReached, false);
    QVERIFY(a.show);
    QVERIFY(!a.useApiKey);
    QVERIFY(a.addApiKey);

    a = bannerActionsFor(ChatGpt::PlanEvent::NotEligible, true);
    QVERIFY(a.show);
    QVERIFY(a.useApiKey);
    QVERIFY(!a.tryPlanAgain); // nothing to resume

    a = bannerActionsFor(ChatGpt::PlanEvent::ReauthRequired, true);
    QVERIFY(a.show);
    QVERIFY(a.signInAgain);
    QVERIFY(!a.useApiKey);

    for (ChatGpt::PlanEvent e : {ChatGpt::PlanEvent::Unavailable, ChatGpt::PlanEvent::Unsupported,
                                 ChatGpt::PlanEvent::Resumed}) {
        QVERIFY(!bannerActionsFor(e, true).show);
    }
}

void TestMidiPilotAuthHelpers::bannerTexts()
{
    QVERIFY(!bannerText(ChatGpt::PlanEvent::LimitReached).english().isEmpty());
    QVERIFY(!bannerText(ChatGpt::PlanEvent::NotEligible).english().isEmpty());
    QVERIFY(!bannerText(ChatGpt::PlanEvent::ReauthRequired).english().isEmpty());
    QVERIFY(bannerText(ChatGpt::PlanEvent::Resumed).english().isEmpty());
    // The explicit switch says where the bill goes and that nothing was resent.
    const QString sw = switchedToApiKeyText().english();
    QVERIFY(sw.contains(QStringLiteral("API key")));
    QVERIFY(sw.contains(QStringLiteral("billed")));
    QVERIFY(sw.contains(QStringLiteral("next request")));
}

void TestMidiPilotAuthHelpers::textsDisplayTranslated()
{
    ScopedScrambling scrambling;
    QVERIFY(scrambling.installed());
    // english() keeps the wording whatever language is installed...
    QCOMPARE(billingText(Billing::ApiKey).english(), QStringLiteral("Using API key"));
    QVERIFY(switchedToApiKeyText().english().startsWith(QStringLiteral("MidiPilot now uses")));
    // ...display() is the translated text, with the link target as a value.
    QCOMPARE(billingText(Billing::ApiKey).display(), ScramblingTranslator::scramble(QStringLiteral("Using API key")));
    const QString shown = billingText(Billing::Plan).display();
    QVERIFY2(shown.startsWith(ScramblingTranslator::scramble(QStringLiteral("Using ChatGPT plan"))), qPrintable(shown));
    QVERIFY2(shown.contains(manageUsageLink()), qPrintable(shown));
    QCOMPARE(bannerText(ChatGpt::PlanEvent::ReauthRequired).display(),
             ScramblingTranslator::scramble(bannerText(ChatGpt::PlanEvent::ReauthRequired).english()));
}

void TestMidiPilotAuthHelpers::statusKinds()
{
    using MidiPilotStatus::Kind;
    using MidiPilotStatus::kindFor;
    QCOMPARE(int(kindFor(QStringLiteral("busy"))), int(Kind::Busy));
    QCOMPARE(int(kindFor(QStringLiteral("notice"))), int(Kind::Notice));
    // An orange line that does not say it is work is a notice, never busy.
    QCOMPARE(int(kindFor(QStringLiteral("orange"))), int(Kind::Notice));
    QCOMPARE(int(kindFor(QStringLiteral("red"))), int(Kind::Error));
    QCOMPARE(int(kindFor(QStringLiteral("green"))), int(Kind::Calm));
    QCOMPARE(int(kindFor(QStringLiteral("gray"))), int(Kind::Calm));
    QCOMPARE(int(kindFor(QString())), int(Kind::Calm));
}

void TestMidiPilotAuthHelpers::statusAnimation_data()
{
    using MidiPilotStatus::Kind;
    QTest::addColumn<int>("kind");
    QTest::addColumn<bool>("agentRunning");
    QTest::addColumn<bool>("workInFlight");
    QTest::addColumn<bool>("animates");

    // "Not configured", "Sign in first", ... on an idle panel: readable, static.
    QTest::newRow("notice, idle") << int(Kind::Notice) << false << false << false;
    // A refused second submit while a simple request runs keeps that request's animation.
    QTest::newRow("notice, simple request running") << int(Kind::Notice) << false << true << true;
    QTest::newRow("notice, agent running") << int(Kind::Notice) << true << true << true;
    // A busy line starts the animation before the request reaches the client.
    QTest::newRow("busy, before the request starts") << int(Kind::Busy) << false << false << true;
    QTest::newRow("busy, agent running") << int(Kind::Busy) << true << true << true;
    // The green "Step N: OK" flash between agent steps does not freeze the bar.
    QTest::newRow("step ok, agent running") << int(Kind::Calm) << true << true << true;
    // The final status of every run (Ready / Error / Stopped) ends the animation.
    QTest::newRow("ready, idle") << int(Kind::Calm) << false << false << false;
    QTest::newRow("error, idle") << int(Kind::Error) << false << false << false;
    QTest::newRow("stopped, idle") << int(Kind::Calm) << false << false << false;
}

void TestMidiPilotAuthHelpers::statusAnimation()
{
    QFETCH(int, kind);
    QFETCH(bool, agentRunning);
    QFETCH(bool, workInFlight);
    QFETCH(bool, animates);
    QCOMPARE(MidiPilotStatus::animates(MidiPilotStatus::Kind(kind), agentRunning, workInFlight), animates);
}

QTEST_GUILESS_MAIN(TestMidiPilotAuthHelpers)
#include "test_midipilot_auth_helpers.moc"
