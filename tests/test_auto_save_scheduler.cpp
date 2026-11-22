/*
 * test_auto_save_scheduler
 *
 * SP-05 (external system/performance review, 2026-09-06): a backup period
 * armed by an edit ran to completion after auto-save was switched off on the
 * Performance page, writing one more backup. AutoSaveScheduler re-reads the
 * setting when the period elapses. Pinned here with a real QSettings file
 * and real timers:
 *   - enabled + edit -> exactly one due() after the quiet period
 *   - armed, then disabled -> no due(), the period is dropped
 *   - disabled -> an edit never arms; re-enabled -> the next edit arms
 *   - stop() disarms; the settings readers fall back on damaged values
 *
 * The maximum wait: edits that keep coming faster than the interval (a song
 * built section by section) re-armed the quiet period for ever and no backup
 * was written while they lasted.
 *   - an edit every 300 ms against a 1 s interval -> due() after the maximum
 *     wait, and again after the next one
 *
 * UntitledBackupStore (same source file): documents without a file of their
 * own shared ONE backup file that only the active tab wrote. Pinned with a
 * real folder:
 *   - every document has its own backup file, its tab title in the index
 *   - a running editor's backups are not another editor's orphans; after it
 *     is gone without a clean exit they are, title included
 *   - a saved / discarded document and a clean exit leave nothing behind
 *   - a recovered or declined orphan is removed, its owner's index and lock
 *     with the last one
 *   - a backup without an index entry and the old shared file are offered too
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QSettings>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTimer>

#include <memory>

#include "../src/gui/AutoSaveScheduler.h"

class TestAutoSaveScheduler : public QObject {
    Q_OBJECT

private:
    QTemporaryDir _dir;
    QSettings *_settings = nullptr;
    int _folders = 0;

    /** A fresh, empty backup folder for one test. */
    QString newFolder()
    {
        return _dir.path() + QStringLiteral("/backups") + QString::number(++_folders);
    }

    /** What a document's backup write leaves at \a path. */
    static bool writeBackup(const QString &path)
    {
        QFile f(path);
        if (!f.open(QIODevice::WriteOnly)) {
            return false;
        }
        return f.write("MThd") == 4;
    }

    /** Every file of the store in \a folder (backups, indexes, locks). */
    static QStringList storeFiles(const QString &folder)
    {
        return QDir(folder).entryList(QStringList() << QStringLiteral("untitled*"), QDir::Files);
    }

private slots:
    void init()
    {
        QVERIFY(_dir.isValid());
        _settings = new QSettings(_dir.path() + QStringLiteral("/autosave.ini"),
                                  QSettings::IniFormat);
        _settings->clear();
        _settings->setValue(QStringLiteral("autosave_enabled"), true);
        _settings->setValue(QStringLiteral("autosave_interval"), 1);
    }

    void cleanup()
    {
        delete _settings;
        _settings = nullptr;
    }

    void enabledEditFiresOnce()
    {
        AutoSaveScheduler s(_settings);
        QSignalSpy spy(&s, &AutoSaveScheduler::due);
        s.noteEdit();
        QVERIFY(s.isArmed());
        QVERIFY(spy.wait(2500));
        QCOMPARE(spy.count(), 1);
        QVERIFY(!s.isArmed());
        QVERIFY(!spy.wait(1500)); // single shot: no second backup without an edit
        QCOMPARE(spy.count(), 1);
    }

    void disabledAfterArmingDoesNotFire()
    {
        AutoSaveScheduler s(_settings);
        QSignalSpy spy(&s, &AutoSaveScheduler::due);
        s.noteEdit();
        QVERIFY(s.isArmed());
        // The Performance page's toggle: written at once, nobody is told.
        _settings->setValue(QStringLiteral("autosave_enabled"), false);
        QVERIFY(!spy.wait(2000));
        QCOMPARE(spy.count(), 0);
        QVERIFY(!s.isArmed());
    }

    void disabledNeverArms()
    {
        _settings->setValue(QStringLiteral("autosave_enabled"), false);
        AutoSaveScheduler s(_settings);
        s.noteEdit();
        QVERIFY(!s.isArmed());
    }

    void reenabledEditArmsAgain()
    {
        _settings->setValue(QStringLiteral("autosave_enabled"), false);
        AutoSaveScheduler s(_settings);
        s.noteEdit();
        QVERIFY(!s.isArmed());
        _settings->setValue(QStringLiteral("autosave_enabled"), true);
        s.noteEdit();
        QVERIFY(s.isArmed());
    }

    void stopDisarms()
    {
        AutoSaveScheduler s(_settings);
        s.noteEdit();
        QVERIFY(s.isArmed());
        s.stop();
        QVERIFY(!s.isArmed());
    }

    void settingsReaders()
    {
        QCOMPARE(AutoSaveScheduler::enabledIn(_settings), true);
        QCOMPARE(AutoSaveScheduler::intervalMsIn(_settings), 1000);
        _settings->setValue(QStringLiteral("autosave_interval"), 0); // damaged value
        QCOMPARE(AutoSaveScheduler::intervalMsIn(_settings), 1000);
        _settings->remove(QStringLiteral("autosave_interval"));
        QCOMPARE(AutoSaveScheduler::intervalMsIn(_settings), 120000);
        _settings->remove(QStringLiteral("autosave_enabled"));
        QCOMPARE(AutoSaveScheduler::enabledIn(_settings), true);
        QCOMPARE(AutoSaveScheduler::enabledIn(nullptr), true);
    }

    // ---- the maximum wait ------------------------------------------------

    void maxWaitIsTwiceTheInterval()
    {
        QCOMPARE(AutoSaveScheduler::maxWaitMsIn(_settings), 2000);
        _settings->remove(QStringLiteral("autosave_interval"));
        QCOMPARE(AutoSaveScheduler::maxWaitMsIn(_settings), 240000);
        QCOMPARE(AutoSaveScheduler::maxWaitMsIn(nullptr), 240000);
    }

    void editsThatNeverPauseStillGetABackup()
    {
        AutoSaveScheduler s(_settings);
        QSignalSpy spy(&s, &AutoSaveScheduler::due);
        // An edit every 300 ms: the 1 s quiet period never elapses.
        QTimer edits;
        edits.setInterval(300);
        connect(&edits, &QTimer::timeout, &s, [&s]() { s.noteEdit(); });
        QElapsedTimer clock;
        clock.start();
        s.noteEdit();
        edits.start();
        QVERIFY2(spy.wait(4000), "no backup although edits kept auto-save armed past the maximum wait");
        QCOMPARE(spy.count(), 1);
        // The maximum wait (2 s from the first edit) fired - not an early backup.
        QVERIFY2(clock.elapsed() >= 1800, "the backup came before the maximum wait");
        // The edits go on: the next one starts a new maximum wait.
        QVERIFY2(spy.wait(4000), "no second backup while the edits went on");
        QCOMPARE(spy.count(), 2);
        edits.stop();
        s.stop();
        QVERIFY(!s.isArmed());
    }

    void quietPeriodEndsTheMaximumWaitToo()
    {
        AutoSaveScheduler s(_settings);
        QSignalSpy spy(&s, &AutoSaveScheduler::due);
        s.noteEdit();
        QVERIFY(spy.wait(2500)); // the quiet period, after 1 s
        QVERIFY(!s.isArmed());   // ... and the maximum wait went with it
        QVERIFY(!spy.wait(2500));
        QCOMPARE(spy.count(), 1);
    }

    // ---- UntitledBackupStore ---------------------------------------------

    void everyUntitledDocumentHasItsOwnBackup()
    {
        const QString folder = newFolder();
        UntitledBackupStore store(folder);
        const QString song = store.newId();
        const QString sketch = store.newId();
        QVERIFY(song != sketch);
        QVERIFY(store.pathFor(song) != store.pathFor(sketch));
        QVERIFY(store.pathFor(song).startsWith(folder));
        QVERIFY(store.pathFor(song) != QDir(folder).filePath(UntitledBackupStore::legacySlotName()));
        QVERIFY(writeBackup(store.pathFor(song)));
        QVERIFY(writeBackup(store.pathFor(sketch)));
        store.noteWritten(song, QStringLiteral("Song: Harbour"));
        store.noteWritten(sketch, QStringLiteral("Untitled"));
        QCOMPARE(store.ownIds(), QStringList({song, sketch}));
        // Its own backups are never its orphans.
        QVERIFY(store.claimOrphans().isEmpty());
        QVERIFY(QFile::exists(store.pathFor(song)));
        QVERIFY(QFile::exists(store.pathFor(sketch)));
    }

    void runningEditorKeepsItsBackupsAndACrashLeavesThemToTheNext()
    {
        const QString folder = newFolder();
        auto first = std::make_unique<UntitledBackupStore>(folder);
        const QString song = first->newId();
        const QString sketch = first->newId();
        const QString songPath = first->pathFor(song);
        QVERIFY(writeBackup(songPath));
        QVERIFY(writeBackup(first->pathFor(sketch)));
        first->noteWritten(song, QStringLiteral("Song: Harbour"));
        first->noteWritten(sketch, QStringLiteral("Recording 3"));

        UntitledBackupStore second(folder);
        // The first editor still runs: nothing of it is offered or touched.
        QVERIFY(second.claimOrphans().isEmpty());
        QVERIFY(QFile::exists(songPath));

        // It goes without a clean exit (no removeAll()): its lock is free.
        first.reset();
        const QList<UntitledBackupStore::Backup> orphans = second.claimOrphans();
        QCOMPARE(orphans.size(), 2);
        QStringList titles;
        for (const UntitledBackupStore::Backup &b : orphans) {
            QVERIFY(QFile::exists(b.path));
            QVERIFY(b.written.isValid());
            titles << b.title;
        }
        titles.sort();
        QCOMPARE(titles, QStringList({QStringLiteral("Recording 3"), QStringLiteral("Song: Harbour")}));
        // Asked again (the prompt is still open): the same two, not fewer.
        QCOMPARE(second.claimOrphans().size(), 2);
    }

    void savedOrDiscardedDocumentLosesItsBackup()
    {
        const QString folder = newFolder();
        auto first = std::make_unique<UntitledBackupStore>(folder);
        const QString kept = first->newId();
        const QString saved = first->newId();
        const QString savedPath = first->pathFor(saved);
        QVERIFY(writeBackup(first->pathFor(kept)));
        QVERIFY(writeBackup(savedPath));
        first->noteWritten(kept, QStringLiteral("Kept"));
        first->noteWritten(saved, QStringLiteral("Saved"));
        first->remove(saved);
        QVERIFY(!QFile::exists(savedPath));
        QCOMPARE(first->ownIds(), QStringList({kept}));
        first->remove(QStringLiteral("never written")); // unknown ids are fine
        first.reset();

        UntitledBackupStore second(folder);
        const QList<UntitledBackupStore::Backup> orphans = second.claimOrphans();
        QCOMPARE(orphans.size(), 1);
        QCOMPARE(orphans.first().title, QStringLiteral("Kept"));
    }

    void cleanExitLeavesNothingBehind()
    {
        const QString folder = newFolder();
        {
            UntitledBackupStore store(folder);
            const QString a = store.newId();
            const QString b = store.newId();
            QVERIFY(writeBackup(store.pathFor(a)));
            QVERIFY(writeBackup(store.pathFor(b)));
            store.noteWritten(a, QStringLiteral("A"));
            store.noteWritten(b, QStringLiteral("B"));
            store.removeAll();
            QVERIFY(store.ownIds().isEmpty());
        }
        QVERIFY2(storeFiles(folder).isEmpty(), qPrintable(storeFiles(folder).join(QLatin1Char(' '))));
        UntitledBackupStore next(folder);
        QVERIFY(next.claimOrphans().isEmpty());
    }

    void handledOrphanIsRemovedWithItsOwnersIndexAndLock()
    {
        const QString folder = newFolder();
        {
            UntitledBackupStore crashed(folder);
            const QString a = crashed.newId();
            const QString b = crashed.newId();
            QVERIFY(writeBackup(crashed.pathFor(a)));
            QVERIFY(writeBackup(crashed.pathFor(b)));
            crashed.noteWritten(a, QStringLiteral("A"));
            crashed.noteWritten(b, QStringLiteral("B"));
        }
        {
            UntitledBackupStore next(folder);
            const QList<UntitledBackupStore::Backup> orphans = next.claimOrphans();
            QCOMPARE(orphans.size(), 2);
            next.removeOrphan(orphans.at(0));
            QVERIFY(!QFile::exists(orphans.at(0).path));
            QVERIFY(QFile::exists(orphans.at(1).path)); // each one on its own
            QCOMPARE(next.claimOrphans().size(), 1);
            next.removeOrphan(orphans.at(1));
            QVERIFY(next.claimOrphans().isEmpty());
        }
        // Both editors are gone and every backup was dealt with.
        QVERIFY2(storeFiles(folder).isEmpty(), qPrintable(storeFiles(folder).join(QLatin1Char(' '))));
    }

    void backupWithoutIndexEntryIsStillOffered()
    {
        const QString folder = newFolder();
        QString path;
        {
            UntitledBackupStore crashed(folder);
            // Written, but the editor went before the index was.
            path = crashed.pathFor(crashed.newId());
            QVERIFY(writeBackup(path));
        }
        UntitledBackupStore next(folder);
        const QList<UntitledBackupStore::Backup> orphans = next.claimOrphans();
        QCOMPARE(orphans.size(), 1);
        QCOMPARE(orphans.first().path, path);
        QVERIFY(orphans.first().title.isEmpty());
    }

    void oldSharedFileIsOfferedOnce()
    {
        const QString folder = newFolder();
        QVERIFY(QDir().mkpath(folder));
        const QString legacy = QDir(folder).filePath(UntitledBackupStore::legacySlotName());
        QVERIFY(writeBackup(legacy));
        UntitledBackupStore store(folder);
        const QList<UntitledBackupStore::Backup> orphans = store.claimOrphans();
        QCOMPARE(orphans.size(), 1);
        QCOMPARE(orphans.first().path, legacy);
        QVERIFY(orphans.first().owner.isEmpty());
        store.removeOrphan(orphans.first());
        QVERIFY(!QFile::exists(legacy));
        QVERIFY(store.claimOrphans().isEmpty());
    }
};

QTEST_GUILESS_MAIN(TestAutoSaveScheduler)
#include "test_auto_save_scheduler.moc"
