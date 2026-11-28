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
 *  2. Which job get_job_status means without a number - only the session's
 *     own, never another client's - and which jobs are kept.
 *  3. waitSeconds and the job id as given by a client (taskId, jobId as the
 *     older name, numbers out of range), and the status tool's schema.
 *  4. cancel_job: the job ends as cancelled, its cancel handle is handed out
 *     (not called inside the bookkeeping), only its own session may.
 *     notifications/cancelled: the request id of a call still waiting for
 *     its answer names the job that call started.
 *  5. Progress by origin: a job tagged with its plan request or build gets
 *     only those lines, also the one sent before it was tagged.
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
        // "taskId", not "jobId": a generation's result has a jobId of its own
        QCOMPARE(running.value(QStringLiteral("taskId")).toInt(), 1);
        QVERIFY(!running.contains(QStringLiteral("jobId")));
        QCOMPARE(running.value(QStringLiteral("tool")).toString(), QStringLiteral("transcribe_audio"));
        QCOMPARE(running.value(QStringLiteral("runningForSeconds")).toInt(), 47);
        QVERIFY(!running.contains(QStringLiteral("success")));     // not a failure, and not the tool's success either
        QVERIFY(!running.contains(QStringLiteral("progress")));    // nothing reported yet
        QVERIFY(!running.contains(QStringLiteral("percent")));
        const QString next = running.value(QStringLiteral("next")).toString();
        QVERIFY(next.contains(QStringLiteral("get_job_status")));
        QVERIFY(next.contains(QStringLiteral("taskId 1")));
        QVERIFY(next.contains(QStringLiteral("cancel_job")));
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
        QCOMPARE(done.value(QStringLiteral("taskId")).toInt(), 1);
        QVERIFY(!done.contains(QStringLiteral("note")));   // the result has no jobId of its own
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
        // a session without one gets none - never another client's job (it
        // would wait on it and report someone else's song as its own)
        QVERIFY(!jobs.latestFor(QStringLiteral("new")));
        // by number: only in the session that started it
        QCOMPARE(jobs.find(b1, QStringLiteral("b"))->tool, QStringLiteral("transcribe_audio"));
        QVERIFY(!jobs.find(b1, QStringLiteral("a")));
        QVERIFY(!jobs.find(a2, QStringLiteral("new")));
        QCOMPARE(jobs.find(b1)->tool, QStringLiteral("transcribe_audio")); // the bookkeeping's own lookup
        QVERIFY(!jobs.find(0));
        QCOMPARE(jobs.runningFor(QStringLiteral("a")), QList<int>({a1, a2}));
        jobs.finish(a1, QJsonObject{{QStringLiteral("success"), true}}, 30);
        QCOMPARE(jobs.runningFor(QStringLiteral("a")), QList<int>({a2}));
        QVERIFY(jobs.runningFor(QStringLiteral("new")).isEmpty());
        QCOMPARE(McpAsyncJobs::noneJson().value(QStringLiteral("status")).toString(), QStringLiteral("none"));
    }

    // The job a call names: "taskId", or "jobId" by its older name; a number
    // written as text counts; anything not a whole number from 1 is refused
    // instead of being converted (1e20 to an int is undefined).
    void requestedIdFromTheArguments() {
        QString error;
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject(), &error), 0);   // none named: the latest
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("taskId"), 3}}, &error), 3);
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("jobId"), 4}}, &error), 4);
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("taskId"), QStringLiteral("5")}}, &error), 5);
        // both given: taskId wins
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("taskId"), 6}, {QStringLiteral("jobId"), 9}},
                                           &error), 6);
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("taskId"), QJsonValue()}}, &error), 0);
        for (const QJsonValue &bad : {QJsonValue(1e20), QJsonValue(-3), QJsonValue(0), QJsonValue(2.5),
                                      QJsonValue(QStringLiteral("three")), QJsonValue(true)}) {
            error.clear();
            QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("taskId"), bad}}, &error), -1);
            QVERIFY(error.contains(QStringLiteral("whole number")));
        }
    }

    // cancel_job: the job ends as cancelled at once, its cancel handle goes
    // to the caller (stopping sends signals that reach this bookkeeping
    // again - not called inside it), and only the session that started it
    // may cancel it.
    void cancelAJob() {
        McpAsyncJobs jobs;
        const int id = jobs.start(QStringLiteral("s1"), QStringLiteral("build_song"), 1000);
        int stopped = 0;
        jobs.setCanceller(id, [&stopped]() { ++stopped; });
        std::function<void()> handle;
        const QJsonObject result{{QStringLiteral("success"), false}, {QStringLiteral("cancelled"), true},
                                 {QStringLiteral("error"), QStringLiteral("Cancelled by the MCP client.")}};
        // another session cannot
        QVERIFY(!jobs.cancel(id, QStringLiteral("s2"), result, 2000, &handle));
        QVERIFY(!handle);
        QVERIFY(!jobs.find(id)->done);
        // its own session can
        QVERIFY(jobs.cancel(id, QStringLiteral("s1"), result, 5000, &handle));
        QCOMPARE(stopped, 0);   // handed out, not called here
        QVERIFY(handle);
        handle();
        QCOMPARE(stopped, 1);
        const McpAsyncJobs::Job *job = jobs.find(id);
        QVERIFY(job->done && job->cancelled);
        QVERIFY(McpAsyncJobs::isError(*job));
        const QJsonObject done = McpAsyncJobs::doneJson(*job);
        QCOMPARE(done.value(QStringLiteral("status")).toString(), QStringLiteral("cancelled"));
        QCOMPARE(done.value(QStringLiteral("tookSeconds")).toInt(), 4);
        QVERIFY(jobs.runningFor(QStringLiteral("s1")).isEmpty());
        // once ended: no second cancel, and the tool's late answer changes nothing
        QVERIFY(!jobs.cancel(id, QStringLiteral("s1"), result, 6000, &handle));
        QVERIFY(!handle);
        jobs.finish(id, QJsonObject{{QStringLiteral("success"), true}}, 7000);
        QVERIFY(jobs.find(id)->cancelled);
        // a finished job keeps no cancel handle
        const int other = jobs.start(QStringLiteral("s1"), QStringLiteral("generate_midi"), 0);
        jobs.setCanceller(other, [&stopped]() { ++stopped; });
        jobs.finish(other, QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("jobId"), 9}}, 10);
        QVERIFY(!jobs.cancel(other, QStringLiteral("s1"), result, 20, &handle));
        QCOMPARE(stopped, 1);
        // a generation's result carries the generator's jobId: the answer says which id is which
        QVERIFY(McpAsyncJobs::doneJson(*jobs.find(other)).value(QStringLiteral("note")).toString()
                    .contains(QStringLiteral("apply_generated_variant")));
    }

    // notifications/cancelled names the tools/call a client gives up on by its
    // request id: the job that call started - only while the call still waits
    // for its answer, only in its own session, only while the job runs.
    void aCancelledCallNamesItsJob() {
        McpAsyncJobs jobs;
        const int byNumber = jobs.start(QStringLiteral("s1"), QStringLiteral("transcribe_audio"), 0, QJsonValue(7));
        const int byText = jobs.start(QStringLiteral("s1"), QStringLiteral("build_song"), 0,
                                      QJsonValue(QStringLiteral("call-8")));
        const int noId = jobs.start(QStringLiteral("s1"), QStringLiteral("generate_midi"), 0);
        QVERIFY(jobs.find(byNumber)->callOpen);
        QVERIFY(!jobs.find(noId)->callOpen);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue(7)), byNumber);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue(7.0)), byNumber);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue(QStringLiteral("call-8"))), byText);
        // a text is not the number, another session not this one, no id names nothing
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue(QStringLiteral("7"))), 0);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s2"), QJsonValue(7)), 0);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue()), 0);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue(99)), 0);
        // answered ("running"): the id is free for the client's next request
        jobs.callAnswered(byNumber);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue(7)), 0);
        QVERIFY(!jobs.find(byNumber)->done); // the job itself goes on
        // an ended job is not named any more
        jobs.finish(byText, QJsonObject{{QStringLiteral("success"), true}}, 5);
        QCOMPARE(jobs.jobOfOpenCall(QStringLiteral("s1"), QJsonValue(QStringLiteral("call-8"))), 0);
        jobs.callAnswered(42); // no such job: nothing happens
        QCOMPARE(jobs.count(), 3);
    }

    // The Song Builder is shared: a job tagged with its own plan request or
    // build gets only those lines - also the first one, sent inside the call
    // before the job was tagged - and no line of the same tool's other work.
    void progressByOrigin() {
        McpAsyncJobs jobs;
        const int plan = jobs.start(QStringLiteral("a"), QStringLiteral("plan_song"), 0);
        jobs.setTaggedProgress(QStringLiteral("plan:7"), QStringLiteral("Planning the song with model X..."), -1);
        jobs.setTag(plan, QStringLiteral("plan:7"));
        QCOMPARE(jobs.find(plan)->progress, QStringLiteral("Planning the song with model X..."));
        const int build = jobs.start(QStringLiteral("b"), QStringLiteral("build_song"), 0);
        jobs.setTag(build, QStringLiteral("build:2"));
        QVERIFY(jobs.find(build)->progress.isEmpty());   // the plan's line is not the build's
        // another plan request's line and the build's line stay apart
        jobs.setTaggedProgress(QStringLiteral("plan:8"), QStringLiteral("Changing the plan with model Y..."), -1);
        jobs.setTaggedProgress(QStringLiteral("build:2"), QStringLiteral("Section 3/8: Chorus (8 bars)..."), -1);
        QCOMPARE(jobs.find(plan)->progress, QStringLiteral("Planning the song with model X..."));
        QCOMPARE(jobs.find(build)->progress, QStringLiteral("Section 3/8: Chorus (8 bars)..."));
        // the untagged lines of a tool no longer reach a tagged job of it
        jobs.setProgress({QStringLiteral("plan_song"), QStringLiteral("build_song")}, QStringLiteral("untagged"), 50);
        QCOMPARE(jobs.find(build)->progress, QStringLiteral("Section 3/8: Chorus (8 bars)..."));
        QCOMPARE(jobs.find(build)->percent, -1);
        // the plan:8 line waits for its job; a later tag claims only its own
        const int late = jobs.start(QStringLiteral("c"), QStringLiteral("change_song_plan"), 0);
        jobs.setTag(late, QStringLiteral("plan:8"));
        QCOMPARE(jobs.find(late)->progress, QStringLiteral("Changing the plan with model Y..."));
        QCOMPARE(jobs.find(plan)->progress, QStringLiteral("Planning the song with model X..."));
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

    // Another client's many jobs never push a session's finished result out;
    // all sessions together still keep only so many.
    void finishedJobsAreKeptPerSession() {
        McpAsyncJobs jobs;
        const int mine = jobs.start(QStringLiteral("a"), QStringLiteral("generate_midi"), 0);
        jobs.finish(mine, QJsonObject{{QStringLiteral("success"), true}}, 1);
        for (int i = 0; i < McpAsyncJobs::kKeepFinished * 2; ++i) {
            const int id = jobs.start(QStringLiteral("b"), QStringLiteral("generate_midi"), 10 + i);
            jobs.finish(id, QJsonObject{{QStringLiteral("n"), i}}, 11 + i);
        }
        QVERIFY(jobs.find(mine, QStringLiteral("a")));
        QCOMPARE(jobs.latestFor(QStringLiteral("a"))->id, mine);

        McpAsyncJobs many;
        for (int s = 0; s < McpAsyncJobs::kKeepFinishedTotal * 2; ++s) {
            const int id = many.start(QStringLiteral("s%1").arg(s), QStringLiteral("generate_midi"), s);
            many.finish(id, QJsonObject{{QStringLiteral("success"), true}}, s + 1);
        }
        QVERIFY(many.count() <= McpAsyncJobs::kKeepFinishedTotal + 1);
    }

    // A null taskId beside a jobId: the jobId is the job meant, not the latest.
    void aNullTaskIdLeavesTheJobId() {
        QString error;
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("taskId"), QJsonValue()},
                                                       {QStringLiteral("jobId"), 3}}, &error), 3);
        QCOMPARE(McpAsyncJobs::requestedId(QJsonObject{{QStringLiteral("taskId"), QJsonValue()},
                                                       {QStringLiteral("jobId"), QJsonValue()}}, &error), 0);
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
        // beyond int: the most / nothing - clamped as a number, never an undefined conversion
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(1e12)), McpAsyncJobs::kMaxWaitSeconds);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(-1e12)), 0);
        QCOMPARE(McpAsyncJobs::waitSeconds(QJsonValue(12.9)), 12);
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
        QVERIFY(props.contains(QStringLiteral("taskId")) && props.contains(QStringLiteral("waitSeconds")));
        QVERIFY(props.contains(QStringLiteral("jobId")));   // the older name, still accepted
        QVERIFY(schema.value(QStringLiteral("required")).toArray().isEmpty());   // all optional

        // the tool that stops a job
        QCOMPARE(McpAsyncJobs::cancelToolName(), QStringLiteral("cancel_job"));
        const QJsonObject cancel = McpAsyncJobs::cancelToolSchema();
        QCOMPARE(cancel.value(QStringLiteral("name")).toString(), QStringLiteral("cancel_job"));
        QVERIFY(cancel.value(QStringLiteral("description")).toString().contains(QStringLiteral("this MCP session")));
        const QJsonObject cancelSchema = cancel.value(QStringLiteral("inputSchema")).toObject();
        QCOMPARE(cancelSchema.value(QStringLiteral("type")).toString(), QStringLiteral("object"));
        const QJsonObject cancelProps = cancelSchema.value(QStringLiteral("properties")).toObject();
        QVERIFY(cancelProps.contains(QStringLiteral("taskId")) && cancelProps.contains(QStringLiteral("jobId")));
        QVERIFY(cancelSchema.value(QStringLiteral("required")).toArray().isEmpty());
    }
};

QTEST_APPLESS_MAIN(TestMcpAsyncJobs)
#include "test_mcp_async_jobs.moc"
