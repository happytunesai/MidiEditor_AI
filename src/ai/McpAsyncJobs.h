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
 * - otherwise it answers with status "running": the job's number, how long
 *   it has been at it, the progress line and percentage the editor shows, and
 *   what to do next;
 * - get_job_status then reports the same - waiting up to `waitSeconds` for
 *   the end, so an agent need not poll in a tight loop - and, once the job is
 *   done, hands over the tool's result.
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

class McpAsyncJobs {
public:
    struct Job {
        int id = 0;
        QString sessionId;
        QString tool;
        qint64 startedMs = 0;
        bool done = false;
        qint64 doneMs = 0;
        QJsonObject result;   ///< the tool's own result, once done
        QString progress;     ///< the editor's status line for it
        int percent = -1;     ///< 0..100, -1 = not known
    };

    /** How long a call waits for the end before it reports "running": under
     *  the one minute many clients allow a tool call. */
    static constexpr int kDefaultWaitSeconds = 45;
    /** The longest get_job_status waits when asked to. */
    static constexpr int kMaxWaitSeconds = 280;
    /** Finished jobs kept for a later get_job_status. */
    static constexpr int kKeepFinished = 8;

    /** A new job; returns its number (1, 2, ...). */
    int start(const QString &sessionId, const QString &tool, qint64 nowMs);
    /** The job is done - with a result or an error, both are its result. */
    void finish(int id, const QJsonObject &result, qint64 nowMs);
    /** The editor's status line / percentage for the running jobs of \a tools
     *  (an empty text or a negative percentage leaves that part as it is). */
    void setProgress(const QStringList &tools, const QString &text, int percent);

    const Job *find(int id) const;
    /** The job get_job_status means without a number: the session's latest,
     *  else the latest of any session (one client, reconnected). */
    const Job *latestFor(const QString &sessionId) const;
    int count() const { return int(_jobs.size()); }

    /** `waitSeconds` as given: missing or no number = \a fallback, clamped to
     *  0..kMaxWaitSeconds. */
    static int waitSeconds(const QJsonValue &value, int fallback = kDefaultWaitSeconds);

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

private:
    QList<Job> _jobs;
    int _nextId = 1;
};

#endif // MCPASYNCJOBS_H
