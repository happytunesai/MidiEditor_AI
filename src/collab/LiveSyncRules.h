/*
 * MidiEditor AI
 *
 * Pure decision rules of the live-sync engine (LanLiveSession), kept apart
 * so they can be unit-tested without the session's transport, discovery and
 * MidiFile dependencies. Header-only, no state, no I/O.
 */

#ifndef LIVESYNCRULES_H
#define LIVESYNCRULES_H

#include <QString>
#include <QtGlobal>

#include "../UiText.h"
#include "../protocol/ProtocolOrigin.h"

namespace LiveSession {

/**
 * \brief The label a finished undo step gives the next hunks frame
 *        (`actionLabel`), or an empty string when it gives none.
 *
 * Peers name their undo step and their history entry after it, and the
 * shared history file stores it - so it is the English rendering of the
 * step's name, whatever the interface language (Phase 54). Steps the
 * collaboration engine recorded itself (a peer's edits applied here, the
 * file length mirrored from a peer, a merge) give none: sending their name
 * with our next frame would echo the peer's edit back under its own label.
 * They are recognised by their origin - matching the English prefixes
 * "Sync:" / "Merge PR" / "Live" missed as soon as a name was translated.
 */
inline QString actionLabelFor(ProtocolOrigin origin, const UiText &name) {
    if (isCollaborationOrigin(origin)) return QString();
    return name.english().trimmed();
}

/**
 * \brief The shared history file's message for a live edit made here:
 *        "<label> - N change(s)", "Live: N change(s)" without a label.
 *        English file content (\a actionLabel is an English label).
 */
inline QString liveCommitMessage(const QString &actionLabel, int changes) {
    return actionLabel.isEmpty()
        ? QStringLiteral("Live: %1 change(s)").arg(changes)
        : QStringLiteral("%1 - %2 change(s)").arg(actionLabel).arg(changes);
}

/// What a receiver does with the file length a peer's sync frame carries.
struct RemoteEndTick {
    /// The end tick to set on the local file, or -1 to leave it alone.
    int setTo = -1;
    /// True when the frame's value is to be remembered as the length the
    /// peers have (so the next sync tick does not send it back, and sends
    /// the local length when that differs).
    bool adoptAsSynced = false;
};

/**
 * \brief Decide how to apply the `fileMaxTick` of a peer's hunks frame.
 *
 * Every frame carries the sender's whole file length, not just a change of
 * it, so a frame built before the sender saw a local extension still says
 * the old, shorter length. Mirroring that blindly cut the file and deleted
 * the notes written past the old end. The rules:
 *
 * - \a frameEndBefore is the length the sender had last sent or received
 *   (the `fileMaxTickPrev` field; -1 when the sender is an older build that
 *   does not send it). When it equals \a frameEnd the sender did not change
 *   its length with this frame, and the value may predate changes it has
 *   not seen yet: the frame leaves the length alone.
 * - An equal length only updates the synced value.
 * - While this side has changed its own length and not sent it yet
 *   (\a localEnd differs from \a lastSyncedEnd), the frame's length is not
 *   applied: the local one goes out with the next tick.
 * - A longer length is applied: growing never removes anything.
 * - A shorter length never goes below \a lastLocalEventTick, the tick of
 *   the last event this side still holds (after the frame's own hunks were
 *   applied: a peer's measure deletion removes its tail events first). A
 *   peer that truly shortened the song had those events removed by its
 *   hunks; whatever is still there, the peer did not know about.
 */
inline RemoteEndTick decideRemoteEndTick(int frameEnd,
                                         int frameEndBefore,
                                         int localEnd,
                                         int lastSyncedEnd,
                                         int lastLocalEventTick) {
    RemoteEndTick d;
    if (frameEnd < 0) return d;
    if (frameEndBefore >= 0 && frameEndBefore == frameEnd) return d;
    if (frameEnd == localEnd) {
        d.adoptAsSynced = true;
        return d;
    }
    if (lastSyncedEnd >= 0 && localEnd != lastSyncedEnd) return d;
    d.adoptAsSynced = true;
    if (frameEnd > localEnd) {
        d.setTo = frameEnd;
        return d;
    }
    const int target = qMax(frameEnd, lastLocalEventTick);
    if (target < localEnd) d.setTo = target;
    return d;
}

}  // namespace LiveSession

#endif  // LIVESYNCRULES_H
