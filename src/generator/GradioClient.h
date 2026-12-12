#ifndef GRADIOCLIENT_H
#define GRADIOCLIENT_H

/*
 * MidiCreator (issue #16): a minimal client for
 * Gradio apps - Hugging Face Spaces or a locally started Gradio server.
 *
 * It speaks the queue protocol the Gradio web page itself uses (sse_v3):
 *   POST <prefix>/upload                      multipart field "files" -> server path
 *   POST <prefix>/queue/join                  {data, fn_index, session_hash} -> event_id
 *   GET  <prefix>/queue/data?session_hash=S   SSE: estimation, process_starts,
 *                                             process_generating, process_completed,
 *                                             heartbeat, close_stream
 *   GET  FileData.url                         generated files
 * What a server answers is untrusted: a file address is fetched only when
 * acceptsFileUrl() says so, bodies and the stream buffer have a size limit,
 * and server text in an error is shortened and marked (serverText()).
 * Every error is a UiText (Phase 54, the display bridge): english() for the
 * AI tools' results and the log, display() for the status line. Its kind says
 * what failed (HttpStatus with the status, Network, Timeout, Quota, Other);
 * the server's own words are a value inserted into the sentence, never part
 * of its template, and never read back.
 * The simpler /call/<api> route binds every call to a throwaway session of
 * its own, so per-session State (midi-composer keeps the prompt mode and the
 * generated sequences there) would not survive from one call to the next.
 *
 * All requests run on the GUI thread (QNetworkAccessManager is asynchronous).
 * cancel() aborts everything in flight; the callbacks of aborted requests are
 * not called. A cancelled call keeps running on the server and still costs
 * GPU quota - Gradio has no cancel that reaches a running ZeroGPU job.
 *
 * A Space that is waking up answers 503 for a while (and so does a Gradio
 * queue that is full): reading /config, an upload and joining the queue are
 * repeated then, with a growing pause (startingRetryDelayMs(), retrying()
 * says so for the status line), until the Space answers or the pauses are
 * used up. Nothing has started on the server when such a request is refused,
 * so repeating it cannot run anything twice.
 * After a failure, failureStatus() / failureIsTransient() tell a caller
 * whether repeating its own request may help; downloadAll() repeats each file
 * itself and keeps what arrived.
 */

#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QNetworkRequest>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QUrl>

#include <functional>
#include <memory>

#include "../UiText.h"

class QNetworkAccessManager;
class QNetworkReply;

class GradioClient : public QObject {
    Q_OBJECT

public:
    explicit GradioClient(QObject *parent = nullptr);
    ~GradioClient() override;

    /** Root of the Gradio app, e.g. https://skytnt-midi-composer.hf.space */
    void setRootUrl(const QUrl &root);
    QUrl rootUrl() const;
    /** Optional Hugging Face token. Sent ONLY over https to the configured
     *  Space and huggingface.co (sendsTokenTo()), never to a custom server. */
    void setToken(const QString &token);
    /** API prefix from /config ("/gradio_api" since Gradio 5). */
    void setApiPrefix(const QString &prefix);
    QString apiPrefix() const;

    using JsonCallback = std::function<void(bool ok, const QJsonObject &obj, const UiText &error)>;
    using UploadCallback = std::function<void(bool ok, const QString &serverPath, const UiText &error)>;
    using BytesCallback = std::function<void(bool ok, const QByteArray &bytes, const UiText &error)>;
    using MessageCallback = std::function<void(const QJsonObject &msg)>;
    using PredictCallback = std::function<void(bool ok, const QJsonArray &data, const UiText &error)>;

    /** GET <root>/config - the app's components and event handlers. Fails
     *  right away for a root whose files could not be fetched later
     *  (acceptsFileUrl()), before a run spends GPU time. A 503 of a starting
     *  Space is waited out. */
    void fetchConfig(JsonCallback done);
    /** GET https://huggingface.co/api/spaces/<spaceId> - runtime.stage etc. */
    void fetchSpaceInfo(const QString &spaceId, JsonCallback done);
    /** Uploads one file; \a done receives the server-side path. A 503 of a
     *  starting Space is waited out. */
    void upload(const QByteArray &bytes, const QString &fileName, UploadCallback done);
    /** Runs event handler \a fnIndex with \a data (every input, State slots as
     *  null) in session \a sessionHash. \a onMessage sees every queue message
     *  of this event (estimation, process_starts, process_generating, ...).
     *  Joining the queue waits out a 503 of a starting Space. */
    void predict(int fnIndex, const QJsonArray &data, const QString &sessionHash,
                 MessageCallback onMessage, PredictCallback done);
    /** Downloads one generated file. An address acceptsFileUrl() refuses is
     *  not requested at all: \a done gets the reason. */
    void download(const QUrl &url, BytesCallback done);
    /** \a files: the ones that arrived, in the order of the addresses (a lost
     *  one is left out); \a lost: how many could not be fetched; \a firstError:
     *  why the first of those failed (empty when none did). */
    using FilesCallback = std::function<void(const QList<QByteArray> &files, int lost, const UiText &firstError)>;
    /** Downloads every file of \a urls at once (the network layer spreads
     *  them over its connections). A file whose download fails in passing
     *  (failureIsTransient()) is fetched again after a short pause, up to
     *  twice (retryDelayMs()); a client error (4xx) or a refused address is
     *  not repeated. \a done comes once, after the last file - also when some
     *  are lost, so a caller can keep what arrived. */
    void downloadAll(const QList<QUrl> &urls, FilesCallback done);
    /** Aborts every request in flight; their callbacks are not called. A
     *  repeat that waits for its pause (later()) is dropped too. */
    void cancel();
    /** A request is in flight, or a repeat waits for its pause (later()). */
    bool busy() const;
    /** Runs \a step after \a delayMs on this thread - unless cancel() comes
     *  first: a repeat a run waits for ends together with the run. */
    void later(int delayMs, std::function<void()> step);
    /** Inside a failure callback of this client: how that request failed. The
     *  HTTP status the server answered with (4xx, 5xx); 0 when no answer came
     *  (the connection failed, timed out or broke off); -1 when repeating it
     *  cannot help (an address that is not fetched, an answer over the size
     *  limit, an error the app itself reported). The next request's end
     *  changes it: read it in the callback. */
    int failureStatus() const;
    /** Inside a failure callback: repeating the request after a short pause
     *  may help (isTransientStatus()) - and this client has not already
     *  waited it out itself (a 503 while a Space starts). */
    bool failureIsTransient() const;
    /** Inside a failure callback: the failure names an exhausted GPU quota -
     *  the Space reported an error without a message (a wrong input or the
     *  quota are the usual causes), or the server's own words say "quota".
     *  What a caller decides on instead of the wording of the error text,
     *  which is translated (UiErrorKind::Quota; Phase 54, D2). */
    bool failureIsQuota() const;
    /** True when a server's own words (an error message, an answer body)
     *  mention the quota. Never used on a text of this client's. */
    static bool mentionsQuota(const QString &serverWords);
    static bool mentionsQuota(const QByteArray &serverWords);

    // ---- pure helpers (unit-tested, no network) ----------------------------

    /** True for a failure worth repeating: no answer (0) or an error of the
     *  server's own (5xx). A client error (4xx) is not - the same request
     *  gets the same answer - and neither is -1 (see failureStatus()). */
    static bool isTransientStatus(int status);
    /** The pause before repeat \a attempt (0 = the first) of a request that
     *  failed in passing: short, two repeats; -1 = no more. */
    static int retryDelayMs(int attempt);
    /** The pause before repeat \a attempt of a request a starting Space
     *  answered with 503: growing, a little over a minute in all (a sleeping
     *  Space takes about that long to wake up); -1 = no more. */
    static int startingRetryDelayMs(int attempt);

    /** Random session id in the format the Gradio web client uses. */
    static QString newSessionHash();
    /** Removes every COMPLETE event (terminated by a blank line, \n or \r\n)
     *  from \a buffer and returns the events' data payloads, multi-line data
     *  joined by \n. Events without data (comments, heartbeats as ": ...")
     *  are dropped. An incomplete trailing event stays in \a buffer. */
    static QList<QByteArray> takeSseData(QByteArray &buffer);
    /** True when \a buffer holds the end of an event (a blank line, \n or
     *  \r\n), so that takeSseData() has something to take. \a searched is
     *  the caller's memory between two pieces of the stream: the count of
     *  leading bytes already known to hold no end. It is set to the buffer's
     *  size when no end was found and to 0 when one was (the caller then
     *  takes the events out, so the buffer starts anew). */
    static bool hasEventEnd(const QByteArray &buffer, qsizetype &searched);
    /** Server path of the first uploaded file, or empty + \a error. */
    static QString parseUploadResponse(const QByteArray &body, UiText *error);

    struct Completion {
        bool finished = false; ///< this message ends the call
        bool ok = false;
        QJsonArray data;       ///< output data on success
        UiText error;          ///< readable error on failure (its kind: Quota, Network, Other)
        bool quota = false;    ///< the failure names an exhausted quota (failureIsQuota())
    };
    /** Interprets one queue message for event \a eventId: process_completed
     *  (success or error), close_stream/unexpected_error/server_stopped end
     *  the call with an error; everything else does not finish it. */
    static Completion interpretMessage(const QJsonObject &msg, const QString &eventId);
    /** api_prefix of a /config answer. Missing or empty: "/gradio_api" for a
     *  Gradio 5 or later server (its "version"), else "" - Gradio 4 serves
     *  its routes at the root. Not a path: "/gradio_api" (it must start with
     *  "/" - anything else could move the requests to another host). */
    static QString apiPrefixOf(const QJsonObject &config);
    /** fn_index of the event handler whose api_name is \a apiName, or -1. */
    static int fnIndexOf(const QJsonObject &config, const QString &apiName);
    /** The component objects of handler \a fnIndex's inputs, in input order
     *  (a missing component id yields an empty object). */
    static QList<QJsonObject> inputComponentsOf(const QJsonObject &config, int fnIndex);
    /** The same for its outputs; \a listed (optional) says whether the
     *  handler lists outputs at all. */
    static QList<QJsonObject> outputComponentsOf(const QJsonObject &config, int fnIndex, bool *listed = nullptr);
    /** The positions of handler \a fnIndex's outputs that are files (type
     *  "file"), in order - where its answer carries the generated files. */
    static QList<int> fileOutputsOf(const QJsonObject &config, int fnIndex, bool *listed = nullptr);
    /** Download URL of a FileData value: its "url", else <root><prefix>/file=<path>.
     *  The "url" is the server's word - download() checks it with
     *  acceptsFileUrl() before anything is requested. */
    static QUrl fileUrl(const QJsonValue &fileData, const QUrl &root, const QString &prefix);
    /** True when a generated file may be fetched from \a url: over https, or
     *  over http when \a root is a server on this computer, and only from
     *  \a root's own host and port (an http address on an https root's host is judged in
     *  its https form, secureFileUrl()). Every other scheme (file, qrc, data, ...) and every
     *  other host is refused - a server must not make the editor open local
     *  files, network shares or machines in the local network. */
    static bool acceptsFileUrl(const QUrl &url, const QUrl &root);
    /** \a url as it is fetched: an http address on exactly the host of an
     *  https \a root becomes https (a server behind a TLS proxy may name its
     *  files with http). Never the other way round; every other address is
     *  returned unchanged. acceptsFileUrl() judges the upgraded address. */
    static QUrl secureFileUrl(const QUrl &url, const QUrl &root);
    /** True for a server on this computer: localhost, 127.0.0.0/8, ::1. */
    static bool isLoopbackHost(const QUrl &url);
    /** The root URL for what the user typed into a server field. A Hugging
     *  Face host always gets https - also "name.hf.space" without a scheme,
     *  which would otherwise become plain http. A Space's page on the Hub
     *  (huggingface.co/spaces/owner/name) becomes the app's own address
     *  (https://owner-name.hf.space). */
    static QUrl rootFromUserInput(const QString &text);
    /** https://owner-name.hf.space for the address of a Space's page on the
     *  Hub (huggingface.co or hf.co, /spaces/owner/name[/...]); an invalid
     *  QUrl for every other address. */
    static QUrl spaceRootOf(const QUrl &page);
    /** The message for a failed request: \a status = HTTP status (0 = none,
     *  then \a networkError says what failed), \a body = the answer - a JSON
     *  "detail" or "error", or other plain text, is quoted with serverText();
     *  a web page is not (its markup says nothing). 401/403, 404, 429 and
     *  502-504 get a hint what to do; \a tokenSent: the request carried the
     *  Hugging Face token, so a 401/403 is about the token. The kind is
     *  HttpStatus (with \a status) or, without a status, Network. */
    static UiText errorText(int status, const QString &networkError, const QByteArray &body, bool tokenSent);
    /** True when \a body is a web page rather than an API answer. */
    static bool looksLikeHtml(const QByteArray &body);
    /** True for Hugging Face hosts (*.hf.space, huggingface.co). */
    static bool isHuggingFaceHost(const QUrl &url);
    /** True when a request to \a url carries the token: only over https, and
     *  only to the configured Space (\a root, an https Hugging Face host, on its
     *  port) or huggingface.co itself (port 443) - never another host or port
     *  a server's answer points to. */
    static bool sendsTokenTo(const QUrl &url, const QUrl &root);
    /** \a text from a server for an error message: one line, at most 500
     *  characters, without control or invisible characters, marked as the
     *  server's words ('Server text: "..."' - a quotation mark inside becomes
     *  an apostrophe). Empty for empty text. Errors reach the status line and
     *  the results of the AI tools, so a server must not get unlimited or
     *  unmarked text in there. The server's words are the value of the
     *  frame, never part of its template. */
    static UiText serverText(const QString &text);
    /** \a root as a string without query, fragment and trailing slashes (the
     *  base for paths). */
    static QString baseOf(const QUrl &root);

signals:
    /** A request waits for its next try: \a text is for the status line
     *  ("The Space is starting - trying again in 6 s..."). */
    void retrying(const UiText &text);

private:
    struct DownloadBatch;

    QNetworkRequest makeRequest(const QUrl &url) const;
    QUrl apiUrl(const QString &path) const;
    void trackReply(QNetworkReply *reply);
    void getJson(const QUrl &url, JsonCallback done);
    void fetchConfigAttempt(int attempt, JsonCallback done);
    void uploadAttempt(const QByteArray &bytes, const QString &fileName, int attempt, UploadCallback done);
    void joinAttempt(int fnIndex, const QJsonArray &data, const QString &sessionHash, int attempt,
                     MessageCallback onMessage, PredictCallback done);
    void openStream(int generation, const QString &sessionHash, const QString &eventId,
                    MessageCallback onMessage, PredictCallback done);
    void fetchForBatch(const std::shared_ptr<DownloadBatch> &batch, int index, int attempt);
    /** The failed request was refused with 503 by a starting server: \a again
     *  runs after the pause for \a attempt (and true is returned) - false
     *  when the answer was another one or the pauses are used up. */
    bool waitOutStarting(int attempt, std::function<void()> again);
    /** Records how the request whose failure callback comes next failed
     *  (\a quota: failureIsQuota()). */
    void noteFailure(int status, bool quota = false);
    static UiText describeReplyError(QNetworkReply *reply, const QByteArray &body);

    QNetworkAccessManager *_nam = nullptr;
    QUrl _root;
    QString _token;
    QString _prefix = QStringLiteral("/gradio_api");
    QList<QPointer<QNetworkReply>> _replies;
    int _generation = 0; ///< bumped by cancel(); older callbacks are dropped
    int _waiting = 0;    ///< steps later() waits to run in this generation (busy())
    int _failureStatus = -1;      ///< failureStatus()
    bool _failureWaited = false;  ///< that failure's 503s were already waited out here
    bool _failureQuota = false;   ///< failureIsQuota()
};

#endif // GRADIOCLIENT_H
