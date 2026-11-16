#include "NativeModels.h"

#include "../AppPaths.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPointer>
#include <QRegularExpression>
#include <QSettings>
#include <QUrl>

namespace {

const QString kOwnFoldersKey = QStringLiteral("Generator/native_models");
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

} // namespace

NativeModels::NativeModels(QObject *parent) : QObject(parent) {}

NativeModels *NativeModels::instance() {
    static QPointer<NativeModels> s;
    if (!s) s = new NativeModels(QCoreApplication::instance());
    return s;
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
    for (const QString &repo : savedRepos()) {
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
    return QStringLiteral("https://huggingface.co/api/models?search=%1&sort=downloads&direction=-1&limit=50")
        .arg(QString::fromLatin1(QUrl::toPercentEncoding(text.trimmed())));
}

NativeModels::RepoInfo NativeModels::parseRepoInfo(const QJsonObject &json) {
    RepoInfo info;
    info.repo = json.value(QStringLiteral("id")).toString();
    if (info.repo.isEmpty()) info.repo = json.value(QStringLiteral("modelId")).toString();
    if (info.repo.isEmpty()) return info;
    info.ok = true;
    bool base = false, token = false;
    for (const QJsonValue &v : json.value(QStringLiteral("siblings")).toArray()) {
        const QJsonObject f = v.toObject();
        const QString name = f.value(QStringLiteral("rfilename")).toString();
        const qint64 size = qint64(f.value(QStringLiteral("size")).toDouble());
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

QStringList NativeModels::parseSearch(const QByteArray &json) {
    QStringList out;
    for (const QJsonValue &v : QJsonDocument::fromJson(json).array()) {
        const QJsonObject o = v.toObject();
        const QString id = o.value(QStringLiteral("id")).toString();
        out << (id.isEmpty() ? o.value(QStringLiteral("modelId")).toString() : id);
    }
    out.removeAll(QString());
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

QString NativeModels::displayName(const CatalogEntry &entry) {
    return entry.name + kSuffix;
}

QString NativeModels::fileUrl(const QString &repo, const QString &path) {
    return QStringLiteral("https://huggingface.co/%1/resolve/main/%2?download=true").arg(repo, path);
}

QList<NativeModels::Model> NativeModels::installed() {
    QList<Model> out;
    QStringList taken;
    for (const CatalogEntry &e : catalog()) {
        const QString folder = folderOf(e);
        if (!checkFolder(folder).isEmpty()) continue;
        out << Model{displayName(e), folder, e.id, familyOf(folder)};
        taken << out.last().name;
    }
    for (const QString &dir : customFolders()) {
        if (!checkFolder(dir).isEmpty()) continue;
        bool duplicate = false;
        for (const Model &m : out) duplicate = duplicate || samePath(m.folder, dir);
        if (duplicate) continue;
        out << Model{ownName(dir, taken), clean(dir), QString(), familyOf(dir)};
        taken << out.last().name;
    }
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
    const QString folder = folderFor(model);
    if (folder.isEmpty()) return false;
    const Family family = familyOf(folder);
    return family == Family::MuScriptor || family == Family::BeatThis;
}

QList<NativeModels::Model> NativeModels::transcribers() {
    QList<Model> out;
    for (const Model &m : installed())
        if (m.family == Family::MuScriptor) out << m;
    return out;
}

bool NativeModels::isNativeName(const QString &model) {
    return model.endsWith(kSuffix) || model.endsWith(kOwnSuffix) || model == QLatin1String(kLegacyName);
}

QString NativeModels::folderFor(const QString &model) {
    const QList<Model> models = installed();
    if (model == QLatin1String(kLegacyName)) {
        // the first version's single native model: the first installed midi-composer one
        for (const Model &m : models)
            if (m.family == Family::MidiComposer) return m.folder;
        return QString();
    }
    for (const Model &m : models)
        if (m.name == model) return m.folder;
    return QString();
}

bool NativeModels::isOrpheusName(const QString &model) {
    if (!isNativeName(model)) return false;
    const QString folder = folderFor(model);
    return !folder.isEmpty() && familyOf(folder) == Family::Orpheus;
}

bool NativeModels::isTranscriberName(const QString &model) {
    if (!isNativeName(model)) return false;
    const QString folder = folderFor(model);
    return !folder.isEmpty() && familyOf(folder) == Family::MuScriptor;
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
    notifyChanged();
    return QString();
}

void NativeModels::removeCustomFolder(const QString &dir) {
    QStringList folders = customFolders();
    for (int i = int(folders.size()) - 1; i >= 0; --i)
        if (samePath(folders[i], dir)) folders.removeAt(i);
    AppPaths::settings()->setValue(kOwnFoldersKey, folders);
    notifyChanged();
}

void NativeModels::migrateLegacySetting() {
    auto s = AppPaths::settings();
    const QString legacy = s->value(kLegacyKey).toString().trimmed();
    if (legacy.isEmpty()) return;
    QStringList folders = customFolders();
    bool known = false;
    for (const QString &f : folders) known = known || samePath(f, legacy);
    if (!known && QFileInfo(legacy).isDir()) {
        folders << QDir::toNativeSeparators(clean(legacy));
        s->setValue(kOwnFoldersKey, folders);
    }
    s->remove(kLegacyKey);
}

void NativeModels::notifyChanged() {
    emit changed();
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
