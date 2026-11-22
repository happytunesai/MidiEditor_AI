#ifndef CREATORSESSION_H
#define CREATORSESSION_H

/*
 * MidiCreator (issue #16): MidiPilot's Creator mode - the MIDI-generation model
 * writes bars of the document the user works on, and the user picks.
 *
 * write_passage (CreatorTools) starts a session: the bars before the range are
 * the prompt (the model continues them; written channels that are silent there
 * - a new track - are announced to it); with nothing before the range the
 * model composes it with the written channels' instruments in the document's
 * tempo, meter and key. The model writes 8-10 variants, the score orders them
 * (with the notes that stay in the range - e.g. a vocal line a new string part
 * goes with - weighing most for the harmony), and the pick window
 * (VariantPickDialog) lets the user
 * listen - every variant placed into the range exactly as it would stay: the
 * variant's notes come in and the range's old notes on the written channels
 * go out, as ONE undo step (TentativePlacement). Selecting another variant
 * takes it back: by undo while its step is the last one, else note by note -
 * only what the variant put in goes, only what it took out comes back, so an
 * edit made meanwhile (also while the model was writing) stays. "Use This
 * Variant" keeps one, "Keep None" (or closing the window) leaves the bars as
 * they were; the answer goes back to MidiPilot's agent, which waited for it.
 * A document that is closed meanwhile ends the session.
 */

#include "GeneratorService.h"
#include "SongAssembly.h"
#include "SongPlan.h"
#include "TentativePlacement.h"
#include "VariantPicker.h"

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QMetaObject>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QString>

#include <functional>

class MainWindow;
class MidiFile;
class MidiTrack;
class VariantPickDialog;

class CreatorSession : public QObject, public VariantPicker {
    Q_OBJECT

public:
    struct Request {
        QPointer<MidiFile> document;
        int startTick = 0;        ///< the range written: a bar line ...
        int endTick = 0;          ///< ... to a bar line
        QSet<int> channels;       ///< written channels; empty = every channel that plays in the bars before
        QString model;            ///< empty = the MidiCreator tab's model
        double temperature = 0.95;
        QString description;      ///< a few words for the pick window
        QString actor;            ///< "MidiPilot": the protocol entries and the job's source
    };
    using Done = std::function<void(const QJsonObject &result)>;

    static CreatorSession *instance();

    /** Generates, then opens the pick window; \a done gets the user's decision
     *  (never synchronously). False with \a error when it cannot start. */
    bool start(const Request &request, MainWindow *mainWindow, Done done, QString *error);
    /** The asker stopped: the generation is cancelled, a variant placed for
     *  listening goes again, no answer is given. */
    void cancel();
    /** A session runs (generating or waiting for the pick). */
    bool isBusy() const;
    /** Bumped by every start: lets a caller's cancel hit only its own session. */
    int run() const { return _run; }

    // ---- VariantPicker (the pick window) ----
    bool isWaitingForPick() const override;
    Offer pickOffer() const override;
    int previewedVariant() const override;
    int placedNotes(int variant) const override;
    int previewVariant(int variant, QString *error) override;
    bool choose(int variant, QString *error) override;
    bool generateAgain(QString *error) override;
    bool discard(QString *error) override;

private:
    explicit CreatorSession(QObject *parent = nullptr);
    bool generate(QString *error);
    void onGenerated(const GeneratorService::Job &job);
    /** The variant's notes into the range (the placement's fill): how many, -1 on error. */
    int fillVariant(int variant, QString *error);
    QString variantLabel(int variant) const;
    /** The model that wrote the variants on offer, for the answer. */
    QString modelText() const;
    void takeBackPreview();
    /** Stops a preview and the document's own playback: no edit under either. */
    void stopPlayback();
    /** The document was closed: the generation is cancelled, the asker hears it. */
    void onDocumentGone();
    void finish(const QJsonObject &result);
    void showDialog(bool waiting, const QString &text = QString());
    int firstBar() const;
    int lastBar() const;
    QString channelText() const;

    Request _request;
    Done _done;
    QPointer<MainWindow> _mainWindow;
    QPointer<MidiFile> _document;
    MidiSnippet::Result _prompt;
    MidiComposerBackend::Request _generatorRequest;
    QSet<int> _channels;              ///< the channels written
    QHash<int, MidiTrack *> _tracks;  ///< where each channel's new notes go
    int _ticksPerBar = 1920;
    bool _musicAfter = false;
    bool _compose = false;            ///< nothing before the range: composed, not continued
    SongAssembly::BandLayout _layout; ///< compose: the written channels' instruments
    QList<int> _entryTicks;           ///< compose: where each variant's music begins (its ticks)
    QList<int> _barGrid;              ///< the document's meters and length when the model started
    QMetaObject::Connection _documentWatch; ///< the document's destroyed()
    GeneratorService::Job _job;
    QList<SongPlan::Score> _scores;
    int _jobId = 0;
    int _run = 0;
    bool _active = false;
    bool _waiting = false;
    TentativePlacement _placement;    ///< the variant that is in the document for listening
    QHash<int, int> _placedNotes;
    QPointer<VariantPickDialog> _dialog;
};

#endif // CREATORSESSION_H
