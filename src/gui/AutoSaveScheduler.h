#ifndef AUTOSAVESCHEDULER_H
#define AUTOSAVESCHEDULER_H

#include <QDateTime>
#include <QHash>
#include <QList>
#include <QLockFile>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QTimer>

#include <memory>

class QSettings;

/**
 * \class AutoSaveScheduler
 *
 * \brief The debounce behind auto-save: every edit re-arms a quiet period,
 *        \ref due fires when it elapses - if auto-save is still switched on.
 *
 * The "autosave_enabled" setting is consulted twice. When arming, so a
 * disabled auto-save never starts the period at all. And again when the timer
 * fires, which is the point of this class: the Performance page writes the
 * setting the moment the box is toggled, without telling the main window, so
 * a period armed by an earlier edit used to run to completion and write one
 * more backup after the user had switched auto-save off (external review
 * 2026-09-06, SP-05). Reading the setting at fire time drops that backup no
 * matter how the settings dialog was closed afterwards.
 *
 * The quiet period alone is not enough: edits that keep coming faster than
 * the interval - a song being built section by section, an agent at work -
 * re-arm it every time, and no backup is written for as long as they last.
 * So the first edit after a backup also starts a maximum wait
 * (\ref maxWaitMsIn) that later edits do not move: \ref due fires when the
 * quiet period OR the maximum wait elapses, whichever comes first.
 */
class AutoSaveScheduler : public QObject {
    Q_OBJECT

public:
    explicit AutoSaveScheduler(QSettings *settings, QObject *parent = nullptr);

    /** An edit happened: (re)start the quiet period when auto-save is enabled. */
    void noteEdit();

    /** Drop a pending period (save done, nothing dirty, shutdown). */
    void stop();

    /** Whether a backup is pending (the quiet period or the maximum wait runs). */
    bool isArmed() const;

    /** "autosave_enabled" (default on). */
    static bool enabledIn(const QSettings *settings);

    /** "autosave_interval" in seconds (default 120, at least 1) as milliseconds. */
    static int intervalMsIn(const QSettings *settings);

    /** The longest time edits can keep a backup waiting: twice the interval. */
    static int maxWaitMsIn(const QSettings *settings);

signals:
    /** The quiet period or the maximum wait elapsed while auto-save was still
     *  enabled. */
    void due();

private:
    void fire();

    QSettings *_settings;
    QTimer _timer;    ///< the quiet period, restarted by every edit
    QTimer _maxWait;  ///< from the first edit after a backup, not restarted
};

/**
 * \class UntitledBackupStore
 *
 * \brief The auto-save backups of documents that have no file of their own
 *        (new, generated, transcribed, cloned, recovered): one backup file
 *        per document in one folder.
 *
 * A named document's backup sits next to its file; an untitled one has no
 * such place. All of them used to share one fixed file, which only the
 * active tab wrote: a second untitled tab had no backup at all, and whichever
 * one was active last replaced the other's.
 *
 * Every running editor owns its backups: their file names carry its owner
 * key, an index (untitled-<owner>.json) keeps each document's tab title for
 * the recovery prompt, and a lock file (untitled-<owner>.lock) is held for
 * as long as the editor runs. A second editor started meanwhile therefore
 * neither offers nor deletes the first one's backups; what a crashed editor
 * left behind has a lock nobody holds and is found by claimOrphans().
 *
 * Pure file bookkeeping (QtCore only): the documents themselves are written
 * by the caller to pathFor().
 */
class UntitledBackupStore {
public:
    struct Backup {
        QString id;        ///< the document's id in its editor ("" = the old shared file)
        QString owner;     ///< the editor that wrote it ("" = the old shared file)
        QString title;     ///< the tab title when it was written; may be empty
        QString path;      ///< the backup file
        QDateTime written; ///< when it was last written
    };

    explicit UntitledBackupStore(const QString &folder);
    ~UntitledBackupStore();
    UntitledBackupStore(const UntitledBackupStore &) = delete;
    UntitledBackupStore &operator=(const UntitledBackupStore &) = delete;

    /** An id for a document that has no backup yet (unique in this editor). */
    QString newId();

    /** Where the backup of document \a id is written. */
    QString pathFor(const QString &id) const;

    /** The backup of \a id was written: \a title goes into this editor's index. */
    void noteWritten(const QString &id, const QString &title);

    /** The document was saved, discarded or closed: its backup file and its
     *  index entry are removed. Unknown ids are fine. */
    void remove(const QString &id);

    /** Removes every backup of this editor (a clean exit: each document was
     *  asked about). */
    void removeAll();

    /** The ids this editor has written a backup for. */
    QStringList ownIds() const;

    /**
     * \brief The backups no running editor owns - what a crash left behind -,
     *        oldest first, the old shared file included.
     *
     * Their owners' locks are taken and kept until removeOrphan() has dealt
     * with every one of them (or this store goes), so that two editors
     * started at the same time do not both offer the same backups.
     */
    QList<Backup> claimOrphans();

    /** An orphaned backup was recovered or declined: its file goes, and with
     *  its owner's last backup that owner's index and lock. */
    void removeOrphan(const Backup &backup);

    /** The folder's old single backup file (one shared slot for every
     *  untitled document). */
    static QString legacySlotName();

private:
    QString fileName(const QString &owner, const QString &id) const;
    QString indexPath(const QString &owner) const;
    QString lockPath(const QString &owner) const;
    /** id -> title from \a owner's index (empty when there is none). */
    QHash<QString, QString> readIndex(const QString &owner) const;
    void writeOwnIndex();
    void releaseOwnerIfEmpty(const QString &owner);

    QString _folder;
    QString _owner;
    int _nextId = 1;
    QHash<QString, QString> _titles;  ///< this editor's backups: id -> title
    std::unique_ptr<QLockFile> _lock; ///< held while this editor runs
    QHash<QString, std::shared_ptr<QLockFile>> _claimed; ///< orphans' owners
};

#endif // AUTOSAVESCHEDULER_H
