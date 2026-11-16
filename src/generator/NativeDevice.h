#ifndef NATIVEDEVICE_H
#define NATIVEDEVICE_H

/*
 * MidiCreator (issue #16): where the native models
 * run - the processor, or an NVIDIA graphics card through CUDA.
 *
 * CUDA needs three things the editor does not ship (the user installs them
 * from NVIDIA, the editor only checks):
 * - an NVIDIA graphics card with a current driver,
 * - the CUDA 12 runtime (cudart, cuBLAS, cuFFT - the CUDA Toolkit 12.x) and
 *   cuDNN 9 for CUDA 12,
 * - ONNX Runtime's CUDA provider (onnxruntime_providers_cuda.dll): the graphics
 *   card package of the runtime, which the model manager downloads
 *   (NativeRuntime), or the DLLs next to the exe in a developer's build.
 * check() looks for all of it - the toolkit's own folders (CUDA_PATH_V12_*),
 * cuDNN's install folder, PATH - and asks the CUDA runtime whether a device
 * answers. The folders it found go to PATH, so ONNX Runtime finds the DLLs.
 * The choice (Generator/native_device) falls back to the processor whenever
 * CUDA is not usable.
 */

#include <QString>
#include <QStringList>

namespace NativeDevice {

enum class Device { Cpu, Cuda };

struct CudaStatus {
    bool built = false;        ///< the runtime in use brings ONNX Runtime's CUDA provider
    bool usable = false;       ///< everything there and a device answers
    QString gpu;               ///< the NVIDIA card's name, empty = none found
    int driverVersion = 0;     ///< CUDA version the driver supports (12090 = 12.9)
    int runtimeVersion = 0;    ///< the CUDA runtime's version
    QStringList missing;       ///< what is missing, in words
    QStringList folders;       ///< where the CUDA / cuDNN DLLs were found
    /** One line for a tooltip ("NVIDIA GeForce RTX 4070, CUDA 12.9" / what is missing). */
    QString summary() const;
};

/** The check (cached; \a recheck runs it again, e.g. after installing). */
CudaStatus check(bool recheck = false);

/** The user's choice, the processor when CUDA is not usable. */
Device preferred();
/** Stores the choice (Generator/native_device) and tells the panels. */
void setPreferred(Device device);
/** "processor" / "graphics card (CUDA)". */
QString name(Device device);
/** Where to get what is missing (NVIDIA's download pages). */
QString installHint();

// ---- pure helpers (unit-tested) -------------------------------------------
/** The DLLs ONNX Runtime's CUDA provider loads. */
QStringList requiredDlls();
/** Folders to look in, best first: the exe's, every CUDA_PATH_V12_* (newest
 *  first), CUDA_PATH when it is a 12.x toolkit, cuDNN 9's install folders
 *  for CUDA 12 under \a cudnnRoot (bin\12.x, newest first), then \a path. */
QStringList candidateFolders(const QString &exeDir, const QList<QPair<QString, QString>> &env,
                             const QString &cudnnRoot);
/** 12090 -> "12.9". */
QString versionText(int cudaVersion);

} // namespace NativeDevice

#endif // NATIVEDEVICE_H
