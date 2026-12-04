#ifndef NATIVERUNTIME_H
#define NATIVERUNTIME_H

/*
 * MidiCreator (issue #16): the runtime the models on this PC run on - ONNX
 * Runtime - fetched when it is wanted instead of shipped with the editor.
 *
 * The editor is built against ONNX Runtime but its DLL is delay-loaded, so an
 * installation without it starts and works as before; whoever wants a model on
 * this PC downloads the runtime once (the model manager offers it):
 * - the processor package: onnxruntime.dll and its helper, about 14 MB;
 * - the graphics card package: the GPU build of the same DLL plus the CUDA
 *   provider, about 290 MB - only for an NVIDIA card (NativeDevice checks the
 *   rest: driver, CUDA 12, cuDNN 9).
 * Both live in <data dir>/runtime/onnxruntime-<version>-cpu|gpu, so an update
 * of the editor keeps them. The files are the unchanged ones of Microsoft's
 * packages (MIT license), hosted with the project's releases; every file is
 * checked against the SHA-256 the editor was built with before it is loaded.
 * Each package brings Microsoft's license and third-party notices along
 * (LICENSE.txt, ThirdPartyNotices.txt), so a copy of the binaries carries
 * them. They are texts, not code: a runtime that lacks them (installed before
 * they were part of the download) is as usable as one that has them.
 *
 * A build that has the DLL next to the exe (a developer's build, a test)
 * uses that one and needs no download.
 */

#include "../UiText.h"

#include <QByteArray>
#include <QList>
#include <QString>
#include <QStringList>

/*
 * Messages (Phase 54, the display bridge): what this namespace says - and what
 * the models on this PC report through OrtShared and their generators - is
 * UiText: english() for the AI, tool results and logs, display() for the
 * widget that shows it. The runtime's own words, paths and file names are
 * values in those sentences and stay as they are.
 */

namespace NativeRuntime {

enum class Kind { None, Cpu, Gpu };

struct File {
    QString asset;      ///< the file's name where it is hosted
    QString name;       ///< its name on disk
    qint64 bytes = 0;
    QByteArray sha256;  ///< lower-case hex
    bool notice = false;  ///< a license text of the package: fetched with it, not needed to run
};

struct Package {
    Kind kind = Kind::None;
    QString version;
    QList<File> files;
    qint64 bytes() const;
    bool isValid() const { return kind != Kind::None && !files.isEmpty(); }
};

/** Built with ONNX Runtime at all (MIDIEDITOR_NATIVE_GENERATOR)? */
bool built();
/** The ONNX Runtime version the editor was built against ("1.24.4"). */
QString version();
/** What a download of \a kind consists of; not valid when this version's
 *  files are not hosted (a build against another ONNX Runtime). */
Package package(Kind kind);
/** Where the files are hosted (the version's folder at a pinned commit of the
 *  Hugging Face repo happytunesai/onnxruntime-windows; empty when this version
 *  is not hosted), and one file's address. */
QString baseUrl();
QString fileUrl(const File &file);

/** <data dir>/runtime, and the folder of one package in it. */
QString root();
QString folderOf(Kind kind);

struct Status {
    bool built = false;        ///< the editor can run models at all
    Kind installed = Kind::None;  ///< the best runtime found on disk
    QString folder;            ///< where it is
    bool bundled = false;      ///< it sits next to the exe (no download involved)
    bool loaded = false;       ///< the DLL is in the process
    Kind loadedKind = Kind::None;
    QString loadedFolder;
    /// A downloaded runtime that failed its check when a model was to be
    /// loaded (a file damaged without a change in size). It does not count as
    /// installed - the model manager offers it again - until its files change.
    Kind damagedKind = Kind::None;
    QString damagedFolder;
    UiText damagedWhy;         ///< what verify() found (a reason for parentheses)
};
/** What is there right now (cheap: file checks only - never waits for the
 *  check of a runtime that is being loaded). */
Status status();
/** A runtime is on disk (or loaded): models can run. */
bool installed();
/** The loaded - or, before the first use, the installed - runtime brings the
 *  CUDA provider. */
bool hasCudaProvider();

/** Does the runtime's error text say that memory ran out (the graphics
 *  card's or the main memory)? */
bool isOutOfMemory(const QString &raw);
/** What to do when the memory ran out (one whole sentence): on the graphics
 *  card (\a gpu) close what else holds video memory or run on the processor;
 *  else close programs or take a smaller model. The places it names (the
 *  Monitor tab, Free Model Memory, Settings > MIDI Models > Device) are the
 *  widgets' own texts, so a language names them as its interface does. */
UiText memoryHint(bool gpu);

/** What ran when the runtime failed - each has sentences of its own
 *  ("Transcription failed: ..."), never a word put into a frame. */
enum class Run { Generation, Repitching, Transcription, TempoDetection, Loading };

/** The message for a run of \a what that failed with the runtime's text
 *  \a raw: in plain words with the way out when the memory ran out (the
 *  runtime's first line, shortened, at the end), "<what> failed: <raw>"
 *  otherwise. */
UiText runError(Run what, const QString &raw, bool gpu);

/** The processor's physical cores (its logical processors where the system
 *  does not tell them apart); at least 1. Asked once. */
int physicalCores();

/** Loads the runtime's DLL into the process if it is not there yet; false
 *  with the reason when none is installed or it does not load. Thread-safe.
 *  Every use of ONNX Runtime comes after a successful call. A runtime that
 *  does not offer the API version the editor is built for (an older
 *  onnxruntime.dll next to the exe, or one some other component brought into
 *  the process) is refused with a message instead of being used. */
bool ensureLoaded(UiText *error);

// ---- pure helpers (unit-tested) -------------------------------------------
/** Folders to look in, best first: the exe's (a bundled runtime), then the
 *  downloaded graphics card package, then the processor package. */
QStringList candidateFolders(const QString &exeDir, const QString &root, const QString &version);
/** Which runtime a folder holds, by its files: Gpu with the CUDA provider,
 *  Cpu with onnxruntime.dll alone, None without it. */
Kind kindIn(const QString &folder);
/** The folders among the candidates that hold a runtime, in the order to try
 *  them: those with the CUDA provider first (a downloaded graphics card
 *  package wins over a processor-only runtime next to the exe), each group in
 *  the candidates' order. */
QStringList runtimeFolders(const QStringList &candidates);
/** Empty when \a folder holds every file of \a package that is needed to run
 *  with the right size and SHA-256; else which file is missing or different -
 *  a short reason ("onnxruntime.dll is missing") that the messages put in
 *  parentheses after the folder. The license texts (File::notice) are not
 *  looked at: they are checked when they are downloaded, and one that is
 *  missing or edited later must not take the runtime away. */
UiText verify(const Package &package, const QString &folder);
/** The quick form of verify(): every file that is needed to run is there with
 *  the right size (an unfinished download is not a runtime). */
bool isComplete(const Package &package, const QString &folder);
/** SHA-256 of a file as lower-case hex, empty when it cannot be read. */
QByteArray sha256Of(const QString &path);
/** Remembers that \a folder failed verify() against \a package for \a why,
 *  for its files as they are now (size and time of the last change). */
void rememberDamaged(const Package &package, const QString &folder, const UiText &why);
/** What verify() found wrong with \a folder while its files were as they are
 *  now; empty when nothing is remembered or a file has changed since (a new
 *  download replaced it). */
UiText knownDamage(const Package &package, const QString &folder);

} // namespace NativeRuntime

#endif // NATIVERUNTIME_H
