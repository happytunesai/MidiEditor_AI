/*
 * MidiEditor AI
 *
 * ProtocolOrigin - who recorded an undo step (Phase 54, the display bridge).
 *
 * An undo step's name is shown in the Protocol list in the interface
 * language, so code must not recognise a step by its name. Steps that the
 * collaboration engine records itself (a peer's edits applied here, the file
 * length mirrored from a peer, a merge the session decided) carry an origin
 * instead; the live session leaves those steps out when it labels the next
 * frame it sends, so applied peer edits are never echoed back under their
 * own name.
 */

#ifndef PROTOCOLORIGIN_H_
#define PROTOCOLORIGIN_H_

#include <QtGlobal>

enum class ProtocolOrigin : quint8 {
    Local = 0,   ///< an edit made here: by the user, a tool, the AI
    CollabSync,  ///< collaboration: the file length mirrored from a peer
    CollabLive,  ///< collaboration: a peer's live edits applied here
    CollabMerge, ///< collaboration: a merge, fast-forward, merge result or
                 ///< revert decided by the session (also an accepted PR)
};

/** True for every step the collaboration engine recorded itself. */
inline bool isCollaborationOrigin(ProtocolOrigin origin) {
    return origin != ProtocolOrigin::Local;
}

#endif // PROTOCOLORIGIN_H_
