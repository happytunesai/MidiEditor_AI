/*
 * test_mcp_async_jobs
 *
 * Long tool calls over MCP (src/ai/McpAsyncJobs): a transcription or a song
 * build outlasts a client's time limit for one call, so the call answers
 * "running" after a while and get_job_status reports on. This is the
 * bookkeeping behind it - no sockets, no timers, times passed in.
 *
 *  1. A job's life: running with the editor's progress line and percentage,
 *     then done with the tool's own result; an error stays an error.
 *  2. Which job get_job_status means without a number, and which jobs are
 *     kept.
 *  3. waitSeconds as given by a client, and the status tool's schema.
 */

#include <QtTest/QtTest>
#include <QJsonArray>
#include <QJsonObject>

#include "../src/ai/McpAsyncJobs.h"

class TestMcpAsyncJobs : public QObject {
    Q_OBJECT

private slots:
    void aJobsLife() {
        McpAsyncJobs jobs;
        QVERIFY(!jobs.find(1));
        QVERIFY(!jobs.latestFor(QStringLiteral("s1")));
        const int id = jobs.start(QStringLiteral("s1"), QStringLiteral("transcribe_audio"), 1000);
        QCOMPARE(id, 1);
        const McpAsyncJobs::Job *job = jobs.find(id);
        QVERIFY(job && !job->done);

        // while it runs: no result, no error, and what to do next
        QJsonObject running = McpAsyncJobs::runningJson(*job, 48500);
        QCOMPARE(running.value(QStringLiteral("status")).toString(), QStringLiteral("running"));
        QCOMPARE(running.value(QStringLiteral("jobId")).toInt(), 1);
        QCOMPARE(running.value(QStringLiteral("tool")).toString(), QStringLiteral("transcribe_audio"));
        QCOMPARE(running.value(QStringLiteral("runningForSeconds")).toInt(), 47);
        QVERIFY(!running.contains(QStringLiteral("success")));     // not a failure, and not the tool's success either
        QVERIFY(!running.contains(QStringLiteral("progress")));    // nothing reported yet
        QVERIFY(!running.contains(QStringLiteral("percent")));
        const QString next = running.value(QStringLiteral("next")).toString();
        QVERIFY(next.contains(QStringLiteral("get_job_status")));
        QVERIFY(next.contains(QStringLiteral("jobId 1")));
        QVERIFY(next.contains(QStringLiteral("Do NOT call transcribe_audio again")));
        QVERIFY(!McpAsyncJobs::isError(*job));

        // the editor's status line and percentage reach the job of that tool - and only a running one of it
        jobs.setProgress({QStringLiteral("generate_midi")}, QStringLiteral("someone else's"), 99);
        jobs.setProgress({QStringLiteral("transcribe_audio"), QStringLiteral("compare_with_recording")},
                         QStringLiteral("Reading 2 of 2 - 447 of 835 s, 12890 notes"), -1);
        jobs.setProgress({QStringLiteral("transcribe_audio")}, QString(), 71);
        running = McpAsyncJobs::runningJson(*jobs.find(id), 300000);
        QCOMPARE(running.value(QStringLiteral("progress")).toString(),
                 QStringLiteral("Reading 2 of 2 - 447 of 835 s, 12890 notes"));   // the percentage did not wipe it
        QCOMPARE(running.value(QStringLiteral("percent")).toInt(), 71);
        QCOMPARE(running.value(QStringLiteral("runningForSeconds")).toInt(), 299);
        jobs.setProgress({QStringLiteral("transcribe_audio")}, QString(), 250);
        QCOMPARE(jobs.find(id)->percent, 100);

        // done: the tool's own result, whole
        const QJsonObject result{{QStringLiteral("success"), true}, {QStringLiteral("notes"), 23929},
                                 {QStringLiteral("documentIndex"), 7}};
        jobs.finish(id, result, 634000);
        job = jobs.find(id);
        QVERIFY(job->done);
        QCOMPARE(job->result, result);
        const QJsonObject done = McpAsyncJobs::doneJson(*job);
        QCOMPARE(done.value(QStringLiteral("status")).toString(), QStringLiteral("done"));
        QCOMPARE(done.value(QStringLiteral("jobId")).toInt(), 1);
        QCOMPARE(done.value(QStringLiteral("tookSeconds")).toInt(), 633);
        QCOMPARE(done.value(QStringLiteral("result")).toObject(), result);
        QVERIFY(!done.contains(QStringLiteral("success")));   // the result says it
        QVERIFY(!McpAsyncJobs::isError(*job));

        // progress and a second "finish" after the end change nothing
        jobs.setProgress({QStringLiteral("transcribe_audio")}, QStringLiteral("late"), 5);
        jobs.finish(id, QJsonObject{{QStringLiteral("success"), false}}, 700000);
        QCOMPARE(jobs.find(id)->result, result);
        QCOMPARE(jobs.find(id)->doneMs, qint64(634000));
        QCOMPARE(jobs.find(id)->percent, 100);
        jobs.finish(99, result, 1);   // no such job: nothing happens
        QCOMPARE(jobs.count(), 1);
    }

    void anErrorStaysAnError() {
        McpAsyncJobs jobs;
        const int id = jobs.start(QStringLiteral("s"), QStringLiteral("generate_midi"), 0);
        jobs.finish(id, QJsonObject{{QStringLiteral("success"), false},
                                    {QStringLiteral("error"), QStringLiteral("The GPU quota is used up.")}}, 9000);
        const McpAsyncJobs::Job *job = jobs.find(id);
        QVERIFY(McpAsyncJobs::isError(*job));
        const QJsonObject done = McpAsyncJobs::doneJson(*job);
        QCOMPARE(done.value(QStringLiteral("status")).toString(), QStringLiteral("done"));
        QCOMPARE(done.value(QStringLiteral("success")).toBool(true), false);
        QCOMPARE(done.value(QStringLiteral("result")).toObject().value(QStringLiteral("error")).toString(),
                 QStringLiteral("The GPU quota is used up."));
        // a running job is never an error, whatever its (empty) result
        const int other = jobs.start(QStringLiteral("s"), QStringLiteral("build_song"), 0);
        QVERIFY(!McpAsyncJobs::isError(*jobs.find(other)));
        // a question to the user is no error
        const int asks = jobs.start(QStringLiteral("s"), QStringLiteral("x"), 0);
        jobs.finish(asks, QJsonObject{{QStringLiteral("success"), false}, {QStringLiteral("decisionNeeded"), true}}, 1);
        QVERIFY(!McpAsyncJobs::isError(*jobs.find(asks)));
    }

    void whichJobIsMeant() {
        McpAsyncJobs jobs;
        const int a1 = jobs.start(QStringLiteral("a"), QStringLiteral("generate_midi"), 0);
        const int b1 = jobs.start(QStringLiteral("b"), QStringLiteral("transcribe_audio"), 10);
        const int a2 = jobs.start(QStringLiteral("a"), QStringLiteral("build_song"), 20);
        QVERIFY(a1 < b1 && b1 < a2);
        // the session's own latest job
        QCOMPARE(jobs.latestFor(QStringLiteral("a"))->id, a2);
        QCOMPARE(jobs.latestFor(QStringLiteral("b"))->id, b1);
        // a session without one (a client that reconnected after its call timed out): the latest there is
        QCOMPARE(jobs.latestFor(QStringLiteral("new"))->id, a2);
        QCOMPARE(jobs.find(b1)->tool, QStringLiteral("transcribe_audio"));
        QVERIFY(!jobs.find(0));
        QCOMPARE(McpAsyncJobs::noneJson().value(QStringLiteral("status")).toString(), QStringLiteral("none"));
    }

    void finishedJobsAreKeptForAWhile() {
        McpAsyncJobs jobs;
        const int running = jobs.start(QStringLiteral("s"), QStringLiteral("build_song"), 0);   // never finishes here
        QList<int> ids;
        for (int i = 0; i < McpAsyncJobs::kKeepFinished + 5; ++i) {
            const int id = jobs.start(QStringLiteral("s"), QStringLiteral("generate_midi"), i);
            jobs.finish(id, QJsonObject{{QStringLiteral("n"), i}}, i + 1);
            ids << id;
        }
        // the newest finished ones are there with their results, the oldest are gone - the running one stays
        QVERIFY(jobs.find(running));
        QVERIFY(!jobs.find(ids.first()));
        QVERIFY(jobs.find(ids.last()));
        QCOMPARE(jobs.find(ids.last())->result.value(QStringLiteral("n")).toInt(), McpAsyncJobs::kKeepFinished + 4);
        int finished = 0;
        for (int id : ids) finished += jobs.find(id) ? 1 : 0;
        QVERIFY(finished >= McpAsyncJobs::kKeepFinished && finished <= McpAsyncJobs::kKeepFinished + 1);
        QCOMPARE(jobs.count(), finished + 1);
    }

    void waitSecondsAndTheSchema() {
        // what a client may send
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue()), McpAsyncJobs::kDefaultWaitSeconds);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(QStringLiteral("30"))), McpAsyncJobs::kDefaultWaitSeconds);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(0)), 0);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(-5)), 0);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(120)), 120);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(100000)), McpAsyncJobs::kMaxWaitSeconds);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(), 10), 10);
        // the first answer comes inside the one minute many clients allow a tool call
        QVERIFY(McpAsyncJobs::kDefaultWaitSeconds < 60);
        QVERIFY(McpAsyncJobs::kMaxWaitSeconds < 300);

        QCOMPARE(McpAsyncJobs::statusToolName(), QStringLiteral("get_job_status"));
        const QJsonObject tool = McpAsyncJobs::statusToolSchema();
        QCOMPARE(tool.value(QStringLiteral("name")).toString(), QStringLiteral("get_job_status"));
        QVERIFY(tool.value(QStringLiteral("description")).toString().contains(QStringLiteral("timed out")));
        const QJsonObject schema = tool.value(QStringLiteral("inputSchema")).toObject();
        QCOMPARE(schema.value(QStringLiteral("type")).toString(), QStringLiteral("object"));
        const QJsonObject props = schema.value(QStringLiteral("properties")).toObject();
        QVERIFY(props.contains(QStringLiteral("jobId")) && props.contains(QStringLiteral("waitSeconds")));
        QVERIFY(schema.value(QStringLiteral("required")).toArray().isEmpty());   // both are optional
    }
};

QTEST_APPLESS_MAIN(TestMcpAsyncJobs)
#include "test_mcp_async_jobs.moc"
