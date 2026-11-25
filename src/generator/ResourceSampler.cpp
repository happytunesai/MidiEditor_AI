#include "ResourceSampler.h"

#include "ResourceStats.h"

#include <QElapsedTimer>
#include <QHash>
#include <QSet>
#include <QThread>

#include <algorithm>
#include <vector>

#ifdef Q_OS_WIN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <dxgi.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <psapi.h>
#include <tlhelp32.h>
#endif

#ifdef Q_OS_WIN

namespace {

quint64 fileTime(const FILETIME &ft) {
    return (quint64(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}

// The table stores the port in network byte order in the low 16 bits.
int portOf(DWORD raw) {
    return int(((raw & 0xFF) << 8) | ((raw >> 8) & 0xFF));
}

// Every instance of a wildcard counter with valid data.
QList<QPair<QString, double>> readCounter(PDH_HCOUNTER counter) {
    QList<QPair<QString, double>> out;
    if (!counter) return out;
    constexpr DWORD kFormat = PDH_FMT_DOUBLE | PDH_FMT_NOCAP100;
    for (int attempt = 0; attempt < 3; ++attempt) {
        DWORD size = 0;
        DWORD count = 0;
        PDH_STATUS status = PdhGetFormattedCounterArrayW(counter, kFormat, &size, &count, nullptr);
        if (status != PDH_MORE_DATA) return out;
        // 8-byte aligned: the items hold doubles, their names follow them.
        std::vector<quint64> buffer(size / sizeof(quint64) + 1);
        auto *items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W *>(buffer.data());
        status = PdhGetFormattedCounterArrayW(counter, kFormat, &size, &count, items);
        if (status == PDH_MORE_DATA) continue;  // an instance appeared in between
        if (status != ERROR_SUCCESS) return out;
        out.reserve(int(count));
        for (DWORD i = 0; i < count; ++i) {
            const DWORD state = items[i].FmtValue.CStatus;
            if (state == PDH_CSTATUS_VALID_DATA || state == PDH_CSTATUS_NEW_DATA) {
                out.append({QString::fromWCharArray(items[i].szName), items[i].FmtValue.doubleValue});
            }
        }
        return out;
    }
    return out;
}

// Listening TCP ports -> owning process (IPv4 first, then IPv6).
QHash<int, quint32> listeningPorts() {
    QHash<int, quint32> out;
    for (const ULONG family : {ULONG(AF_INET), ULONG(AF_INET6)}) {
        for (int attempt = 0; attempt < 3; ++attempt) {
            DWORD size = 0;
            if (GetExtendedTcpTable(nullptr, &size, FALSE, family, TCP_TABLE_OWNER_PID_LISTENER, 0)
                != ERROR_INSUFFICIENT_BUFFER) {
                break;
            }
            std::vector<quint64> buffer(size / sizeof(quint64) + 64);
            size = DWORD(buffer.size() * sizeof(quint64));
            const DWORD status = GetExtendedTcpTable(buffer.data(), &size, FALSE, family,
                                                     TCP_TABLE_OWNER_PID_LISTENER, 0);
            if (status == ERROR_INSUFFICIENT_BUFFER) continue;
            if (status != NO_ERROR) break;
            if (family == AF_INET) {
                const auto *table = reinterpret_cast<const MIB_TCPTABLE_OWNER_PID *>(buffer.data());
                for (DWORD i = 0; i < table->dwNumEntries; ++i) {
                    const int port = portOf(table->table[i].dwLocalPort);
                    if (!out.contains(port)) out.insert(port, table->table[i].dwOwningPid);
                }
            } else {
                const auto *table = reinterpret_cast<const MIB_TCP6TABLE_OWNER_PID *>(buffer.data());
                for (DWORD i = 0; i < table->dwNumEntries; ++i) {
                    const int port = portOf(table->table[i].dwLocalPort);
                    if (!out.contains(port)) out.insert(port, table->table[i].dwOwningPid);
                }
            }
            break;
        }
    }
    return out;
}

struct ProcessTable {
    QHash<quint32, QString> names;
    QMultiHash<quint32, quint32> children;
};

ProcessTable processTable() {
    ProcessTable table;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return table;
    PROCESSENTRY32W entry;
    entry.dwSize = sizeof(entry);
    if (Process32FirstW(snapshot, &entry)) {
        do {
            table.names.insert(entry.th32ProcessID, QString::fromWCharArray(entry.szExeFile));
            if (entry.th32ParentProcessID != entry.th32ProcessID) {
                table.children.insert(entry.th32ParentProcessID, entry.th32ProcessID);
            }
        } while (Process32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return table;
}

// When \a pid was started (100 ns since 1601), 0 when that cannot be asked.
quint64 startTime(quint32 pid) {
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return 0;
    FILETIME created, exited, kernel, user;
    const bool ok = GetProcessTimes(h, &created, &exited, &kernel, &user);
    CloseHandle(h);
    return ok ? fileTime(created) : 0;
}

// One reading of "GPU Process Memory": a process's dedicated memory on one card.
struct ProcessMemory {
    quint32 pid = 0;
    QString adapter;
    qint64 bytes = 0;
};

} // namespace

#endif // Q_OS_WIN

struct ResourceSampler::Private {
#ifdef Q_OS_WIN
    bool opened = false;
    PDH_HQUERY query = nullptr;
    PDH_HCOUNTER engines = nullptr;
    PDH_HCOUNTER adapterDedicated = nullptr;
    PDH_HCOUNTER adapterShared = nullptr;
    PDH_HCOUNTER processDedicated = nullptr;
    /** The counters were read for a baseline: a rate needs a second reading
     *  at least this long after it to mean anything. */
    QElapsedTimer baseline;
    bool baselineOk = false;
    struct Adapter {
        QString key;      ///< ResourceStats::adapterKey
        QString name;
        qint64 vramTotal = 0;
        qint64 sharedTotal = 0;
    };
    QList<Adapter> adapters;  ///< every graphics card DXGI lists (no software adapter)
    QString adapter;  ///< ResourceStats::adapterKey of the GPU we show
    QString gpuName;
    qint64 vramTotal = 0;
    qint64 sharedTotal = 0;
    ResourceStats::EngineCache engineNames;

    bool haveSystemTimes = false;
    quint64 lastIdle = 0;
    quint64 lastTotal = 0;

    struct CpuMark {
        quint64 time = 0;   ///< kernel + user, 100 ns
        qint64 wallNs = 0;
    };
    QElapsedTimer clock;
    QHash<quint32, CpuMark> lastProcess;

    void open() {
        opened = true;
        clock.start();
        findAdapter();
        if (PdhOpenQueryW(nullptr, 0, &query) != ERROR_SUCCESS) {
            query = nullptr;
            return;
        }
        const auto add = [this](const wchar_t *path, PDH_HCOUNTER *counter) {
            if (PdhAddEnglishCounterW(query, path, 0, counter) != ERROR_SUCCESS) *counter = nullptr;
        };
        add(L"\\GPU Engine(*)\\Utilization Percentage", &engines);
        add(L"\\GPU Adapter Memory(*)\\Dedicated Usage", &adapterDedicated);
        add(L"\\GPU Adapter Memory(*)\\Shared Usage", &adapterShared);
        add(L"\\GPU Process Memory(*)\\Dedicated Usage", &processDedicated);
        takeBaseline();
    }

    // A rate needs a first reading; the next one comes a sample later.
    void takeBaseline() {
        baselineOk = query && PdhCollectQueryData(query) == ERROR_SUCCESS;
        baseline.start();
    }

    // Every graphics card; shown first: the one with the most dedicated
    // memory - the discrete GPU next to an integrated one. Software adapters
    // do not count.
    void findAdapter() {
        IDXGIFactory1 *factory = nullptr;
        if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), reinterpret_cast<void **>(&factory)))
            || !factory) {
            return;
        }
        SIZE_T best = 0;
        for (UINT i = 0;; ++i) {
            IDXGIAdapter1 *candidate = nullptr;
            if (FAILED(factory->EnumAdapters1(i, &candidate)) || !candidate) break;
            DXGI_ADAPTER_DESC1 desc;
            if (SUCCEEDED(candidate->GetDesc1(&desc)) && !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)) {
                Adapter a;
                a.key = ResourceStats::adapterKey(quint32(desc.AdapterLuid.HighPart),
                                                  quint32(desc.AdapterLuid.LowPart));
                a.name = QString::fromWCharArray(desc.Description).trimmed();
                a.vramTotal = qint64(desc.DedicatedVideoMemory);
                a.sharedTotal = qint64(desc.SharedSystemMemory);
                adapters << a;
                if (desc.DedicatedVideoMemory > best || adapter.isEmpty()) {
                    best = desc.DedicatedVideoMemory;
                    show(a);
                }
            }
            candidate->Release();
        }
        factory->Release();
    }

    void show(const Adapter &a) {
        adapter = a.key;
        gpuName = a.name;
        vramTotal = a.vramTotal;
        sharedTotal = a.sharedTotal;
    }

    const Adapter *adapterOf(const QString &key) const {
        for (const Adapter &a : adapters)
            if (a.key == key) return &a;
        return nullptr;
    }

    void close() {
        if (query) PdhCloseQuery(query);
        query = nullptr;
    }

    // CPU (percent of the machine) and working set of \a pid.
    bool processUse(quint32 pid, int cores, double *cpu, qint64 *ram, QHash<quint32, CpuMark> *marks) {
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, pid);
        if (!h) h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!h) return false;
        FILETIME created, exited, kernel, user;
        const bool timesOk = GetProcessTimes(h, &created, &exited, &kernel, &user);
        PROCESS_MEMORY_COUNTERS memory;
        memory.cb = sizeof(memory);
        if (GetProcessMemoryInfo(h, &memory, sizeof(memory))) *ram = qint64(memory.WorkingSetSize);
        CloseHandle(h);
        if (!timesOk) return true;
        const CpuMark now{fileTime(kernel) + fileTime(user), clock.nsecsElapsed()};
        const auto last = lastProcess.constFind(pid);
        if (last != lastProcess.constEnd() && now.wallNs > last->wallNs && now.time >= last->time) {
            const double busy = double(now.time - last->time) * 100.0;  // 100 ns -> ns
            *cpu = std::min(100.0, 100.0 * busy / (double(now.wallNs - last->wallNs) * std::max(1, cores)));
        }
        marks->insert(pid, now);
        return true;
    }
#endif
};

ResourceSampler::ResourceSampler(QObject *parent)
    : QObject(parent), d(new Private) {
    qRegisterMetaType<ResourceSample>();
}

ResourceSampler::~ResourceSampler() {
#ifdef Q_OS_WIN
    d->close();
#endif
}

void ResourceSampler::restart() {
#ifdef Q_OS_WIN
    if (!d->opened) return;  // the first sample opens everything fresh anyway
    d->haveSystemTimes = false;
    d->lastProcess.clear();
    d->takeBaseline();
#endif
}

void ResourceSampler::sample(const QList<Watch> &watched) {
    ResourceSample s;
    s.cores = std::max(1, QThread::idealThreadCount());
    for (const Watch &w : watched) {
        EndpointUse endpoint;
        endpoint.id = w.id;
        endpoint.port = w.pid != 0 ? -1 : w.port;
        endpoint.counts = w.counts;
        s.endpoints << endpoint;
    }
#ifdef Q_OS_WIN
    if (!d->opened) d->open();

    FILETIME idle, kernel, user;
    if (GetSystemTimes(&idle, &kernel, &user)) {
        const quint64 idleNow = fileTime(idle);
        const quint64 totalNow = fileTime(kernel) + fileTime(user);  // kernel time includes idle
        if (d->haveSystemTimes && totalNow > d->lastTotal) {
            const double idleShare = double(idleNow - d->lastIdle) / double(totalNow - d->lastTotal);
            s.cpu = std::clamp(100.0 * (1.0 - idleShare), 0.0, 100.0);
            s.cpuValid = true;
        }
        d->lastIdle = idleNow;
        d->lastTotal = totalNow;
        d->haveSystemTimes = true;
    }

    MEMORYSTATUSEX memory;
    memory.dwLength = sizeof(memory);
    if (GlobalMemoryStatusEx(&memory)) {
        s.memoryTotal = qint64(memory.ullTotalPhys);
        s.memoryUsed = qint64(memory.ullTotalPhys - memory.ullAvailPhys);
        s.memoryValid = true;
    }

    // Right after the counters were (re)started their last reading is a
    // moment old: the memory values in it are good, a rate from a second
    // reading now would be measured over almost no time. The utilisation
    // waits for the next sample then.
    const bool rateReady = d->baseline.isValid() && d->baseline.elapsed() >= 500;
    bool haveCounters = false;
    if (d->query) {
        haveCounters = rateReady ? PdhCollectQueryData(d->query) == ERROR_SUCCESS : d->baselineOk;
    }
    QList<ResourceStats::EngineValue> engines;
    QHash<QString, qint64> dedicated;
    QHash<QString, qint64> shared;
    QList<ProcessMemory> processMemory;
    QHash<quint32, qint64> processVram;  // every card together
    if (haveCounters) {
        for (const auto &item : readCounter(d->adapterDedicated)) {
            const ResourceStats::MemoryInstance m = ResourceStats::parseMemory(item.first);
            if (m.ok) dedicated[m.adapter] += qint64(item.second);
        }
        for (const auto &item : readCounter(d->adapterShared)) {
            const ResourceStats::MemoryInstance m = ResourceStats::parseMemory(item.first);
            if (m.ok) shared[m.adapter] += qint64(item.second);
        }
        if (rateReady) engines = d->engineNames.values(readCounter(d->engines));
        for (const auto &item : readCounter(d->processDedicated)) {
            const ResourceStats::MemoryInstance m = ResourceStats::parseMemory(item.first);
            if (!m.ok || m.pid == 0) continue;
            processMemory.append(ProcessMemory{m.pid, m.adapter, qint64(item.second)});
            processVram[m.pid] += qint64(item.second);
        }
        // Without DXGI the adapter with the most memory in use stands in; the
        // first stand-in stays, so the graphs do not jump.
        if (d->adapter.isEmpty()) {
            qint64 most = -1;
            for (auto it = dedicated.constBegin(); it != dedicated.constEnd(); ++it) {
                if (it.value() > most) {
                    most = it.value();
                    d->adapter = it.key();
                }
            }
        }
    }

    // The servers: the process on each watched port and its children; the
    // editor: its own process.
    const QHash<int, quint32> listeners = listeningPorts();
    const ProcessTable table = processTable();
    QHash<quint32, quint64> started;  // asked once per sample
    const auto startedAt = [&started](quint32 pid) {
        const auto known = started.constFind(pid);
        if (known != started.constEnd()) return known.value();
        const quint64 t = startTime(pid);
        started.insert(pid, t);
        return t;
    };
    QHash<quint32, Private::CpuMark> marks;
    QSet<quint32> countedPids;
    for (int i = 0; i < s.endpoints.size(); ++i) {
        EndpointUse &endpoint = s.endpoints[i];
        const Watch &watch = watched.at(i);
        QList<quint32> tree;
        if (watch.pid != 0) {
            if (!table.names.contains(watch.pid)) continue;
            endpoint.pid = watch.pid;
            tree = {watch.pid};
        } else {
            const auto found = listeners.constFind(endpoint.port);
            if (endpoint.port <= 0 || found == listeners.constEnd() || found.value() == 0) continue;
            endpoint.pid = found.value();
            tree = ResourceStats::processTree(table.children, endpoint.pid, startedAt);
        }
        endpoint.listening = true;
        endpoint.process = table.names.value(endpoint.pid);
        endpoint.processCount = int(tree.size());
        endpoint.pids = tree;
        QSet<quint32> pids;
        for (const quint32 pid : tree) {
            // Video memory and GPU engines come from the counters, which need no
            // handle: a server that runs as a service under another account
            // (OpenProcess refused) still counts there, only without CPU and RAM.
            endpoint.vram += processVram.value(pid);
            pids.insert(pid);
            double cpu = 0.0;
            qint64 ram = 0;
            if (!d->processUse(pid, s.cores, &cpu, &ram, &marks)) continue;
            endpoint.cpu += cpu;
            endpoint.ram += ram;
        }
        endpoint.cpu = std::min(100.0, endpoint.cpu);
        if (!engines.isEmpty() && !pids.isEmpty()) {
            // wherever the work runs: a model may sit on another card than the one shown
            endpoint.gpu = ResourceStats::gpuUtilization(engines, QString(), pids);
        }
        if (endpoint.counts) countedPids.unite(pids);
    }
    d->lastProcess = marks;  // drops processes that are gone

    // The graphs show the card that holds most of the models' video memory:
    // native models run on the CUDA card, which need not be the biggest one.
    // A small share (the editor's own drawing, for one) does not move them.
    if (d->adapters.size() > 1 && !countedPids.isEmpty()) {
        constexpr qint64 kMoveAt = 256LL * 1024 * 1024;
        QHash<QString, qint64> modelVram;
        for (const ProcessMemory &m : processMemory) {
            if (countedPids.contains(m.pid)) modelVram[m.adapter] += m.bytes;
        }
        QString best = d->adapter;
        qint64 bestBytes = modelVram.value(d->adapter);
        for (auto it = modelVram.constBegin(); it != modelVram.constEnd(); ++it) {
            if (it.value() >= kMoveAt && it.value() > bestBytes && d->adapterOf(it.key())) {
                best = it.key();
                bestBytes = it.value();
            }
        }
        if (best != d->adapter) {
            d->show(*d->adapterOf(best));
            s.adapterChanged = true;
        }
    }
    for (const Private::Adapter &a : d->adapters) {
        if (a.key != d->adapter) s.otherGpus << a.name;
    }

    const QString adapter = d->adapter;
    if (haveCounters && !adapter.isEmpty() && (d->engines || d->adapterDedicated)) {
        s.gpuValid = true;
        s.gpuRateValid = rateReady && d->engines;
        s.gpuName = d->gpuName;
        s.vramTotal = d->vramTotal;
        s.sharedTotal = d->sharedTotal;
        s.vramUsed = dedicated.value(adapter);
        s.sharedUsed = shared.value(adapter);
        s.gpu = ResourceStats::gpuUtilization(engines, adapter, {}, &s.gpuEngine);
        if (!countedPids.isEmpty()) {
            s.modelsGpu = ResourceStats::gpuUtilization(engines, adapter, countedPids);
        }
    }

    QList<QPair<qint64, quint32>> byVram;
    for (auto it = processVram.constBegin(); it != processVram.constEnd(); ++it) {
        if (it.value() > 0) byVram.append({it.value(), it.key()});
    }
    std::sort(byVram.begin(), byVram.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
    for (int i = 0; i < byVram.size() && i < 6; ++i) {
        ProcessUse use;
        use.pid = byVram.at(i).second;
        use.name = table.names.value(use.pid, QStringLiteral("PID %1").arg(use.pid));
        use.vram = byVram.at(i).first;
        s.topVram << use;
    }
#endif
    emit sampled(s);
}
