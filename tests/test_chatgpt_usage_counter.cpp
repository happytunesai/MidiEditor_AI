/*
 * test_chatgpt_usage_counter
 *
 * This app's own ChatGPT-plan counters (src/ai/ChatGptUsageCounter): record / day,
 * the week from Monday to today across a Monday boundary, pruning of old days,
 * per-account separation and the account hash (never the subject itself).
 * Uses a throwaway INI file, never the real settings.
 */

#include <QtTest/QtTest>

#include <QSettings>
#include <QTemporaryDir>

#include "../src/ai/ChatGptUsageCounter.h"

class TestChatGptUsageCounter : public QObject {
    Q_OBJECT

private:
    QTemporaryDir _dir;
    QString iniPath() const { return _dir.filePath(QStringLiteral("usage.ini")); }

private slots:
    void init() { QFile::remove(iniPath()); }

    void accountHash()
    {
        const QString h = ChatGptUsageCounter::accountHashFor(QStringLiteral("user-123"));
        QCOMPARE(h.size(), 16);
        QVERIFY(!h.contains(QStringLiteral("user")));
        QCOMPARE(h, ChatGptUsageCounter::accountHashFor(QStringLiteral("user-123")));
        QVERIFY(h != ChatGptUsageCounter::accountHashFor(QStringLiteral("user-124")));
        QVERIFY(ChatGptUsageCounter::accountHashFor(QString()).isEmpty());
    }

    void recordAndDay()
    {
        QSettings s(iniPath(), QSettings::IniFormat);
        ChatGptUsageCounter c(&s, QStringLiteral("abc"));
        const QDate d(2026, 11, 25);
        c.record(d, 100, 20);
        c.record(d, 50, 5);
        const auto t = c.day(d);
        QCOMPARE(t.requests, qint64(2));
        QCOMPARE(t.inputTokens, qint64(150));
        QCOMPARE(t.outputTokens, qint64(25));
        QCOMPARE(s.value(QStringLiteral("AI/chatgpt/usage/abc/2026-11-25")).toString(), QStringLiteral("2,150,25"));
        QCOMPARE(c.day(d.addDays(1)).requests, qint64(0));
        c.record(d, -5, -1); // negative usage is never subtracted
        QCOMPARE(c.day(d).inputTokens, qint64(150));
        QCOMPARE(c.day(d).requests, qint64(3));
    }

    void weekStartsMonday()
    {
        QSettings s(iniPath(), QSettings::IniFormat);
        ChatGptUsageCounter c(&s, QStringLiteral("abc"));
        const QDate sunday(2026, 11, 22);  // Sunday
        const QDate monday(2026, 11, 23);  // Monday
        const QDate wednesday(2026, 11, 25);
        QCOMPARE(sunday.dayOfWeek(), 7);
        QCOMPARE(monday.dayOfWeek(), 1);
        c.record(sunday, 1000, 1000);
        c.record(monday, 10, 1);
        c.record(wednesday, 20, 2);
        c.record(wednesday.addDays(1), 999, 999); // after "today": not in the week so far

        const auto w = c.week(wednesday);
        QCOMPARE(w.requests, qint64(2));
        QCOMPARE(w.inputTokens, qint64(30));
        QCOMPARE(w.outputTokens, qint64(3));

        const auto lastWeek = c.week(sunday);
        QCOMPARE(lastWeek.requests, qint64(1));
        QCOMPARE(lastWeek.inputTokens, qint64(1000));
        QCOMPARE(c.week(monday).requests, qint64(1));
    }

    void perAccountSeparation()
    {
        QSettings s(iniPath(), QSettings::IniFormat);
        ChatGptUsageCounter a(&s, QStringLiteral("aaa"));
        ChatGptUsageCounter b(&s, QStringLiteral("bbb"));
        const QDate d(2026, 11, 25);
        a.record(d, 10, 1);
        QCOMPARE(b.day(d).requests, qint64(0));
        b.record(d, 7, 7);
        QCOMPARE(a.day(d).inputTokens, qint64(10));
        QCOMPARE(b.day(d).inputTokens, qint64(7));
        ChatGptUsageCounter none(&s, QString());
        none.record(d, 1, 1);
        QCOMPARE(none.day(d).requests, qint64(0));
    }

    void pruneOldDays()
    {
        QSettings s(iniPath(), QSettings::IniFormat);
        ChatGptUsageCounter a(&s, QStringLiteral("aaa"));
        ChatGptUsageCounter b(&s, QStringLiteral("bbb"));
        const QDate today(2026, 11, 25);
        a.record(today, 1, 1);
        a.record(today.addDays(-21), 1, 1);
        a.record(today.addDays(-22), 1, 1);
        b.record(today.addDays(-40), 1, 1);
        s.setValue(QStringLiteral("AI/chatgpt/usage/aaa/not-a-date"), QStringLiteral("1,1,1"));

        a.prune(today, 21);
        QCOMPARE(a.day(today).requests, qint64(1));
        QCOMPARE(a.day(today.addDays(-21)).requests, qint64(1));
        QCOMPARE(a.day(today.addDays(-22)).requests, qint64(0));
        QVERIFY(!s.contains(QStringLiteral("AI/chatgpt/usage/aaa/not-a-date")));
        // Old days of other accounts go too, and an emptied account disappears.
        QCOMPARE(b.day(today.addDays(-40)).requests, qint64(0));
        s.beginGroup(QStringLiteral("AI/chatgpt/usage"));
        QCOMPARE(s.childGroups(), QStringList{QStringLiteral("aaa")});
        s.endGroup();
    }
};

QTEST_GUILESS_MAIN(TestChatGptUsageCounter)
#include "test_chatgpt_usage_counter.moc"
