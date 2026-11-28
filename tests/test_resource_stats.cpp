/*
 * test_resource_stats
 *
 * MidiCreator: the pure part of the resource
 * monitor for local models - no system calls.
 *
 *  1. parseEngine() / parseMemory(): the instance names of the Windows GPU
 *     counters (process, adapter LUID, engine and its type).
 *  2. gpuUtilization(): like the Task Manager - per engine the sum over the
 *     processes (capped at 100), the busiest engine wins; per adapter and per
 *     group of processes.
 *  3. localPort(): which server URLs run on this machine - also by its own
 *     LAN address or name. processTree(): children only when started after
 *     their parent (PIDs are reused).
 *  4. formatBytes(), engineLabel(), Ollama's /api/ps and its API root.
 */

#include <QtTest/QtTest>
#include <QObject>

#include <algorithm>

#include "../src/generator/ResourceStats.h"

using namespace ResourceStats;

class TestResourceStats : public QObject {
    Q_OBJECT

private:
    static EngineValue engine(quint32 pid, quint32 low, int eng, const QString &type, double percent) {
        EngineValue v;
        v.instance = parseEngine(QStringLiteral("pid_%1_luid_0x00000000_0x%2_phys_0_eng_%3_engtype_%4")
                                     .arg(pid)
                                     .arg(low, 8, 16, QLatin1Char('0'))
                                     .arg(eng)
                                     .arg(type));
        v.percent = percent;
        return v;
    }

private slots:
    void parseEngine_readsEveryPart() {
        const EngineInstance e = parseEngine(
            QStringLiteral("pid_4242_luid_0x00000000_0x0000C8F9_phys_0_eng_3_engtype_Compute_0"));
        QVERIFY(e.ok);
        QCOMPARE(e.pid, quint32(4242));
        QCOMPARE(e.adapter, adapterKey(0, 0xC8F9));
        QCOMPARE(e.engine, 3);
        QCOMPARE(e.type, QStringLiteral("Compute_0"));

        const EngineInstance video = parseEngine(
            QStringLiteral("pid_7_luid_0x00000001_0x0000abcd_phys_0_eng_12_engtype_Video Decode"));
        QVERIFY(video.ok);
        QCOMPARE(video.adapter, adapterKey(1, 0xABCD));
        QCOMPARE(video.type, QStringLiteral("Video Decode"));

        QVERIFY(!parseEngine(QStringLiteral("_Total")).ok);
        QVERIFY(!parseEngine(QStringLiteral("luid_0x00000000_0x0000C8F9_phys_0")).ok);
    }

    void parseMemory_adapterAndProcessInstances() {
        const MemoryInstance adapter = parseMemory(QStringLiteral("luid_0x00000000_0x0000C8F9_phys_0"));
        QVERIFY(adapter.ok);
        QCOMPARE(adapter.pid, quint32(0));
        QCOMPARE(adapter.adapter, QStringLiteral("0x00000000_0x0000c8f9"));

        const MemoryInstance process = parseMemory(QStringLiteral("pid_31337_luid_0x00000000_0x0000C8F9_phys_0"));
        QVERIFY(process.ok);
        QCOMPARE(process.pid, quint32(31337));
        QCOMPARE(process.adapter, adapter.adapter);

        QVERIFY(!parseMemory(QStringLiteral("pid_1_luid_0x0_phys_0")).ok);
        QVERIFY(!parseMemory(QString()).ok);
    }

    void gpuUtilization_sumsPerEngineAndTakesTheBusiest() {
        const QString gpu = adapterKey(0, 0xC8F9);
        const QList<EngineValue> values{
            engine(10, 0xC8F9, 0, QStringLiteral("3D"), 12.0),        // the desktop
            engine(20, 0xC8F9, 0, QStringLiteral("3D"), 8.0),         // the editor
            engine(30, 0xC8F9, 3, QStringLiteral("Compute_0"), 55.0), // a model
            engine(31, 0xC8F9, 3, QStringLiteral("Compute_0"), 30.0), // its child
            engine(30, 0xC8F9, 5, QStringLiteral("Copy"), 4.0),
            engine(40, 0x1111, 0, QStringLiteral("3D"), 99.0),        // another adapter
        };
        QString type;
        QCOMPARE(gpuUtilization(values, gpu, {}, &type), 85.0);
        QCOMPARE(type, QStringLiteral("Compute_0"));

        // only the model's processes
        QCOMPARE(gpuUtilization(values, gpu, {30, 31}, &type), 85.0);
        QCOMPARE(gpuUtilization(values, gpu, {30}, &type), 55.0);
        QCOMPARE(gpuUtilization(values, gpu, {10, 20}, &type), 20.0);
        QCOMPARE(type, QStringLiteral("3D"));

        // the other adapter alone
        QCOMPARE(gpuUtilization(values, adapterKey(0, 0x1111)), 99.0);
        // an engine is capped at 100 (rounding in the counters can exceed it)
        const QList<EngineValue> busy{engine(1, 0xC8F9, 0, QStringLiteral("3D"), 70.0),
                                      engine(2, 0xC8F9, 0, QStringLiteral("3D"), 45.0)};
        QCOMPARE(gpuUtilization(busy, gpu), 100.0);
        // nothing for an unknown adapter or a process without GPU work
        QCOMPARE(gpuUtilization(values, adapterKey(9, 9)), 0.0);
        QCOMPARE(gpuUtilization(values, gpu, {777}, &type), 0.0);
        QVERIFY(type.isEmpty());
    }

    void gpuUtilization_sameEngineNumberOnTwoAdapters() {
        // without an adapter every card counts, each engine for itself:
        // engine 0 of one card and engine 0 of the other are not one engine
        const QList<EngineValue> values{
            engine(10, 0xC8F9, 0, QStringLiteral("3D"), 60.0),
            engine(11, 0xC8F9, 0, QStringLiteral("3D"), 5.0),
            engine(40, 0x1111, 0, QStringLiteral("Cuda"), 70.0),
        };
        QString type;
        QCOMPARE(gpuUtilization(values, QString(), {}, &type), 70.0);
        QCOMPARE(type, QStringLiteral("Cuda"));
        QCOMPARE(gpuUtilization(values, QString(), {10, 11}, &type), 65.0);
        QCOMPARE(type, QStringLiteral("3D"));
    }

    void engineCache_parsesANameOnlyOnce() {
        const QString model = QStringLiteral("pid_30_luid_0x00000000_0x0000C8F9_phys_0_eng_3_engtype_Compute_0");
        const QString desktop = QStringLiteral("pid_10_luid_0x00000000_0x0000C8F9_phys_0_eng_0_engtype_3D");
        const QString total = QStringLiteral("_Total");  // not an engine instance

        EngineCache cache;
        QList<EngineValue> values = cache.values({{model, 55.0}, {desktop, 12.0}, {total, 67.0}});
        QCOMPARE(values.size(), 2);  // "_Total" is left out
        QCOMPARE(values.at(0).instance.pid, quint32(30));
        QCOMPARE(values.at(0).instance.adapter, adapterKey(0, 0xC8F9));
        QCOMPARE(values.at(0).instance.engine, 3);
        QCOMPARE(values.at(0).instance.type, QStringLiteral("Compute_0"));
        QCOMPARE(values.at(0).percent, 55.0);
        QCOMPARE(values.at(1).instance.pid, quint32(10));
        QCOMPARE(values.at(1).percent, 12.0);
        QCOMPARE(cache.parsed(), qint64(3));
        QCOMPARE(cache.size(), 3);

        // the next samples: the same names, new values - nothing is parsed again
        for (int i = 0; i < 5; ++i) {
            values = cache.values({{model, 80.0 + i}, {desktop, 3.0}, {total, 83.0}});
            QCOMPARE(values.size(), 2);
            QCOMPARE(values.at(0).instance.type, QStringLiteral("Compute_0"));
            QCOMPARE(values.at(0).percent, 80.0 + i);
        }
        QCOMPARE(cache.parsed(), qint64(3));

        // the same result as without the cache
        QCOMPARE(gpuUtilization(values, adapterKey(0, 0xC8F9)), 84.0);
        QCOMPARE(gpuUtilization(values, adapterKey(0, 0xC8F9), {10}), 3.0);
    }

    void engineCache_forgetsInstancesThatAreGone() {
        const QString model = QStringLiteral("pid_30_luid_0x00000000_0x0000C8F9_phys_0_eng_3_engtype_Compute_0");
        const QString desktop = QStringLiteral("pid_10_luid_0x00000000_0x0000C8F9_phys_0_eng_0_engtype_3D");
        const QString other = QStringLiteral("pid_77_luid_0x00000000_0x0000C8F9_phys_0_eng_5_engtype_Copy");

        EngineCache cache;
        cache.values({{model, 1.0}, {desktop, 2.0}});
        QCOMPARE(cache.size(), 2);

        // the model's process ended, another one started
        QList<EngineValue> values = cache.values({{desktop, 2.0}, {other, 4.0}});
        QCOMPARE(values.size(), 2);
        QCOMPARE(values.at(1).instance.pid, quint32(77));
        QCOMPARE(cache.size(), 2);
        QCOMPARE(cache.parsed(), qint64(3));

        // a name that comes back is read again, with the same result
        values = cache.values({{model, 9.0}});
        QCOMPARE(values.size(), 1);
        QCOMPARE(values.at(0).instance.pid, quint32(30));
        QCOMPARE(values.at(0).instance.engine, 3);
        QCOMPARE(cache.size(), 1);
        QCOMPARE(cache.parsed(), qint64(4));

        QVERIFY(cache.values({}).isEmpty());
        QCOMPARE(cache.size(), 0);
    }

    void localPort_onlyServersOnThisMachine() {
        QCOMPARE(localPort(QUrl(QStringLiteral("http://127.0.0.1:7861"))), 7861);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://localhost:11434/v1"))), 11434);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://[::1]:1234/v1"))), 1234);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://0.0.0.0:7860"))), 7860);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://127.0.0.2"))), 80);
        QCOMPARE(localPort(QUrl(QStringLiteral("https://localhost"))), 443);
        QCOMPARE(localPort(QUrl::fromUserInput(QStringLiteral("127.0.0.1:7860"))), 7860);
        QCOMPARE(localPort(QUrl(QStringLiteral("https://asigalov61-orpheus-music-transformer.hf.space"))), -1);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://192.168.1.20:7860"))), -1);
        QCOMPARE(localPort(QUrl()), -1);
    }

    // A server addressed by this PC's own LAN IP or name runs here: it is
    // watched, not reported as a server on another machine.
    void localPort_ownAddressesAndName() {
        const QStringList own = {QStringLiteral("192.168.1.20"), QStringLiteral("fe80::1c2d:3e4f:5a6b:7c8d"),
                                 QStringLiteral("Studio-PC")};
        QCOMPARE(localPort(QUrl(QStringLiteral("http://192.168.1.20:7860")), own), 7860);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://studio-pc:7861")), own), 7861);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://[fe80::1c2d:3e4f:5a6b:7c8d]:7860")), own), 7860);
        QVERIFY(isLocalHost(QStringLiteral("192.168.1.20"), own));
        QVERIFY(isLocalHost(QStringLiteral("::ffff:192.168.1.20"), own));   // the same address in IPv6 form
        // other machines stay remote, loopback stays local
        QCOMPARE(localPort(QUrl(QStringLiteral("http://192.168.1.21:7860")), own), -1);
        QCOMPARE(localPort(QUrl(QStringLiteral("https://skytnt-midi-composer.hf.space")), own), -1);
        QCOMPARE(localPort(QUrl(QStringLiteral("http://127.0.0.1:7860")), own), 7860);
        QVERIFY(!isLocalHost(QString(), own));
        QVERIFY(!isLocalHost(QStringLiteral("192.168.1.20"), {QString(), QStringLiteral("  ")}));
    }

    // Windows reuses PIDs: processes left behind by an ended parent are not
    // the children of the process that got its PID later.
    void processTree_onlyChildrenStartedAfterTheirParent() {
        // 8124 is a model server now; 500 was started by the launcher that had
        // PID 8124 before (long ago) and kept running with its own child 501.
        QMultiHash<quint32, quint32> children;
        children.insert(8124, 500);
        children.insert(500, 501);
        children.insert(8124, 9000);   // the server's own runner
        children.insert(9000, 9001);
        const QHash<quint32, quint64> started = {{8124, 5000}, {500, 1000}, {501, 1200}, {9000, 6000}, {9001, 6100}};
        const auto startedAt = [&started](quint32 pid) { return started.value(pid, 0); };
        QList<quint32> tree = processTree(children, 8124, startedAt);
        std::sort(tree.begin(), tree.end());
        QCOMPARE(tree, QList<quint32>({8124, 9000, 9001}));

        // an unknown start time (access denied) keeps the edge
        const auto unknown = [&started](quint32 pid) { return pid == 500 ? quint64(0) : started.value(pid, 0); };
        tree = processTree(children, 8124, unknown);
        QVERIFY(tree.contains(500));

        // a cycle through a reused PID ends
        QMultiHash<quint32, quint32> cycle;
        cycle.insert(1, 2);
        cycle.insert(2, 1);
        QCOMPARE(processTree(cycle, 1, nullptr).size(), 2);
    }

    void formatting() {
        QCOMPARE(formatBytes(0), QStringLiteral("0 MB"));
        QCOMPARE(formatBytes(-5), QStringLiteral("0 MB"));
        QCOMPARE(formatBytes(512LL * 1024 * 1024), QStringLiteral("512 MB"));
        QCOMPARE(formatBytes(qint64(9.7 * 1024 * 1024 * 1024)), QStringLiteral("9.7 GB"));
        QCOMPARE(formatBytes(16LL * 1024 * 1024 * 1024), QStringLiteral("16.0 GB"));
        QCOMPARE(engineLabel(QStringLiteral("Compute_0")), QStringLiteral("Compute 0"));
        QCOMPARE(engineLabel(QStringLiteral("Cuda")), QStringLiteral("CUDA"));
        QCOMPARE(engineLabel(QStringLiteral("3D")), QStringLiteral("3D"));
    }

    void ollama_loadedModelsAndRoot() {
        bool ok = false;
        const QList<LoadedModel> models = parseOllamaPs(
            R"({"models":[{"name":"llama3.2:3b","model":"llama3.2:3b","size":3400000000,"size_vram":3400000000},
                           {"model":"qwen3:14b","size":12000000000,"size_vram":9000000000}]})",
            &ok);
        QVERIFY(ok);
        QCOMPARE(models.size(), 2);
        QCOMPARE(models.at(0).name, QStringLiteral("llama3.2:3b"));
        QCOMPARE(models.at(0).vram, models.at(0).size);
        QCOMPARE(models.at(1).name, QStringLiteral("qwen3:14b"));  // "model" when "name" is missing
        QCOMPARE(models.at(1).vram, qint64(9000000000));

        QVERIFY(parseOllamaPs(R"({"models":[]})", &ok).isEmpty());
        QVERIFY(ok);
        parseOllamaPs("not json", &ok);
        QVERIFY(!ok);
        parseOllamaPs(R"({"error":"x"})", &ok);
        QVERIFY(!ok);

        QCOMPARE(ollamaRoot(QUrl(QStringLiteral("http://localhost:11434/v1"))).toString(),
                 QStringLiteral("http://localhost:11434"));
        QCOMPARE(ollamaRoot(QUrl(QStringLiteral("http://localhost:11434/v1/"))).toString(),
                 QStringLiteral("http://localhost:11434"));
        QCOMPARE(ollamaRoot(QUrl(QStringLiteral("http://127.0.0.1:11434"))).toString(),
                 QStringLiteral("http://127.0.0.1:11434"));
    }
};

QTEST_GUILESS_MAIN(TestResourceStats)
#include "test_resource_stats.moc"
