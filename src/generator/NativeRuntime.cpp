#include "NativeRuntime.h"

#include "../AppPaths.h"

#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QMutex>
#include <QMutexLocker>
#include <QThread>

#include <vector>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

#if defined(Q_OS_WIN) && defined(MIDIEDITOR_NATIVE_GENERATOR)
// only the C API's entry point: whether a DLL in the process offers the API version this build needs
#include <onnxruntime_c_api.h>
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

// gMutex guards the state below and is held only for a moment, so the window's questions
// (status(), installed()) never wait. gLoadMutex keeps two loads apart - a load hashes up
// to 290 MB, and nothing else waits for it.
// Never destroyed (made once, left at the end): a load that is still hashing when the editor
// quits goes on on its worker thread while the static objects are torn down.
QMutex &gMutex = *new QMutex;
QMutex &gLoadMutex = *new QMutex;
bool gLoaded = false;
Kind gLoadedKind = Kind::None;
QString &gLoadedFolder = *new QString;

/** One file of a package as it is on the disk now. */
struct Stamp {
    QString name;
    qint64 size = -1;     ///< -1 = missing
    qint64 changed = 0;   ///< last change, ms since the epoch
    bool operator==(const Stamp &o) const { return name == o.name && size == o.size && changed == o.changed; }
};

struct Damage {
    QList<Stamp> stamps;
    UiText why;
};
QHash<QString, Damage> &gDamaged = *new QHash<QString, Damage>;   // by folder key (guarded by gMutex); never destroyed

QString kindName(Kind kind) {
    return kind == Kind::Gpu ? QStringLiteral("gpu") : QStringLiteral("cpu");
}

QString folderKey(const QString &folder) {
    const QString clean = QDir::cleanPath(QDir(folder).absolutePath());
#ifdef Q_OS_WIN
    return clean.toLower();
#else
    return clean;
#endif
}

/** The files of \a package that are loaded, as they are in \a folder now. */
QList<Stamp> stampsOf(const Package &package, const QString &folder) {
    QList<Stamp> out;
    const QDir d(folder);
    for (const File &f : package.files) {
        if (f.notice) continue;
        const QFileInfo info(d.filePath(f.name));
        Stamp s;
        s.name = f.name;
        if (info.isFile()) {
            s.size = info.size();
            s.changed = info.lastModified().toMSecsSinceEpoch();
        }
        out << s;
    }
    return out;
}

#if defined(Q_OS_WIN) && defined(MIDIEDITOR_NATIVE_GENERATOR)
/** Empty when \a module offers the ONNX Runtime API this build is made for; else why not
 *  (a short reason the load messages quote). Asked through the module's own export, not
 *  through the delay-load stub - an older runtime answers nullptr for a newer API version,
 *  and the C++ API would use that pointer without a look. */
UiText apiProblem(HMODULE module) {
    using GetApiBaseFn = const OrtApiBase *(ORT_API_CALL *)(void);
    const auto getApiBase = reinterpret_cast<GetApiBaseFn>(GetProcAddress(module, "OrtGetApiBase"));
    //: why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; "it" is the DLL
    if (!getApiBase) return UiText::translate("NativeRuntime", "it is not ONNX Runtime");
    const OrtApiBase *base = getApiBase();
    //: why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; "it" is the DLL
    if (!base || !base->GetApi) return UiText::translate("NativeRuntime", "it does not answer");
    if (!base->GetApi(ORT_API_VERSION)) {
        const char *theirs = base->GetVersionString ? base->GetVersionString() : nullptr;
        //: why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; %1 its version, %2 the one needed
        return UiText::translate("NativeRuntime", "it is version %1, the editor needs %2")
            .arg(theirs ? QString::fromUtf8(theirs) : QStringLiteral("?"))
            .arg(version());
    }
    return UiText();
}
#endif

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
 *  complete and has not failed its check as it is now; the one next to the
 *  exe is taken as it is. */
QStringList foldersOnDisk(const QString &exeDir) {
    QStringList out;
    for (const QString &folder : runtimeFolders(candidateFolders(exeDir, root(), version()))) {
        if (folder == exeDir) {
            out << folder;
            continue;
        }
        const Package p = package(kindIn(folder));
        if (isComplete(p, folder) && knownDamage(p, folder).isEmpty()) out << folder;
    }
    return out;
}

} // namespace

void rememberDamaged(const Package &package, const QString &folder, const UiText &why) {
    const QList<Stamp> stamps = stampsOf(package, folder);   // file checks outside the lock
    QMutexLocker lock(&gMutex);
    gDamaged.insert(folderKey(folder), Damage{stamps, why});
}

UiText knownDamage(const Package &package, const QString &folder) {
    const QString key = folderKey(folder);
    Damage damage;
    {
        QMutexLocker lock(&gMutex);
        const auto it = gDamaged.constFind(key);
        if (it == gDamaged.constEnd()) return UiText();
        damage = it.value();
    }
    // a file that changed since (a new download, a repair) is looked at again when it is loaded
    if (stampsOf(package, folder) != damage.stamps) return UiText();
    return damage.why;
}

UiText verify(const Package &package, const QString &folder) {
    //: why a downloaded runtime failed its check - quoted in parentheses: there is no list of files to check it against
    if (!package.isValid()) return UiText::translate("NativeRuntime", "no package");
    const QDir d(folder);
    for (const File &f : package.files) {
        // only what is loaded decides: a text that is missing or was edited is no reason to refuse the runtime
        if (f.notice) continue;
        const QFileInfo info(d.filePath(f.name));
        //: why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name
        if (!info.isFile()) return UiText::translate("NativeRuntime", "%1 is missing").arg(f.name);
        //: why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name
        if (info.size() != f.bytes) return UiText::translate("NativeRuntime", "%1 has the wrong size").arg(f.name);
        if (sha256Of(info.filePath()) != f.sha256) {
            //: why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name
            return UiText::translate("NativeRuntime", "%1 is not the expected file").arg(f.name);
        }
    }
    return UiText();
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
    // a downloaded package that failed its check: named, so the model manager offers it again
    for (const Kind kind : {Kind::Gpu, Kind::Cpu}) {
        const QString folder = folderOf(kind);
        const UiText why = knownDamage(package(kind), folder);
        if (why.isEmpty()) continue;
        s.damagedKind = kind;
        s.damagedFolder = folder;
        s.damagedWhy = why;
        break;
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
        // what MSVC's std::bad_alloc::what() says, passed through by the runtime
        // for an allocation outside its memory pool
        "bad allocation",
    };
    const QString text = raw.toLower();
    for (const char *sign : kSigns)
        if (text.contains(QLatin1String(sign))) return true;
    return false;
}

UiText memoryHint(bool gpu) {
    if (!gpu) return UiText::translate("NativeRuntime", "Close other programs, or choose a smaller model.");
    // The places named are the widgets' own texts (same context, source and comment as
    // there): a language names them exactly as its interface shows them.
    //: %1 the resource monitor's tab, %2 its button that releases the models, %3 > %4 > %5 the settings page and section of the device
    return UiText::translate("NativeRuntime", "Close what else uses the graphics card - a game, a video or stream, another "
                                              "model or another MidiEditor AI window (the %1 tab shows who holds video "
                                              "memory; %2 there releases what a window holds) - or run on the processor "
                                              "(%3 > %4 > %5).")
        .arg(UiText::translate("MainWindow", "Monitor", "tab name: the resource monitor"))
        .arg(UiText::translate("ResourceMonitorWidget", "Free Model Memory"))
        .arg(UiText::translate("MainWindow", "Settings"))
        .arg(UiText::translate("MidiModelsSettingsWidget", "MIDI Models"))
        .arg(UiText::translate("MidiModelsSettingsWidget", "Device"));
}

int physicalCores() {
    static const int cores = []() {
#ifdef Q_OS_WIN
        DWORD length = 0;
        GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &length);
        if (length > 0) {
            std::vector<char> buffer(length);
            if (GetLogicalProcessorInformationEx(
                    RelationProcessorCore, reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buffer.data()),
                    &length)) {
                int count = 0;
                for (DWORD at = 0; at + sizeof(DWORD) * 2 <= length;) {
                    const auto *entry =
                        reinterpret_cast<const SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX *>(buffer.data() + at);
                    if (entry->Relationship == RelationProcessorCore) ++count;
                    if (entry->Size == 0) break;
                    at += entry->Size;
                }
                if (count > 0) return count;
            }
        }
#endif
        // elsewhere (or when Windows does not say): the logical processors
        return qMax(1, QThread::idealThreadCount());
    }();
    return cores;
}

UiText runError(Run what, const QString &raw, bool gpu) {
    if (!isOutOfMemory(raw)) {
        // %1 below: the runtime's own words
        switch (what) {
        case Run::Generation:
            return UiText::translate("NativeRuntime", "Generation failed: %1").arg(raw);
        case Run::Repitching:
            return UiText::translate("NativeRuntime", "Re-pitching failed: %1").arg(raw);
        case Run::Transcription:
            return UiText::translate("NativeRuntime", "Transcription failed: %1").arg(raw);
        case Run::TempoDetection:
            return UiText::translate("NativeRuntime", "Tempo detection failed: %1").arg(raw);
        case Run::Loading:
            break;
        }
        return UiText::translate("NativeRuntime", "Loading the model failed: %1").arg(raw);
    }
    // the runtime's own words stay at the end, shortened, for whoever has to look into it
    QString detail = raw.section(QLatin1Char('\n'), 0, 0).trimmed();
    if (detail.size() > 160) detail = detail.left(157) + QStringLiteral("...");
    // %1 below: what to do (memoryHint(), a whole sentence), %2 the runtime's first line
    UiText text;
    switch (what) {
    case Run::Generation:
        text = gpu ? UiText::translate("NativeRuntime", "Generation stopped: the graphics card ran out of memory. %1 "
                                                        "(ONNX Runtime: %2)")
                   : UiText::translate("NativeRuntime", "Generation stopped: there is not enough free memory. %1 "
                                                        "(ONNX Runtime: %2)");
        break;
    case Run::Repitching:
        text = gpu ? UiText::translate("NativeRuntime", "Re-pitching stopped: the graphics card ran out of memory. %1 "
                                                        "(ONNX Runtime: %2)")
                   : UiText::translate("NativeRuntime", "Re-pitching stopped: there is not enough free memory. %1 "
                                                        "(ONNX Runtime: %2)");
        break;
    case Run::Transcription:
        text = gpu ? UiText::translate("NativeRuntime", "Transcription stopped: the graphics card ran out of memory. %1 "
                                                        "(ONNX Runtime: %2)")
                   : UiText::translate("NativeRuntime", "Transcription stopped: there is not enough free memory. %1 "
                                                        "(ONNX Runtime: %2)");
        break;
    case Run::TempoDetection:
        text = gpu ? UiText::translate("NativeRuntime", "Tempo detection stopped: the graphics card ran out of memory. "
                                                        "%1 (ONNX Runtime: %2)")
                   : UiText::translate("NativeRuntime", "Tempo detection stopped: there is not enough free memory. %1 "
                                                        "(ONNX Runtime: %2)");
        break;
    case Run::Loading:
        text = gpu ? UiText::translate("NativeRuntime", "Loading the model stopped: the graphics card ran out of "
                                                        "memory. %1 (ONNX Runtime: %2)")
                   : UiText::translate("NativeRuntime", "Loading the model stopped: there is not enough free memory. "
                                                        "%1 (ONNX Runtime: %2)");
        break;
    }
    return text.arg(memoryHint(gpu)).arg(detail);
}

bool ensureLoaded(UiText *error) {
    if (!built()) {
        if (error) *error = UiText::translate("NativeRuntime", "This build has no ONNX Runtime - models on this PC are not available.");
        return false;
    }
    {
        QMutexLocker state(&gMutex);
        if (gLoaded) return true;
    }
    // One load at a time. The state lock is not held while a package is hashed, so the
    // window's status questions get their answer meanwhile instead of waiting for it.
    QMutexLocker loading(&gLoadMutex);
    {
        QMutexLocker state(&gMutex);
        if (gLoaded) return true;   // another thread loaded it meanwhile
    }
#ifdef Q_OS_WIN
    // already in the process: a build that links it the ordinary way (the tests) - or a DLL
    // of that name some other component brought in, which may be far older
    if (HMODULE module = GetModuleHandleW(L"onnxruntime.dll")) {
        wchar_t path[MAX_PATH * 4] = {0};
        const DWORD n = GetModuleFileNameW(module, path, DWORD(sizeof(path) / sizeof(path[0])));
        const QString folder = n > 0 ? QFileInfo(QString::fromWCharArray(path, int(n))).absolutePath() : QString();
#ifdef MIDIEDITOR_NATIVE_GENERATOR
        const UiText bad = apiProblem(module);
        if (!bad.isEmpty()) {
            // it cannot be taken out of the process again: only a restart helps
            if (error) {
                //: %1 a folder, %2 why that DLL cannot be used ("it is version 1.17.0, the editor needs 1.24.4")
                *error = UiText::translate("NativeRuntime", "Another ONNX Runtime is already loaded in the editor (%1): "
                                                            "%2. Restart the editor - if this comes back, remove that "
                                                            "onnxruntime.dll or the program that puts it into other "
                                                            "programs.")
                             .arg(QDir::toNativeSeparators(folder))
                             .arg(bad);
            }
            return false;
        }
#endif
        QMutexLocker state(&gMutex);
        gLoadedFolder = folder;
        gLoadedKind = kindIn(gLoadedFolder) == Kind::Gpu ? Kind::Gpu : Kind::Cpu;
        gLoaded = true;
        return true;
    }
    const QString exeDir = QDir::cleanPath(AppPaths::exeDir());
    // why the last runtime tried did not load: the whole message (a sentence per case, the
    // reason a value in it)
    UiText why;
    const auto damaged = [](const QString &folder, const UiText &bad) {
        //: %1 a folder, %2 why its files failed the check ("onnxruntime.dll is missing")
        return UiText::translate("NativeRuntime", "The runtime for models on this PC could not be loaded: the runtime "
                                                  "in %1 is not usable (%2). \"Models...\" downloads it again.")
            .arg(QDir::toNativeSeparators(folder))
            .arg(bad);
    };
    for (const QString &folder : foldersOnDisk(exeDir)) {
        const Kind kind = kindIn(folder);
        // a downloaded runtime is loaded only as the file it was published as
        if (folder != exeDir) {
            const UiText bad = verify(package(kind), folder);
            if (!bad.isEmpty()) {
                // remembered: the model manager offers it again instead of calling it installed
                rememberDamaged(package(kind), folder, bad);
                why = damaged(folder, bad);
                continue;
            }
        }
        const QString dll = QDir::toNativeSeparators(QDir(folder).filePath(kDll));
        // the altered search path: its helper DLLs come from its own folder
        HMODULE module =
            LoadLibraryExW(reinterpret_cast<const wchar_t *>(dll.utf16()), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
        if (!module) {
            //: %1 the DLL's path, %2 the number of the Windows error
            why = UiText::translate("NativeRuntime", "The runtime for models on this PC could not be loaded: %1 does "
                                                     "not load (Windows error %2). \"Models...\" downloads it again.")
                      .arg(dll)
                      .arg(qulonglong(GetLastError()));
            continue;
        }
#ifdef MIDIEDITOR_NATIVE_GENERATOR
        // the DLL next to the exe is not checked against a hash: it may be any version
        const UiText bad = apiProblem(module);
        if (!bad.isEmpty()) {
            FreeLibrary(module);
            //: %1 the DLL's path, %2 why it cannot be used ("it is version 1.17.0, the editor needs 1.24.4")
            why = UiText::translate("NativeRuntime", "The runtime for models on this PC could not be loaded: %1 is not "
                                                     "usable (%2). \"Models...\" downloads it again.")
                      .arg(dll)
                      .arg(bad);
            continue;
        }
#endif
        QMutexLocker state(&gMutex);
        gLoaded = true;
        gLoadedKind = kind;
        gLoadedFolder = folder;
        return true;
    }
    if (why.isEmpty()) {
        // a package that failed its check at an earlier try is not tried again until its files change
        for (const Kind kind : {Kind::Gpu, Kind::Cpu}) {
            const UiText bad = knownDamage(package(kind), folderOf(kind));
            if (bad.isEmpty()) continue;
            why = damaged(folderOf(kind), bad);
            break;
        }
    }
    if (error) {
        *error = why.isEmpty() ? UiText::translate("NativeRuntime", "The runtime for models on this PC is not installed "
                                                                    "- \"Models...\" downloads it.")
                               : why;
    }
    return false;
#else
    // elsewhere the runtime is linked the ordinary way
    QMutexLocker state(&gMutex);
    gLoaded = true;
    gLoadedKind = Kind::Cpu;
    return true;
#endif
}

} // namespace NativeRuntime
