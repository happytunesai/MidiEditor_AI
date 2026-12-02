#include "NativeDevice.h"

#include "NativeRuntime.h"

#include "NativeModels.h"

#include "../AppPaths.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QPair>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QSettings>
#include <QVersionNumber>

#include <algorithm>
#include <atomic>
#include <vector>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dxgi.h>
#endif

namespace NativeDevice {

namespace {

const QString kDeviceKey = QStringLiteral("Generator/native_device");

// The translation context of this unit's texts (a namespace has no tr() of its
// own; Q_DECLARE_TR_FUNCTIONS also tells lupdate the context).
struct Tr {
    Q_DECLARE_TR_FUNCTIONS(NativeDevice)
};

// Subfolders named like versions ("v12.9", "12.4"), newest first.
QStringList versionFolders(const QString &root, const QRegularExpression &pattern) {
    QList<QPair<QVersionNumber, QString>> found;
    for (const QString &name : QDir(root).entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        const QRegularExpressionMatch m = pattern.match(name);
        if (m.hasMatch()) found.append({QVersionNumber::fromString(m.captured(1)), QDir(root).filePath(name)});
    }
    std::sort(found.begin(), found.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
    QStringList out;
    for (const auto &f : found) out << f.second;
    return out;
}

#ifdef Q_OS_WIN
QString nvidiaGpu() {
    IDXGIFactory1 *factory = nullptr;
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), reinterpret_cast<void **>(&factory)))) return QString();
    QString name;
    SIZE_T best = 0;
    for (UINT i = 0;; ++i) {
        // any failure ends the list, not only "no more adapters": nothing is handed out then
        IDXGIAdapter1 *adapter = nullptr;
        if (FAILED(factory->EnumAdapters1(i, &adapter)) || !adapter) break;
        DXGI_ADAPTER_DESC1 desc;
        if (SUCCEEDED(adapter->GetDesc1(&desc)) && desc.VendorId == 0x10DE && desc.DedicatedVideoMemory >= best) {
            best = desc.DedicatedVideoMemory;
            name = QString::fromWCharArray(desc.Description);
        }
        adapter->Release();
    }
    factory->Release();
    return name;
}

// The process's PATH as Windows holds it. The C runtime's 8-bit copy has every
// character outside the ANSI code page replaced, and writing that copy back
// breaks those entries for the loader and for every program started from here.
QString processPath() {
    DWORD size = GetEnvironmentVariableW(L"PATH", nullptr, 0); // with the terminator
    while (size > 0) {
        std::vector<wchar_t> buffer(size);
        const DWORD n = GetEnvironmentVariableW(L"PATH", buffer.data(), size);
        if (n == 0) break;
        if (n < size) return QString::fromWCharArray(buffer.data(), qsizetype(n));
        size = n; // it grew in between: n is the size needed now
    }
    return QString();
}

// Loads the DLL at an absolute path. What it imports is looked for next to it,
// next to the exe and in the system folder only - not in the current directory
// and not on PATH, so nothing of the same name from elsewhere can slip in.
HMODULE loadFrom(const QString &file) {
    const QString native = QDir::toNativeSeparators(file);
    return LoadLibraryExW(reinterpret_cast<LPCWSTR>(native.utf16()), nullptr,
                          LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
}
#endif

CudaStatus runCheck() {
    CudaStatus s;
    // the runtime in use - the one next to the exe or the downloaded one - with the CUDA provider
    s.built = NativeRuntime::hasCudaProvider();
    if (!s.built) {
        const NativeRuntime::Status runtime = NativeRuntime::status();
        if (!NativeRuntime::built()) {
            s.missing << Tr::tr("this build of the editor cannot run models on this PC");
        } else if (runtime.loaded && runtime.loadedKind != NativeRuntime::Kind::Gpu
                   && runtime.installed == NativeRuntime::Kind::Gpu) {
            // downloaded while the processor runtime was already in use: it cannot be swapped
            // in a running editor, and downloading it again would change nothing
            s.missing << Tr::tr("a restart of the editor (the runtime's graphics card support is installed; the "
                            "processor runtime stays in use until then)");
        } else {
            s.missing << Tr::tr("the runtime's graphics card support (\"Models...\" downloads it)");
        }
        return s;
    }
#ifdef Q_OS_WIN
    s.gpu = nvidiaGpu();
    if (s.gpu.isEmpty()) s.missing << Tr::tr("no NVIDIA graphics card");
    const QString exeDir = AppPaths::exeDir();

    QList<QPair<QString, QString>> env;
    const QProcessEnvironment pe = QProcessEnvironment::systemEnvironment();
    for (const QString &k : pe.keys()) env.append({k, pe.value(k)});
    const QString cudnnRoot = QStringLiteral("C:/Program Files/NVIDIA/CUDNN");
    const QStringList folders = candidateFolders(exeDir, env, cudnnRoot);
    QStringList used;
    QList<QPair<QString, QString>> found; // the DLL's name, where it is - in requiredDlls()' order
    for (const QString &dll : requiredDlls()) {
        QString at;
        for (const QString &f : folders) {
            // a relative PATH entry is the current directory under another name:
            // nothing is taken from wherever the editor happened to be started
            if (!isFullPath(f)) continue;
            if (QFileInfo::exists(QDir(f).filePath(dll))) {
                at = QDir::toNativeSeparators(QDir::cleanPath(f));
                break;
            }
        }
        if (at.isEmpty()) {
            s.missing << (dll.startsWith(QLatin1String("cudnn")) ? Tr::tr("cuDNN 9 for CUDA 12 (%1)").arg(dll)
                                                                 : Tr::tr("CUDA 12 runtime (%1)").arg(dll));
        } else {
            found.append({dll, QDir(at).filePath(dll)});
            if (!used.contains(at, Qt::CaseInsensitive)) used << at;
        }
    }
    s.folders = used;
    if (!used.isEmpty()) {
        // CUDA and cuDNN load more of their own libraries by bare name while a
        // model runs (cuDNN's engines, the CUDA compiler): PATH is where Windows
        // looks for those, so the folders go first on it - also when they are
        // on it already further back. Another entry in front of them could hold
        // libraries of the same names (a second cuDNN install), and the DLLs
        // loaded below would then run with another install's parts.
        const QString path = processPath();
        const QString extended = pathWithFolders(path, used);
        if (extended != path) SetEnvironmentVariableW(L"PATH", reinterpret_cast<LPCWSTR>(extended.utf16()));
    }
    HMODULE cudart = nullptr;
    if (s.missing.isEmpty()) {
        // ONNX Runtime's CUDA provider imports these DLLs by name, and an import
        // by name binds to a module of that name already in the process. Loading
        // each one from the folder it was found in - what it needs before it -
        // makes the checked files the ones that run, whatever else is on PATH.
        std::vector<HMODULE> loaded;
        for (const auto &dll : found) {
            const HMODULE handle = loadFrom(dll.second);
            if (!handle) {
                const DWORD code = GetLastError();
                // Not half a set: the ones loaded so far would bind every later import by
                // name, also after the install was repaired, until the editor restarts.
                for (auto it = loaded.rbegin(); it != loaded.rend(); ++it) FreeLibrary(*it);
                cudart = nullptr;
                s.missing << (dll.first.startsWith(QLatin1String("cudnn"))
                                  ? Tr::tr("cuDNN 9 for CUDA 12 (%1 does not load - Windows error %2)")
                                  : Tr::tr("CUDA 12 runtime (%1 does not load - Windows error %2)"))
                                 .arg(dll.first)
                                 .arg(code);
                break;
            }
            loaded.push_back(handle);
            if (dll.first.compare(QLatin1String("cudart64_12.dll"), Qt::CaseInsensitive) == 0) cudart = handle;
        }
    }
    if (s.missing.isEmpty()) {
        // the real test: does the CUDA runtime see a device?
        using IntFn = int(__cdecl *)(int *);
        IntFn count = cudart ? reinterpret_cast<IntFn>(GetProcAddress(cudart, "cudaGetDeviceCount")) : nullptr;
        IntFn driver = cudart ? reinterpret_cast<IntFn>(GetProcAddress(cudart, "cudaDriverGetVersion")) : nullptr;
        IntFn runtime = cudart ? reinterpret_cast<IntFn>(GetProcAddress(cudart, "cudaRuntimeGetVersion")) : nullptr;
        int devices = 0;
        if (!count || count(&devices) != 0 || devices < 1) {
            s.missing << Tr::tr("a CUDA device (the driver does not answer - update the NVIDIA driver)");
        } else {
            if (driver) driver(&s.driverVersion);
            if (runtime) runtime(&s.runtimeVersion);
            if (driverTooOld(s.driverVersion)) {
                s.missing << Tr::tr("a newer NVIDIA driver (it supports CUDA %1, CUDA 12 is needed)")
                                 .arg(versionText(s.driverVersion));
            } else if (s.driverVersion > 0 && s.runtimeVersion > s.driverVersion) {
                // CUDA 12 runtimes run on any CUDA 12 driver: only worth a word, the card is tried
                s.notes << Tr::tr("the driver supports CUDA %1, the runtime is %2 - should the card fail, a newer "
                              "driver helps").arg(versionText(s.driverVersion), versionText(s.runtimeVersion));
            }
        }
    }
#else
    s.missing << Tr::tr("CUDA is only checked on Windows");
#endif
    s.usable = s.missing.isEmpty();
    return s;
}

} // namespace

QString CudaStatus::summary() const {
    if (usable) {
        const QString line = Tr::tr("%1, CUDA %2").arg(gpu, versionText(runtimeVersion > 0 ? runtimeVersion : driverVersion));
        return notes.isEmpty() ? line : line + QStringLiteral(" (") + notes.join(QStringLiteral("; ")) + QLatin1Char(')');
    }
    return Tr::tr("GPU not available - missing: %1").arg(missing.join(QStringLiteral("; ")));
}

namespace {
std::atomic<int> &serialCounter() {
    static std::atomic<int> serial{0};
    return serial;
}
} // namespace

CudaStatus check(bool recheck) {
    static bool done = false;
    static CudaStatus cached;
    if (!done || recheck) {
        cached = runCheck();
        done = true;
        serialCounter().fetch_add(1);
    }
    return cached;
}

int checkSerial() {
    return serialCounter().load();
}

Device preferred() {
    const bool cuda = AppPaths::settings()->value(kDeviceKey).toString() == QLatin1String("cuda");
    return cuda && check().usable ? Device::Cuda : Device::Cpu;
}

void setPreferred(Device device) {
    AppPaths::settings()->setValue(kDeviceKey, device == Device::Cuda ? QStringLiteral("cuda") : QStringLiteral("cpu"));
    NativeModels::instance()->notifyChanged();
}

QString name(Device device) {
    return device == Device::Cuda ? Tr::tr("graphics card (CUDA)") : Tr::tr("processor");
}

QString installHint() {
    return Tr::tr("For the graphics card: an NVIDIA card with a current driver, the CUDA Toolkit 12.x "
              "(developer.nvidia.com/cuda-downloads - version 12, not 13) and cuDNN 9 for CUDA 12 "
              "(developer.nvidia.com/cudnn-downloads); the editor finds them in their install folders.");
}

QStringList requiredDlls() {
    // the order they are loaded in: cuBLAS imports cuBLASLt, so cuBLASLt comes first
    return {QStringLiteral("cudart64_12.dll"), QStringLiteral("cublasLt64_12.dll"), QStringLiteral("cublas64_12.dll"),
            QStringLiteral("cufft64_11.dll"), QStringLiteral("cudnn64_9.dll")};
}

bool isFullPath(const QString &folder) {
    // QDir::isAbsolutePath() is not the test: it also accepts "C:folder" and
    // "\folder", which Windows completes from the current directory
    const auto separator = [&folder](qsizetype i) {
        return folder.at(i) == QLatin1Char('/') || folder.at(i) == QLatin1Char('\\');
    };
    if (folder.size() < 3) return false;
    if (separator(0)) return separator(1); // a share
    return folder.at(0).isLetter() && folder.at(1) == QLatin1Char(':') && separator(2);
}

QString pathWithFolders(const QString &path, const QStringList &folders) {
    const auto same = [](const QString &a, const QString &b) {
        return QDir::cleanPath(a).compare(QDir::cleanPath(b), Qt::CaseInsensitive) == 0;
    };
    QStringList front; // each folder once
    for (const QString &folder : folders) {
        if (folder.isEmpty()) continue;
        bool listed = false;
        for (const QString &f : front) listed = listed || same(f, folder);
        if (!listed) front << folder;
    }
    if (front.isEmpty()) return path;
    // Being on PATH somewhere is not enough: a library loaded by name comes
    // from the first entry that has it, and an entry further up may hold one
    // of the same name. Only when the folders lead PATH already, in this
    // order, is there nothing to do - so a repeated check adds nothing.
    const QStringList entries = path.split(QLatin1Char(';'));
    bool leading = entries.size() >= front.size();
    for (qsizetype i = 0; leading && i < front.size(); ++i) leading = same(entries.at(i), front.at(i));
    if (leading) return path;
    // what is on PATH already stays as it is, character for character (a
    // folder that is on it further back simply appears twice)
    const QString added = front.join(QLatin1Char(';'));
    return path.isEmpty() ? added : added + QLatin1Char(';') + path;
}

QStringList candidateFolders(const QString &exeDir, const QList<QPair<QString, QString>> &env,
                             const QString &cudnnRoot) {
    QStringList out;
    auto add = [&out](const QString &dir) {
        if (dir.isEmpty()) return;
        const QString clean = QDir::cleanPath(dir);
        for (const QString &o : out)
            if (o.compare(clean, Qt::CaseInsensitive) == 0) return;
        out << clean;
    };
    add(exeDir);
    // CUDA 12 toolkits, newest first (CUDA_PATH_V12_9 before CUDA_PATH_V12_4)
    QList<QPair<QVersionNumber, QString>> toolkits;
    QString cudaPath, path;
    static const QRegularExpression v12(QStringLiteral("^CUDA_PATH_V12_(\\d+)$"), QRegularExpression::CaseInsensitiveOption);
    for (const auto &kv : env) {
        const QRegularExpressionMatch m = v12.match(kv.first);
        if (m.hasMatch()) toolkits.append({QVersionNumber(12, m.captured(1).toInt()), kv.second});
        if (kv.first.compare(QLatin1String("CUDA_PATH"), Qt::CaseInsensitive) == 0) cudaPath = kv.second;
        if (kv.first.compare(QLatin1String("PATH"), Qt::CaseInsensitive) == 0) path = kv.second;
    }
    std::sort(toolkits.begin(), toolkits.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
    for (const auto &t : toolkits) add(QDir(t.second).filePath(QStringLiteral("bin")));
    static const QRegularExpression cuda12(QStringLiteral("[\\\\/]v12\\.\\d+[\\\\/]?$"), QRegularExpression::CaseInsensitiveOption);
    if (cuda12.match(cudaPath).hasMatch()) add(QDir(cudaPath).filePath(QStringLiteral("bin")));
    // cuDNN 9's installer: <root>/v9.x/bin/12.y
    static const QRegularExpression cudnnVersion(QStringLiteral("^v(9(?:\\.\\d+)*)$"));
    static const QRegularExpression cudaVersion(QStringLiteral("^(12(?:\\.\\d+)*)$"));
    for (const QString &cudnn : versionFolders(cudnnRoot, cudnnVersion)) {
        const QString bin = QDir(cudnn).filePath(QStringLiteral("bin"));
        for (const QString &sub : versionFolders(bin, cudaVersion)) add(sub);
        add(bin);
    }
    for (const QString &p : path.split(QLatin1Char(';'), Qt::SkipEmptyParts)) add(p);
    return out;
}

QString versionText(int cudaVersion) {
    if (cudaVersion <= 0) return QStringLiteral("?");
    return QStringLiteral("%1.%2").arg(cudaVersion / 1000).arg((cudaVersion % 1000) / 10);
}

bool driverTooOld(int driverVersion) {
    return driverVersion > 0 && driverVersion < 12000;
}

} // namespace NativeDevice
