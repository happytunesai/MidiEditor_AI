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
 * Variant" keeps one, "Keep None" leaves the bars as they were; the answer
 * goes back to MidiPilot's agent, which waited for it. Closing the window only
 * hides it - the variants keep waiting, showPickWindow() (the piano roll's
 * ruler menu) brings it back, MidiPilot's Stop ends the pick. A document that
 * is closed meanwhile ends the session.
 *
 * The prompt is the song as written: muted channels and a solo left on while
 * listening do not change what is continued. Only when nothing sounds before
 * the range - also after reaching back over a rest longer than the window -
 * the bars are composed; any other reason the bars before cannot be the prompt
 * is an error.
 *
 * A "Generate Again" that fails (a quota, a queue, no variants) brings the
 * earlier variants back on offer - nothing kept is lost to a failed retry.
 * Composing, the model writes one part per instrument: of written channels
 * that share one program only the first is written (the others keep their
 * notes, and the answer says so). "Keep None" also takes back an empty track
 * that add_instrument_track made for these bars - and so do a run that fails
 * and MidiPilot's Stop; a track that holds notes is never removed.
 *
 * A range longer than one run of the model writes is written in parts: the
 * user picks from the first run's variants as above, and when the kept one
 * stops a whole bar or more before the range's end, up to two more runs
 * continue it from its first empty bar (the score picks their variant for the
 * missing bars) - joined into the kept variant's undo step (GrowingUndoStep),
 * the answer says how many bars they filled. Only a range longer than three
 * runs write (or than write_passage's 32 bars) is refused; with
 * Generator/fill_sections off, one longer than one run is.
 */

#include "GeneratorService.h"
#include "SongAssembly.h"
#include "SongPlan.h"
#include "TentativePlacement.h"
#include "VariantPicker.h"

#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QMetaObject>
#include <QObject>
#include <QPair>
#include <QPointer>
#include <QSet>
#include <QString>
#include <QStringList>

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
     *  (never synchronously; its texts are English: it goes to MidiPilot's
     *  agent). False with \a error when it cannot start. */
    bool start(const Request &request, MainWindow *mainWindow, Done done, UiText *error);
    /** The asker stopped: the generation is cancelled, a variant placed for
     *  listening goes again, no answer is given. An empty track
     *  add_instrument_track made for the bars is removed (the status bar
     *  says so). */
    void cancel();
    /** A session runs (generating or waiting for the pick). */
    bool isBusy() const;
    /** Brings the pick window back (Close only hides it): with the waiting
     *  variants, or saying that the model still writes. False when no
     *  session runs. */
    bool showPickWindow();
    /** The document the running session writes into (nullptr = none). */
    MidiFile *document() const;
    /** Bumped by every start: lets a caller's cancel hit only its own session. */
    int run() const { return _run; }
    /** add_instrument_track made \a track (empty, for a part to be written):
     *  "Keep None" of a session that writes its channel takes it back. */
    void noteAddedTrack(MidiFile *file, MidiTrack *track);

    // ---- VariantPicker (the pick window) ----
    bool isWaitingForPick() const override;
    Offer pickOffer() const override;
    int previewedVariant() const override;
    int placedNotes(int variant) const override;
    int previewVariant(int variant, UiText *error) override;
    bool choose(int variant, UiText *error) override;
    bool generateAgain(UiText *error) override;
    bool discard(UiText *error) override;

private:
    explicit CreatorSession(QObject *parent = nullptr);
    bool generate(UiText *error);
    void onGenerated(const GeneratorService::Job &job);
    /** The variant's notes into the range (the placement's fill): how many, -1 on error. */
    int fillVariant(int variant, UiText *error);
    UiText variantLabel(int variant) const;
    /** The model that wrote the variants on offer, for the answer. */
    QString modelText() const;
    void takeBackPreview();
    /** Stops a preview and the document's own playback: no edit under either. */
    void stopPlayback();
    /** The document was closed: the generation is cancelled, the asker hears it. */
    void onDocumentGone();
    void finish(const QJsonObject &result);
    void showDialog(bool waiting, const UiText &text = UiText());
    int firstBar() const;
    int lastBar() const;
    /** The written channels by their track names: english() for the answer,
     *  display() for the pick window (I18N-033). */
    UiText channelText() const;
    /** The range's length in whole bars. */
    int rangeBars() const;
    /** Quarter notes per bar of the range. */
    double barQuarters() const;
    /** The harmony the variants for [from, to) are scored against: the bars
     *  before (and after the range), the notes that stay in it weighing most. */
    QVector<double> fitProfile(int from, int to) const;
    /** Empty bars at the range's end on the written channels (the document now). */
    int emptyBars() const;
    /** The kept variant is in the document: its empty end is filled with one
     *  more run, or the answer goes back. */
    void fillOrFinish();
    /** Starts the run that writes \a step's bars; false = none started. */
    bool startFill(const SongPlan::FillStep &step);
    void onFillGenerated(const GeneratorService::Job &job);
    /** One fill variant into the gap on \a channels: its notes, -1 on error. */
    int placeFill(const GeneratorService::Job &job, int variant, const QSet<int> &channels, UiText *error);
    /** The answer for the kept variant, with the bars as the document holds them now. */
    void finishKept();
    /** Keep None, a failed run, Stop: the written channels' tracks that
     *  add_instrument_track made and that hold no note are removed (one undo
     *  step); their names. */
    QStringList removeAddedEmptyTracks();
    /** removeAddedEmptyTracks() for an answer: \a result (when given) lists
     *  the removed tracks and its note says so. */
    QStringList dropAddedEmptyTracks(QJsonObject *result);
    /** The names of the instruments \a programs (parts left out). */
    static QJsonArray instrumentNames(const QList<int> &programs);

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
    int _runBars = 0;                 ///< bars one run writes for the voices (an estimate)
    int _runVoices = 0;               ///< voices the first run was budgeted for (its density)
    QList<int> _sharedProgram;        ///< written channels left out: their program is a first channel's
    QHash<int, QList<int>> _leftOut;  ///< variant -> programs of its parts no written channel took

    // "Generate Again": the offer before it, back on offer when the new run fails
    bool _regenerating = false;
    GeneratorService::Job _previousJob;
    QList<SongPlan::Score> _previousScores;
    QList<int> _previousEntryTicks;
    QString _offerNote;               ///< said with the offer (why the earlier variants are back)

    // tracks add_instrument_track made (Keep None takes an empty one back)
    QList<QPair<QPointer<MidiFile>, MidiTrack *>> _addedTracks;

    // the kept variant's empty end, filled by more runs
    bool _filling = false;            ///< a fill run is generating
    QJsonObject _kept;                ///< the answer for the kept variant, until its end is filled
    int _keptVariant = -1;
    int _keptNotes = 0;               ///< notes of the kept variant and its fills
    GrowingUndoStep _keptStep;        ///< the kept variant's undo step, which the fills join
    bool _fillSeparate = false;       ///< a fill became an undo step of its own (an edit in between)
    int _fillsDone = 0;               ///< fill runs that came back
    int _fillNotes = -1;              ///< notes the last fill added (-1 = none ran yet)
    int _fillRunsUsed = 0;            ///< fill runs that added notes
    int _emptyBefore = 0;             ///< empty bars at the end before the first fill
    int _fillFrom = 0;                ///< the running fill: where the gap starts
    int _fillBars = 0;                ///< ... its bars
    int _fillVoices = 0;              ///< ... the voices it was budgeted for
    QSet<int> _fillChannels;          ///< ... the channels it writes
};

#endif // CREATORSESSION_H
