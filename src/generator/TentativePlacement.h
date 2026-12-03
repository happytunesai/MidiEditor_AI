#ifndef TENTATIVEPLACEMENT_H
#define TENTATIVEPLACEMENT_H

/*
 * MidiCreator (issue #16): a variant that is in a document only for listening.
 *
 * The pick window places each variant exactly as it would stay - a real edit
 * of the user's document, one undo step - and takes it back when another one
 * is selected, none is kept, the asker stops or the document is about to be
 * saved. Both pickers (the Song Plan's build and MidiPilot's Creator mode)
 * keep their tentative variant in one of these.
 *
 * It works by identity, not by range: it remembers exactly the notes it put
 * in and the notes it took out (the latter also as values, with their track,
 * read at the moment of the placement), and the notes of the document it
 * ended early because one of the variant's notes strikes their pitch again
 * while they still sound (with both ends). Taking back undoes its own step
 * while that is still the last one - and drops the redo entry, so Redo cannot
 * bring the variant back underneath the next one. After anything else
 * happened (an edit, a selection, an undo by hand) it removes the notes it put
 * in that are still there, puts back the notes it took out that are missing
 * and gives the notes it ended early their end back (while that end is still
 * where it left it), as one undo step. Notes anyone else wrote into the same
 * bars are never touched.
 *
 * A document that was unmodified before the placement is unmodified again
 * after a take-back that left it with what it held before.
 */

#include <QCoreApplication>
#include <QList>
#include <QPointer>
#include <QSet>
#include <QString>

#include <functional>

#include "../UiText.h"

class MidiEvent;
class MidiFile;
class MidiTrack;
class ProtocolStep;

class TentativePlacement {
    Q_DECLARE_TR_FUNCTIONS(TentativePlacement)

public:
    TentativePlacement();
    ~TentativePlacement();
    TentativePlacement(const TentativePlacement &) = delete;
    TentativePlacement &operator=(const TentativePlacement &) = delete;

    /** Called before the document is edited (placing, taking back): whatever
     *  plays it stops - no edit under a playing preview. */
    void setBeforeEdit(std::function<void()> stop);

    /** Places \a variant into \a file as ONE undo step named \a label: \a fill
     *  puts its notes in (with SongAssembly; the steps it records are joined)
     *  and returns how many, then the notes that were there before and start
     *  in [\a clearFrom, \a clearTo) on \a clearChannels (empty = every note
     *  channel) go out - nothing is cleared when \a clearTo <= \a clearFrom. A
     *  variant placed before is taken back first. Returns \a fill's answer;
     *  at 0 or less nothing stays in the document and nothing is remembered. */
    int place(MidiFile *file, int variant, const UiText &label, int clearFrom, int clearTo,
              const QSet<int> &clearChannels, const std::function<int()> &fill);
    /** place() with a plain undo step name (UiText::verbatim). */
    int place(MidiFile *file, int variant, const QString &label, int clearFrom, int clearTo,
              const QSet<int> &clearChannels, const std::function<int()> &fill) {
        return place(file, variant, UiText::verbatim(label), clearFrom, clearTo, clearChannels, fill);
    }

    /** Takes the placed variant back out (see above); true when the document
     *  changed. Nothing is placed afterwards. */
    bool takeBack();

    /** The placed variant stays for good: it is forgotten here, its undo step
     *  remains the user's. Also for a document that is gone. */
    void keep();

    /** A variant was placed and neither taken back nor kept (the document
     *  still exists). It may have been undone by hand - see isInDocument(). */
    bool isPlaced() const;
    /** The placed variant is really in the document: at least one of its
     *  notes is still there (not undone or deleted by hand). */
    bool isInDocument() const;
    /** How many of its notes are in the document right now. */
    int notesInDocument() const;
    /** The placed variant, -1 = none. */
    int variant() const;
    MidiFile *file() const;
    /** The placed variant's undo step is still the last one of its document
     *  (nothing was recorded on top of it). Asked before keep(): a run that
     *  fills the variant's end later joins that step (GrowingUndoStep). */
    bool stepIsLast() const;

    /** Every variant placed for listening in \a file (nullptr = in any
     *  document) is taken back out. */
    static void takeBackAll(MidiFile *file = nullptr);
    /** A variant placed for listening is in \a file (nullptr = in any document). */
    static bool anyInDocument(const MidiFile *file);
    /** A variant is in \a file and is all that changed it since it was last
     *  unmodified: there is nothing to back up or to ask about. */
    static bool onlyChangeIn(const MidiFile *file);
    /** Called after a placement or a take-back changed \a file (its notes or
     *  its modified state). One listener; an empty function removes it. */
    static void setChangeNotifier(std::function<void(MidiFile *file)> notifier);

private:
    /** A note the placement took out: found again by its address, put back by its values. */
    struct Original {
        MidiEvent *event = nullptr; ///< for comparing only - not dereferenced after the placement
        int channel = 0;
        MidiTrack *track = nullptr;
        int tick = 0;
        int endTick = 0;
        int note = 0;
        int velocity = 100;
    };
    /** A note of the document the placement ended early (a note of the
     *  variant starts on its pitch while it sounds). */
    struct Shortened {
        MidiEvent *event = nullptr; ///< its note-on - dereferenced only once found in a channel's map
        int channel = 0;
        int tick = 0;
        int note = 0;
        int endBefore = 0;          ///< its end before the placement
        int endAfter = 0;           ///< where the placement ended it
    };

    bool stepOnTop() const;
    bool isOnlyChange() const;
    void clearRecord();

    std::function<void()> _beforeEdit;
    QPointer<MidiFile> _file;
    bool _placed = false;
    int _variant = -1;
    UiText _label;                  ///< its undo step's name (the take-back step is named after it)
    QList<MidiEvent *> _inserted;   ///< the notes put in (note-ons; for comparing with the channel maps)
    QList<Original> _removed;       ///< the notes taken out
    QList<Shortened> _shortened;    ///< the document's notes it ended early
    ProtocolStep *_step = nullptr;  ///< its undo step (compared, together with the id)
    quint64 _stepId = 0;            ///< ProtocolStep::id() of its undo step - kept through undo and redo
    int _depth = 0;                 ///< undo steps right after the placement
    bool _savedBefore = false;      ///< the document was unmodified before the placement
    quint64 _marks = 0;             ///< MidiFile::changeMarks() right after the placement
};

/*
 * One action of the user's that is written in parts: a kept variant and the
 * runs that fill its end later (the Song Builder's section, a Creator range).
 * Each part joins the action's undo step while that step is still the last
 * one - so the whole of it goes with one undo. Whatever was recorded in
 * between (an edit while the next part was generated, an undo by hand) is
 * never swallowed: the part then becomes a step of its own, and the parts
 * after it join that one.
 */
class GrowingUndoStep {
public:
    /** The action's step is the last one of \a file's undo stack now (just
     *  recorded, named \a label); with \a stepIsLast false something was
     *  recorded after it, and the first part becomes a step of its own. */
    void start(MidiFile *file, const UiText &label, bool stepIsLast = true);
    /** start() with a plain undo step name (UiText::verbatim). */
    void start(MidiFile *file, const QString &label, bool stepIsLast = true) {
        start(file, UiText::verbatim(label), stepIsLast);
    }
    /** Records a part: \a part writes it (with SongAssembly - the steps it
     *  records are joined) and returns how many notes. Joined with the
     *  action's step when that was still the last one (\a joined true), else
     *  one step of its own, which the parts after it join. Returns \a part's
     *  answer; -1 without a started action or document. */
    int add(const std::function<int()> &part, bool *joined = nullptr);
    /** The action's step is still the last one: the undo stack is as deep as
     *  it was right after it and nothing was recorded or marked since (an
     *  undo and redo by hand cancel out). */
    bool isLast() const;
    void clear();

private:
    QPointer<MidiFile> _file;
    UiText _label;
    bool _hasStep = false;          ///< false: the next part cannot join anything
    quint64 _stepId = 0;            ///< ProtocolStep::id() of the action's step
    int _depth = 0;                 ///< undo steps right after it
    quint64 _marks = 0;             ///< MidiFile::changeMarks() right after it
};

#endif // TENTATIVEPLACEMENT_H
