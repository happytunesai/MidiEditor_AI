#ifndef RESOURCESTATS_H
#define RESOURCESTATS_H

/*
 * MidiCreator (issue #16): the pure part of the
 * resource monitor for local models - no system calls, so it can be tested.
 * Windows reports GPU use through performance counters whose instance names
 * carry the process, the adapter and the engine
 * ("pid_1234_luid_0x00000000_0x0000C8F9_phys_0_eng_3_engtype_Compute_0");
 * the GPU utilisation is computed the way the Task Manager does it: per
 * engine the sum over all processes, the busiest engine wins.
 */

#include <QHash>
#include <QList>
#include <QPair>
#include <QSet>
#include <QString>
#include <QUrl>

namespace ResourceStats {

/** An instance of the "GPU Engine" counter set. */
struct EngineInstance {
    bool ok = false;
    quint32 pid = 0;
    QString adapter;  ///< the adapter's LUID, see adapterKey()
    int engine = -1;
    QString type;     ///< "3D", "Compute_0", "Copy", "Cuda", ...
};
EngineInstance parseEngine(const QString &instance);

/** An instance of "GPU Process Memory" (with a pid) or "GPU Adapter Memory"
 *  (without one, pid = 0). */
struct MemoryInstance {
    bool ok = false;
    quint32 pid = 0;
    QString adapter;
};
MemoryInstance parseMemory(const QString &instance);

/** The adapter key the parsers produce for a LUID ("0x00000000_0x0000c8f9"). */
QString adapterKey(quint32 highPart, quint32 lowPart);

struct EngineValue {
    EngineInstance instance;
    double percent = 0.0;
};

/** The parsed "GPU Engine" instance names, kept from one sample to the next.
 *  There is one instance per process and engine - easily more than a
 *  thousand - and a name says the same for as long as it exists, so each one
 *  is parsed only when it first shows up. */
class EngineCache {
public:
    /** One sample's counter values (instance name, percent) as engine values;
     *  names that are not "GPU Engine" instances are left out. Names missing
     *  from \a items are forgotten: their process has ended. */
    QList<EngineValue> values(const QList<QPair<QString, double>> &items);
    /** How many names are remembered. */
    int size() const { return int(_known.size()); }
    /** How many names had to be parsed so far. */
    qint64 parsed() const { return _parsed; }

private:
    QHash<QString, EngineInstance> _known;
    qint64 _parsed = 0;
};

/** The utilisation of \a adapter in percent: per engine the sum over the
 *  processes (capped at 100), the busiest engine wins. \a pids limits it to
 *  these processes (empty = all). \a busiestType gets that engine's type. */
double gpuUtilization(const QList<EngineValue> &values, const QString &adapter,
                      const QSet<quint32> &pids = {}, QString *busiestType = nullptr);

/** "Compute_0" -> "Compute 0", "Cuda" -> "CUDA". */
QString engineLabel(const QString &type);

/** True for hosts on this machine (localhost, 127.x.x.x, ::1, 0.0.0.0). */
bool isLocalHost(const QString &host);
/** The TCP port of a server on this machine, -1 for a remote or invalid URL. */
int localPort(const QUrl &url);

/** "9.7 GB", "512 MB", "0 MB". */
QString formatBytes(qint64 bytes);

/** A model Ollama keeps loaded (GET /api/ps): its size and how much of it
 *  sits in video memory. */
struct LoadedModel {
    QString name;
    qint64 size = 0;
    qint64 vram = 0;
};
QList<LoadedModel> parseOllamaPs(const QByteArray &json, bool *ok = nullptr);
/** Ollama's native API root of an OpenAI-compatible base URL
 *  ("http://localhost:11434/v1" -> "http://localhost:11434"). */
QUrl ollamaRoot(const QUrl &baseUrl);

} // namespace ResourceStats

#endif // RESOURCESTATS_H
