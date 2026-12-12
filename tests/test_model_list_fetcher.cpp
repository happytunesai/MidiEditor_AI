/*
 * test_model_list_fetcher
 *
 * Unit tests for ModelListFetcher::normaliseOllama() — the transform that turns
 * Ollama's /api/tags `models` array into the cache schema (id, displayName,
 * contextWindow, supportsTools, supportsReasoning). Pure JSON-in/JSON-out, no
 * network: normaliseOllama is static and uses no instance state.
 *
 * These cover the defensive edge cases the live MCP test can't easily exercise
 * repeatedly: capabilities present / absent / present-but-empty, the
 * embedding-model filter, the size badge, the name/model id fallback, and the
 * large-size (multi-GB) value that must not overflow a 32-bit int.
 */

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonObject>
#include <QTest>

#include "../src/ai/ModelListFetcher.h"

namespace {

// Build one /api/tags-style model object. Pass capsList=nullptr to omit the
// "capabilities" key entirely (older Ollama); pass an empty list for present-
// but-empty.
QJsonObject makeModel(const QString &name, qint64 sizeBytes,
                      const QString &paramSize,
                      const QStringList *capsList)
{
    QJsonObject m;
    if (!name.isEmpty()) m[QStringLiteral("name")] = name;
    if (sizeBytes > 0) m[QStringLiteral("size")] = static_cast<double>(sizeBytes);
    QJsonObject details;
    if (!paramSize.isEmpty()) details[QStringLiteral("parameter_size")] = paramSize;
    if (!details.isEmpty()) m[QStringLiteral("details")] = details;
    if (capsList) {
        QJsonArray caps;
        for (const QString &c : *capsList) caps.append(c);
        m[QStringLiteral("capabilities")] = caps;
    }
    return m;
}

// Find the normalised entry for a given model id (returns {} if absent).
QJsonObject byId(const QJsonArray &out, const QString &id)
{
    for (const QJsonValue &v : out) {
        if (v.toObject().value(QStringLiteral("id")).toString() == id)
            return v.toObject();
    }
    return QJsonObject();
}

} // namespace

class TestModelListFetcher : public QObject {
    Q_OBJECT

private slots:

    // ASTRA-001 (2026-09-07): the OpenAI list must flag gpt-6-astra as a
    // reasoning model (footer effort combo) with its 1.05M context; gpt-4o
    // stays a plain chat model.
    void openAi_gpt6Astra_reasoningWith1050kContext() {
        QJsonArray raw{QJsonObject{{"id", "gpt-6-astra"}},
                       QJsonObject{{"id", "gpt-4o"}},
                       QJsonObject{{"id", "gpt-6-astra-realtime"}}}; // dropped: realtime
        ModelListFetcher fetcher;
        QJsonArray out = fetcher.normaliseOpenAi(raw);
        QCOMPARE(out.size(), 2);
        QJsonObject astra = byId(out, QStringLiteral("gpt-6-astra"));
        QVERIFY(!astra.isEmpty());
        QCOMPARE(astra.value("supportsReasoning").toBool(), true);
        QCOMPARE(astra.value("supportsTools").toBool(), true);
        QCOMPARE(astra.value("contextWindow").toInt(), 1050000);
        QJsonObject gpt4o = byId(out, QStringLiteral("gpt-4o"));
        QCOMPARE(gpt4o.value("supportsReasoning").toBool(), false);
        QCOMPARE(gpt4o.value("contextWindow").toInt(), 128000);
        QCOMPARE(ModelListFetcher::contextWindowFromId(QStringLiteral("gpt-6-astra")), 1050000);
        QCOMPARE(ModelListFetcher::contextWindowFromId(QStringLiteral("gpt-5.6-sol")), 1000000);
    }

    // v2.5.4: Anthropic's /v1/models - display name, context window from
    // max_input_tokens, id fallback, non-Claude entries dropped.
    void anthropic_displayNameAndContextWindow() {
        QJsonArray raw{QJsonObject{{"id", "claude-opus-5-5"},
                                   {"display_name", "Claude Opus 5.5"},
                                   {"max_input_tokens", 1000000},
                                   {"max_tokens", 128000}},
                       QJsonObject{{"id", "claude-haiku-4-5"}},
                       QJsonObject{{"id", "not-a-claude-model"}}};
        QJsonArray out = ModelListFetcher::normaliseAnthropic(raw);
        QCOMPARE(out.size(), 2);
        QJsonObject opus = byId(out, QStringLiteral("claude-opus-5-5"));
        QCOMPARE(opus.value("displayName").toString(), QStringLiteral("Claude Opus 5.5"));
        QCOMPARE(opus.value("contextWindow").toInt(), 1000000);
        QCOMPARE(opus.value("maxOutputTokens").toInt(), 128000); // the output limit
        QCOMPARE(opus.value("supportsTools").toBool(), true);
        QCOMPARE(opus.value("supportsReasoning").toBool(), true);
        QJsonObject haiku = byId(out, QStringLiteral("claude-haiku-4-5"));
        QCOMPARE(haiku.value("displayName").toString(), QStringLiteral("claude-haiku-4-5"));
        QCOMPARE(haiku.value("contextWindow").toInt(), 200000);
        QCOMPARE(haiku.value("maxOutputTokens").toInt(), 0); // not stated: unknown
        QCOMPARE(ModelListFetcher::contextWindowFromId(QStringLiteral("claude-sonnet-4-6")), 1000000);
        QCOMPARE(ModelListFetcher::contextWindowFromId(QStringLiteral("claude-sonnet-4-20250514")), 200000);
        QCOMPARE(ModelListFetcher::contextWindowFromId(QStringLiteral("claude-fable-5-1")), 1000000);
    }

    // capabilities present: tools + thinking -> flags set; completion kept.
    void capabilities_toolsAndThinking_flagged() {
        QStringList caps{"vision", "completion", "tools", "thinking"};
        QJsonArray raw{makeModel("qwen3.6:latest", 22000000000LL, "36.0B", &caps)};
        QJsonArray out = ModelListFetcher::normaliseOllama(raw);

        QCOMPARE(out.size(), 1);
        QJsonObject m = byId(out, QStringLiteral("qwen3.6:latest"));
        QVERIFY(!m.isEmpty());
        QCOMPARE(m.value("supportsTools").toBool(), true);
        QCOMPARE(m.value("supportsReasoning").toBool(), true);
    }

    // completion + tools but no thinking -> reasoning false, tools true.
    void capabilities_noThinking_reasoningFalse() {
        QStringList caps{"completion", "tools"};
        QJsonArray raw{makeModel("llama3.1:8b", 4700000000LL, "8.0B", &caps)};
        QJsonObject m = byId(ModelListFetcher::normaliseOllama(raw), QStringLiteral("llama3.1:8b"));
        QCOMPARE(m.value("supportsTools").toBool(), true);
        QCOMPARE(m.value("supportsReasoning").toBool(), false);
    }

    // No capabilities key at all (older Ollama): keep the model, default
    // supportsTools=true so Agent Mode isn't falsely blocked.
    void capabilities_absent_keptToolsDefaultTrue() {
        QJsonArray raw{makeModel("mistral:latest", 4100000000LL, "7.0B", nullptr)};
        QJsonArray out = ModelListFetcher::normaliseOllama(raw);
        QCOMPARE(out.size(), 1);
        QJsonObject m = byId(out, QStringLiteral("mistral:latest"));
        QCOMPARE(m.value("supportsTools").toBool(), true);
        QCOMPARE(m.value("supportsReasoning").toBool(), false);
    }

    // Present-but-empty capabilities behaves like absent (kept, tools default).
    void capabilities_empty_treatedAsAbsent() {
        QStringList empty;
        QJsonArray raw{makeModel("foo:latest", 1000000000LL, "3.0B", &empty)};
        QJsonArray out = ModelListFetcher::normaliseOllama(raw);
        QCOMPARE(out.size(), 1);
        QCOMPARE(byId(out, QStringLiteral("foo:latest")).value("supportsTools").toBool(), true);
    }

    // Embedding-only model (capabilities known, no "completion") is dropped.
    void embeddingModel_isFiltered() {
        QStringList emb{"embedding"};
        QStringList chat{"completion", "tools"};
        QJsonArray raw{
            makeModel("nomic-embed-text:latest", 270000000LL, "137M", &emb),
            makeModel("llama3.1:8b", 4700000000LL, "8.0B", &chat)};
        QJsonArray out = ModelListFetcher::normaliseOllama(raw);
        QCOMPARE(out.size(), 1); // embedding model filtered out
        QVERIFY(byId(out, QStringLiteral("nomic-embed-text:latest")).isEmpty());
        QVERIFY(!byId(out, QStringLiteral("llama3.1:8b")).isEmpty());
    }

    // displayName carries the param-size badge and the model id.
    void displayName_hasIdAndSizeBadge() {
        QStringList caps{"completion"};
        QJsonArray raw{makeModel("gemma4:latest", 9600000000LL, "8.0B", &caps)};
        QString disp = byId(ModelListFetcher::normaliseOllama(raw),
                            QStringLiteral("gemma4:latest")).value("displayName").toString();
        QVERIFY2(disp.contains(QStringLiteral("gemma4:latest")), qPrintable(disp));
        QVERIFY2(disp.contains(QStringLiteral("8.0B")), qPrintable(disp));
    }

    // Falls back to "model" when "name" is missing.
    void id_fallsBackToModelField() {
        QJsonObject m;
        m[QStringLiteral("model")] = QStringLiteral("phi3:mini");
        QJsonArray raw{m};
        QJsonArray out = ModelListFetcher::normaliseOllama(raw);
        QCOMPARE(out.size(), 1);
        QCOMPARE(out.at(0).toObject().value("id").toString(), QStringLiteral("phi3:mini"));
    }

    // Entries with neither name nor model are skipped.
    void entryWithoutId_isSkipped() {
        QJsonArray raw{QJsonObject{{"size", 123.0}}};
        QCOMPARE(ModelListFetcher::normaliseOllama(raw).size(), 0);
    }

    // Multi-GB size must survive as a real byte count (no 32-bit overflow) and
    // produce a non-empty size badge.
    void largeSize_noOverflow() {
        QStringList caps{"completion"};
        QJsonArray raw{makeModel("big:latest", 22000000000LL, "36.0B", &caps)};
        QString disp = byId(ModelListFetcher::normaliseOllama(raw),
                            QStringLiteral("big:latest")).value("displayName").toString();
        // SI formatter renders ~22 GB; just assert a GB-scale unit is present
        // (exact decimal separator is locale-dependent, so don't pin the number).
        QVERIFY2(disp.contains(QStringLiteral("GB")), qPrintable(disp));
    }

    // Empty input -> empty output.
    void emptyInput_emptyOutput() {
        QCOMPARE(ModelListFetcher::normaliseOllama(QJsonArray{}).size(), 0);
    }

    // The ChatGPT plan's list: only visibility "list", slug as id (id as the
    // fallback), display_name shown, server order kept, duplicates dropped,
    // reasoning by family - nothing hardcoded, nothing from the API catalogue.
    void chatGpt_listVisibleModelsInServerOrder() {
        auto model = [](const QString &slug, const QString &display, const QString &visibility) {
            QJsonObject m;
            if (!slug.isEmpty()) m[QStringLiteral("slug")] = slug;
            if (!display.isEmpty()) m[QStringLiteral("display_name")] = display;
            if (!visibility.isEmpty()) m[QStringLiteral("visibility")] = visibility;
            return m;
        };
        QJsonObject byIdOnly{{QStringLiteral("id"), QStringLiteral("o4-mini")},
                             {QStringLiteral("visibility"), QStringLiteral("list")}};
        QJsonArray raw{model(QStringLiteral("gpt-5.5"), QStringLiteral("GPT-5.5"), QStringLiteral("list")),
                       model(QStringLiteral("gpt-5.5-internal"), QStringLiteral("Internal"), QStringLiteral("hide")),
                       model(QStringLiteral("gpt-4.1"), QString(), QStringLiteral("list")),
                       model(QStringLiteral("no-visibility"), QString(), QString()),
                       model(QString(), QStringLiteral("No slug"), QStringLiteral("list")),
                       byIdOnly,
                       model(QStringLiteral("gpt-5.5"), QStringLiteral("dup"), QStringLiteral("list"))};

        const QJsonArray out = ModelListFetcher::normaliseChatGpt(raw);
        QCOMPARE(out.size(), 3);
        QCOMPARE(out[0].toObject().value("id").toString(), QStringLiteral("gpt-5.5"));
        QCOMPARE(out[0].toObject().value("displayName").toString(), QStringLiteral("GPT-5.5"));
        QCOMPARE(out[0].toObject().value("supportsReasoning").toBool(), true);
        QCOMPARE(out[0].toObject().value("supportsTools").toBool(), true);
        QCOMPARE(out[0].toObject().value("contextWindow").toInt(),
                 ModelListFetcher::contextWindowFromId(QStringLiteral("gpt-5.5")));
        QCOMPARE(out[1].toObject().value("id").toString(), QStringLiteral("gpt-4.1"));
        QCOMPARE(out[1].toObject().value("displayName").toString(), QStringLiteral("gpt-4.1"));
        QCOMPARE(out[1].toObject().value("supportsReasoning").toBool(), false);
        QCOMPARE(out[2].toObject().value("id").toString(), QStringLiteral("o4-mini"));
        QCOMPARE(out[2].toObject().value("supportsReasoning").toBool(), true);

        QCOMPARE(ModelListFetcher::normaliseChatGpt(QJsonArray{}).size(), 0);
    }

    // The Hugging Face router's list: text models that an inference provider
    // serves, with the limits of those providers and the model's own levels.
    void huggingFace_textModelsWithTheirLimits() {
        auto provider = [](const char *status, int context, int output, bool tools) {
            return QJsonObject{{QStringLiteral("status"), QLatin1String(status)},
                               {QStringLiteral("context_length"), context},
                               {QStringLiteral("max_completion_tokens"), output},
                               {QStringLiteral("supports_tools"), tools}};
        };
        auto model = [](const char *id, const QJsonArray &providers, const char *in = "text",
                        const char *out = "text") {
            return QJsonObject{
                {QStringLiteral("id"), QLatin1String(id)},
                {QStringLiteral("architecture"),
                 QJsonObject{{QStringLiteral("input_modalities"), QJsonArray{QLatin1String(in)}},
                             {QStringLiteral("output_modalities"), QJsonArray{QLatin1String(out)}}}},
                {QStringLiteral("providers"), providers}};
        };
        // Limits: the middle value of the providers that run tools; one that
        // does not, or is not live, does not count.
        QJsonObject tools = model("Qwen/Qwen4-35B-A3B",
                                  {provider("live", 100000, 8000, true), provider("live", 300000, 0, true),
                                   provider("live", 200000, 4000, true), provider("live", 1000, 10, false),
                                   provider("error", 5, 5, true)});
        tools[QStringLiteral("reasoning")] = QJsonObject{
            {QStringLiteral("supported_efforts"), QJsonArray{QStringLiteral("high"), QStringLiteral("low")}}};
        QJsonObject noLevels = model("org/o3-like-name", {provider("live", 0, 0, false)});
        noLevels[QStringLiteral("reasoning")] = QJsonObject{{QStringLiteral("mandatory"), true}};

        const QJsonArray out = ModelListFetcher::normaliseHuggingFace(
            {tools, noLevels, model("org/image", {provider("live", 1, 1, true)}, "text", "image"),
             model("org/speech", {provider("live", 1, 1, true)}, "audio", "text"),
             model("org/offline", {provider("staging", 1, 1, true)}), model("org/nobody", {}),
             model("", {provider("live", 1, 1, true)})});
        QCOMPARE(out.size(), 2);

        const QJsonObject first = out[0].toObject();
        QCOMPARE(first.value("id").toString(), QStringLiteral("Qwen/Qwen4-35B-A3B"));
        QCOMPARE(first.value("displayName").toString(), QStringLiteral("Qwen/Qwen4-35B-A3B"));
        QCOMPARE(first.value("contextWindow").toInt(), 200000);
        QCOMPARE(first.value("maxOutputTokens").toInt(), 4000); // the lower one of two
        QCOMPARE(first.value("supportsTools").toBool(), true);
        QCOMPARE(first.value("supportsReasoning").toBool(), true);
        QCOMPARE(first.value("reasoningEfforts").toArray(),
                 (QJsonArray{QStringLiteral("high"), QStringLiteral("low")}));

        // Nothing stated: 0, never a guess from the letters "o3" in the name.
        const QJsonObject second = out[1].toObject();
        QCOMPARE(second.value("contextWindow").toInt(-1), 0);
        QCOMPARE(second.value("maxOutputTokens").toInt(-1), 0);
        QCOMPARE(second.value("supportsTools").toBool(true), false);
        QCOMPARE(second.value("supportsReasoning").toBool(), true);
        QVERIFY(!second.contains("reasoningEfforts"));
    }
};

QTEST_GUILESS_MAIN(TestModelListFetcher)
#include "test_model_list_fetcher.moc"
