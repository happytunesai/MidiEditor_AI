#include "McpAsyncJobs.h"

#include <QHash>
#include <QJsonArray>

#include <climits>
#include <cmath>

int McpAsyncJobs::start(const QString &sessionId, const QString &tool, qint64 nowMs, const QJsonValue &requestId) {
    Job job;
    job.id = _nextId++;
    job.sessionId = sessionId;
    job.tool = tool;
    job.startedMs = nowMs;
    // JSON-RPC ids are numbers or strings; a call without one has nothing a
    // cancellation could name
    if (requestId.isDouble() || requestId.isString()) {
        job.requestId = requestId;
        job.callOpen = true;
    }
    _jobs.append(job);
    // Old finished ones go, counted per session: another client's jobs must
    // not push a session's results out before it asked for them. Past a
    // ceiling for all sessions together the oldest go as well - sessions that
    // ended leave theirs behind. A running job is never dropped.
    QHash<QString, int> keptOfSession;
    int keptTotal = 0;
    for (int i = int(_jobs.size()) - 1; i >= 0; --i) {
        if (!_jobs[i].done) continue;
        int &kept = keptOfSession[_jobs[i].sessionId];
        if (kept >= kKeepFinished || keptTotal >= kKeepFinishedTotal) {
            _jobs.removeAt(i);
            continue;
        }
        ++kept;
        ++keptTotal;
    }
    return job.id;
}

McpAsyncJobs::Job *McpAsyncJobs::findRunning(int id) {
    for (Job &j : _jobs) {
        if (j.id == id && !j.done) return &j;
    }
    return nullptr;
}

void McpAsyncJobs::finish(int id, const QJsonObject &result, qint64 nowMs) {
    Job *j = findRunning(id);
    if (!j) return;
    j->done = true;
    j->doneMs = nowMs;
    j->result = result;
    j->canceller = nullptr; // nothing left to stop
}

void McpAsyncJobs::setCanceller(int id, std::function<void()> canceller) {
    if (Job *j = findRunning(id)) {
        j->canceller = std::move(canceller);
    }
}

bool McpAsyncJobs::cancel(int id, const QString &sessionId, const QJsonObject &result, qint64 nowMs,
                          std::function<void()> *canceller) {
    if (canceller) *canceller = nullptr;
    Job *j = findRunning(id);
    if (!j || j->sessionId != sessionId) return false;
    if (canceller) *canceller = j->canceller;
    j->canceller = nullptr;
    j->done = true;
    j->cancelled = true;
    j->doneMs = nowMs;
    j->result = result;
    return true;
}

void McpAsyncJobs::callAnswered(int id) {
    for (Job &j : _jobs) {
        if (j.id == id) {
            j.callOpen = false;
            return;
        }
    }
}

int McpAsyncJobs::jobOfOpenCall(const QString &sessionId, const QJsonValue &requestId) const {
    if (!requestId.isDouble() && !requestId.isString()) {
        return 0;
    }
    // A number and a string never name the same request ("7" is not the id
    // 7); numbers compare by value, however the client wrote them.
    const auto sameId = [&requestId](const QJsonValue &id) {
        if (id.isDouble() && requestId.isDouble()) return id.toDouble() == requestId.toDouble();
        return id.isString() && requestId.isString() && id.toString() == requestId.toString();
    };
    for (const Job &j : _jobs) {
        if (!j.done && j.callOpen && j.sessionId == sessionId && sameId(j.requestId)) {
            return j.id;
        }
    }
    return 0;
}

QList<int> McpAsyncJobs::runningFor(const QString &sessionId) const {
    QList<int> ids;
    for (const Job &j : _jobs) {
        if (!j.done && j.sessionId == sessionId) ids.append(j.id);
    }
    return ids;
}

void McpAsyncJobs::setProgress(const QStringList &tools, const QString &text, int percent) {
    for (Job &j : _jobs) {
        if (j.done || !j.tag.isEmpty() || !tools.contains(j.tool)) continue;
        if (!text.isEmpty()) j.progress = text;
        if (percent >= 0) j.percent = qMin(100, percent);
    }
}

void McpAsyncJobs::setTag(int id, const QString &tag) {
    Job *j = findRunning(id);
    if (!j) return;
    j->tag = tag;
    // the line the work sent while the call that started it was still running
    if (!tag.isEmpty() && tag == _unclaimedTag) {
        j->progress = _unclaimedText;
        _unclaimedTag.clear();
        _unclaimedText.clear();
    }
}

void McpAsyncJobs::setTaggedProgress(const QString &tag, const QString &text, int percent) {
    if (tag.isEmpty()) return;
    bool reached = false;
    for (Job &j : _jobs) {
        if (j.done || j.tag != tag) continue;
        reached = true;
        if (!text.isEmpty()) j.progress = text;
        if (percent >= 0) j.percent = qMin(100, percent);
    }
    if (!reached && !text.isEmpty()) {
        // work starts inside the tool call, before its job is tagged: its
        // first line is kept for the job that claims the tag next
        _unclaimedTag = tag;
        _unclaimedText = text;
    }
}

const McpAsyncJobs::Job *McpAsyncJobs::find(int id) const {
    for (const Job &j : _jobs)
        if (j.id == id) return &j;
    return nullptr;
}

const McpAsyncJobs::Job *McpAsyncJobs::find(int id, const QString &sessionId) const {
    const Job *j = find(id);
    return j && j->sessionId == sessionId ? j : nullptr;
}

const McpAsyncJobs::Job *McpAsyncJobs::latestFor(const QString &sessionId) const {
    // Only the session's own: a client that has none must not wait on, or be
    // handed, another client's job as if it were its own.
    for (int i = int(_jobs.size()) - 1; i >= 0; --i)
        if (_jobs[i].sessionId == sessionId) return &_jobs[i];
    return nullptr;
}

int McpAsyncJobs::waitSeconds(const QJsonValue &value, int fallback) {
    if (!value.isDouble()) {
        return qBound(0, fallback, kMaxWaitSeconds);
    }
    const double wanted = value.toDouble();
    if (!std::isfinite(wanted)) {
        return qBound(0, fallback, kMaxWaitSeconds);
    }
    // clamped as a double: converting 1e12 to an int is undefined
    return int(qBound(0.0, wanted, double(kMaxWaitSeconds)));
}

int McpAsyncJobs::requestedId(const QJsonObject &args, QString *error) {
    // A null taskId names nothing: a jobId sent beside it is the job meant,
    // not "the latest" (cancel_job would stop another job than asked).
    const QJsonValue task = args.value(QStringLiteral("taskId"));
    const QString name = !task.isUndefined() && !task.isNull() ? QStringLiteral("taskId") : QStringLiteral("jobId");
    const QJsonValue v = args.value(name);
    if (v.isUndefined() || v.isNull()) {
        return 0;
    }
    double d = 0.0;
    bool number = false;
    if (v.isDouble()) {
        d = v.toDouble();
        number = true;
    } else if (v.isString()) {
        d = v.toString().trimmed().toDouble(&number);
    }
    // checked as a double: a value outside int would be undefined to convert
    if (!number || !std::isfinite(d) || d < 1.0 || d > double(INT_MAX) || std::floor(d) != d) {
        if (error) {
            *error = QStringLiteral("%1 must be a whole number from 1 - the taskId of a \"running\" answer.").arg(name);
        }
        return -1;
    }
    return int(d);
}

QJsonObject McpAsyncJobs::runningJson(const Job &job, qint64 nowMs) {
    QJsonObject o;
    o[QStringLiteral("status")] = QStringLiteral("running");
    o[QStringLiteral("taskId")] = job.id;
    o[QStringLiteral("tool")] = job.tool;
    o[QStringLiteral("runningForSeconds")] = int(qMax<qint64>(0, nowMs - job.startedMs) / 1000);
    if (!job.progress.isEmpty()) o[QStringLiteral("progress")] = job.progress;
    if (job.percent >= 0) o[QStringLiteral("percent")] = job.percent;
    o[QStringLiteral("next")] = QStringLiteral(
        "The job is still running in the editor - this is not an error and nothing is lost. Do NOT call %1 "
        "again. Call %2 with taskId %3: it waits for the end (up to waitSeconds) and then returns %1's result; "
        "while the status is still \"running\" tell the user the progress and call it again. %4 with taskId "
        "%3 stops it.")
        .arg(job.tool, statusToolName()).arg(job.id).arg(cancelToolName());
    return o;
}

QJsonObject McpAsyncJobs::doneJson(const Job &job) {
    QJsonObject o;
    o[QStringLiteral("status")] = job.cancelled ? QStringLiteral("cancelled") : QStringLiteral("done");
    o[QStringLiteral("taskId")] = job.id;
    o[QStringLiteral("tool")] = job.tool;
    o[QStringLiteral("tookSeconds")] = int(qMax<qint64>(0, job.doneMs - job.startedMs) / 1000);
    o[QStringLiteral("result")] = job.result;
    // an error of the tool is this answer's error too
    if (isError(job)) o[QStringLiteral("success")] = false;
    // the tool's own id is the one its follow-up tools take
    if (job.result.contains(QStringLiteral("jobId"))) {
        o[QStringLiteral("note")] = QStringLiteral(
            "result.jobId is the generator's job - pass that one to get_generated_variant and "
            "apply_generated_variant, not this taskId.");
    }
    return o;
}

QJsonObject McpAsyncJobs::noneJson() {
    return QJsonObject{{QStringLiteral("status"), QStringLiteral("none")},
                       {QStringLiteral("note"),
                        QStringLiteral("No long-running job was started in this MCP session.")}};
}

bool McpAsyncJobs::isError(const Job &job) {
    return job.done && job.result.contains(QStringLiteral("success"))
           && !job.result.value(QStringLiteral("success")).toBool()
           && !job.result.contains(QStringLiteral("decisionNeeded"));
}

QString McpAsyncJobs::statusToolName() {
    return QStringLiteral("get_job_status");
}

QString McpAsyncJobs::cancelToolName() {
    return QStringLiteral("cancel_job");
}

namespace {

// The id argument both job tools take: "taskId", and "jobId" as its older name.
QJsonObject idProperties(const QString &taskIdText) {
    QJsonObject props;
    props[QStringLiteral("taskId")] = QJsonObject{
        {QStringLiteral("type"), QStringLiteral("integer")},
        {QStringLiteral("description"), taskIdText}};
    props[QStringLiteral("jobId")] = QJsonObject{
        {QStringLiteral("type"), QStringLiteral("integer")},
        {QStringLiteral("description"),
         QStringLiteral("The older name of taskId, still accepted. Not the jobId inside a generate_midi result.")}};
    return props;
}

} // namespace

QJsonObject McpAsyncJobs::statusToolSchema() {
    QJsonObject t;
    t[QStringLiteral("name")] = statusToolName();
    t[QStringLiteral("description")] = QStringLiteral(
        "The state of a long-running job: a transcription, a comparison with a recording, a generation or a "
        "song build can take minutes, longer than a tool call may. Such a tool answers with status \"running\" "
        "and a taskId when it is not done in time; this tool then reports how far it is (status \"running\" "
        "with the progress line and percentage the editor shows) and, once it is finished, returns the job's "
        "result (status \"done\", the tool's own answer under `result`). It waits for the end up to "
        "`waitSeconds`, so there is no need to call it in a tight loop. Use it also after a tool call timed out "
        "on your side: the job went on in the editor. It reports only jobs this MCP session started.");
    QJsonObject props = idProperties(
        QStringLiteral("The taskId from the \"running\" answer. Omit it for this session's latest job."));
    props[QStringLiteral("waitSeconds")] = QJsonObject{
        {QStringLiteral("type"), QStringLiteral("integer")},
        {QStringLiteral("description"),
         QStringLiteral("How long to wait for the job's end before answering \"running\" again: 0 to %1, "
                        "default %2. Stay below your own time limit for a tool call - many clients allow "
                        "60 seconds; raise it only when you know yours allows more.")
             .arg(kMaxWaitSeconds).arg(kDefaultWaitSeconds)}};
    QJsonObject schema;
    schema[QStringLiteral("type")] = QStringLiteral("object");
    schema[QStringLiteral("properties")] = props;
    schema[QStringLiteral("required")] = QJsonArray();
    t[QStringLiteral("inputSchema")] = schema;
    return t;
}

QJsonObject McpAsyncJobs::cancelToolSchema() {
    QJsonObject t;
    t[QStringLiteral("name")] = cancelToolName();
    t[QStringLiteral("description")] = QStringLiteral(
        "Stops a long-running job this MCP session started - a generation, a plan request, a song build, a "
        "transcription or a comparison - as Stop in the editor would. What a stopped song build already "
        "wrote stays in its tab (the Song Plan tab can resume it); a stopped generation or transcription "
        "leaves nothing behind. Answers status \"cancelled\", or the job's state when it had already ended. "
        "Use it when the user asks to stop, instead of leaving the job to run.");
    QJsonObject schema;
    schema[QStringLiteral("type")] = QStringLiteral("object");
    schema[QStringLiteral("properties")] = idProperties(
        QStringLiteral("The taskId from the \"running\" answer. Omit it for this session's latest job."));
    schema[QStringLiteral("required")] = QJsonArray();
    t[QStringLiteral("inputSchema")] = schema;
    return t;
}
