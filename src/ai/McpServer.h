#ifndef MCPSERVER_H
#define MCPSERVER_H

#include <QObject>
#include <QJsonArray>
#include <QJsonObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include <QDateTime>
#include <QPointer>
#include <QTimer>

#include "McpAsyncJobs.h"
#include "McpSessionTable.h"

class MidiFile;
class MidiPilotWidget;

/**
 * \class McpServer
 *
 * \brief MCP (Model Context Protocol) server for MidiEditor AI.
 *
 * Exposes MidiEditor's MIDI editing tools via the MCP 2025-03-26 protocol
 * so that any MCP-compatible client (Claude Desktop, VS Code Copilot, Cursor,
 * etc.) can discover and invoke them.
 *
 * Transport: Streamable HTTP over a single /mcp endpoint.
 * - POST /mcp -> JSON-RPC 2.0 request/response
 * - GET  /mcp -> SSE stream for server-initiated notifications
 *
 * Security: localhost-only, Origin header validation, optional Bearer token,
 * rate limiting (100 calls/min per session).
 */
class McpServer : public QObject {
    Q_OBJECT

public:
    explicit McpServer(QObject *parent = nullptr);
    ~McpServer() override;

    /** Start listening on the configured port. Returns true on success. */
    bool start(quint16 port = 9420);

    /** Stop the server and disconnect all clients. */
    void stop();

    /** Whether the server is currently listening. */
    bool isRunning() const;

    /** The port the server is listening on (0 if not running). */
    quint16 port() const;

    /** Set the current MIDI file reference (updated on file load). */
    void setFile(MidiFile *file);

    /** Phase 28 (editor groups): a document was closed - drop it as the bound
     *  document of any session so no session keeps acting on a freed file. */
    void forgetFile(MidiFile *file);

    /** Set the MidiPilot widget reference (for tool execution). */
    void setWidget(MidiPilotWidget *widget);

    /** Set the authentication token. Empty = no auth required. */
    void setAuthToken(const QString &token);
    QString authToken() const;

    /** Generate a random auth token. */
    static QString generateToken();

    /** Get the MCP client config JSON snippet for user convenience. */
    QString clientConfigSnippet() const;

    /** Number of active sessions. */
    int sessionCount() const;

    /** Phase 46: tell every connected client the tool list changed
     *  (notifications/tools/list_changed). Public because the trigger lives
     *  outside the server: MainWindow forwards MidiPilot's ffxivModeChanged
     *  here - the FFXIV tool bundle appears/disappears with the mode. */
    void broadcastToolsChanged();

signals:
    void started(quint16 port);
    void stopped();
    void clientConnected(const QString &sessionId);
    void clientDisconnected(const QString &sessionId);
    /** Emitted after every tools/call on the GUI thread. \a client is the
     *  client's name from initialize (may be empty); \a detail is the written
     *  or opened path for the document tools, else the error of a failed
     *  call. v2.5.0: MainWindow shows it as a status-bar line. */
    void toolCalled(const QString &sessionId, const QString &client,
                    const QString &toolName, bool success, const QString &detail);
    void logMessage(const QString &message);

private slots:
    void onNewConnection();

private:
    // HTTP parsing
    struct HttpRequest {
        QString method;        // GET, POST, DELETE
        QString path;          // /mcp
        QMap<QString, QString> headers;
        QByteArray body;
        bool valid = false;
    };

    // Session bookkeeping lives in McpSessionTable, which never touches a
    // socket: closing a stream while holding the session lock re-entered the
    // lock from the disconnected handler (SP-06).
    using Session = McpSessionTable::Session;

    HttpRequest parseHttpRequest(const QByteArray &data);
    void handleClient(QTcpSocket *socket);
    /** Handles the first complete request in \a socket's buffer, if there is one.
     *  \return true when it did and more bytes follow (a pipelined next request). */
    bool takeRequest(QTcpSocket *socket);
    void processHttpRequest(QTcpSocket *socket, const HttpRequest &req);

    // HTTP responses
    void sendJsonResponse(QTcpSocket *socket, int statusCode,
                          const QJsonObject &body,
                          const QString &sessionId = QString(),
                          const QString &allowOrigin = QString());
    void sendErrorResponse(QTcpSocket *socket, int httpStatus,
                           const QString &message);
    void sendSseEvent(QTcpSocket *socket, const QJsonObject &data);

    // JSON-RPC 2.0
    QJsonObject handleJsonRpc(const QJsonObject &request, Session &session);
    QJsonObject makeJsonRpcError(const QJsonValue &id, int code, const QString &message);
    QJsonObject makeJsonRpcResult(const QJsonValue &id, const QJsonObject &result);

    // MCP method handlers
    QJsonObject handleInitialize(const QJsonObject &params, Session &session);
    QJsonObject handleToolsList(const QJsonObject &params);
    QJsonObject handleToolsCall(const QJsonObject &params, Session &session);
    QJsonObject handleResourcesList(const QJsonObject &params);
    QJsonObject handleResourcesRead(const QJsonObject &params, Session &session);

    // Security
    bool validateOrigin(const HttpRequest &req);
    bool validateAuth(const HttpRequest &req);
    bool checkRateLimit(Session &session);

    // Tool schema conversion (OpenAI -> MCP format)
    QJsonArray convertToolSchemas();

    // Session management
    QString createSession();
    Session *findSession(const QString &id);
    void removeSession(const QString &id);
    void cleanupStaleSessions();

    QTcpServer *_server = nullptr;    ///< 127.0.0.1 - the server's state
    QTcpServer *_server6 = nullptr;   ///< ::1 on the same port, when available
    MidiFile *_file = nullptr;
    MidiPilotWidget *_widget = nullptr;
    QString _authToken;
    quint16 _port = 0;

    McpSessionTable _sessions;
    QMap<QTcpSocket *, QByteArray> _pendingData;

    // Where the JSON-RPC request being handled came from - set around
    // handleJsonRpc() so an asynchronous tool (MidiCreator's
    // generate_midi) can answer later on the same connection.
    struct ReplyContext {
        QPointer<QTcpSocket> socket;
        QJsonValue id;
        QString sessionId;
        QString origin;
    };
    ReplyContext _currentReply;

    // Long tool calls (McpAsyncJobs): a transcription or a song build outlasts
    // a client's time limit for one call. The jobs, and the requests that are
    // waiting for one of them - each with the timer that ends its wait.
    struct JobWaiter {
        int jobId = 0;
        ReplyContext reply;
        QTimer *timer = nullptr;
        bool statusTool = false;   ///< get_job_status: the result goes inside its answer
        QString clientName;
    };
    McpAsyncJobs _jobs;
    QList<JobWaiter> _jobWaiters;
    bool _jobProgressConnected = false;
    /** Answers \a reply when the job ends, or after \a seconds with its state. */
    void waitForJob(int jobId, const ReplyContext &reply, int seconds, bool statusTool, const QString &clientName);
    void answerJobWaiters(int jobId);
    void answerJobWaiter(const JobWaiter &waiter);
    /** A request on \a socket is still waiting for its job: what the client
     *  sent after it is answered only then (answers go in request order). */
    bool answerPending(const QTcpSocket *socket) const;
    /** Handles what \a socket sent while one of its requests waited. */
    void resumeRequests(QTcpSocket *socket);
    /** The tool get_job_status. */
    QJsonObject jobStatusCall(const QJsonObject &args, Session &session);
    /** The tool cancel_job. */
    QJsonObject cancelJobCall(const QJsonObject &args, Session &session);
    /** The job a get_job_status / cancel_job call names (taskId, or jobId by
     *  its older name), in \a session only; null with \a answer (and
     *  \a isError) filled when there is none. */
    const McpAsyncJobs::Job *requestedJob(const QJsonObject &args, const Session &session, QJsonObject *answer,
                                          bool *isError);
    /** Ends \a sessionId's running job \a jobId as cancelled (\a reason), stops
     *  it in the editor through its cancel handle and answers its waiters. */
    void cancelJob(int jobId, const QString &sessionId, const QString &reason);
    /** The editor's status lines become the running jobs' progress. */
    void connectJobProgress();

    QTimer _cleanupTimer;

    static const int MAX_RATE_PER_MINUTE = 100;
    static const int SESSION_TIMEOUT_SECS = 3600;  // 1 hour
    /** Sessions held at once. A client that calls initialize again and again
     *  (every call opened a session that lived for an hour) pushes out the one
     *  idle longest instead of growing the table without bound. */
    static const int MAX_SESSIONS = 32;

    /** Before a new session: expired ones go, then - while the table is still
     *  full - the one idle longest (its jobs keep running, as on expiry). */
    void makeRoomForSession();
};

#endif // MCPSERVER_H
