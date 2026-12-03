/*
 * MidiEditor AI
 *
 * LiveRejection - why a live session turned a peer away (Phase 54, the
 * display bridge).
 *
 * The host answers a join it refuses with a "joinrejected" frame and a hat
 * transfer it refuses with a "hatRejected" frame. Both frames always carried
 * a "reason" sentence, and that sentence was in the host's interface
 * language. Now the reasons the program itself gives travel as a stable code
 * ("reasonCode") next to the English sentence ("reason"): the receiver words
 * the message from the code in its own language, and a peer on an older
 * version - which knows no code - still shows the English sentence. A reason
 * the host typed itself has no code and is shown as typed.
 *
 * Qt Core and UiText only, so tests can use it without LanLiveSession.
 */

#ifndef LIVEREJECTION_H_
#define LIVEREJECTION_H_

#include <QString>

#include "../UiText.h"

namespace LiveRejection {

/** Why the host refused a join (or a returning peer's merge). */
enum class Join {
    None,              ///< no code: a reason the host typed, or an older host
    FileTooLarge,      ///< the host's file is over the transport budget
    FileNotSaved,      ///< the host's file has no path yet
    MergeBundleFailed, ///< the returning peer's history gave no valid bundle
    MergeDeclined,     ///< the host declined the merge without a reason
    MergeDismissed,    ///< the host closed the merge prompt
};

/** Why the host refused a hat transfer. */
enum class Hat {
    None,               ///< no code: an older host
    HostTakeoverDenied, ///< a peer claimed the host-only take-over
    NotPresenter,       ///< the sender does not hold the hat
    TargetDisconnected, ///< the new presenter left before the transfer
};

/** The code on the wire; empty for None. */
QString code(Join reason);
QString code(Hat reason);

/** The reason for a code from the wire; None for an empty or unknown code
 *  (a reason of a newer version). */
Join joinFromCode(const QString &code);
Hat hatFromCode(const QString &code);

/** The message for a reason; empty for None. \a targetName is the new
 *  presenter's display name (TargetDisconnected only; empty gives a
 *  placeholder). */
UiText text(Join reason);
UiText text(Hat reason, const QString &targetName = QString());

/** What the receiver of a "joinrejected" frame shows: its own words for a
 *  known \a code, else the \a reason sentence as received, else - neither
 *  present - "Host rejected the connection." */
UiText joinRejectedMessage(const QString &code, const QString &reason);

/** What the receiver of a "hatRejected" frame shows: its own words for a
 *  known \a code (with \a targetName), else the \a reason sentence as
 *  received. */
UiText hatRejectedMessage(const QString &code, const QString &reason,
                          const QString &targetName);

} // namespace LiveRejection

#endif // LIVEREJECTION_H_
