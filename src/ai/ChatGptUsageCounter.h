#ifndef CHATGPTUSAGECOUNTER_H
#define CHATGPTUSAGECOUNTER_H

#include <QDate>
#include <QString>

class QSettings;

/**
 * \class ChatGptUsageCounter
 * \brief This app's own count of ChatGPT-plan requests and tokens, per account and day.
 *
 * OpenAI offers apps no usage or limit information, so nothing here is a plan limit or
 * a remaining amount: it is what MidiEditor AI itself sent from this computer, counted
 * from the usage of completed responses. Stored as
 * AI/chatgpt/usage/<accountHash>/<yyyy-MM-dd> = "requests,input,output".
 */
class ChatGptUsageCounter {
public:
    struct Totals {
        qint64 requests = 0;
        qint64 inputTokens = 0;
        qint64 outputTokens = 0;
    };

    ChatGptUsageCounter(QSettings *settings, const QString &accountHash);

    /// One completed request with its token usage.
    void record(const QDate &day, qint64 inputTokens, qint64 outputTokens);
    Totals day(const QDate &day) const;
    /// Monday of \a today's week up to and including \a today.
    Totals week(const QDate &today) const;
    /// Drops day entries older than \a keepDays before \a today, for every account.
    void prune(const QDate &today, int keepDays = 21);

    /// Local settings key for an account: first 16 hex chars of SHA-256(sub). Never the sub itself.
    static QString accountHashFor(const QString &sub);
    static QString groupPrefix() { return QStringLiteral("AI/chatgpt/usage"); }

private:
    QString keyFor(const QDate &day) const;

    QSettings *_settings;
    QString _accountHash;
};

#endif // CHATGPTUSAGECOUNTER_H
