#ifndef VARIANTPICKER_H
#define VARIANTPICKER_H

/*
 * MidiCreator (issue #16): what the pick window (VariantPickDialog) works on -
 * a generation whose variants wait for the user's pick, each one placed into
 * a document for listening before one is used. The Song Plan's build
 * (SongBuilder) and MidiPilot's Creator mode (CreatorSession) offer their
 * variants through it. Header only, no Qt meta object: the tests link the
 * pickers without the window.
 */

#include <QList>
#include <QPointer>
#include <QString>

#include "../UiText.h"

class MidiFile;

class VariantPicker {
public:
    struct Variant {
        int index = 0;            ///< 0-based (shown as v<index + 1>)
        double score = 0.0;
        double coverage = 0.0;    ///< share of the range's bars it fills
        UiText reason;            ///< what the score says (SongPlan::Score::reason)
    };
    struct Offer {
        QString title;            ///< rich text: what is picked for, where
        /** Where the variants are placed for listening. The pick window keeps
         *  the offer across event-loop turns: a document closed meanwhile
         *  must read as null there, not as a stale address. */
        QPointer<MidiFile> document;
        int startTick = 0;        ///< the range the variant fills
        int endTick = 0;
        int ticksPerBar = 0;
        bool musicAfter = false;  ///< the piece goes on after the range: "in context" plays on
        QList<Variant> variants;  ///< in the order to show (the score's)
        int scoreBest = 0;
        int suggested = -1;       ///< a language model's pick, -1 = none
        QString suggestion;       ///< its reason
        QString handOverText;     ///< e.g. "Let the Score Pick the Rest"; empty = no such button
        QString handOverTip;
        QString discardText;      ///< e.g. "Keep None"; empty = one must be used
        QString discardTip;
        QString useTip;
        /** The Close button's tool tip: where the hidden window comes back
         *  from. Empty = the panel that asked opens it again. Close (and Esc,
         *  and the window's X) only hide the window; the variants keep
         *  waiting. */
        QString closeTip;
    };

    virtual ~VariantPicker() = default;

    /** Variants wait for the user's pick. */
    virtual bool isWaitingForPick() const = 0;
    virtual Offer pickOffer() const = 0;
    /** The variant that is in the document for listening, -1 = none - also
     *  when the one put in was undone by hand or taken back out before a
     *  save: it is put in again before it is played or kept. */
    virtual int previewedVariant() const = 0;
    /** Notes \a variant placed when it was put in, -1 = not tried. */
    virtual int placedNotes(int variant) const = 0;
    /** Puts \a variant into the document for listening, exactly as it would be
     *  used (the one before is taken back first). Its notes, 0 = it has
     *  nothing to place (nothing placed), -1 = error. The errors of these
     *  calls are UiText (Phase 54): english() for a tool result, display()
     *  for the pick window. */
    virtual int previewVariant(int variant, UiText *error) = 0;
    /** Keeps \a variant. */
    virtual bool choose(int variant, UiText *error) = 0;
    /** New variants for the same range. */
    virtual bool generateAgain(UiText *error) = 0;
    /** Offer::handOverText: someone else picks from here on. */
    virtual bool handOver(UiText *error) {
        *error = UiText::translate("VariantPicker", "Not available here.");
        return false;
    }
    /** Offer::discardText: none is kept, the document is as before. */
    virtual bool discard(UiText *error) {
        *error = UiText::translate("VariantPicker", "Not available here.");
        return false;
    }
};

#endif // VARIANTPICKER_H
