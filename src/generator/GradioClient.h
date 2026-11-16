#ifndef GRADIOCLIENT_H
#define GRADIOCLIENT_H

/*
 * Experimental MidiCreator (issue #16, playground): a minimal client for
 * Gradio apps - Hugging Face Spaces or a locally started Gradio server.
 *
 * It speaks the queue protocol the Gradio web page itself uses (sse_v3):
 *   POST <prefix>/upload                      multipart field "files" -> server path
 *   POST <prefix>/queue/join                  {data, fn_index, session_hash} -> event_id
 *   GET  <prefix>/queue/data?session_hash=S   SSE: estimation, process_starts,
 *                                             process_generating, process_completed,
 *                                             heartbeat, close_stream
 *   GET  FileData.url                         generated files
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
    /** Optional Hugging Face token. Sent ONLY to *.hf.space and huggingface.co
     *  hosts, never to a custom server. */
    void setToken(const QString &token);
    /** API prefix from /config ("/gradio_api" since Gradio 5). */
    void setApiPrefix(const QString &prefix);
    QString apiPrefix() const;

    using JsonCallback = std::function<void(bool ok, const QJsonObject &obj, const QString &error)>;
    using UploadCallback = std::function<void(bool ok, const QString &serverPath, const QString &error)>;
    using BytesCallback = std::function<void(bool ok, const QByteArray &bytes, const QString &error)>;
    using MessageCallback = std::function<void(const QJsonObject &msg)>;
    using PredictCallback = std::function<void(bool ok, const QJsonArray &data, const QString &error)>;

    /** GET <root>/config - the app's components and event handlers. */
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
    /** Downloads one generated file. */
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
    /** api_prefix of a /config answer ("/gradio_api" when missing). */
    static QString apiPrefixOf(const QJsonObject &config);
    /** fn_index of the event handler whose api_name is \a apiName, or -1. */
    static int fnIndexOf(const QJsonObject &config, const QString &apiName);
    /** The component objects of handler \a fnIndex's inputs, in input order
     *  (a missing component id yields an empty object). */
    static QList<QJsonObject> inputComponentsOf(const QJsonObject &config, int fnIndex);
    /** Download URL of a FileData value: its "url", else <root><prefix>/file=<path>. */
    static QUrl fileUrl(const QJsonValue &fileData, const QUrl &root, const QString &prefix);
    /** True for hosts the HF token may be sent to. */
    static bool isHuggingFaceHost(const QUrl &url);
    /** True when a request to \a url carries the token: the configured
     *  Space (\a root on a Hugging Face host) or huggingface.co itself - never
     *  another host a server's answer points to. */
    static bool sendsTokenTo(const QUrl &url, const QUrl &root);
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
