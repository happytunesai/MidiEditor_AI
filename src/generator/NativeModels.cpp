#include "NativeModels.h"

#include "../AppPaths.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLockFile>
#include <QMutex>
#include <QMutexLocker>
#include <QPointer>
#include <QRegularExpression>
#include <QSettings>
#include <QUrl>
#include <QVariantMap>

namespace {

const QString kOwnFoldersKey = QStringLiteral("Generator/native_models");
// The names the user's own folders have in the model lists, by folder: kept so
// a folder keeps its name when another one of the same folder name is removed
// from the list - a saved choice of the removed one then finds no model instead
// of quietly running the other folder.
const QString kOwnNamesKey = QStringLiteral("Generator/native_model_names");
const QString kReposKey = QStringLiteral("Generator/native_repos");
const QString kLegacyKey = QStringLiteral("Generator/native_model_dir");
const QString kOwnSuffix = QStringLiteral(" (native, own)");
const QString kSuffix = QStringLiteral(" (native)");

QString tr(const char *text) {
    return QCoreApplication::translate("NativeModels", text);
}

QString clean(const QString &dir) {
    return QDir::cleanPath(QDir(dir.trimmed()).absolutePath());
}

bool samePath(const QString &a, const QString &b) {
#ifdef Q_OS_WIN
    return clean(a).compare(clean(b), Qt::CaseInsensitive) == 0;
#else
    return clean(a) == clean(b);
#endif
}

// The installed models are asked for in bursts - every model question of a run
// start, each item of a model list - and one answer costs dozens of file checks
// and a config.json per model: one look at the folders serves the burst. It is
// forgotten when the editor changes the list (notifyChanged) and after a
// moment, so a folder that was deleted or unplugged outside the editor is
// still noticed.
struct InstalledCache {
    QMutex mutex;   // model questions also come from worker threads
    QList<NativeModels::Model> models;
    QElapsedTimer age;
    bool valid = false;
};

InstalledCache &installedCache() {
    // never destroyed: a worker thread that is left running when the editor quits may still ask
    static InstalledCache *cache = new InstalledCache;
    return *cache;
}

constexpr qint64 kInstalledCacheMs = 2000;

void forgetInstalled() {
    InstalledCache &cache = installedCache();
    const QMutexLocker lock(&cache.mutex);
    cache.valid = false;
}

/** The installed model a name of the model lists stands for, null when none. */
const NativeModels::Model *modelNamed(const QList<NativeModels::Model> &models, const QString &name) {
    if (name == QLatin1String(NativeModels::kLegacyName)) {
        // the first version's single native model: the first installed midi-composer one
        for (const NativeModels::Model &m : models)
            if (m.family == NativeModels::Family::MidiComposer) return &m;
        return nullptr;
    }
    for (const NativeModels::Model &m : models)
        if (m.name == name) return &m;
    for (const NativeModels::Model &m : models)
        if (!m.alias.isEmpty() && m.alias == name) return &m;
    // a name with blanks around it (typed, or from a tool call) stands for the same model
    const QString trimmed = name.trimmed();
    if (trimmed != name) return modelNamed(models, trimmed);
    return nullptr;
}

/** The names stored for \a folders (same order; empty = none stored). */
QStringList storedOwnNames(const QStringList &folders) {
    const QVariantMap stored = AppPaths::settings()->value(kOwnNamesKey).toMap();
    QStringList out;
    for (const QString &folder : folders) {
        QString name;
        for (auto it = stored.constBegin(); it != stored.constEnd() && name.isEmpty(); ++it)
            if (samePath(it.key(), folder)) name = it.value().toString();
        out << name;
    }
    return out;
}

/** Stores the names \a folders have now, so none of them changes when the
 *  list changes - and forgets the names of folders that are not listed. */
void storeOwnNames(const QStringList &folders) {
    const QStringList names = NativeModels::ownNames(folders, storedOwnNames(folders));
    QVariantMap map;
    for (int i = 0; i < folders.size(); ++i) map.insert(QDir::toNativeSeparators(clean(folders[i])), names.value(i));
    if (map.isEmpty()) AppPaths::settings()->remove(kOwnNamesKey);
    else AppPaths::settings()->setValue(kOwnNamesKey, map);
}

// What the Hub said about repos this session, shared by every opening of the
// model manager. Only the dialog (the GUI thread) uses it; the lock is cheap.
struct RepoInfoCache {
    QMutex mutex;
    QHash<QString, QPair<NativeModels::RepoInfo, qint64>> entries;   // by lower-case id: answer, when (ms)
};

RepoInfoCache &repoInfoCache() {
    static RepoInfoCache cache;
    return cache;
}

QByteArray gitBlobHeader(qint64 size) {
    return QByteArrayLiteral("blob ") + QByteArray::number(size) + QByteArray(1, '\0');
}

/** Feeds a file to a hash in pieces, so that the check of a large file can be
 *  given up in between; false when it cannot be read or was given up. */
bool hashFile(QFile &file, QCryptographicHash &hash, const std::atomic_bool *cancel) {
    QByteArray buffer(1 << 20, Qt::Uninitialized);
    for (;;) {
        if (cancel && cancel->load()) return false;
        const qint64 n = file.read(buffer.data(), buffer.size());
        if (n < 0) return false;
        if (n == 0) return true;
        hash.addData(QByteArrayView(buffer.constData(), qsizetype(n)));
    }
}

} // namespace

NativeModels::NativeModels(QObject *parent) : QObject(parent) {
    // what the panels that connect now will list: a change made by another
    // editor window is told apart from it later (the look is kept for the
    // burst of questions the panels ask right after)
    _announced = signatureOf(installed());
    _lastLookMs = QDateTime::currentMSecsSinceEpoch();
}

NativeModels *NativeModels::instance() {
    static QPointer<NativeModels> s;
    if (!s) s = new NativeModels(QCoreApplication::instance());
    return s;
}

namespace {

// The statement on MuScriptor's model page (the gate of
// huggingface.co/MuScriptor/muscriptor-small), word for word - not translated.
const char *const kMuScriptorTerms =
    "MuScriptor is the result of a research collaboration between Mirelo and Kyutai whose purpose is to "
    "transcribe audio to MIDI/music sheet. It is provided primarily for research purposes under the "
    "CC BY-NC 4.0 licence supplemented by the below specific conditions of use.\n\n"
    "Specific conditions of use: MuScriptor and any generated content by MuScriptor are provided as is "
    "without any warranty of any kind, including but not limited to any warranty of non-infringement. Use of "
    "MuScriptor and its output must comply with all applicable laws and must not result in, involve, or "
    "facilitate any illegal or unauthorized activity. Prohibited uses include, without limitation, inputting "
    "music files and transcribing them to MIDI/music sheet without having all the necessary rights, including "
    "intellectual property rights, under applicable laws. Accordingly, users of MuScriptor undertake and "
    "warrant to have all the necessary rights, including intellectual property rights, in connection with "
    "their use of MuScriptor and its output. We disclaim all liability for any non-compliant use and users of "
    "MuScriptor shall indemnify, defend, and hold harmless Mirelo and Kyutai from and against any and all "
    "claims, damages, losses, liabilities, and expenses (including reasonable attorneys' fees) incurred by "
    "Mirelo and/or Kyutai arising out of or resulting from their failure to comply with the terms of the "
    "CC BY-NC 4.0 licence and/or these specific conditions of use.";

/** The exports made for the editor: converted copies of other authors' models
 *  in the project's own repos. README.md is each repo's model page - who made
 *  the original, what was changed, the license - and comes along. */
QList<NativeModels::CatalogEntry> projectExports() {
    using Family = NativeModels::Family;
    const QString account = NativeModels::projectAccount() + QLatin1Char('/');
    QList<NativeModels::CatalogEntry> out;
    // both sizes carry the same statement of their authors
    const auto muscriptor = [&](const QString &size, const QString &name, const QString &what, int mb) {
        NativeModels::CatalogEntry e;
        e.id = QStringLiteral("muscriptor-") + size;
        e.recommended = size == QLatin1String("medium");
        e.name = name;
        e.author = QStringLiteral("Kyutai x Mirelo");
        e.repo = account + QStringLiteral("muscriptor-%1-onnx").arg(size);
        e.license = QStringLiteral("CC BY-NC 4.0");
        e.description = what;
        e.sizeMB = mb;
        e.hasConfig = false;
        e.family = Family::MuScriptor;
        e.files = {QStringLiteral("frontend.onnx"), QStringLiteral("decoder.onnx"), QStringLiteral("decoder.onnx.data"),
                   QStringLiteral("muscriptor.json"), QStringLiteral("README.md")};
        e.terms = QString::fromLatin1(kMuScriptorTerms);
        e.termsUrl = QStringLiteral("https://huggingface.co/MuScriptor/muscriptor-") + size;
        out << e;
    };
    muscriptor(QStringLiteral("small"), QStringLiteral("MuScriptor small"),
               NativeModels::tr("Turns a recording into MIDI (the Transcribe tab) - the lighter model: a third of "
                                "the size and clearly faster, a little less accurate. For a PC whose processor or "
                                "graphics card is too slow for medium. The authors' weights converted for the "
                                "editor - non-commercial use only."),
               212);
    muscriptor(QStringLiteral("medium"), QStringLiteral("MuScriptor medium"),
               NativeModels::tr("Turns a recording into MIDI (the Transcribe tab) - the one to start with: more "
                                "accurate than small, three times the size and slower; fastest on a graphics card. "
                                "The authors' weights converted for the editor - non-commercial use only."),
               605);
    {
        NativeModels::CatalogEntry e;
        e.id = QStringLiteral("beat-this");
        e.name = QStringLiteral("Beat This! (beat tracker)");
        e.author = QStringLiteral("JKU Linz");
        e.repo = account + QStringLiteral("beat-this-onnx");
        e.license = QStringLiteral("MIT");
        e.description = NativeModels::tr("Finds tempo, bars and time signature for a transcription. The authors' "
                                         "model converted for the editor.");
        e.sizeMB = 80;
        e.hasConfig = false;
        e.family = Family::BeatThis;
        e.recommended = true;
        e.files = {QStringLiteral("beat_frontend.onnx"), QStringLiteral("beat_model.onnx"),
                   QStringLiteral("beat_this.json"), QStringLiteral("LICENSE"), QStringLiteral("README.md")};
        out << e;
    }
    const auto orpheus = [&](const QString &id, const QString &name, const QString &repo, const QString &what, int mb) {
        NativeModels::CatalogEntry e;
        e.id = id;
        e.name = name;
        e.author = QStringLiteral("Project Los Angeles");
        e.repo = account + repo;
        e.license = QStringLiteral("Apache-2.0");
        e.description = what;
        e.sizeMB = mb;
        e.hasConfig = false;
        e.family = Family::Orpheus;
        e.recommended = id == QLatin1String("orpheus-medium");
        e.files = {QStringLiteral("orpheus.onnx"), QStringLiteral("orpheus.json"), QStringLiteral("README.md")};
        out << e;
    };
    orpheus(QStringLiteral("orpheus-medium"), QStringLiteral("Orpheus medium"), QStringLiteral("orpheus-medium-onnx"),
            NativeModels::tr("Orpheus Music Transformer, the base model, converted for the editor (4 bit): continue, "
                             "compose, re-pitch."),
            411);
    orpheus(QStringLiteral("orpheus-large-ft"), QStringLiteral("Orpheus large (quality fine-tune)"),
            QStringLiteral("orpheus-large-ft-onnx"),
            NativeModels::tr("Orpheus Music Transformer, the large quality fine-tune, converted for the editor "
                             "(4 bit): more detail, slower."),
            572);
    return out;
}

} // namespace

QString NativeModels::projectAccount() {
    return QStringLiteral("happytunesai");
}

QStringList NativeModels::downloadFiles(const CatalogEntry &entry, bool hasConfig) {
    if (!entry.files.isEmpty()) return entry.files;
    QStringList files;
    if (hasConfig) files << QStringLiteral("config.json");
    files << QStringLiteral("onnx/model_token.onnx") << QStringLiteral("onnx/model_base.onnx");
    return files;
}

qint64 NativeModels::downloadBytes(const CatalogEntry &entry, const RepoInfo &info) {
    if (!info.ok) return 0;
    if (entry.files.isEmpty()) return info.onnxBytes;
    qint64 bytes = 0;
    for (const QString &f : entry.files) bytes += info.files.value(f, 0);
    return bytes;
}

bool NativeModels::isAvailable(const CatalogEntry &entry, const RepoInfo &info) {
    if (!info.ok) return false;
    if (entry.files.isEmpty()) return info.compatible;
    for (const QString &f : entry.files)
        if (!info.files.contains(f)) return false;
    return true;
}

QList<NativeModels::CatalogEntry> NativeModels::catalog() {
    // The starting list: midi-composer's models with an ONNX export and the
    // v2 tokenizer (the Space's list without the v1 model). Sizes and
    // licenses as of 2026-10; the model manager shows the Hub's current ones.
    static const QList<CatalogEntry> builtIn{
        {QStringLiteral("tv2o-medium"), QStringLiteral("midi-composer tv2o-medium"), QStringLiteral("skytnt"),
         QStringLiteral("skytnt/midi-model-tv2o-medium"), QStringLiteral("Apache-2.0"),
         tr("The generic model - the Space's default. A good all-rounder."), 895, true},
        {QStringLiteral("music-llama-medium"), QStringLiteral("Music-Llama-Medium"), QStringLiteral("asigalov61"),
         QStringLiteral("asigalov61/Music-Llama-Medium"), QStringLiteral("Apache-2.0"),
         tr("A generic model of the same size with its own training."), 896, true},
        {QStringLiteral("music-llama"), QStringLiteral("Music-Llama"), QStringLiteral("asigalov61"),
         QStringLiteral("asigalov61/Music-Llama"), QStringLiteral("Apache-2.0"),
         tr("The large one (24 layers): more detail, about twice as slow and twice the memory."), 1750, true},
        {QStringLiteral("tv2o-medium-jpop"), QStringLiteral("tv2o-medium J-pop"), QStringLiteral("skytnt"),
         QStringLiteral("skytnt/midi-model-tv2om-jpop-lora"), QStringLiteral("Apache-2.0"),
         tr("tv2o-medium fine-tuned on J-pop."), 895, false},
        {QStringLiteral("tv2o-medium-touhou"), QStringLiteral("tv2o-medium Touhou"), QStringLiteral("skytnt"),
         QStringLiteral("skytnt/midi-model-tv2om-touhou-lora"), QStringLiteral("Apache-2.0"),
         tr("tv2o-medium fine-tuned on Touhou game music."), 895, false},
        {QStringLiteral("bread-tv2o-medium"), QStringLiteral("bread-tv2o-medium"), QStringLiteral("breadlicker45"),
         QStringLiteral("breadlicker45/bread-tv2o-medium"), tr("none stated"),
         tr("A community model built like tv2o-medium."), 895, true},
    };
    QList<CatalogEntry> entries = builtIn;
    // the general model: composes and continues on its own, and is the one an
    // Orpheus model works together with (Song Plan, Creator mode)
    entries.first().recommended = true;
    entries << projectExports();
    // The models the two public Spaces also run (their model tables as of 2026-11;
    // the Space reports its current list itself when it is asked): the same
    // weights online, no download - the prompt bars then go to the Space.
    static const struct {
        const char *id;
        const char *space;
        const char *model;
    } kOnSpace[] = {
        {"tv2o-medium", "midi-composer", "generic pretrain model (tv2o-medium) by skytnt"},
        {"tv2o-medium-jpop", "midi-composer", "generic pretrain model (tv2o-medium) by skytnt with jpop lora"},
        {"tv2o-medium-touhou", "midi-composer", "generic pretrain model (tv2o-medium) by skytnt with touhou lora"},
        {"music-llama", "midi-composer", "generic pretrain model (tv2o-large) by asigalov61"},
        {"music-llama-medium", "midi-composer", "generic pretrain model (tv2o-medium) by asigalov61"},
        {"orpheus-medium", "Orpheus", "Orpheus Medium Base Model"},
        {"orpheus-large-ft", "Orpheus", "Orpheus Large Fine-Tuned Model"},
    };
    for (CatalogEntry &e : entries) {
        for (const auto &s : kOnSpace) {
            if (e.id == QLatin1String(s.id)) {
                e.space = QString::fromLatin1(s.space);
                e.spaceModel = QString::fromLatin1(s.model);
            }
        }
    }
    for (const QString &repo : savedRepos()) {
        // an id becomes a folder name: one that is not "user/name" (a hand-edited
        // or damaged setting) could point outside the models folder
        if (!isRepoId(repo)) continue;
        bool known = false;
        for (const CatalogEntry &e : entries) known = known || e.repo.compare(repo, Qt::CaseInsensitive) == 0;
        if (!known) entries << entryForRepo(repo);
    }
    return entries;
}

bool NativeModels::catalogEntry(const QString &id, CatalogEntry *entry) {
    for (const CatalogEntry &e : catalog()) {
        if (e.id == id) {
            if (entry) *entry = e;
            return true;
        }
    }
    return false;
}

NativeModels::CatalogEntry NativeModels::entryForRepo(const QString &repo) {
    CatalogEntry e;
    e.repo = repo.trimmed();
    e.id = QString(e.repo).replace(QLatin1Char('/'), QStringLiteral("--"));
    e.author = e.repo.section(QLatin1Char('/'), 0, 0);
    e.name = e.repo.section(QLatin1Char('/'), 1);
    e.description = tr("Found on Hugging Face.");
    e.hasConfig = true;
    e.builtIn = false;
    return e;
}

QStringList NativeModels::savedRepos() {
    return AppPaths::settings()->value(kReposKey).toStringList();
}

void NativeModels::addRepo(const QString &repo) {
    if (!isRepoId(repo)) return;   // it would become a folder name
    QStringList repos = savedRepos();
    for (const QString &r : repos)
        if (r.compare(repo, Qt::CaseInsensitive) == 0) return;
    repos << repo.trimmed();
    AppPaths::settings()->setValue(kReposKey, repos);
    notifyChanged();
}

void NativeModels::removeRepo(const QString &repo) {
    QStringList repos = savedRepos();
    for (int i = int(repos.size()) - 1; i >= 0; --i)
        if (repos[i].compare(repo, Qt::CaseInsensitive) == 0) repos.removeAt(i);
    AppPaths::settings()->setValue(kReposKey, repos);
    notifyChanged();
}

QString NativeModels::hubModelUrl(const QString &repo) {
    return QStringLiteral("https://huggingface.co/api/models/%1?blobs=true").arg(repo);
}

QString NativeModels::hubSearchUrl(const QString &text) {
    // full=true: every result with its file list, so the results without the two
    // ONNX files are ruled out by this one answer instead of a request each
    return QStringLiteral("https://huggingface.co/api/models?search=%1&sort=downloads&direction=-1&limit=50&full=true")
        .arg(QString::fromLatin1(QUrl::toPercentEncoding(text.trimmed())));
}

NativeModels::RepoInfo NativeModels::parseRepoInfo(const QJsonObject &json) {
    RepoInfo info;
    info.repo = json.value(QStringLiteral("id")).toString();
    if (info.repo.isEmpty()) info.repo = json.value(QStringLiteral("modelId")).toString();
    // the id names the folder the files go to: anything but "user/name" is no answer
    if (!isRepoId(info.repo)) {
        info.repo.clear();
        return info;
    }
    info.repo = info.repo.trimmed();
    info.ok = true;
    bool base = false, token = false;
    for (const QJsonValue &v : json.value(QStringLiteral("siblings")).toArray()) {
        const QJsonObject f = v.toObject();
        const QString name = f.value(QStringLiteral("rfilename")).toString();
        const qint64 size = qint64(f.value(QStringLiteral("size")).toDouble());
        if (!name.isEmpty()) {
            info.files.insert(name, size);
            // a large file's own hash; a small file's blob id (an LFS file's blob id is its pointer's)
            const QString sha = f.value(QStringLiteral("lfs")).toObject().value(QStringLiteral("sha256")).toString();
            const QString blob = f.value(QStringLiteral("blobId")).toString();
            if (!sha.isEmpty()) info.sha256.insert(name, sha.toLower().toLatin1());
            else if (!blob.isEmpty()) info.blobIds.insert(name, blob.toLower().toLatin1());
        }
        if (name == QLatin1String("onnx/model_base.onnx")) {
            base = true;
            info.onnxBytes += size;
        } else if (name == QLatin1String("onnx/model_token.onnx")) {
            token = true;
            info.onnxBytes += size;
        } else if (name == QLatin1String("config.json")) {
            info.hasConfig = true;
        }
    }
    info.compatible = base && token;
    const QJsonValue gated = json.value(QStringLiteral("gated"));
    info.gated = gated.isBool() ? gated.toBool() : (gated.isString() && !gated.toString().isEmpty());
    const QJsonValue license = json.value(QStringLiteral("cardData")).toObject().value(QStringLiteral("license"));
    if (license.isString()) {
        info.license = license.toString();
    } else if (license.isArray() && !license.toArray().isEmpty()) {
        info.license = license.toArray().first().toString();
    }
    if (info.license.isEmpty()) {
        for (const QJsonValue &t : json.value(QStringLiteral("tags")).toArray()) {
            if (t.toString().startsWith(QLatin1String("license:"))) info.license = t.toString().mid(8);
        }
    }
    info.lastModified = json.value(QStringLiteral("lastModified")).toString();
    return info;
}

QList<NativeModels::DownloadFile> NativeModels::downloadPlan(const CatalogEntry &entry, const RepoInfo &info,
                                                             bool hasConfig, const QString &folder) {
    QList<DownloadFile> plan;
    for (const QString &path : downloadFiles(entry, hasConfig)) {
        DownloadFile f;
        f.url = fileUrl(entry.repo, path);
        f.target = QDir(folder).filePath(QFileInfo(path).fileName());
        if (info.ok) {
            f.bytes = info.files.value(path, 0);
            f.sha256 = info.sha256.value(path);
            f.gitSha1 = info.blobIds.value(path);
        }
        plan << f;
    }
    return plan;
}

bool NativeModels::isCheckable(const DownloadFile &file) {
    return file.bytes > 0 || !file.sha256.isEmpty() || !file.gitSha1.isEmpty();
}

bool NativeModels::canDownload(const CatalogEntry &entry, const RepoInfo &info) {
    if (!info.ok || info.gated || !isAvailable(entry, info)) return false;
    for (const DownloadFile &f : downloadPlan(entry, info, info.hasConfig, QString()))
        if (!isCheckable(f)) return false;
    return true;
}

qint64 NativeModels::remainingBytes(const QList<DownloadFile> &plan) {
    qint64 bytes = 0;
    for (const DownloadFile &f : plan) {
        const QFileInfo part(f.target + QStringLiteral(".part"));
        const qint64 have = part.isFile() ? part.size() : 0;
        // a part longer than the file starts over: its space is free again first
        bytes += qMax<qint64>(0, f.bytes - have);
    }
    return bytes;
}

bool NativeModels::parseContentRange(const QByteArray &header, qint64 *first, qint64 *total) {
    const QByteArray text = header.trimmed();
    if (!text.toLower().startsWith("bytes")) return false;
    const QByteArray spec = text.mid(5).trimmed();
    const qsizetype dash = spec.indexOf('-');
    const qsizetype slash = spec.indexOf('/');
    if (dash <= 0 || slash < dash) return false;   // "*/<total>" names no range
    bool okFirst = false, okLast = false;
    const qint64 from = spec.left(dash).trimmed().toLongLong(&okFirst);
    const qint64 to = spec.mid(dash + 1, slash - dash - 1).trimmed().toLongLong(&okLast);
    if (!okFirst || !okLast || from < 0 || to < from) return false;
    const QByteArray size = spec.mid(slash + 1).trimmed();
    qint64 all = -1;
    if (size != "*") {
        bool okSize = false;
        all = size.toLongLong(&okSize);
        if (!okSize || all <= to) return false;
    }
    if (first) *first = from;
    if (total) *total = all;
    return true;
}

NativeModels::BodyAction NativeModels::bodyAction(int httpStatus, qint64 offset, const QByteArray &contentRange,
                                                  qint64 expectedBytes) {
    // the whole file: right from the start, and what a server sends that ignores the range
    if (httpStatus == 200) return offset > 0 ? BodyAction::Restart : BodyAction::Append;
    // anything else but a part of the file is an error page or nothing at all - written into the
    // part it would be continued after, and the file could never become right
    if (httpStatus != 206) return BodyAction::Drop;
    qint64 first = -1, total = -1;
    if (!parseContentRange(contentRange, &first, &total)) return BodyAction::Drop;
    if (first != qMax<qint64>(0, offset)) return BodyAction::Drop;
    // another size than the Hub named: the file changed, the part belongs to the old one
    if (expectedBytes > 0 && total > 0 && total != expectedBytes) return BodyAction::Drop;
    return BodyAction::Append;
}

qint64 NativeModels::resumeOffset(qint64 partBytes, qint64 expectedBytes) {
    if (partBytes <= 0) return 0;
    if (expectedBytes > 0 && partBytes == expectedBytes) return -1;
    if (expectedBytes > 0 && partBytes > expectedBytes) return 0;  // not this file: start over
    return partBytes;
}

QByteArray NativeModels::gitBlobSha1(const QByteArray &content) {
    QCryptographicHash hash(QCryptographicHash::Sha1);
    hash.addData(gitBlobHeader(content.size()));
    hash.addData(content);
    return hash.result().toHex();
}

UiText NativeModels::checkDownloaded(const QString &path, const DownloadFile &file, const std::atomic_bool *cancel) {
    // each a clause of the model manager's "not the expected file (%1) - it was removed, ..."
    const QFileInfo info(path);
    const QString name = QFileInfo(file.target).fileName();
    if (!info.isFile()) {
        //: a downloaded file's check; %1 is the file name; inserted into "not the expected file (%1) - ..."
        return UiText::translate("NativeModels", "%1 is missing").arg(name);
    }
    if (file.bytes > 0 && info.size() != file.bytes) {
        //: a downloaded file's check; %1 is the file name; inserted into "not the expected file (%1) - ..."
        return UiText::translate("NativeModels", "%1 has %2 bytes instead of %3")
            .arg(name)
            .arg(qlonglong(info.size()))
            .arg(qlonglong(file.bytes));
    }
    if (file.sha256.isEmpty() && file.gitSha1.isEmpty()) return UiText();
    const bool lfs = !file.sha256.isEmpty();
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        //: a downloaded file's check; %1 is the file name; inserted into "not the expected file (%1) - ..."
        return UiText::translate("NativeModels", "%1 cannot be read").arg(name);
    }
    QCryptographicHash hash(lfs ? QCryptographicHash::Sha256 : QCryptographicHash::Sha1);
    if (!lfs) hash.addData(gitBlobHeader(f.size()));
    if (!hashFile(f, hash, cancel)) {
        return cancel && cancel->load()
                   //: a downloaded file's check, given up by Cancel; %1 is the file name
                   ? UiText::translate("NativeModels", "the check of %1 was stopped").arg(name)
                   //: a downloaded file's check; %1 is the file name; inserted into "not the expected file (%1) - ..."
                   : UiText::translate("NativeModels", "%1 cannot be read").arg(name);
    }
    if (hash.result().toHex() != (lfs ? file.sha256 : file.gitSha1)) {
        //: a downloaded file's check; %1 is the file name; inserted into "not the expected file (%1) - ..."
        return UiText::translate("NativeModels", "%1 is not the published file").arg(name);
    }
    return UiText();
}

bool NativeModels::isRetryable(int networkError, int httpStatus) {
    if (httpStatus >= 400) return httpStatus == 408 || httpStatus == 429 || httpStatus >= 500;
    // QNetworkReply's network layer: refused, closed, not found, timed out, cancelled by a
    // transfer timeout, a temporary failure, ... (proxy and content errors start at 100).
    // Not a failed TLS handshake (6) or a redirect that is refused (10 too many, 11 insecure):
    // the next try meets the same certificate or the same redirect, and the message would
    // blame the connection while the user waits for nothing.
    if (networkError == 6 || networkError == 10 || networkError == 11) return false;
    return networkError > 0 && networkError < 100;
}

QStringList NativeModels::parseSearch(const QByteArray &json) {
    QStringList out;
    for (const QJsonValue &v : QJsonDocument::fromJson(json).array()) {
        const QJsonObject o = v.toObject();
        QString id = o.value(QStringLiteral("id")).toString();
        if (id.isEmpty()) id = o.value(QStringLiteral("modelId")).toString();
        if (isRepoId(id)) out << id.trimmed();
    }
    return out;
}

QList<NativeModels::RepoInfo> NativeModels::parseSearchInfos(const QByteArray &json) {
    QList<RepoInfo> out;
    for (const QJsonValue &v : QJsonDocument::fromJson(json).array()) {
        const RepoInfo info = parseRepoInfo(v.toObject());
        if (info.ok) out << info;
    }
    return out;
}

bool NativeModels::isRepoId(const QString &text) {
    static const QRegularExpression re(QStringLiteral("^[A-Za-z0-9][A-Za-z0-9._-]*/[A-Za-z0-9][A-Za-z0-9._-]*$"));
    return re.match(text.trimmed()).hasMatch();
}

QString NativeModels::modelsRoot() {
    return QDir(AppPaths::dataDir()).filePath(QStringLiteral("models"));
}

QString NativeModels::folderOf(const CatalogEntry &entry) {
    return QDir(modelsRoot()).filePath(entry.id);
}

QString NativeModels::shownName(const QString &model) {
    if (model == QLatin1String(kLegacyName)) {
        return tr("midi-composer (native, on this PC)");
    }
    if (model.endsWith(kOwnSuffix)) {
        //: a model folder of the user's own that runs in the editor; %1 = its name
        return QCoreApplication::translate("NativeModels", "%1 (native, own)").arg(model.chopped(kOwnSuffix.size()));
    }
    if (model.endsWith(kSuffix)) {
        //: a model that runs in the editor; %1 = its name
        return QCoreApplication::translate("NativeModels", "%1 (native)").arg(model.chopped(kSuffix.size()));
    }
    return model;
}

QString NativeModels::displayName(const CatalogEntry &entry) {
    return entry.name + kSuffix;
}

QString NativeModels::qualifiedName(const CatalogEntry &entry) {
    return QStringLiteral("%1 (%2)").arg(entry.name, entry.author) + kSuffix;
}

QString NativeModels::listName(const CatalogEntry &entry, const QList<CatalogEntry> &entries) {
    // The starting list's names are unique and fixed. A found or entered repo
    // that shares its name with another model gets its author added - also
    // when that other one is not installed yet, so the name does not change
    // the day it is.
    if (entry.builtIn) return displayName(entry);
    for (const CatalogEntry &other : entries) {
        if (other.repo.compare(entry.repo, Qt::CaseInsensitive) == 0) continue;
        if (other.name.compare(entry.name, Qt::CaseInsensitive) == 0) return qualifiedName(entry);
    }
    return displayName(entry);
}

QString NativeModels::listName(const CatalogEntry &entry) {
    return listName(entry, catalog());
}

bool NativeModels::answersTo(const Model &model, const QString &name) {
    return model.name == name || (!model.alias.isEmpty() && model.alias == name);
}

QString NativeModels::idOf(const Model &model) {
    if (!model.catalogId.isEmpty()) return model.catalogId;
    return QStringLiteral("own:") + QDir::fromNativeSeparators(clean(model.folder));
}

QString NativeModels::nameForId(const QString &id) {
    if (id.isEmpty()) return QString();
    for (const Model &m : installed()) {
        if (m.catalogId.isEmpty() ? idOf(m).compare(id, Qt::CaseInsensitive) == 0 : m.catalogId == id) return m.name;
    }
    return QString();
}

QString NativeModels::idForName(const QString &name) {
    const QList<Model> models = installed();
    const Model *m = modelNamed(models, name);
    return m ? idOf(*m) : QString();
}

bool NativeModels::isInside(const QString &root, const QString &folder) {
    if (root.trimmed().isEmpty() || folder.trimmed().isEmpty()) return false;
    const QString base = QDir::cleanPath(QDir(root).absolutePath()) + QLatin1Char('/');
    const QString path = QDir::cleanPath(QDir(folder).absolutePath());
#ifdef Q_OS_WIN
    return path.size() > base.size() && path.startsWith(base, Qt::CaseInsensitive);
#else
    return path.size() > base.size() && path.startsWith(base);
#endif
}

QString NativeModels::fileUrl(const QString &repo, const QString &path) {
    return QStringLiteral("https://huggingface.co/%1/resolve/main/%2?download=true").arg(repo, path);
}

QList<NativeModels::Model> NativeModels::installed() {
    InstalledCache &cache = installedCache();
    const QMutexLocker lock(&cache.mutex);
    if (cache.valid && cache.age.elapsed() < kInstalledCacheMs) return cache.models;
    QList<Model> out;
    const QList<CatalogEntry> entries = catalog();
    for (const CatalogEntry &e : entries) {
        const QString folder = folderOf(e);
        if (!checkFolder(folder).isEmpty()) continue;
        out << Model{listName(e, entries), folder, e.id, familyOf(folder),
                     e.builtIn ? QString() : qualifiedName(e)};
    }
    // every saved folder takes its name, there or not: the names stay put
    const QStringList folders = customFolders();
    const QStringList names = ownNames(folders, storedOwnNames(folders));
    for (int i = 0; i < folders.size(); ++i) {
        const QString &dir = folders[i];
        if (!checkFolder(dir).isEmpty()) continue;
        bool duplicate = false;
        for (const Model &m : out) duplicate = duplicate || samePath(m.folder, dir);
        if (duplicate) continue;
        out << Model{names.value(i), clean(dir), QString(), familyOf(dir), QString()};
    }
    cache.models = out;
    cache.valid = true;
    cache.age.start();
    return out;
}

QList<NativeModels::Model> NativeModels::generators() {
    QList<Model> out;
    for (const Model &m : installed())
        if (m.family != Family::MuScriptor && m.family != Family::BeatThis) out << m;
    return out;
}

QString NativeModels::beatTrackerFolder() {
    for (const Model &m : installed())
        if (m.family == Family::BeatThis) return m.folder;
    return QString();
}

bool NativeModels::isHelperName(const QString &model) {
    if (!isNativeName(model)) return false;
    const QList<Model> models = installed();
    const Model *m = modelNamed(models, model);
    return m && (m->family == Family::MuScriptor || m->family == Family::BeatThis);
}

QList<NativeModels::Model> NativeModels::transcribers() {
    QList<Model> out;
    for (const Model &m : installed())
        if (m.family == Family::MuScriptor) out << m;
    return out;
}

bool NativeModels::isNativeName(const QString &model) {
    // blanks around the name do not make it another model: such a name is never sent to a Space
    const QString name = model.trimmed();
    return name.endsWith(kSuffix) || name.endsWith(kOwnSuffix) || name == QLatin1String(kLegacyName);
}

QString NativeModels::folderFor(const QString &model) {
    const QList<Model> models = installed();
    const Model *m = modelNamed(models, model);
    return m ? m->folder : QString();
}

bool NativeModels::isOrpheusName(const QString &model) {
    if (!isNativeName(model)) return false;
    const QList<Model> models = installed();
    const Model *m = modelNamed(models, model);
    return m && m->family == Family::Orpheus;
}

bool NativeModels::isTranscriberName(const QString &model) {
    if (!isNativeName(model)) return false;
    const QList<Model> models = installed();
    const Model *m = modelNamed(models, model);
    return m && m->family == Family::MuScriptor;
}

QStringList NativeModels::customFolders() {
    return AppPaths::settings()->value(kOwnFoldersKey).toStringList();
}

QString NativeModels::addCustomFolder(const QString &dir) {
    const QString why = checkFolder(dir);
    if (!why.isEmpty()) return why;
    QStringList folders = customFolders();
    for (const QString &f : folders)
        if (samePath(f, dir)) return QString();
    folders << QDir::toNativeSeparators(clean(dir));
    AppPaths::settings()->setValue(kOwnFoldersKey, folders);
    storeOwnNames(folders);   // its name is given once and kept
    notifyChanged();
    return QString();
}

void NativeModels::removeCustomFolder(const QString &dir) {
    QStringList folders = customFolders();
    // the names the others have now are kept: removing one folder must not hand
    // its name to another folder of the same folder name
    storeOwnNames(folders);
    for (int i = int(folders.size()) - 1; i >= 0; --i)
        if (samePath(folders[i], dir)) folders.removeAt(i);
    AppPaths::settings()->setValue(kOwnFoldersKey, folders);
    storeOwnNames(folders);
    notifyChanged();
}

void NativeModels::migrateLegacySetting() {
    auto s = AppPaths::settings();
    const QString legacy = s->value(kLegacyKey).toString().trimmed();
    if (legacy.isEmpty()) return;
    QStringList folders = customFolders();
    bool known = false;
    for (const QString &f : folders) known = known || samePath(f, legacy);
    if (!known) {
        // a folder on a drive that is not there right now keeps the setting for a later start
        if (!QFileInfo(legacy).isDir()) return;
        folders << QDir::toNativeSeparators(clean(legacy));
        s->setValue(kOwnFoldersKey, folders);
        storeOwnNames(folders);
        forgetInstalled();
    }
    s->remove(kLegacyKey);
}

void NativeModels::notifyChanged() {
    forgetInstalled();   // before anyone who hears of the change asks for the list
    // the look serves those who hear of the change and ask for the list right away
    _announced = signatureOf(installed());
    emit changed();
}

QString NativeModels::signatureOf(const QList<Model> &models) {
    QStringList parts;
    for (const Model &m : models) {
        parts << QStringLiteral("%1|%2|%3").arg(m.name, QDir::fromNativeSeparators(m.folder)).arg(int(m.family));
    }
    return parts.join(QLatin1Char('\n'));
}

bool NativeModels::noticeChangesElsewhere() {
    // every activation of the editor asks; a burst of them looks once
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (_lastLookMs >= 0 && now - _lastLookMs < 3000) return false;
    _lastLookMs = now;
    forgetInstalled();
    const QString seen = signatureOf(installed());
    if (seen == _announced) return false;
    _announced = seen;
    emit changed();
    return true;
}

void NativeModels::rememberRepoInfo(const QString &repo, const RepoInfo &info) {
    if (repo.isEmpty() || !info.ok) return;
    RepoInfoCache &cache = repoInfoCache();
    const QMutexLocker lock(&cache.mutex);
    cache.entries.insert(repo.toLower(), {info, QDateTime::currentMSecsSinceEpoch()});
}

bool NativeModels::cachedRepoInfo(const QString &repo, RepoInfo *info, qint64 maxAgeMs) {
    RepoInfoCache &cache = repoInfoCache();
    const QMutexLocker lock(&cache.mutex);
    const auto it = cache.entries.constFind(repo.toLower());
    if (it == cache.entries.constEnd()) return false;
    const qint64 age = QDateTime::currentMSecsSinceEpoch() - it->second;
    if (age < 0 || age >= maxAgeMs) return false;
    if (info) *info = it->first;
    return true;
}

void NativeModels::forgetRepoInfo(const QString &repo) {
    RepoInfoCache &cache = repoInfoCache();
    const QMutexLocker lock(&cache.mutex);
    cache.entries.remove(repo.toLower());
}

QString NativeModels::downloadLockPath(const QString &folder) {
    return QDir(folder).filePath(QStringLiteral(".download.lock"));
}

bool NativeModels::isBeingDownloaded(const QString &folder, qint64 *pid) {
    const QString path = downloadLockPath(folder);
    if (folder.trimmed().isEmpty() || !QFileInfo::exists(path)) return false;
    QLockFile probe(path);
    // only an ended process makes a lock stale - a download takes far longer than any fixed time
    probe.setStaleLockTime(0);
    if (probe.tryLock(0)) {
        probe.unlock();   // left behind by a process that ended: gone now
        return false;
    }
    if (probe.error() != QLockFile::LockFailedError) return false;   // could not be told: nothing in the way
    qint64 owner = 0;
    QString host, app;
    if (pid && probe.getLockInfo(&owner, &host, &app)) *pid = owner;
    return true;
}

QString NativeModels::checkFolder(const QString &dir) {
    if (dir.trimmed().isEmpty()) return tr("No folder.");
    const QDir d(dir);
    if (!d.exists()) return tr("The folder does not exist.");
    if (familyOf(dir) != Family::MidiComposer) return QString();
    if (!QFileInfo(d.filePath(QStringLiteral("model_base.onnx"))).isFile()
        || !QFileInfo(d.filePath(QStringLiteral("model_token.onnx"))).isFile()) {
        return tr("It needs model_base.onnx and model_token.onnx (a midi-composer ONNX export), "
                  "orpheus.onnx (an Orpheus export for the editor), frontend.onnx, decoder.onnx and "
                  "muscriptor.json (a MuScriptor export for the editor), or beat_frontend.onnx, "
                  "beat_model.onnx and beat_this.json (the beat tracker).");
    }
    const QString version = tokenizerVersion(dir);
    if (!version.isEmpty() && version != QLatin1String("v2")) {
        return tr("Its tokenizer is %1 - only v2 models work (not the older midi-model).").arg(version);
    }
    return QString();
}

NativeModels::Family NativeModels::familyOf(const QString &dir) {
    const QDir d(dir);
    if (QFileInfo(d.filePath(QStringLiteral("orpheus.onnx"))).isFile()) return Family::Orpheus;
    if (QFileInfo(d.filePath(QStringLiteral("muscriptor.json"))).isFile()
        && QFileInfo(d.filePath(QStringLiteral("frontend.onnx"))).isFile()
        && QFileInfo(d.filePath(QStringLiteral("decoder.onnx"))).isFile()) {
        return Family::MuScriptor;
    }
    if (QFileInfo(d.filePath(QStringLiteral("beat_this.json"))).isFile()
        && QFileInfo(d.filePath(QStringLiteral("beat_frontend.onnx"))).isFile()
        && QFileInfo(d.filePath(QStringLiteral("beat_model.onnx"))).isFile()) {
        return Family::BeatThis;
    }
    return Family::MidiComposer;
}

QString NativeModels::tokenizerVersion(const QString &dir) {
    QFile f(QDir(dir).filePath(QStringLiteral("config.json")));
    if (!f.open(QIODevice::ReadOnly)) return QString();
    return tokenizerVersionOf(f.readAll());
}

QString NativeModels::tokenizerVersionOf(const QByteArray &configJson) {
    const QJsonObject config = QJsonDocument::fromJson(configJson).object();
    return config.value(QStringLiteral("tokenizer")).toObject().value(QStringLiteral("version")).toString();
}

QString NativeModels::ownName(const QString &dir, const QStringList &taken) {
    const QString base = QFileInfo(QDir::cleanPath(dir.trimmed())).fileName();
    QString name = base + kOwnSuffix;
    for (int n = 2; taken.contains(name); ++n) name = QStringLiteral("%1 %2").arg(base).arg(n) + kOwnSuffix;
    return name;
}

QStringList NativeModels::ownNames(const QStringList &folders, const QStringList &stored) {
    QStringList names;
    for (int i = 0; i < folders.size(); ++i) {
        const QString keep = stored.value(i).trimmed();
        // a stored name is only taken as one of the user's own folders' names
        const bool usable = keep.endsWith(kOwnSuffix) && !names.contains(keep);
        names << (usable ? keep : ownName(folders[i], names));
    }
    return names;
}
