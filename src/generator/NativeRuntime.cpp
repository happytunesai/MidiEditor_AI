#include "NativeRuntime.h"

#include "../AppPaths.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QMutexLocker>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

#ifndef MIDIEDITOR_ORT_VERSION
#define MIDIEDITOR_ORT_VERSION ""
#endif

namespace NativeRuntime {

namespace {

const QString kDll = QStringLiteral("onnxruntime.dll");
const QString kShared = QStringLiteral("onnxruntime_providers_shared.dll");
const QString kCuda = QStringLiteral("onnxruntime_providers_cuda.dll");

// The files of Microsoft's packages as they are (Microsoft.ML.OnnxRuntime and
// Microsoft.ML.OnnxRuntime.Gpu.Windows, runtimes/win-x64/native), per version
// the editor can be built against. The hash is what makes a download safe to
// load: a file that differs is not used.
// Each package's license and third-party notices (the files LICENSE and
// ThirdPartyNotices.txt at the top of the package) are hosted and installed
// with it: the binaries are passed on under the MIT license, which asks for
// its text to go with every copy.
// The build reads this table: CMakeLists.txt stops a build without the DLLs
// next to the exe when the ONNX Runtime version it is built against has no
// row starting {"<version>", Kind::Cpu, here - keep that form.
struct Hosted {
    const char *version;
    Kind kind;
    const char *asset;
    const char *name;
    qint64 bytes;
    const char *sha256;
    bool notice = false;   // a license text: fetched with the package, not needed to run
};
const Hosted kHosted[] = {
    {"1.24.4", Kind::Cpu, "cpu-onnxruntime.dll", "onnxruntime.dll", 14203464,
     "b95efb2113b603bbbf3f191061c5516a871ed546893c820e4f3b7b6c358dbf2a"},
    {"1.24.4", Kind::Cpu, "cpu-onnxruntime_providers_shared.dll", "onnxruntime_providers_shared.dll", 22088,
     "f2540b89707b47895c2a732bfd04e34a695c580d22301ef44c0f01f09b001673"},
    {"1.24.4", Kind::Cpu, "cpu-LICENSE.txt", "LICENSE.txt", 1094,
     "c250d6278f0b47a6439fb7592b08b58a55eb9f535aa49a1db63211c3f982b674", true},
    {"1.24.4", Kind::Cpu, "cpu-ThirdPartyNotices.txt", "ThirdPartyNotices.txt", 331175,
     "fb0af774b4d7cffc5b9d046f2aaeade2f37df2f80abf8033c95dfffcc77a8866", true},
    {"1.24.4", Kind::Gpu, "gpu-onnxruntime.dll", "onnxruntime.dll", 14430752,
     "3b46571d12a9567791a42a2b2967a79c4e2e957aacdba09a2ddb4fb391707baa"},
    {"1.24.4", Kind::Gpu, "gpu-onnxruntime_providers_shared.dll", "onnxruntime_providers_shared.dll", 22040,
     "1bcbad19d14bc8395c1422c752e9e4cdd79e316e2582cdcd767bb8f500cdae99"},
    {"1.24.4", Kind::Gpu, "gpu-onnxruntime_providers_cuda.dll", "onnxruntime_providers_cuda.dll", 275606552,
     "ce1c698cae708fd4ed9ab36eddf256213df40779d0806d20f32132c5d422da72"},
    {"1.24.4", Kind::Gpu, "gpu-LICENSE.txt", "LICENSE.txt", 1094,
     "c250d6278f0b47a6439fb7592b08b58a55eb9f535aa49a1db63211c3f982b674", true},
    {"1.24.4", Kind::Gpu, "gpu-ThirdPartyNotices.txt", "ThirdPartyNotices.txt", 331175,
     "fb0af774b4d7cffc5b9d046f2aaeade2f37df2f80abf8033c95dfffcc77a8866", true},
};

// Where each version's files are hosted: the Hugging Face repo
// happytunesai/onnxruntime-windows, one folder per version, read at the commit that
// added them - an address whose content cannot change afterwards (the hashes above
// would refuse a changed file anyway). A new version: upload its folder, put the
// commit here. scripts/check_runtime_assets.ps1 reads this table - keep the form.
struct HostedCommit {
    const char *version;
    const char *commit;
};
const HostedCommit kHostedCommits[] = {
    {"1.24.4", "5c0fe02db118f37cfc15ca451893c4b98e2d420c"},
};

QMutex gMutex;
bool gLoaded = false;
Kind gLoadedKind = Kind::None;
QString gLoadedFolder;

QString kindName(Kind kind) {
    return kind == Kind::Gpu ? QStringLiteral("gpu") : QStringLiteral("cpu");
}

} // namespace

qint64 Package::bytes() const {
    qint64 sum = 0;
    for (const File &f : files) sum += f.bytes;
    return sum;
}

bool built() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return true;
#else
    return false;
#endif
}

QString version() {
    return QString::fromLatin1(MIDIEDITOR_ORT_VERSION);
}

Package package(Kind kind) {
    Package p;
    if (kind == Kind::None) return p;
    const QString v = version();
    for (const Hosted &h : kHosted) {
        if (h.kind != kind || v != QLatin1String(h.version)) continue;
        p.files << File{QString::fromLatin1(h.asset), QString::fromLatin1(h.name), h.bytes, QByteArray(h.sha256),
                        h.notice};
    }
    if (!p.files.isEmpty() && !baseUrl().isEmpty()) {
        p.kind = kind;
        p.version = v;
    } else {
        p.files.clear(); // files without a place they are hosted at cannot be downloaded
    }
    return p;
}

QString baseUrl() {
    const QString v = version();
    for (const HostedCommit &h : kHostedCommits) {
        if (v == QLatin1String(h.version)) {
            return QStringLiteral("https://huggingface.co/happytunesai/onnxruntime-windows/resolve/%1/%2/")
                .arg(QLatin1String(h.commit), v);
        }
    }
    return QString(); // not hosted: package() is not valid either
}

QString fileUrl(const File &file) {
    return baseUrl() + file.asset;
}

QString root() {
    return QDir(AppPaths::dataDir()).filePath(QStringLiteral("runtime"));
}

QString folderOf(Kind kind) {
    return QDir(root()).filePath(QStringLiteral("onnxruntime-%1-%2").arg(version(), kindName(kind)));
}

QStringList candidateFolders(const QString &exeDir, const QString &rootDir, const QString &v) {
    QStringList out;
    if (!exeDir.isEmpty()) out << QDir::cleanPath(exeDir);
    if (!rootDir.isEmpty() && !v.isEmpty()) {
        out << QDir(rootDir).filePath(QStringLiteral("onnxruntime-%1-gpu").arg(v));
        out << QDir(rootDir).filePath(QStringLiteral("onnxruntime-%1-cpu").arg(v));
    }
    return out;
}

Kind kindIn(const QString &folder) {
    if (folder.trimmed().isEmpty()) return Kind::None;
    const QDir d(folder);
    if (!QFileInfo(d.filePath(kDll)).isFile()) return Kind::None;
    return QFileInfo(d.filePath(kCuda)).isFile() ? Kind::Gpu : Kind::Cpu;
}

QStringList runtimeFolders(const QStringList &candidates) {
    QStringList gpu, cpu;
    for (const QString &folder : candidates) {
        const Kind kind = kindIn(folder);
        if (kind == Kind::Gpu) gpu << folder;
        else if (kind == Kind::Cpu) cpu << folder;
    }
    return gpu + cpu;
}

QByteArray sha256Of(const QString &path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return QByteArray();
    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!hash.addData(&f)) return QByteArray();
    return hash.result().toHex();
}

bool isComplete(const Package &package, const QString &folder) {
    if (!package.isValid()) return false;
    const QDir d(folder);
    for (const File &f : package.files) {
        if (f.notice) continue;   // a runtime without its license texts still runs
        const QFileInfo info(d.filePath(f.name));
        if (!info.isFile() || info.size() != f.bytes) return false;
    }
    return true;
}

namespace {

/** The runtimes on disk, best first. A downloaded one counts only when it is
 *  complete; the one next to the exe is taken as it is. */
QStringList foldersOnDisk(const QString &exeDir) {
    QStringList out;
    for (const QString &folder : runtimeFolders(candidateFolders(exeDir, root(), version()))) {
        if (folder == exeDir || isComplete(package(kindIn(folder)), folder)) out << folder;
    }
    return out;
}

} // namespace

QString verify(const Package &package, const QString &folder) {
    if (!package.isValid()) return QStringLiteral("no package");
    const QDir d(folder);
    for (const File &f : package.files) {
        // only what is loaded decides: a text that is missing or was edited is no reason to refuse the runtime
        if (f.notice) continue;
        const QFileInfo info(d.filePath(f.name));
        if (!info.isFile()) return QStringLiteral("%1 is missing").arg(f.name);
        if (info.size() != f.bytes) return QStringLiteral("%1 has the wrong size").arg(f.name);
        if (sha256Of(info.filePath()) != f.sha256) return QStringLiteral("%1 is not the expected file").arg(f.name);
    }
    return QString();
}

Status status() {
    Status s;
    s.built = built();
    {
        QMutexLocker lock(&gMutex);
        s.loaded = gLoaded;
        s.loadedKind = gLoadedKind;
        s.loadedFolder = gLoadedFolder;
    }
    if (!s.built) return s;
    const QString exeDir = QDir::cleanPath(AppPaths::exeDir());
    const QStringList folders = foldersOnDisk(exeDir);
    if (!folders.isEmpty()) {
        s.folder = folders.first();
        s.installed = kindIn(s.folder);
        s.bundled = s.folder == exeDir;
    }
    return s;
}

bool installed() {
    const Status s = status();
    return s.loaded || s.installed != Kind::None;
}

bool hasCudaProvider() {
    const Status s = status();
    if (s.loaded) return s.loadedKind == Kind::Gpu;
    return s.installed == Kind::Gpu;
}

bool isOutOfMemory(const QString &raw) {
    static const char *const kSigns[] = {
        "out of memory", "failed to allocate", "alloc_failed", "cudaerrormemoryallocation",
        "bad_alloc", "not enough memory", "allocation failed", "memory allocation",
    };
    const QString text = raw.toLower();
    for (const char *sign : kSigns)
        if (text.contains(QLatin1String(sign))) return true;
    return false;
}

QString memoryHint(bool gpu) {
    return gpu ? QStringLiteral("Close what else uses the graphics card - a game, a video or stream, another model "
                                "(the Monitor tab shows who holds video memory) - or run on the processor (Settings > "
                                "MIDI Models > Device).")
               : QStringLiteral("Close other programs, or choose a smaller model.");
}

QString runError(const QString &what, const QString &raw, bool gpu) {
    if (!isOutOfMemory(raw)) return QStringLiteral("%1 failed: %2").arg(what, raw);
    // the runtime's own words stay at the end, shortened, for whoever has to look into it
    QString detail = raw.section(QLatin1Char('\n'), 0, 0).trimmed();
    if (detail.size() > 160) detail = detail.left(157) + QStringLiteral("...");
    return QStringLiteral("%1 stopped: %2 %3 (ONNX Runtime: %4)")
        .arg(what,
             gpu ? QStringLiteral("the graphics card ran out of memory.")
                 : QStringLiteral("there is not enough free memory."),
             memoryHint(gpu), detail);
}

bool ensureLoaded(QString *error) {
    if (!built()) {
        if (error) *error = QStringLiteral("This build has no ONNX Runtime - models on this PC are not available.");
        return false;
    }
    QMutexLocker lock(&gMutex);
    if (gLoaded) return true;
#ifdef Q_OS_WIN
    // already in the process: a build that links it the ordinary way (the tests)
    if (HMODULE module = GetModuleHandleW(L"onnxruntime.dll")) {
        wchar_t path[MAX_PATH * 4] = {0};
        const DWORD n = GetModuleFileNameW(module, path, DWORD(sizeof(path) / sizeof(path[0])));
        gLoadedFolder = n > 0 ? QFileInfo(QString::fromWCharArray(path, int(n))).absolutePath() : QString();
        gLoadedKind = kindIn(gLoadedFolder) == Kind::Gpu ? Kind::Gpu : Kind::Cpu;
        gLoaded = true;
        return true;
    }
    const QString exeDir = QDir::cleanPath(AppPaths::exeDir());
    QString why;
    for (const QString &folder : foldersOnDisk(exeDir)) {
        const Kind kind = kindIn(folder);
        // a downloaded runtime is loaded only as the file it was published as
        if (folder != exeDir) {
            const QString bad = verify(package(kind), folder);
            if (!bad.isEmpty()) {
                why = QStringLiteral("the runtime in %1 is not usable (%2)").arg(QDir::toNativeSeparators(folder), bad);
                continue;
            }
        }
        const QString dll = QDir::toNativeSeparators(QDir(folder).filePath(kDll));
        // the altered search path: its helper DLLs come from its own folder
        if (LoadLibraryExW(reinterpret_cast<const wchar_t *>(dll.utf16()), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH)) {
            gLoaded = true;
            gLoadedKind = kind;
            gLoadedFolder = folder;
            return true;
        }
        why = QStringLiteral("%1 does not load (Windows error %2)").arg(dll).arg(GetLastError());
    }
    if (error) {
        *error = why.isEmpty() ? QStringLiteral("The runtime for models on this PC is not installed - \"Models...\" "
                                                "downloads it.")
                               : QStringLiteral("The runtime for models on this PC could not be loaded: %1. "
                                                "\"Models...\" downloads it again.").arg(why);
    }
    return false;
#else
    // elsewhere the runtime is linked the ordinary way
    gLoaded = true;
    gLoadedKind = Kind::Cpu;
    return true;
#endif
}

} // namespace NativeRuntime
