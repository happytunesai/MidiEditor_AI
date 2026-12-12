// Proposed tests/test_openai_auth_mode.cpp (Settings lane handoff).
// Pins the provider-id mapping of the OpenAI entry's "ChatGPT plan | API key"
// switch. AiSettingsWidget::providerIdFor() is a static inline in the header,
// so nothing of the page has to be built or linked: only Qt Widgets headers.
#include <QtTest>

#include "../src/gui/AiSettingsWidget.h"

class TestOpenAiAuthMode : public QObject {
    Q_OBJECT
private slots:
    void fixedOpenAiEntryFollowsTheSwitch()
    {
        QCOMPARE(AiSettingsWidget::providerIdFor(QStringLiteral("openai"), false, true),
                 QStringLiteral("chatgpt"));
        QCOMPARE(AiSettingsWidget::providerIdFor(QStringLiteral("openai"), false, false),
                 QStringLiteral("openai"));
    }

    void profileEntriesNeverBecomeThePlan()
    {
        // A provider profile is an endpoint plus a key; the switch must not
        // turn an OpenAI profile into a plan connection.
        QCOMPARE(AiSettingsWidget::providerIdFor(QStringLiteral("openai"), true, true),
                 QStringLiteral("openai"));
    }

    void otherProvidersIgnoreTheSwitch()
    {
        const QStringList others{QStringLiteral("openrouter"), QStringLiteral("gemini"),
                                 QStringLiteral("anthropic"), QStringLiteral("huggingface"),
                                 QStringLiteral("ollama"), QStringLiteral("custom"), QString()};
        for (const QString &p : others) {
            QCOMPARE(AiSettingsWidget::providerIdFor(p, false, true), p);
            QCOMPARE(AiSettingsWidget::providerIdFor(p, false, false), p);
            QCOMPARE(AiSettingsWidget::providerIdFor(p, true, true), p);
        }
    }

    void modeRoundTripThroughAiProviderIds()
    {
        // accept() stores the mode with rememberOpenAiMode(); the page and the
        // footer read it back with lastOpenAiMode(). Both ids must round-trip.
        QSettings s(QSettings::IniFormat, QSettings::UserScope,
                    QStringLiteral("MidiEditorTest"), QStringLiteral("openai_auth_mode"));
        s.clear();
        QCOMPARE(AiProviderIds::lastOpenAiMode(&s), AiProviderIds::apiKeyMode());
        AiProviderIds::rememberOpenAiMode(&s, AiSettingsWidget::providerIdFor(
                                                  QStringLiteral("openai"), false, true));
        QCOMPARE(AiProviderIds::lastOpenAiMode(&s), AiProviderIds::planMode());
        QCOMPARE(AiProviderIds::openAiIdForMode(AiProviderIds::lastOpenAiMode(&s)),
                 QStringLiteral("chatgpt"));
        AiProviderIds::rememberOpenAiMode(&s, QStringLiteral("gemini"));  // no-op
        QCOMPARE(AiProviderIds::lastOpenAiMode(&s), AiProviderIds::planMode());
        AiProviderIds::rememberOpenAiMode(&s, QStringLiteral("openai"));
        QCOMPARE(AiProviderIds::lastOpenAiMode(&s), AiProviderIds::apiKeyMode());
        s.clear();
    }
};

QTEST_GUILESS_MAIN(TestOpenAiAuthMode)
#include "test_openai_auth_mode.moc"
