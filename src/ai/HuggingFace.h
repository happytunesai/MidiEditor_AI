#ifndef HUGGINGFACE_H
#define HUGGINGFACE_H

#include <QString>
#include <QStringList>

/**
 * \file HuggingFace.h
 * \brief The Hugging Face provider: its id, its addresses and the few rules
 *        that follow from its model list.
 *
 * The router is OpenAI-compatible and passes a request on to one of several
 * inference providers. What a model takes (tools, reasoning levels) therefore
 * comes from the public model list, never from the name of the model.
 * Header-only, so the settings pages and the tests need no extra source file.
 */
namespace HuggingFace {

inline const QString &providerId() {
    static const QString id = QStringLiteral("huggingface");
    return id;
}
inline bool isProvider(const QString &id) { return id == providerId(); }

/// A brand name: the same in every language.
inline QString displayName() { return QStringLiteral("Hugging Face"); }

inline QString apiBaseUrl() { return QStringLiteral("https://router.huggingface.co/v1"); }
inline QString tokenPageUrl() { return QStringLiteral("https://huggingface.co/settings/tokens"); }
inline QString billingPageUrl() { return QStringLiteral("https://huggingface.co/settings/billing"); }

/// The models offered until the model list has been loaded.
inline QStringList builtInModels() {
    return {QStringLiteral("openai/gpt-oss-120b"),
            QStringLiteral("Qwen/Qwen4-35B-A3B"),
            QStringLiteral("deepseek-ai/DeepSeek-V4.1-Flash"),
            QStringLiteral("zai-org/GLM-5.3-Flash"),
            QStringLiteral("moonshotai/Kimi-K3")};
}

/// "Qwen/Qwen4-35B-A3B:fastest" -> "Qwen/Qwen4-35B-A3B": the part behind the
/// colon only says which inference provider answers; the model list has the
/// plain id.
inline QString baseModelId(const QString &modelId) {
    const int colon = modelId.indexOf(QLatin1Char(':'), modelId.indexOf(QLatin1Char('/')) + 1);
    return colon > 0 ? modelId.left(colon) : modelId;
}

/**
 * The reasoning effort to send, out of the levels the model list names for the
 * model. Empty: send none (the list names no levels, so the endpoint may refuse
 * the field).
 *
 * Thinking on: \a effort itself, else the next lower level that still thinks,
 * else the next higher one. Thinking off: the level nearest to "low", a lower
 * one first ("none" included).
 */
inline QString effortToSend(bool thinking, const QString &effort, const QStringList &supported) {
    static const QStringList order{
        QStringLiteral("none"), QStringLiteral("minimal"), QStringLiteral("low"),
        QStringLiteral("medium"), QStringLiteral("high"), QStringLiteral("xhigh"),
        QStringLiteral("max")};
    const int low = int(order.indexOf(QStringLiteral("low")));
    int wanted = thinking ? int(order.indexOf(effort)) : low;
    if (wanted < 0)
        wanted = int(order.indexOf(QStringLiteral("medium")));
    if (supported.contains(order.at(wanted)))
        return order.at(wanted);
    const int lowest = thinking ? 1 : 0; // "none" would switch the thinking off
    for (int i = wanted - 1; i >= lowest; --i)
        if (supported.contains(order.at(i)))
            return order.at(i);
    for (int i = wanted + 1; i < order.size(); ++i)
        if (supported.contains(order.at(i)))
            return order.at(i);
    return QString();
}

} // namespace HuggingFace

#endif // HUGGINGFACE_H
