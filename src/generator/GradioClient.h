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
 * The simpler /call/<api> route binds every call to a throwaway session of
 * its own, so per-session State (midi-composer keeps the prompt mode and the
 * generated sequences there) would not survive from one call to the next.
 *
 * All requests run on the GUI thread (QNetworkAccessManager is asynchronous).
 * cancel() aborts everything in flight; the callbacks of aborted requests are
 * not called. A cancelled call keeps running on the server and still costs
 * GPU quota - Gradio has no cancel that reaches a running ZeroGPU job.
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

    using JsonCallback = std::function<void(bool ok, const QJsonObject &obj, const QString &error)>;
    using UploadCallback = std::function<void(bool ok, const QString &serverPath, const QString &error)>;
    using BytesCallback = std::function<void(bool ok, const QByteArray &bytes, const QString &error)>;
    using MessageCallback = std::function<void(const QJsonObject &msg)>;
    using PredictCallback = std::function<void(bool ok, const QJsonArray &data, const QString &error)>;

    /** GET <root>/config - the app's components and event handlers. Fails
     *  right away for a root whose files could not be fetched later
     *  (acceptsFileUrl()), before a run spends GPU time. */
    void fetchConfig(JsonCallback done);
    /** GET https://huggingface.co/api/spaces/<spaceId> - runtime.stage etc. */
    void fetchSpaceInfo(const QString &spaceId, JsonCallback done);
    /** Uploads one file; \a done receives the server-side path. */
    void upload(const QByteArray &bytes, const QString &fileName, UploadCallback done);
    /** Runs event handler \a fnIndex with \a data (every input, State slots as
     *  null) in session \a sessionHash. \a onMessage sees every queue message
     *  of this event (estimation, process_starts, process_generating, ...). */
    void predict(int fnIndex, const QJsonArray &data, const QString &sessionHash,
                 MessageCallback onMessage, PredictCallback done);
    /** Downloads one generated file. An address acceptsFileUrl() refuses is
     *  not requested at all: \a done gets the reason. */
    void download(const QUrl &url, BytesCallback done);
    /** Aborts every request in flight; their callbacks are not called. */
    void cancel();
    bool busy() const;

    // ---- pure helpers (unit-tested, no network) ----------------------------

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
    static QString parseUploadResponse(const QByteArray &body, QString *error);

    struct Completion {
        bool finished = false; ///< this message ends the call
        bool ok = false;
        QJsonArray data;       ///< output data on success
        QString error;         ///< readable error on failure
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
     *  \a root's own host (an http address on an https root's host is judged in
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
     *  Hugging Face token, so a 401/403 is about the token. */
    static QString errorText(int status, const QString &networkError, const QByteArray &body, bool tokenSent);
    /** True when \a body is a web page rather than an API answer. */
    static bool looksLikeHtml(const QByteArray &body);
    /** True for Hugging Face hosts (*.hf.space, huggingface.co). */
    static bool isHuggingFaceHost(const QUrl &url);
    /** True when a request to \a url carries the token: only over https, and
     *  only to the configured Space (\a root, an https Hugging Face host) or
     *  huggingface.co itself - never another host a server's answer points to. */
    static bool sendsTokenTo(const QUrl &url, const QUrl &root);
    /** \a text from a server for an error message: one line, at most 500
     *  characters, without control or invisible characters, marked as the
     *  server's words ('Server text: "..."' - a quotation mark inside becomes
     *  an apostrophe). Empty for empty text. Errors reach the status line and
     *  the results of the AI tools, so a server must not get unlimited or
     *  unmarked text in there. */
    static QString serverText(const QString &text);
    /** \a root as a string without trailing slashes (the base for paths). */
    static QString baseOf(const QUrl &root);

private:
    QNetworkRequest makeRequest(const QUrl &url) const;
    QUrl apiUrl(const QString &path) const;
    void trackReply(QNetworkReply *reply);
    void getJson(const QUrl &url, JsonCallback done);
    void openStream(int generation, const QString &sessionHash, const QString &eventId,
                    MessageCallback onMessage, PredictCallback done);
    static QString describeReplyError(QNetworkReply *reply, const QByteArray &body);

    QNetworkAccessManager *_nam = nullptr;
    QUrl _root;
    QString _token;
    QString _prefix = QStringLiteral("/gradio_api");
    QList<QPointer<QNetworkReply>> _replies;
    int _generation = 0; ///< bumped by cancel(); older callbacks are dropped
};

#endif // GRADIOCLIENT_H
