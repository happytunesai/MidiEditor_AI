/*
 * test_ort_shared
 *
 * What the models on this PC share (OrtShared), the part that needs no ONNX
 * Runtime: the worker lane of a backend and the stop request of a job.
 *
 *  1. A job runs on a worker thread and reports to its owner's thread.
 *  2. A start behind a cancelled job that cannot end yet comes back at once:
 *     the new job follows on the thread's end, the caller never waits.
 *  3. A cancel forgets the job that waits, and the end of the cancelled one
 *     is reported once.
 *  4. The owner's end waits only briefly for a job that does not stop, and
 *     what that job reports afterwards reaches nobody.
 *  5. The session helpers' pure parts: a core left free for the editor, the
 *     runtime's error text read as UTF-8, the memory pools a last run gives
 *     back, and a model that fell back to the processor trying the card
 *     again after a new device check.
 */

#include <QtTest/QtTest>
#include <QElapsedTimer>
#include <QObject>
#include <QSemaphore>
#include <QStringList>
#include <QThread>

#include <atomic>
#include <memory>

#include "../src/generator/OrtShared.h"

using OrtShared::Interrupt;
using OrtShared::Lane;

namespace {

/** An owner with its lane, as a backend holds it: the lane ends first. */
struct Backend {
    QObject owner;
    Lane lane{&owner};
};

/** What a job and the test share; outlives both. */
struct Gate {
    QSemaphore release;                 ///< lets a job out of its step
    std::atomic<bool> entered{false};
    std::atomic<bool> done{false};
    std::atomic<bool> reported{false};
    std::atomic<int> runs{0};
};

/** A step that cannot be stopped (a model being loaded). It gives up after a
 *  while on its own, so a caller that wrongly waits for it fails instead of
 *  hanging. */
void stuck(const std::shared_ptr<Gate> &gate) {
    gate->entered.store(true);
    gate->release.tryAcquire(1, 5000);
}

} // namespace

class TestOrtShared : public QObject {
    Q_OBJECT

private slots:
    void interruptStaysSet() {
        Interrupt stop;
        QVERIFY(!stop.requested());
        stop.request();
        QVERIFY(stop.requested());
        stop.request();
        QVERIFY(stop.requested());
    }

    void jobReportsToTheOwner() {
        Backend b;
        int stopped = 0;
        b.lane.onStopped([&stopped]() { ++stopped; });
        QStringList seen;
        QThread *jobThread = nullptr;
        b.lane.start(std::make_shared<Interrupt>(), [&seen, &jobThread](const Lane::Post &post) {
            QThread *here = QThread::currentThread();
            post([&seen, &jobThread, here]() {
                jobThread = here;
                seen << QStringLiteral("done");
            });
        });
        QVERIFY(b.lane.isActive());
        QVERIFY(!b.lane.isStopping());
        const QStringList expected{QStringLiteral("done")};
        QTRY_COMPARE(seen, expected);
        QVERIFY(jobThread != QThread::currentThread());
        QTRY_VERIFY(!b.lane.isActive());
        // a job that ends unasked is no stop
        QCOMPARE(stopped, 0);
    }

    void startBehindACancelledJobDoesNotWait() {
        Backend b;
        auto gate = std::make_shared<Gate>();
        int stopped = 0;
        b.lane.onStopped([&stopped]() { ++stopped; });
        QStringList order;
        auto first = std::make_shared<Interrupt>();
        b.lane.start(first, [gate, &order](const Lane::Post &post) {
            stuck(gate);
            post([&order]() { order << QStringLiteral("first ended"); });
        });
        QTRY_VERIFY(gate->entered.load());
        b.lane.cancel();
        QVERIFY(first->requested());
        QVERIFY(b.lane.isStopping());

        auto second = std::make_shared<Interrupt>();
        QElapsedTimer timer;
        timer.start();
        b.lane.start(second, [gate, &order](const Lane::Post &post) {
            gate->runs.fetch_add(1);
            post([&order]() { order << QStringLiteral("second ran"); });
        });
        // back at once, although the first job is still in its step
        QVERIFY(timer.elapsed() < 2000);
        QCOMPARE(gate->runs.load(), 0);
        QVERIFY(order.isEmpty());
        QVERIFY(b.lane.isStopping());
        QVERIFY(!second->requested());

        gate->release.release();
        QTRY_COMPARE(int(order.size()), 2);
        QCOMPARE(order.at(0), QStringLiteral("first ended"));
        QCOMPARE(order.at(1), QStringLiteral("second ran"));
        QCOMPARE(gate->runs.load(), 1);
        QTRY_VERIFY(!b.lane.isActive());
        QVERIFY(!b.lane.isStopping());
        // a job followed the cancelled one: the lane never stood still
        QCOMPARE(stopped, 0);
    }

    void cancelForgetsTheWaitingJob() {
        Backend b;
        auto gate = std::make_shared<Gate>();
        int stopped = 0;
        b.lane.onStopped([&stopped]() { ++stopped; });
        b.lane.start(std::make_shared<Interrupt>(), [gate](const Lane::Post &) { stuck(gate); });
        QTRY_VERIFY(gate->entered.load());
        b.lane.cancel();
        b.lane.start(std::make_shared<Interrupt>(), [gate](const Lane::Post &) { gate->runs.fetch_add(1); });
        b.lane.cancel();
        QVERIFY(b.lane.isStopping());
        QCOMPARE(stopped, 0);

        gate->release.release();
        QTRY_COMPARE(stopped, 1);
        QVERIFY(!b.lane.isActive());
        QVERIFY(!b.lane.isStopping());
        QTest::qWait(100);
        QCOMPARE(gate->runs.load(), 0);
        QCOMPARE(stopped, 1);
    }

    void shutdownEndsAJobThatListens() {
        Backend b;
        auto gate = std::make_shared<Gate>();
        auto stop = std::make_shared<Interrupt>();
        b.lane.start(stop, [gate, stop](const Lane::Post &) {
            gate->entered.store(true);
            for (int i = 0; i < 1000 && !stop->requested(); ++i) QThread::msleep(5);
            gate->done.store(true);
        });
        QTRY_VERIFY(gate->entered.load());
        b.lane.shutdown(4000);
        QVERIFY(stop->requested());
        QVERIFY(gate->done.load());
    }

    void shutdownDoesNotWaitForAJobThatCannotStop() {
        auto gate = std::make_shared<Gate>();
        auto stop = std::make_shared<Interrupt>();
        {
            Backend b;
            b.lane.start(stop, [gate](const Lane::Post &post) {
                stuck(gate);
                gate->done.store(true);
                post([gate]() { gate->reported.store(true); });
            });
            QTRY_VERIFY(gate->entered.load());
            QElapsedTimer timer;
            timer.start();
            b.lane.shutdown(100);
            QVERIFY(timer.elapsed() < 2000);
            QVERIFY(stop->requested());
            QVERIFY(!gate->done.load());
        }
        // the owner is gone, the job ends on its own and reports to nobody
        gate->release.release();
        QTRY_VERIFY(gate->done.load());
        QTest::qWait(100);
        QVERIFY(!gate->reported.load());
    }

    void threadsLeaveACoreFree() {
        QCOMPARE(OrtShared::intraOpThreads(8), 7);
        QCOMPARE(OrtShared::intraOpThreads(2), 1);
        QCOMPARE(OrtShared::intraOpThreads(1), 1);
        QCOMPARE(OrtShared::intraOpThreads(0), 1);
        // set for a test run: as given, 0 = the runtime's own choice
        QCOMPARE(OrtShared::intraOpThreads(8, 3), 3);
        QCOMPARE(OrtShared::intraOpThreads(8, 0), 0);
    }

    void errorTextIsReadAsUtf8() {
        // the runtime writes UTF-8: a folder name with an umlaut stays readable
        const QByteArray utf8("Load model from C:\\Users\\J\xc3\xbcrgen\\decoder.onnx failed");
        const QString text = OrtShared::errorText(utf8.constData());
        QVERIFY(text.contains(QStringLiteral("J") + QChar(0x00FC) + QStringLiteral("rgen")));
        QCOMPARE(text, QString::fromUtf8(utf8));
        // a text that is no UTF-8 comes from elsewhere: it is read in the local code page
        const QByteArray local("caf\xe9");
        QCOMPARE(OrtShared::errorText(local.constData()), QString::fromLocal8Bit(local));
        QCOMPARE(OrtShared::errorText(static_cast<const char *>(nullptr)), QString());
        QVERIFY(OrtShared::cpuFallbackNote(QStringLiteral("x")).english().contains(QStringLiteral("processor")));
    }

    void memoryPoolsToGiveBack() {
        QCOMPARE(QString::fromLatin1(OrtShared::shrinkDevices(false)), QStringLiteral("cpu:0"));
        QCOMPARE(QString::fromLatin1(OrtShared::shrinkDevices(true)), QStringLiteral("cpu:0;gpu:0"));
    }

    void aFallenBackModelTriesTheCardAfterANewCheck() {
        // on the card: a new check changes nothing
        QVERIFY(OrtShared::keepLoaded(true, true, 1, true, 2));
        // the processor was asked for
        QVERIFY(OrtShared::keepLoaded(false, false, 1, false, 2));
        // fell back to the processor, nothing checked since: it stays
        QVERIFY(OrtShared::keepLoaded(true, false, 2, true, 2));
        // fell back, and the device was checked again since: the card is tried again
        QVERIFY(!OrtShared::keepLoaded(true, false, 1, true, 2));
        // another choice: loaded again
        QVERIFY(!OrtShared::keepLoaded(false, false, 2, true, 2));
        QVERIFY(!OrtShared::keepLoaded(true, true, 2, false, 2));
    }
};

QTEST_GUILESS_MAIN(TestOrtShared)
#include "test_ort_shared.moc"
