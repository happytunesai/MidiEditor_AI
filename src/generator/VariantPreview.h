#ifndef VARIANTPREVIEW_H
#define VARIANTPREVIEW_H

/*
 * MidiCreator (issue #16): listening to a generated variant before it is
 * used - the Song Plan's pick window and the MidiCreator tab share it.
 * - playDocument(): a document (the song with a variant placed in it for
 *   listening) through the editor's own playback, from one tick to another:
 *   the piano roll follows, the transport's Stop stops it too.
 * - playBytes(): a variant on its own, straight from its generated MIDI, from
 *   a position in quarter notes (a continuation's new part).
 * One playback at a time: starting one stops the other and whatever plays.
 */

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

    QPointer<MainWindow> _mainWindow;
    MidiFile *_own = nullptr;     ///< playBytes(): the variant loaded for playing
    int _stopMs = -1;             ///< playDocument(): where it stops
    int _run = 0;                 ///< bumped per start/stop: a late signal of an old run is dropped
    bool _playing = false;
};

#endif // VARIANTPREVIEW_H
