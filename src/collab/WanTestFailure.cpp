/*
 * MidiEditor AI
 *
 * WanTestFailure - see WanTestFailure.h.
 */

#include "WanTestFailure.h"

namespace WanTestFailure {

UiText stageText(Stage stage, const QString &rendezvousCall) {
    switch (stage) {
    case Stage::None:
        return UiText();
    case Stage::OverallTimeout:
        return UiText::translate("WanConnectionTest", "timeout");
    case Stage::RendezvousHealth:
        return UiText::translate("WanConnectionTest", "rendezvous (health)");
    case Stage::RendezvousHost:
        return UiText::translate("WanConnectionTest", "rendezvous (host %1)").arg(rendezvousCall);
    case Stage::RendezvousPeer:
        return UiText::translate("WanConnectionTest", "rendezvous (peer %1)").arg(rendezvousCall);
    case Stage::TransportHost:
        return UiText::translate("WanConnectionTest", "transport (host)");
    case Stage::TransportPeer:
        return UiText::translate("WanConnectionTest", "transport (peer)");
    case Stage::Aborted:
        return UiText::translate("WanConnectionTest", "aborted");
    }
    return UiText();
}

bool isRendezvous(Stage stage) {
    return stage == Stage::RendezvousHealth || stage == Stage::RendezvousHost
           || stage == Stage::RendezvousPeer;
}

bool isInconclusive(Stage stage, bool rendezvousReached) {
    const bool transportStage = stage == Stage::TransportHost
                                || stage == Stage::TransportPeer
                                || stage == Stage::OverallTimeout;
    return rendezvousReached && transportStage;
}

Hint hintFor(Stage stage, UiErrorKind reasonKind) {
    // Phase 9.8 troubleshooting: the /health pre-flight gets no response at
    // all when the OS or an antivirus silently blocks the app's outbound HTTPS
    // while the same URL works in a browser.
    if (stage == Stage::RendezvousHealth && reasonKind == UiErrorKind::Timeout) {
        return Hint::SilentFirewallBlock;
    }
    if (isRendezvous(stage)) {
        return Hint::RendezvousUnreachable;
    }
    if (stage == Stage::OverallTimeout) {
        return Hint::OverallTimeout;
    }
    return Hint::None;
}

UiText pingTimeoutReason(qint64 elapsedMs, const QString &networkDetail) {
    if (networkDetail.isEmpty()) {
        return UiText::translate("RtcRendezvousClient", "Timed out after %1 ms (no response)")
            .arg(elapsedMs)
            .withKind(UiErrorKind::Timeout);
    }
    return UiText::translate("RtcRendezvousClient", "Timed out after %1 ms — %2")
        .arg(elapsedMs)
        .arg(networkDetail)
        .withKind(UiErrorKind::Network);
}

} // namespace WanTestFailure
