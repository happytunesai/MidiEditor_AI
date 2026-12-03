/*
 * MidiEditor AI
 *
 * LiveRejection - see LiveRejection.h.
 */

#include "LiveRejection.h"

namespace LiveRejection {

QString code(Join reason) {
    switch (reason) {
    case Join::FileTooLarge: return QStringLiteral("file-too-large");
    case Join::FileNotSaved: return QStringLiteral("file-not-saved");
    case Join::MergeBundleFailed: return QStringLiteral("merge-bundle-failed");
    case Join::MergeDeclined: return QStringLiteral("merge-declined");
    case Join::MergeDismissed: return QStringLiteral("merge-dismissed");
    case Join::None: break;
    }
    return QString();
}

QString code(Hat reason) {
    switch (reason) {
    case Hat::HostTakeoverDenied: return QStringLiteral("host-takeover-denied");
    case Hat::NotPresenter: return QStringLiteral("not-presenter");
    case Hat::TargetDisconnected: return QStringLiteral("target-disconnected");
    case Hat::None: break;
    }
    return QString();
}

Join joinFromCode(const QString &value) {
    for (Join r : {Join::FileTooLarge, Join::FileNotSaved, Join::MergeBundleFailed,
                   Join::MergeDeclined, Join::MergeDismissed}) {
        if (value == code(r)) return r;
    }
    return Join::None;
}

Hat hatFromCode(const QString &value) {
    for (Hat r : {Hat::HostTakeoverDenied, Hat::NotPresenter, Hat::TargetDisconnected}) {
        if (value == code(r)) return r;
    }
    return Hat::None;
}

// The texts keep the context and source of the tr() calls they replace
// (LanLiveSession, ReturningPeerDialog), so the translations keep their
// entries.
UiText text(Join reason) {
    switch (reason) {
    case Join::FileTooLarge:
        return UiText::translate("LanLiveSession",
                                 "Host file is too large for the LAN transport "
                                 "(over 24 MB). Save a slimmer .mid before sharing.");
    case Join::FileNotSaved:
        return UiText::translate("LanLiveSession",
                                 "Host hasn't saved this file yet. Tell the host "
                                 "to save the .mid before joining.");
    case Join::MergeBundleFailed:
        return UiText::translate("LanLiveSession", "Couldn't build a merge bundle from your history.");
    case Join::MergeDeclined:
        return UiText::translate("LanLiveSession", "Host doesn't want to merge your changes right now.");
    case Join::MergeDismissed:
        return UiText::translate("ReturningPeerDialog", "Host dismissed the merge prompt.");
    case Join::None: break;
    }
    return UiText();
}

UiText text(Hat reason, const QString &targetName) {
    switch (reason) {
    case Hat::HostTakeoverDenied:
        return UiText::translate("LanLiveSession", "Host-takeover is a host-only privilege.");
    case Hat::NotPresenter:
        return UiText::translate("LanLiveSession", "Only the current presenter can transfer the hat.");
    case Hat::TargetDisconnected:
        return UiText::translate("LanLiveSession", "%1 has disconnected — the hat stays with you.")
            .arg(targetName.isEmpty() ? UiText::translate("LanLiveSession", "the target peer")
                                      : UiText::verbatim(targetName));
    case Hat::None: break;
    }
    return UiText();
}

UiText joinRejectedMessage(const QString &value, const QString &reason) {
    const Join known = joinFromCode(value);
    if (known != Join::None) return text(known);
    if (!reason.isEmpty()) return UiText::verbatim(reason);
    return UiText::translate("LanLiveSession", "Host rejected the connection.");
}

UiText hatRejectedMessage(const QString &value, const QString &reason,
                          const QString &targetName) {
    const Hat known = hatFromCode(value);
    if (known != Hat::None) return text(known, targetName);
    return UiText::verbatim(reason);
}

} // namespace LiveRejection
