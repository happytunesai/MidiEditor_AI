/*
 * MidiEditor AI
 *
 * PrApply — apply a set of selected hunks from a PrBundle to the current
 * MidiFile, wrapped in a single Protocol action so the entire merge is
 * one undo step (per Plan §8 final paragraph).
 *
 * Best-effort by design:
 *   - `removed` events are looked up in the live file by identity tuple;
 *     missing ones are skipped with a warning, never a hard failure
 *     (the file may have diverged since the bundle was created).
 *   - `modified` entries are applied as remove-old + insert-new, which
 *     keeps NoteOn/Off pairing correct (the existing event-creation code
 *     handles the pair).
 *   - `added` events are deserialized via MidiEventSerializer. With
 *     skipPresent, an addition whose exact event is already in the file is
 *     left out, so re-applying hunks the file already holds leaves it
 *     unchanged instead of doubling every note.
 *
 * The result struct gives the caller enough info for a status message
 * ("Merged 12 added, 0 removed, 2 modified — 1 skipped").
 */

#ifndef PRAPPLY_H
#define PRAPPLY_H

#include <QJsonObject>
#include <QList>
#include <QString>
#include <QStringList>

#include "../UiText.h"
#include "../protocol/ProtocolOrigin.h"

class MidiEvent;
class MidiFile;

class PrApply {
public:
    struct Result {
        int addedCount = 0;
        int removedCount = 0;
        int modifiedCount = 0;
        int skippedCount = 0;
        /** With skipPresent: additions (and modifications) whose exact event
         *  the file already held, so nothing was inserted; neither applied
         *  nor skipped. */
        int alreadyPresentCount = 0;
        QStringList warnings;
        bool success = false;
    };

    /**
     * \brief Apply the selected hunks to \a file.
     *
     * Wraps the apply in `Protocol::startNewAction("Merge PR from <author>: <message>")`
     * so the whole thing collapses to a single undo step. Returns the
     * counts and warnings for caller to display.
     *
     * \param silent  When true, suppress the auto-save + pending-merge
     *                marker side effects. Used by LAN Live Mode where
     *                hunks arrive every ~1 second and an auto-save per
     *                tick would be wrong (Plan §11.8). The local
     *                Protocol step + event-author tag for highlight
     *                still happen — only the file-save is skipped.
     *                Default false (legacy PR-merge behavior).
     * \param skipPresent When true, an addition whose exact event is
     *                already in the file is not inserted again, and neither
     *                is the "after" of a modification whose exact "before"
     *                is gone while that "after" is already there. For hunks
     *                the file may already hold: a returning peer gets its
     *                own commits back in the merge result. Default false:
     *                hunks are deltas, and an addition identical to an
     *                existing event can be a deliberate second copy (a
     *                stacked duplicate) that has to arrive as one.
     * \param origin  The undo step's origin. Every apply is recorded by the
     *                collaboration side (a peer's edits, a merge, an
     *                accepted PR), so the live session never sends it back
     *                as a local edit; CollabLive for live frames.
     *
     * Phase 54: \a message is part of the undo step's name (shown in the
     * Protocol list in the interface language); its English rendering goes
     * into the shared history file (non-silent applies) and the log.
     */
    static Result apply(MidiFile *file,
                        const QList<QJsonObject> &hunks,
                        const QString &author,
                        const UiText &message,
                        bool silent = false,
                        bool skipPresent = false,
                        ProtocolOrigin origin = ProtocolOrigin::CollabMerge);

    /** The same with a finished message (taken as it is - a PR's or a
     *  commit's own message). */
    static Result apply(MidiFile *file,
                        const QList<QJsonObject> &hunks,
                        const QString &author,
                        const QString &message,
                        bool silent = false,
                        bool skipPresent = false);

    /**
     * \brief Find a single live MidiEvent matching the identity of a
     *        serialized event (channel, track, tick + per-type extra).
     *
     * Returns nullptr when no match exists in \a file. Used both during
     * apply (to remove or modify existing events) and during pre-flight
     * conflict checking by PrReviewDialog (to estimate how many of a
     * hunk's `removed` / `modified.before` events still exist in the
     * current file). Identity matching mirrors MidiDiff::identityKey.
     */
    static MidiEvent *findMatchingEvent(MidiFile *file, const QJsonObject &serializedEvent);

    /**
     * \brief Apply hunks in their **inverted** form.
     *
     * Used by the AI-as-PR-creator review (Phase 9.3): when the user
     * rejects hunks that were already applied to the live file by the
     * agent, we revert them by:
     *   - Treating each `added` event as if it were `removed` → delete it
     *   - Treating each `removed` event as if it were `added` → insert it
     *   - Swapping `modified` before↔after
     *
     * Same Protocol-action wrapping as apply(). Returns a Result with
     * inverted counts (addedCount = events un-added; removedCount =
     * events restored; modifiedCount = events reverted).
     *
     * \a origin: Local for the user's own revert (the AI review), so it
     * goes to the peers of a live session like any edit; CollabMerge when
     * the session reverts what the host turned down.
     */
    static Result applyInverted(MidiFile *file,
                                const QList<QJsonObject> &hunks,
                                const QString &author,
                                const UiText &message,
                                ProtocolOrigin origin = ProtocolOrigin::Local);

    /** The same with a finished message (taken as it is). */
    static Result applyInverted(MidiFile *file,
                                const QList<QJsonObject> &hunks,
                                const QString &author,
                                const QString &message);
};

#endif // PRAPPLY_H
