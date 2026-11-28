#ifndef AIPROVIDERIDS_H
#define AIPROVIDERIDS_H

#include <QSettings>
#include <QString>

/**
 * \file AiProviderIds.h
 * \brief OpenAI with an API key and OpenAI through the ChatGPT plan.
 *
 * Internally these are two provider ids, "openai" (API key) and "chatgpt" (signed-in
 * ChatGPT account). The UI shows ONE "OpenAI" entry with a switch "ChatGPT plan | API key".
 * Two ids fail closed: every existing provider == "openai" check excludes the plan, so a
 * plan token can never reach Chat Completions or the API-key paths, and model lists,
 * favourites and remembered keys stay apart without extra conditions.
 */
namespace AiProviderIds {

inline const QString &openAi() {
    static const QString id = QStringLiteral("openai");
    return id;
}
inline const QString &chatGpt() {
    static const QString id = QStringLiteral("chatgpt");
    return id;
}

inline bool isChatGpt(const QString &providerId) { return providerId == chatGpt(); }

/// The entry a provider id is shown under in provider lists ("chatgpt" -> "openai").
inline QString uiFamily(const QString &providerId) {
    return isChatGpt(providerId) ? openAi() : providerId;
}

/// Auth modes of the OpenAI entry, as stored in AI/openai_auth_mode.
inline const QString &planMode() {
    static const QString m = QStringLiteral("plan");
    return m;
}
inline const QString &apiKeyMode() {
    static const QString m = QStringLiteral("api_key");
    return m;
}

inline QString openAiIdForMode(const QString &mode) {
    return mode == planMode() ? chatGpt() : openAi();
}

/// The mode last chosen for the OpenAI entry (default: API key, the behaviour before the plan existed).
inline QString lastOpenAiMode(QSettings *settings) {
    if (!settings) return apiKeyMode();
    const QString m = settings->value(QStringLiteral("AI/openai_auth_mode"), apiKeyMode()).toString();
    return m == planMode() ? planMode() : apiKeyMode();
}

inline void rememberOpenAiMode(QSettings *settings, const QString &providerId) {
    if (!settings) return;
    if (providerId == chatGpt())
        settings->setValue(QStringLiteral("AI/openai_auth_mode"), planMode());
    else if (providerId == openAi())
        settings->setValue(QStringLiteral("AI/openai_auth_mode"), apiKeyMode());
}

} // namespace AiProviderIds

#endif // AIPROVIDERIDS_H
