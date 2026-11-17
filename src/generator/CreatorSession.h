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
 * range's old notes on the written channels go out (one undo step), the
 * variant's notes come in (one undo step). Selecting another variant undoes
 * both while they are the last steps; after an edit in between the range is
 * put back from a copy of its old notes instead. "Use This Variant" keeps
 * one, "Keep None" (or closing the window) leaves the bars as they were; the
 * answer goes back to MidiPilot's agent, which waited for it.
 */

#include "GeneratorService.h"
#include "SongAssembly.h"
#include "SongPlan.h"
#include "VariantPicker.h"

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QPair>
#include <QPointer>
#include <QSet>
#include <QString>

#include <functional>

class MainWindow;
class MidiFile;
class MidiTrack;
class ProtocolStep;
class VariantPickDialog;

class CreatorSession : public QObject, public VariantPicker {
    Q_OBJECT

public:
    struct Request {
        MidiFile *document = nullptr;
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
    int placeVariant(int variant, QString *error);
    void takeBackPreview();
    bool previewOnTop() const;
    /** One step: the range's notes on the written channels out, its old notes back. */
    void restoreOriginals();
    void finish(const QJsonObject &result);
    void showDialog(bool waiting, const QString &text = QString());
    int firstBar() const;
    int lastBar() const;
    QString channelText() const;

    struct NoteCopy {
        int channel = 0;
        MidiTrack *track = nullptr;
        int tick = 0;
        int endTick = 0;
        int note = 0;
        int velocity = 100;
    };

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
    QList<NoteCopy> _originals;       ///< the range's notes before (written channels)
    GeneratorService::Job _job;
    QList<SongPlan::Score> _scores;
    int _jobId = 0;
    int _run = 0;
    bool _active = false;
    bool _waiting = false;
    int _previewVariant = -1;
    QList<QPair<ProtocolStep *, QString>> _previewSteps;
    QHash<int, int> _placedNotes;
    QPointer<VariantPickDialog> _dialog;
};

#endif // CREATORSESSION_H
