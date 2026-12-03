/*
 * MidiEditor AI
 *
 * WanTestFailure - how the WAN connection test (Settings > Collaboration >
 * Test connection) describes a failure, as codes (Phase 54, the display
 * bridge - see src/UiText.h).
 *
 * The stage a test failed at is an enum, the reason a UiText with a kind; the
 * hint the Settings page shows and the traffic-light colour are decided on
 * these codes, never on the wording. stageText() is the stage in words (the
 * English wording the page always showed: "rendezvous (health)",
 * "transport (peer)", ...). Qt Core only, no WebRTC - testable on its own.
 */

#ifndef WANTESTFAILURE_H_
#define WANTESTFAILURE_H_

#include "../UiText.h"

#include <QString>

namespace WanTestFailure {

enum class Stage {
    None,              ///< no failure
    OverallTimeout,    ///< the whole test exceeded its budget
    RendezvousHealth,  ///< the /health pre-flight probe failed
    RendezvousHost,    ///< a rendezvous call of the host side failed
    RendezvousPeer,    ///< a rendezvous call of the peer side failed
    TransportHost,     ///< the host's WebRTC transport failed
    TransportPeer,     ///< the peer's WebRTC transport failed
    Aborted,           ///< cancelled
};

/** The hint the Settings page adds below a failed (red) result. */
enum class Hint {
    None,
    SilentFirewallBlock,   ///< /health got no response at all
    RendezvousUnreachable, ///< any other rendezvous failure
    OverallTimeout,        ///< the test ran out of time
};

/** The stage in words. \a rendezvousCall is RtcRendezvousClient's name of the
 *  failed call ("postSession", "verifyCode", ...) for RendezvousHost/Peer -
 *  an identifier, inserted as is. */
UiText stageText(Stage stage, const QString &rendezvousCall = QString());

/** True for the three rendezvous stages. */
bool isRendezvous(Stage stage);

/** Inconclusive (amber) instead of Failed (red): the rendezvous round trip had
 *  worked (\a rendezvousReached) and only the in-process transport or the
 *  overall budget failed afterwards. */
bool isInconclusive(Stage stage, bool rendezvousReached);

/** The hint for a failed result: decided on the stage and the reason's kind. */
Hint hintFor(Stage stage, UiErrorKind reasonKind);

/** The reason RtcRendezvousClient::ping() reports when its timer fires:
 *  without \a networkDetail "Timed out after N ms (no response)" with the kind
 *  Timeout (nothing came back - the silent-block signature); with a detail
 *  from the network layer the kind is Network. */
UiText pingTimeoutReason(qint64 elapsedMs, const QString &networkDetail);

} // namespace WanTestFailure

#endif // WANTESTFAILURE_H_
