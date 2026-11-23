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
 * answers. What it found is what runs: the DLLs are loaded from exactly the
 * folders they were found in (by full path, so the provider's imports by name
 * bind to them), and those folders lead PATH - in front of every other entry,
 * also when they were on it further back - for the libraries CUDA and cuDNN
 * load later by name on their own: a library those folders hold is taken from
 * them, whatever else PATH lists. The check takes nothing from the current
 * directory (main() takes it out of the DLL search, relative PATH entries are
 * not looked in).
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
    QStringList notes;         ///< worth knowing, but no reason not to try the card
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
/** Counts the checks run so far (the first one and every recheck), from any
 *  thread: a model that fell back to the processor although the graphics card
 *  was wanted tries the card again once this has changed since its load -
 *  video memory may have been freed or what was missing installed. */
int checkSerial();
/** "processor" / "graphics card (CUDA)". */
QString name(Device device);
/** Where to get what is missing (NVIDIA's download pages). */
QString installHint();

// ---- pure helpers (unit-tested) -------------------------------------------
/** The DLLs ONNX Runtime's CUDA provider loads, in the order to load them
 *  (a DLL comes after the ones it imports). */
QStringList requiredDlls();
/** Whether \a folder names one place whatever the current directory is: a
 *  drive with a root ("C:\x") or a share ("\\server\x") - not "x", ".",
 *  "C:x" or "\x". */
bool isFullPath(const QString &folder);
/** \a path (a PATH value, ';' between entries) with \a folders in front, each
 *  once, in their order - unchanged when they lead it already. What is on
 *  \a path is kept as it is, also an entry that names one of the folders. */
QString pathWithFolders(const QString &path, const QStringList &folders);
/** Folders to look in, best first: the exe's, every CUDA_PATH_V12_* (newest
 *  first), CUDA_PATH when it is a 12.x toolkit, cuDNN 9's install folders
 *  for CUDA 12 under \a cudnnRoot (bin\12.x, newest first), then \a path. */
QStringList candidateFolders(const QString &exeDir, const QList<QPair<QString, QString>> &env,
                             const QString &cudnnRoot);
/** 12090 -> "12.9". */
QString versionText(int cudaVersion);
/** Is a driver that supports CUDA \a driverVersion too old for the CUDA 12
 *  runtime? Only below 12.0 (0 = not known: not too old). A CUDA 12.x runtime
 *  newer than the driver's own 12.y still runs on it (CUDA's minor version
 *  compatibility) - and a real failure falls back to the processor. */
bool driverTooOld(int driverVersion);

} // namespace NativeDevice

#endif // NATIVEDEVICE_H
