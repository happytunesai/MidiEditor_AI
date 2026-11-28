#ifndef VARIANTPREVIEW_H
#define VARIANTPREVIEW_H

/*
 * MidiCreator (issue #16): listening to a generated variant before it is
 * used - the Song Plan's pick window and the MidiCreator tab share it.
 * - playDocument(): a document (the song with a variant placed in it for
 *   listening) through the editor's own playback, from one tick to another:
 *   the piano roll follows, the transport's Stop stops it too. The document's
 *   cursor and pause position are back where they were when it ends.
 * - playBytes(): a variant on its own, straight from its generated MIDI, from
 *   a position in quarter notes (a continuation's new part). It plays
 *   detached (MidiPlayer::playDetached): the editor stays editable, and the
 *   active document's programs are sent to the output again afterwards.
 * One playback at a time: starting one stops the other and whatever plays.
 * A preview only ever stops its own playback - one somebody started since is
 * left alone.
 */

#include <QMetaObject>
#include <QObject>
#include <QPointer>

class MainWindow;
class MidiFile;

class VariantPreview : public QObject {
    Q_OBJECT

public:
    static VariantPreview *instance();
    ~VariantPreview() override;

    /** Plays \a document from \a fromTick and stops at \a toTick; its tab
     *  comes to the front. False (with \a error) when it cannot play. */
    bool playDocument(MainWindow *mainWindow, MidiFile *document, int fromTick, int toTick, QString *error);
    /** Plays generated MIDI \a smf from \a fromQuarters quarter notes on. */
    bool playBytes(MainWindow *mainWindow, const QByteArray &smf, double fromQuarters, QString *error);
    /** Stops a preview (nothing else). */
    void stop();
    bool isPlaying() const;

    /** Where playing with a lead-in starts: \a bars bars before \a start (not
     *  before 0); \a bars < 0 = from the song's start. */
    static int leadInStart(int start, int bars, int ticksPerBar);

signals:
    void playingChanged(bool playing);

private:
    explicit VariantPreview(QObject *parent = nullptr);
    /** Ends what plays now - another preview or the editor's playback. */
    void stopEverything(MainWindow *mainWindow);
    void watch(int run);
    void ended(int run);
    /** The player thread's connections of this preview go: on platforms where the
     *  thread is not made anew per playback they would pile up. */
    void releaseConnections();
    /** After a document preview: its cursor and pause position as they were. */
    void restoreDocument();
    /** After a bytes preview: the variant file goes, and the output gets the
     *  active document's programs back. \a stopPlayer: the player still plays it. */
    void releaseOwn(bool stopPlayer);

    QPointer<MainWindow> _mainWindow;
    MidiFile *_own = nullptr;     ///< playBytes(): the variant loaded for playing
    QPointer<MidiFile> _document; ///< playDocument(): the document it plays
    int _savedCursor = 0;         ///< ... its cursor and
    int _savedPause = -1;         ///< pause position before
    int _stopMs = -1;             ///< playDocument(): where it stops
    int _run = 0;                 ///< bumped per start/stop: a late signal of an old run is dropped
    bool _playing = false;
    QMetaObject::Connection _timeConnection;
    QMetaObject::Connection _stopConnection;
};

#endif // VARIANTPREVIEW_H
