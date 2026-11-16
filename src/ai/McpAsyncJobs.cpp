#include "McpAsyncJobs.h"

#include <QJsonArray>

int McpAsyncJobs::start(const QString &sessionId, const QString &tool, qint64 nowMs) {
    Job job;
    job.id = _nextId++;
    job.sessionId = sessionId;
    job.tool = tool;
    job.startedMs = nowMs;
    _jobs.append(job);
    // old finished ones go; a running job is never dropped
    int finished = 0;
    for (const Job &j : _jobs) finished += j.done ? 1 : 0;
    for (int i = 0; i < _jobs.size() && finished > kKeepFinished;) {
        if (_jobs[i].done) {
            _jobs.removeAt(i);
            --finished;
        } else {
            ++i;
        }
    }
    return job.id;
}

void McpAsyncJobs::finish(int id, const QJsonObject &result, qint64 nowMs) {
    for (Job &j : _jobs) {
        if (j.id != id || j.done) continue;
        j.done = true;
        j.doneMs = nowMs;
        j.result = result;
        return;
    }
}

void McpAsyncJobs::setProgress(const QStringList &tools, const QString &text, int percent) {
    for (Job &j : _jobs) {
        if (j.done || !tools.contains(j.tool)) continue;
        if (!text.isEmpty()) j.progress = text;
        if (percent >= 0) j.percent = qMin(100, percent);
    }
}

const McpAsyncJobs::Job *McpAsyncJobs::find(int id) const {
    for (const Job &j : _jobs)
        if (j.id == id) return &j;
    return nullptr;
}

const McpAsyncJobs::Job *McpAsyncJobs::latestFor(const QString &sessionId) const {
    for (int i = int(_jobs.size()) - 1; i >= 0; --i)
        if (_jobs[i].sessionId == sessionId) return &_jobs[i];
    return _jobs.isEmpty() ? nullptr : &_jobs.last();
}

int McpAsyncJobs::waitSeconds(const QJsonValue &value, int fallback) {
    const int wanted = value.isDouble() ? int(value.toDouble()) : fallback;
    return qBound(0, wanted, kMaxWaitSeconds);
}

QJsonObject McpAsyncJobs::runningJson(const Job &job, qint64 nowMs) {
    QJsonObject o;
    o[QStringLiteral("status")] = QStringLiteral("running");
    o[QStringLiteral("jobId")] = job.id;
    o[QStringLiteral("tool")] = job.tool;
    o[QStringLiteral("runningForSeconds")] = int(qMax<qint64>(0, nowMs - job.startedMs) / 1000);
    if (!job.progress.isEmpty()) o[QStringLiteral("progress")] = job.progress;
    if (job.percent >= 0) o[QStringLiteral("percent")] = job.percent;
    o[QStringLiteral("next")] = QStringLiteral(
        "The job is still running in the editor - this is not an error and nothing is lost. Do NOT call %1 "
        "again. Call %2 with jobId %3: it waits for the end (up to waitSeconds) and then returns %1's result; "
        "while the status is still \"running\" tell the user the progress and call it again.")
        .arg(job.tool, statusToolName()).arg(job.id);
    return o;
}

QJsonObject McpAsyncJobs::doneJson(const Job &job) {
    QJsonObject o;
    o[QStringLiteral("status")] = QStringLiteral("done");
    o[QStringLiteral("jobId")] = job.id;
    o[QStringLiteral("tool")] = job.tool;
    o[QStringLiteral("tookSeconds")] = int(qMax<qint64>(0, job.doneMs - job.startedMs) / 1000);
    o[QStringLiteral("result")] = job.result;
    // an error of the tool is this answer's error too
    if (isError(job)) o[QStringLiteral("success")] = false;
    return o;
}

QJsonObject McpAsyncJobs::noneJson() {
    return QJsonObject{{QStringLiteral("status"), QStringLiteral("none")},
                       {QStringLiteral("note"),
                        QStringLiteral("No long-running job was started in this editor session.")}};
}

bool McpAsyncJobs::isError(const Job &job) {
    return job.done && job.result.contains(QStringLiteral("success"))
           && !job.result.value(QStringLiteral("success")).toBool()
           && !job.result.contains(QStringLiteral("decisionNeeded"));
}

QString McpAsyncJobs::statusToolName() {
    return QStringLiteral("get_job_status");
}

QJsonObject McpAsyncJobs::statusToolSchema() {
    QJsonObject t;
    t[QStringLiteral("name")] = statusToolName();
    t[QStringLiteral("description")] = QStringLiteral(
        "The state of a long-running job: a transcription, a comparison with a recording, a generation or a "
        "song build can take minutes, longer than a tool call may. Such a tool answers with status \"running\" "
        "when it is not done in time; this tool then reports how far it is (status \"running\" with the "
        "progress line and percentage the editor shows) and, once it is finished, returns the job's result "
        "(status \"done\", the tool's own answer under `result`). It waits for the end up to `waitSeconds`, "
        "so there is no need to call it in a tight loop. Use it also after a tool call timed out on your "
        "side: the job went on in the editor.");
    QJsonObject props;
    props[QStringLiteral("jobId")] = QJsonObject{
        {QStringLiteral("type"), QStringLiteral("integer")},
        {QStringLiteral("description"),
         QStringLiteral("The jobId from the \"running\" answer. Omit it for the latest job.")}};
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
