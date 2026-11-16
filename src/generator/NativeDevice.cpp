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

QString tr(const char *text) {
    return QCoreApplication::translate("NativeDevice", text);
}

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
    IDXGIAdapter1 *adapter = nullptr;
    for (UINT i = 0; factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; ++i) {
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
#endif

CudaStatus runCheck() {
    CudaStatus s;
    // the runtime in use - the one next to the exe or the downloaded one - with the CUDA provider
    s.built = NativeRuntime::hasCudaProvider();
    if (!s.built) {
        s.missing << (NativeRuntime::built()
                          ? tr("the runtime's graphics card support (\"Models...\" downloads it)")
                          : tr("this build of the editor cannot run models on this PC"));
        return s;
    }
#ifdef Q_OS_WIN
    s.gpu = nvidiaGpu();
    if (s.gpu.isEmpty()) s.missing << tr("no NVIDIA graphics card");
    const QString exeDir = AppPaths::exeDir();

    QList<QPair<QString, QString>> env;
    const QProcessEnvironment pe = QProcessEnvironment::systemEnvironment();
    for (const QString &k : pe.keys()) env.append({k, pe.value(k)});
    const QString cudnnRoot = QStringLiteral("C:/Program Files/NVIDIA/CUDNN");
    const QStringList folders = candidateFolders(exeDir, env, cudnnRoot);
    QStringList used;
    for (const QString &dll : requiredDlls()) {
        QString at;
        for (const QString &f : folders) {
            if (QFileInfo::exists(QDir(f).filePath(dll))) {
                at = QDir::toNativeSeparators(QDir::cleanPath(f));
                break;
            }
        }
        if (at.isEmpty()) {
            s.missing << (dll.startsWith(QLatin1String("cudnn")) ? tr("cuDNN 9 for CUDA 12 (%1)").arg(dll)
                                                                 : tr("CUDA 12 runtime (%1)").arg(dll));
        } else if (!used.contains(at, Qt::CaseInsensitive)) {
            used << at;
        }
    }
    s.folders = used;
    if (!used.isEmpty()) {
        // ONNX Runtime loads the CUDA DLLs by name: put their folders first on PATH
        QStringList path = QString::fromLocal8Bit(qgetenv("PATH")).split(QLatin1Char(';'), Qt::SkipEmptyParts);
        QStringList front;
        for (const QString &f : used) {
            bool present = false;
            for (const QString &p : path) present = present || QDir::cleanPath(p).compare(QDir::cleanPath(f), Qt::CaseInsensitive) == 0;
            if (!present) front << f;
        }
        if (!front.isEmpty()) qputenv("PATH", (front + path).join(QLatin1Char(';')).toLocal8Bit());
    }
    if (s.missing.isEmpty()) {
        // the real test: does the CUDA runtime see a device?
        HMODULE cudart = LoadLibraryW(reinterpret_cast<LPCWSTR>(QDir(used.value(0)).filePath(QStringLiteral("cudart64_12.dll")).utf16()));
        if (!cudart) cudart = LoadLibraryW(L"cudart64_12.dll");
        using IntFn = int(__cdecl *)(int *);
        IntFn count = cudart ? reinterpret_cast<IntFn>(GetProcAddress(cudart, "cudaGetDeviceCount")) : nullptr;
        IntFn driver = cudart ? reinterpret_cast<IntFn>(GetProcAddress(cudart, "cudaDriverGetVersion")) : nullptr;
        IntFn runtime = cudart ? reinterpret_cast<IntFn>(GetProcAddress(cudart, "cudaRuntimeGetVersion")) : nullptr;
        int devices = 0;
        if (!count || count(&devices) != 0 || devices < 1) {
            s.missing << tr("a CUDA device (the driver does not answer - update the NVIDIA driver)");
        } else {
            if (driver) driver(&s.driverVersion);
            if (runtime) runtime(&s.runtimeVersion);
            if (s.driverVersion > 0 && s.runtimeVersion > s.driverVersion)
                s.missing << tr("a newer NVIDIA driver (it supports CUDA %1, the runtime is %2)")
                                 .arg(versionText(s.driverVersion), versionText(s.runtimeVersion));
        }
    }
#else
    s.missing << tr("CUDA is only checked on Windows");
#endif
    s.usable = s.missing.isEmpty();
    return s;
}

} // namespace

QString CudaStatus::summary() const {
    if (usable) {
        return tr("%1, CUDA %2").arg(gpu, versionText(runtimeVersion > 0 ? runtimeVersion : driverVersion));
    }
    return tr("GPU not available - missing: %1").arg(missing.join(QStringLiteral("; ")));
}

CudaStatus check(bool recheck) {
    static bool done = false;
    static CudaStatus cached;
    if (!done || recheck) {
        cached = runCheck();
        done = true;
    }
    return cached;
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
    return device == Device::Cuda ? tr("graphics card (CUDA)") : tr("processor");
}

QString installHint() {
    return tr("For the graphics card: an NVIDIA card with a current driver, the CUDA Toolkit 12.x "
              "(developer.nvidia.com/cuda-downloads - version 12, not 13) and cuDNN 9 for CUDA 12 "
              "(developer.nvidia.com/cudnn-downloads); the editor finds them in their install folders.");
}

QStringList requiredDlls() {
    return {QStringLiteral("cudart64_12.dll"), QStringLiteral("cublas64_12.dll"), QStringLiteral("cublasLt64_12.dll"),
            QStringLiteral("cufft64_11.dll"), QStringLiteral("cudnn64_9.dll")};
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

} // namespace NativeDevice
