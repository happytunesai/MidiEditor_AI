#include "AutoSaveScheduler.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QSet>
#include <QSettings>
#include <QUuid>

#include <algorithm>
#include <utility>

AutoSaveScheduler::AutoSaveScheduler(QSettings *settings, QObject *parent)
    : QObject(parent), _settings(settings) {
    _timer.setSingleShot(true);
    _maxWait.setSingleShot(true);
    connect(&_timer, &QTimer::timeout, this, &AutoSaveScheduler::fire);
    connect(&_maxWait, &QTimer::timeout, this, &AutoSaveScheduler::fire);
}

void AutoSaveScheduler::fire() {
    // One backup per armed period, whichever of the two timers got here first.
    _timer.stop();
    _maxWait.stop();
    // The setting may have changed while the period was running (the
    // Performance page writes it on toggle, and Esc / the window's X close
    // the dialog without any notification). A period that was armed while
    // auto-save was on must not write a backup after it went off.
    if (!enabledIn(_settings)) {
        return;
    }
    emit due();
}

void AutoSaveScheduler::noteEdit() {
    if (!enabledIn(_settings)) {
        _timer.stop();
        _maxWait.stop();
        return;
    }
    _timer.start(intervalMsIn(_settings));
    // Not restarted while it runs: it measures from the first edit that has
    // no backup yet, so edits that never pause cannot push it away.
    if (!_maxWait.isActive()) {
        _maxWait.start(maxWaitMsIn(_settings));
    }
}

void AutoSaveScheduler::stop() {
    _timer.stop();
    _maxWait.stop();
}

bool AutoSaveScheduler::isArmed() const {
    return _timer.isActive() || _maxWait.isActive();
}

bool AutoSaveScheduler::enabledIn(const QSettings *settings) {
    return !settings || settings->value(QStringLiteral("autosave_enabled"), true).toBool();
}

int AutoSaveScheduler::intervalMsIn(const QSettings *settings) {
    const int seconds = settings
        ? settings->value(QStringLiteral("autosave_interval"), 120).toInt()
        : 120;
    return qMax(1, seconds) * 1000;
}

int AutoSaveScheduler::maxWaitMsIn(const QSettings *settings) {
    return 2 * intervalMsIn(settings);
}

// ---------------------------------------------------------------------------
// UntitledBackupStore
// ---------------------------------------------------------------------------

namespace {

QString prefix() { return QStringLiteral("untitled-"); }
QString indexSuffix() { return QStringLiteral(".json"); }
QString lockSuffix() { return QStringLiteral(".lock"); }
QString backupSuffix() { return QStringLiteral(".mid"); }

/** The owner key a file of the folder belongs to: the part between the prefix
 *  and the next '-' or '.' (owner keys are hexadecimal). Empty = not ours. */
QString ownerOf(const QString &name) {
    const QString head = prefix();
    if (!name.startsWith(head)) {
        return QString();
    }
    qsizetype end = head.size();
    while (end < name.size() && name.at(end) != QLatin1Char('-') && name.at(end) != QLatin1Char('.')) {
        ++end;
    }
    return name.mid(head.size(), end - head.size());
}

} // namespace

UntitledBackupStore::UntitledBackupStore(const QString &folder)
    : _folder(folder),
      _owner(QUuid::createUuid().toString(QUuid::Id128).left(12)) {
    QDir().mkpath(_folder);
    // Held for as long as this editor runs. Stale-lock time 0: the lock of a
    // crashed editor is recognised by its process being gone, never by age -
    // an editor that has been open for hours still owns its backups.
    _lock.reset(new QLockFile(lockPath(_owner)));
    _lock->setStaleLockTime(0);
    if (!_lock->tryLock(0)) {
        // No lock (the folder cannot be written): the backups are still
        // written where they can be, they are only not marked as in use.
    }
}

UntitledBackupStore::~UntitledBackupStore() {
    // The backups stay: only removeAll() - a clean exit - deletes them. The
    // locks are given back, so what is left is the next editor's to offer.
    _claimed.clear();
    if (_lock && _lock->isLocked()) {
        _lock->unlock();
    }
}

QString UntitledBackupStore::legacySlotName() {
    return QStringLiteral("untitled.autosave.mid");
}

QString UntitledBackupStore::newId() {
    return QString::number(_nextId++);
}

QString UntitledBackupStore::fileName(const QString &owner, const QString &id) const {
    return prefix() + owner + QLatin1Char('-') + id + backupSuffix();
}

QString UntitledBackupStore::indexPath(const QString &owner) const {
    return QDir(_folder).filePath(prefix() + owner + indexSuffix());
}

QString UntitledBackupStore::lockPath(const QString &owner) const {
    return QDir(_folder).filePath(prefix() + owner + lockSuffix());
}

QString UntitledBackupStore::pathFor(const QString &id) const {
    return QDir(_folder).filePath(fileName(_owner, id));
}

void UntitledBackupStore::noteWritten(const QString &id, const QString &title) {
    if (id.isEmpty()) {
        return;
    }
    const auto it = _titles.constFind(id);
    if (it != _titles.constEnd() && it.value() == title) {
        return; // the index already says so
    }
    _titles.insert(id, title);
    writeOwnIndex();
}

void UntitledBackupStore::remove(const QString &id) {
    if (id.isEmpty()) {
        return;
    }
    QFile::remove(pathFor(id));
    if (_titles.remove(id)) {
        writeOwnIndex();
    }
}

void UntitledBackupStore::removeAll() {
    const QStringList ids = _titles.keys();
    for (const QString &id : ids) {
        QFile::remove(pathFor(id));
    }
    _titles.clear();
    writeOwnIndex();
}

QStringList UntitledBackupStore::ownIds() const {
    QStringList ids = _titles.keys();
    ids.sort();
    return ids;
}

QHash<QString, QString> UntitledBackupStore::readIndex(const QString &owner) const {
    QHash<QString, QString> titles;
    QFile file(indexPath(owner));
    if (!file.open(QIODevice::ReadOnly)) {
        return titles;
    }
    const QJsonArray backups = QJsonDocument::fromJson(file.readAll())
                                   .object().value(QStringLiteral("backups")).toArray();
    for (const QJsonValue &value : backups) {
        const QJsonObject entry = value.toObject();
        const QString id = entry.value(QStringLiteral("id")).toString();
        if (!id.isEmpty()) {
            titles.insert(id, entry.value(QStringLiteral("title")).toString());
        }
    }
    return titles;
}

void UntitledBackupStore::writeOwnIndex() {
    if (_titles.isEmpty()) {
        QFile::remove(indexPath(_owner));
        return;
    }
    QJsonArray backups;
    const QStringList ids = ownIds();
    for (const QString &id : ids) {
        QJsonObject entry;
        entry.insert(QStringLiteral("id"), id);
        entry.insert(QStringLiteral("title"), _titles.value(id));
        entry.insert(QStringLiteral("file"), fileName(_owner, id));
        backups.append(entry);
    }
    QJsonObject root;
    root.insert(QStringLiteral("backups"), backups);
    // Written whole or not at all. A failed write costs only the titles: the
    // backups themselves are found by their file names.
    QSaveFile file(indexPath(_owner));
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(root).toJson(QJsonDocument::Compact));
        const bool written = file.commit();
        Q_UNUSED(written);
    }
}

QList<UntitledBackupStore::Backup> UntitledBackupStore::claimOrphans() {
    QList<Backup> found;
    const QDir dir(_folder);

    // The single file every untitled document used to share.
    const QString legacy = dir.filePath(legacySlotName());
    if (QFile::exists(legacy)) {
        Backup b;
        b.path = legacy;
        b.written = QFileInfo(legacy).lastModified();
        found.append(b);
    }

    // Every owner that left anything in the folder - a backup, an index or
    // only a lock.
    QSet<QString> owners;
    const QStringList names = dir.entryList(QStringList() << (prefix() + QLatin1Char('*')), QDir::Files);
    for (const QString &name : names) {
        const QString owner = ownerOf(name);
        if (!owner.isEmpty() && owner != _owner) {
            owners.insert(owner);
        }
    }

    for (const QString &owner : std::as_const(owners)) {
        if (!_claimed.contains(owner)) {
            std::shared_ptr<QLockFile> lock(new QLockFile(lockPath(owner)));
            lock->setStaleLockTime(0);
            if (!lock->tryLock(0)) {
                continue; // its editor runs: these are not orphans
            }
            _claimed.insert(owner, lock);
        }
        const QHash<QString, QString> titles = readIndex(owner);
        const QString head = prefix() + owner + QLatin1Char('-');
        const QString tail = backupSuffix();
        const QStringList files = dir.entryList(QStringList() << (head + QLatin1Char('*') + tail), QDir::Files);
        for (const QString &name : files) {
            Backup b;
            b.owner = owner;
            b.id = name.mid(head.size(), name.size() - head.size() - tail.size());
            b.title = titles.value(b.id);
            b.path = dir.filePath(name);
            b.written = QFileInfo(b.path).lastModified();
            found.append(b);
        }
        // Nothing to recover behind this lock (an editor that restarted
        // itself leaves only the lock file): tidy up.
        releaseOwnerIfEmpty(owner);
    }

    std::sort(found.begin(), found.end(), [](const Backup &a, const Backup &b) {
        return a.written < b.written;
    });
    return found;
}

void UntitledBackupStore::removeOrphan(const Backup &backup) {
    QFile::remove(backup.path);
    if (!backup.owner.isEmpty()) {
        releaseOwnerIfEmpty(backup.owner);
    }
}

void UntitledBackupStore::releaseOwnerIfEmpty(const QString &owner) {
    if (owner.isEmpty() || owner == _owner || !_claimed.contains(owner)) {
        return;
    }
    const QString pattern = prefix() + owner + QLatin1Char('-') + QLatin1Char('*') + backupSuffix();
    const QStringList left = QDir(_folder).entryList(QStringList() << pattern, QDir::Files);
    if (!left.isEmpty()) {
        return;
    }
    QFile::remove(indexPath(owner));
    // unlock() deletes the lock file.
    const std::shared_ptr<QLockFile> lock = _claimed.take(owner);
    if (lock && lock->isLocked()) {
        lock->unlock();
    }
}
