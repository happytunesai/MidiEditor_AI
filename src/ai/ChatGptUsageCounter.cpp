#include "ChatGptUsageCounter.h"

#include <QCryptographicHash>
#include <QSettings>
#include <QStringList>

namespace {
ChatGptUsageCounter::Totals parseTotals(const QString &value)
{
    ChatGptUsageCounter::Totals t;
    const QStringList parts = value.split(QLatin1Char(','));
    if (parts.size() == 3) {
        t.requests = qMax<qint64>(0, parts.at(0).toLongLong());
        t.inputTokens = qMax<qint64>(0, parts.at(1).toLongLong());
        t.outputTokens = qMax<qint64>(0, parts.at(2).toLongLong());
    }
    return t;
}
} // namespace

ChatGptUsageCounter::ChatGptUsageCounter(QSettings *settings, const QString &accountHash)
    : _settings(settings), _accountHash(accountHash)
{
}

QString ChatGptUsageCounter::accountHashFor(const QString &sub)
{
    if (sub.isEmpty())
        return QString();
    return QString::fromLatin1(QCryptographicHash::hash(sub.toUtf8(), QCryptographicHash::Sha256).toHex().left(16));
}

QString ChatGptUsageCounter::keyFor(const QDate &day) const
{
    return groupPrefix() + QLatin1Char('/') + _accountHash + QLatin1Char('/') + day.toString(Qt::ISODate);
}

void ChatGptUsageCounter::record(const QDate &day, qint64 inputTokens, qint64 outputTokens)
{
    if (!_settings || _accountHash.isEmpty() || !day.isValid())
        return;
    Totals t = parseTotals(_settings->value(keyFor(day)).toString());
    t.requests += 1;
    t.inputTokens += qMax<qint64>(0, inputTokens);
    t.outputTokens += qMax<qint64>(0, outputTokens);
    _settings->setValue(keyFor(day), QStringLiteral("%1,%2,%3").arg(t.requests).arg(t.inputTokens).arg(t.outputTokens));
}

ChatGptUsageCounter::Totals ChatGptUsageCounter::day(const QDate &d) const
{
    if (!_settings || _accountHash.isEmpty() || !d.isValid())
        return Totals();
    return parseTotals(_settings->value(keyFor(d)).toString());
}

ChatGptUsageCounter::Totals ChatGptUsageCounter::week(const QDate &today) const
{
    Totals sum;
    if (!today.isValid())
        return sum;
    const QDate monday = today.addDays(-(today.dayOfWeek() - 1));
    for (QDate d = monday; d <= today; d = d.addDays(1)) {
        const Totals t = day(d);
        sum.requests += t.requests;
        sum.inputTokens += t.inputTokens;
        sum.outputTokens += t.outputTokens;
    }
    return sum;
}

void ChatGptUsageCounter::prune(const QDate &today, int keepDays)
{
    if (!_settings || !today.isValid())
        return;
    const QDate oldest = today.addDays(-qMax(0, keepDays));
    _settings->beginGroup(groupPrefix());
    const QStringList accounts = _settings->childGroups();
    for (const QString &account : accounts) {
        _settings->beginGroup(account);
        const QStringList days = _settings->childKeys();
        for (const QString &k : days) {
            const QDate d = QDate::fromString(k, Qt::ISODate);
            if (!d.isValid() || d < oldest)
                _settings->remove(k);
        }
        const bool empty = _settings->childKeys().isEmpty() && _settings->childGroups().isEmpty();
        _settings->endGroup();
        if (empty)
            _settings->remove(account);
    }
    _settings->endGroup();
}
