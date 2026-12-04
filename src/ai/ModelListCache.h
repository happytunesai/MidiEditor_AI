#ifndef MODELLISTCACHE_H
#define MODELLISTCACHE_H

#include <QDateTime>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>

/**
 * \class ModelListCache
 *
 * \brief On-disk cache of provider model lists.
 *
 * Stores per-scope model lists (id, display name, context window, capability
 * flags) in a single JSON file under the application data directory
 * (\c "<userdata>/midipilot_models.json"). Used by AiSettingsWidget,
 * MidiPilotWidget and AiClient::contextWindowForModel to avoid hardcoded
 * model lists.
 *
 * The \c provider argument below is really a \e scope key: a provider id for
 * the built-in providers, or \c "custom:profile:<id>" for a stored Custom
 * provider profile, so two custom endpoints keep separate model lists. Callers
 * resolve it with ProviderProfileStore::modelScopeId(); the cache itself
 * treats the key as opaque. \ref contextWindowFor searches every scope.
 *
 * Schema per entry (each object inside the \c "models" array):
 * \code
 * {
 *   "id": "gpt-5.4",
 *   "displayName": "GPT-5.4",
 *   "contextWindow": 1000000,
 *   "maxOutputTokens": 128000,
 *   "supportsTools": true,
 *   "supportsReasoning": true
 * }
 * \endcode
 * \c maxOutputTokens is present only where the provider's model list states
 * it (Anthropic, Gemini, OpenRouter, Hugging Face); entries written before it
 * existed lack it. Hugging Face entries also carry \c reasoningEfforts, the
 * reasoning levels the model takes, when its list names them.
 *
 * TTL is 7 days. The cache is intentionally synchronous and tiny: the file
 * never exceeds a few KB because we keep at most a few hundred model entries
 * across all providers.
 */
class ModelListCache {
public:
    /** Cache version. Bump to invalidate older on-disk caches. */
    static constexpr int CACHE_VERSION = 1;

    /** TTL after which a provider entry is considered stale. */
    static constexpr int TTL_DAYS = 7;

    /**
     * \brief Returns the absolute path to the cache file.
     */
    static QString cacheFilePath();

    /**
     * \brief Returns the cached model list for the given provider.
     * \return JSON array of model objects (empty if no cache or wrong version)
     */
    static QJsonArray models(const QString &provider);

    /**
     * \brief Returns the timestamp of the last successful fetch for the provider.
     * \return Invalid QDateTime if never fetched.
     */
    static QDateTime lastFetched(const QString &provider);

    /**
     * \brief True if the cached entry for the provider is older than TTL_DAYS
     *        or has never been fetched.
     */
    static bool isStale(const QString &provider);

    /**
     * \brief Replaces the cached entry for the provider with the given list.
     *
     * Saves to disk synchronously. The caller is expected to have already
     * normalised the entries to the schema documented above.
     */
    static void store(const QString &provider, const QJsonArray &models);

    /**
     * \brief Drops the cached entry for one scope.
     *
     * Used when the endpoint a scope stands for stops existing - deleting a
     * provider profile takes its \c "custom:profile:<id>" entry with it, so a
     * later profile of the same name does not inherit a foreign server's model
     * list. A no-op when the scope has no entry (the file is not rewritten),
     * and the on-disk format is unchanged - only one key of the \c "providers"
     * object disappears.
     *
     * \return \c true when nothing is cached under \a scope any more - including
     *         the case where nothing ever was. \c false when the entry is still
     *         there: an empty scope addresses nothing, and a rewrite of the
     *         cache file can fail (read-only directory, the file open
     *         elsewhere). Callers cannot repair that, but they must not report
     *         a clean deletion when a foreign server's model list survived.
     */
    static bool forget(const QString &scope);

    /**
     * \brief The cached entry of one model in one scope; empty when the scope
     *        does not list it.
     */
    static QJsonObject entry(const QString &scope, const QString &modelId);

    /**
     * \brief Returns the context window declared in the cache for the given
     *        model id, or 0 if unknown. Searches every scope except the
     *        Hugging Face one, whose limits apply to that provider only.
     */
    static int contextWindowFor(const QString &modelId);

    /**
     * \brief Returns the output-token limit declared in the cache for the
     *        given model id, or 0 if unknown.
     */
    static int maxOutputTokensFor(const QString &modelId);

private:
    /// One integer field of the first cached entry with this id, any scope
    /// but the Hugging Face one.
    static int intFieldFor(const QString &modelId, const QString &field);
    static QJsonObject readFile();
    /// \return false when the cache file could not be (re)written.
    static bool writeFile(const QJsonObject &obj);
};

#endif // MODELLISTCACHE_H
