#ifndef MCPASYNCJOBS_H
#define MCPASYNCJOBS_H

/*
 * Long tool calls over MCP.
 *
 * A transcription or a whole song can take many minutes, and an MCP client
 * gives up on a tool call after its own time limit (one minute with many,
 * five with others) - the job then goes on in the editor, but the agent that
 * started it hears nothing more. So a tool that finishes asynchronously
 * (ToolDefinitions::isAsyncTool) does not keep its caller waiting for as long
 * as it takes:
 * - it answers with its result when it is done within kDefaultWaitSeconds;
 * - otherwise it answers with status "running": the job's taskId, how long
 *   it has been at it, the progress line and percentage the editor shows, and
 *   what to do next;
 * - get_job_status then reports the same - waiting up to `waitSeconds` for
 *   the end, so an agent need not poll in a tight loop - and, once the job is
 *   done, hands over the tool's result;
 * - cancel_job stops it, as Stop in the editor would.
 *
 * The id is called "taskId": a generation's own result carries a "jobId" of
 * the generator (for get_generated_variant / apply_generated_variant), and
 * one name for two counters invites applying the wrong one. "jobId" is still
 * accepted as the argument, for clients written against the older name.
 *
 * A job belongs to the MCP session that started it: only that session sees,
 * waits for or cancels it - another client never receives someone else's
 * result as its own.
 *
 * A client that gives up on a tool call it is still waiting for sends
 * notifications/cancelled with that call's request id: the job the call
 * started stops as with cancel_job. Once the call was answered (with the
 * result or with "running"), its id no longer names the job - a client may
 * use the id again for a new request - and cancel_job is the way.
 *
 * This class is the bookkeeping, without sockets or timers (McpServer has
 * those): which jobs there are, how far they are, their results. Times are
 * passed in as milliseconds so it can be tested.
 */

#include <QJsonObject>
#include <QJsonValue>
#include <QList>
#include <QString>
#include <QStringList>

#include <functional>

class McpAsyncJobs {
public:
    struct Job {
        int id = 0;
        QString sessionId;
        QString tool;
        qint64 startedMs = 0;
        bool done = false;
        bool cancelled = false;
        qint64 doneMs = 0;
        QJsonObject result;   ///< the tool's own result, once done
        QString progress;     ///< the editor's status line for it
        int percent = -1;     ///< 0..100, -1 = not known
        /** Whose progress lines are this job's ("plan:3", "build:2"); empty =
         *  the lines of its tool reach it (setProgress()). */
        QString tag;
        std::function<void()> canceller;  ///< what stops it in the editor
        QJsonValue requestId;  ///< the JSON-RPC id of the tools/call that started it
        bool callOpen = false; ///< that call has not been answered yet
    };

    /** How long a call waits for the end before it reports "running": under
     *  the one minute many clients allow a tool call. */
    static constexpr int kDefaultWaitSeconds = 45;
    /** The longest get_job_status waits when asked to. */
    static constexpr int kMaxWaitSeconds = 280;
    /** Finished jobs kept per session for a later get_job_status. */
    static constexpr int kKeepFinished = 8;
    /** Finished jobs kept for all sessions together. */
    static constexpr int kKeepFinishedTotal = 32;

    /** A new job; returns its number (1, 2, ...). \a requestId: the JSON-RPC
     *  id of the call that started it (a number or a string; anything else =
     *  none), whose answer is still to come. */
    int start(const QString &sessionId, const QString &tool, qint64 nowMs,
              const QJsonValue &requestId = QJsonValue());
    /** The call that started job \a id got its answer (the result, or
     *  "running"): from now on its request id no longer names the job. */
    void callAnswered(int id);
    /** The running job whose starting call \a requestId is still waiting for
     *  its answer in \a sessionId - what notifications/cancelled means; 0 =
     *  none (unknown, already answered, another session's, or ended). */
    int jobOfOpenCall(const QString &sessionId, const QJsonValue &requestId) const;
    /** The job is done - with a result or an error, both are its result. */
    void finish(int id, const QJsonObject &result, qint64 nowMs);
    /** What stops the running job \a id (the tool's cancel handle). */
    void setCanceller(int id, std::function<void()> canceller);
    /** Ends the running job \a id of \a sessionId as cancelled, with
     *  \a result. Returns false when it is not running (or not that
     *  session's). \a canceller gets its cancel handle, to be called by the
     *  caller once this returns - stopping a job sends signals that may reach
     *  this bookkeeping again. */
    bool cancel(int id, const QString &sessionId, const QJsonObject &result, qint64 nowMs,
                std::function<void()> *canceller);
    /** The running jobs of \a sessionId (ids). */
    QList<int> runningFor(const QString &sessionId) const;

    /** The editor's status line / percentage for the running jobs of \a tools
     *  without a tag (an empty text or a negative percentage leaves that part
     *  as it is). */
    void setProgress(const QStringList &tools, const QString &text, int percent);
    /** Ties the job to the progress lines of \a tag (one plan request, one
     *  build): another caller's work on the same tool no longer reaches it.
     *  The last line \a tag sent before any job had it becomes its progress -
     *  the work starts inside the call, before the job is tagged. */
    void setTag(int id, const QString &tag);
    /** The editor's status line for the running jobs tagged \a tag. */
    void setTaggedProgress(const QString &tag, const QString &text, int percent);

    /** Any session's job (the bookkeeping's own lookup). */
    const Job *find(int id) const;
    /** \a sessionId's job \a id; null for another session's. */
    const Job *find(int id, const QString &sessionId) const;
    /** The job get_job_status / cancel_job mean without a number: the
     *  session's latest - null when the session started none (never another
     *  session's). */
    const Job *latestFor(const QString &sessionId) const;
    int count() const { return int(_jobs.size()); }

    /** `waitSeconds` as given: missing or no number = \a fallback, clamped to
     *  0..kMaxWaitSeconds (as a number first - a huge value is the most, not
     *  an undefined conversion). */
    static int waitSeconds(const QJsonValue &value, int fallback = kDefaultWaitSeconds);
    /** The job a call names: "taskId", else "jobId" (the older name) - a
     *  whole number from 1, also written as text. 0 = none named (the
     *  session's latest); -1 = not a valid id, \a error says why. */
    static int requestedId(const QJsonObject &args, QString *error);

    /** The answer while a job runs. */
    static QJsonObject runningJson(const Job &job, qint64 nowMs);
    /** get_job_status' answer for a finished job: the tool's result inside. */
    static QJsonObject doneJson(const Job &job);
    /** get_job_status' answer when there is no job to report. */
    static QJsonObject noneJson();
    /** True when the result a job ended with is an error (success: false). */
    static bool isError(const Job &job);

    /** The name and the MCP schema of the status tool. */
    static QString statusToolName();
    static QJsonObject statusToolSchema();
    /** The name and the MCP schema of the tool that stops a job. */
    static QString cancelToolName();
    static QJsonObject cancelToolSchema();

private:
    Job *findRunning(int id);
    QList<Job> _jobs;
    int _nextId = 1;
    QString _unclaimedTag;   ///< a tag whose line reached no job yet
    QString _unclaimedText;  ///< ... and that line
};

#endif // MCPASYNCJOBS_H
