#ifndef MIDIPILOTAUTHHELPERS_H
#define MIDIPILOTAUTHHELPERS_H

#include <QSettings>
#include <QString>

#include "../UiText.h"
#include "../ai/AiProviderIds.h"
#include "../ai/ChatGptCredentials.h"

/**
 * \file MidiPilotAuthHelpers.h
 * \brief The decisions behind the MidiPilot panel's "ChatGPT plan | API key" switch,
 *  billing indicator, limit banner and deferred connection reload - and when the
 *  status bar's busy animation runs (MidiPilotStatus).
 *
 * Header-only and free of widgets, so the rules can be unit-tested without the panel
 * (test_midipilot_auth_helpers). The panel only turns the answers into UI.
 */
namespace MidiPilotAuth {

// --- deferred connection reload -------------------------------------------

/// A connection change (Settings OK, a preset, an applied profile) must not re-point
/// the shared client while a request, an agent run or a pending self-healing retry is
/// in flight: the rest of that run would go to another model, endpoint or billing
/// account with the accumulated history. It is applied when the request ends.
inline bool shouldDeferConnectionReload(bool clientBusy, bool agentRunning, bool retryPending) {
    return clientBusy || agentRunning || retryPending;
}

// --- provider entries and presets -----------------------------------------

/// The provider id a FIXED footer entry selects: the one "OpenAI" entry stands for
/// both auth modes and resolves to the mode the user chose last.
inline QString providerIdForEntry(const QString &entryId, const QString &lastOpenAiMode) {
    if (entryId == AiProviderIds::openAi())
        return AiProviderIds::openAiIdForMode(lastOpenAiMode);
    return entryId;
}

/// What a file preset stores as its provider. Presets travel with MIDI files, so they
/// name the provider family only - never the auth mode (billing account).
inline QString presetProviderToStore(const QString &providerId) {
    return AiProviderIds::uiFamily(providerId.trimmed());
}

/// The footer entry a stored preset provider selects. "openai" and "chatgpt" both mean
/// "OpenAI in the user's current mode": a shared file can never switch someone from
/// plan billing to API-key billing or back.
inline QString presetEntryFor(const QString &storedProviderId) {
    return AiProviderIds::uiFamily(storedProviderId.trimmed());
}

/// Whether a file preset may re-point the provider (its provider profile or its provider
/// entry). Not while the plan is in use: a preset is somebody else's choice that travels
/// with the file, and leaving the plan would move the user onto API-key or custom-endpoint
/// billing. Presets never switch billing.
inline bool presetMayChangeProvider(const QString &currentProvider) {
    return !AiProviderIds::isChatGpt(currentProvider);
}

/// True when the preset asks for a provider change that presetMayChangeProvider() refuses
/// (a profile, or a provider outside the OpenAI family) - the panel then says it kept the plan.
inline bool presetSwitchRefusedOnPlan(const QString &currentProvider, const QString &presetProfile,
                                      const QString &presetProvider) {
    if (presetMayChangeProvider(currentProvider))
        return false;
    if (!presetProfile.trimmed().isEmpty())
        return true;
    const QString family = presetEntryFor(presetProvider);
    return !family.isEmpty() && family != AiProviderIds::openAi();
}

// --- the auth switch -------------------------------------------------------

/// Whether an OpenAI API key is stored. While the API-key mode is active the key is
/// the live AI/api_key; otherwise it waits in the per-provider memory.
inline bool openAiKeyStored(QSettings *settings, const QString &currentProvider) {
    if (!settings)
        return false;
    const QString key = currentProvider == AiProviderIds::openAi()
                            ? settings->value(QStringLiteral("AI/api_key")).toString()
                            : settings->value(QStringLiteral("AI/api_key/openai")).toString();
    return !key.trimmed().isEmpty();
}

enum class AuthPick {
    NoChange,            ///< already in that mode
    Switch,              ///< switch for the next request
    OpenAccountSettings, ///< plan picked but not usable: Settings at the account card
    OpenKeySettings      ///< API key picked but none stored: Settings at the key field
};

/**
 * What picking a mode in the footer's auth combo does. Never a silent change: a mode
 * that cannot work yet opens Settings at the place that fixes it, and the footer stays
 * where it was. \a planReady = signed in, plan scope granted, supported platform.
 */
inline AuthPick authPickAction(const QString &currentProvider, bool wantPlan, bool planReady,
                               bool hasOpenAiKey) {
    const QString target = wantPlan ? AiProviderIds::chatGpt() : AiProviderIds::openAi();
    if (currentProvider == target)
        return AuthPick::NoChange;
    if (wantPlan && !planReady)
        return AuthPick::OpenAccountSettings;
    if (!wantPlan && !hasOpenAiKey)
        return AuthPick::OpenKeySettings;
    return AuthPick::Switch;
}

// --- the billing indicator ------------------------------------------------

enum class Billing {
    Plan,        ///< "Using ChatGPT plan"
    PlanPaused,  ///< the usage limit was reached
    PlanSignIn,  ///< signed out, sign-in expired, or plan access not granted
    NotEligible, ///< the account or workspace cannot use its plan here
    ApiKey,      ///< any provider billed through an API key
    Local        ///< keyless local endpoint (Ollama, a custom server on this machine)
};

inline Billing billingFor(const QString &provider, bool keyRequired, bool planReady,
                          bool planPaused, bool notEligible) {
    if (AiProviderIds::isChatGpt(provider)) {
        if (notEligible)
            return Billing::NotEligible;
        if (!planReady)
            return Billing::PlanSignIn;
        return planPaused ? Billing::PlanPaused : Billing::Plan;
    }
    return keyRequired ? Billing::ApiKey : Billing::Local;
}

/// Link targets used in the indicator and banner texts (handled by the panel).
inline QString manageUsageLink() { return QStringLiteral("midipilot:manage-usage"); }
inline QString signInLink() { return QStringLiteral("midipilot:sign-in"); }

/// Rich text of the always-visible indicator (the panel shows display(); the
/// link targets are values, never part of the translated text).
inline UiText billingText(Billing b) {
    switch (b) {
    case Billing::Plan:
        //: %1 = an internal link target - keep the <a href="%1"> markup as it is
        return UiText::translate("MidiPilotAuth", "Using ChatGPT plan - <a href=\"%1\">Manage usage</a>")
            .arg(manageUsageLink());
    case Billing::PlanPaused:
        //: %1 = an internal link target - keep the <a href="%1"> markup as it is
        return UiText::translate("MidiPilotAuth", "ChatGPT plan limit reached - <a href=\"%1\">Manage usage</a>")
            .arg(manageUsageLink());
    case Billing::PlanSignIn:
        //: %1 = an internal link target - keep the <a href="%1"> markup as it is
        return UiText::translate("MidiPilotAuth", "ChatGPT sign-in needed - <a href=\"%1\">Sign in</a>")
            .arg(signInLink());
    case Billing::NotEligible:
        //: %1 = an internal link target - keep the <a href="%1"> markup as it is
        return UiText::translate("MidiPilotAuth", "ChatGPT plan not available - <a href=\"%1\">Settings</a>")
            .arg(signInLink());
    case Billing::ApiKey:
        return UiText::translate("MidiPilotAuth", "Using API key");
    case Billing::Local:
        return UiText::translate("MidiPilotAuth", "Local endpoint");
    }
    return UiText::verbatim(QString());
}

// --- the limit banner -----------------------------------------------------

struct BannerActions {
    bool show = false;
    bool manageUsage = false; ///< primary: open ChatGPT's own usage page
    bool useApiKey = false;   ///< switch to the stored OpenAI key for the NEXT request
    bool addApiKey = false;   ///< no key stored: open Settings at the key field
    bool tryPlanAgain = false;///< lift the local pause
    bool signInAgain = false; ///< open Settings at the account card
};

/// Which actions the in-chat banner offers for a plan event from MidiPilot's client.
/// The API key is offered only when one exists - and only as an explicit choice.
inline BannerActions bannerActionsFor(ChatGpt::PlanEvent event, bool hasOpenAiKey) {
    BannerActions a;
    switch (event) {
    case ChatGpt::PlanEvent::LimitReached:
        a.show = true;
        a.manageUsage = true;
        a.useApiKey = hasOpenAiKey;
        a.addApiKey = !hasOpenAiKey;
        a.tryPlanAgain = true;
        break;
    case ChatGpt::PlanEvent::NotEligible:
        a.show = true;
        a.manageUsage = true;
        a.useApiKey = hasOpenAiKey;
        a.addApiKey = !hasOpenAiKey;
        break;
    case ChatGpt::PlanEvent::ReauthRequired:
        a.show = true;
        a.signInAgain = true;
        break;
    case ChatGpt::PlanEvent::Unavailable:
    case ChatGpt::PlanEvent::Unsupported:
    case ChatGpt::PlanEvent::Resumed:
        break; // the error text says it all (or there is nothing to say)
    }
    return a;
}

/// Headline of the banner (empty for the events without a banner).
inline UiText bannerText(ChatGpt::PlanEvent event) {
    switch (event) {
    case ChatGpt::PlanEvent::LimitReached:
        return UiText::translate("MidiPilotAuth", "Your ChatGPT plan's usage for MidiEditor AI is used up for now.");
    case ChatGpt::PlanEvent::NotEligible:
        return UiText::translate("MidiPilotAuth",
                                 "This ChatGPT account or workspace can't use its plan in MidiEditor AI. "
                                 "Check your plan, or ask your workspace admin.");
    case ChatGpt::PlanEvent::ReauthRequired:
        return UiText::translate("MidiPilotAuth",
                                 "Your ChatGPT sign-in has expired. Sign in again to keep using your plan.");
    default:
        return UiText::verbatim(QString());
    }
}

/// Confirmation after "Use API key instead" - the switch is explicit and says so.
inline UiText switchedToApiKeyText() {
    return UiText::translate("MidiPilotAuth",
                             "MidiPilot now uses your OpenAI API key - requests are billed to your "
                             "API account. This applies from your next request; nothing was resent.");
}

} // namespace MidiPilotAuth

namespace MidiPilotStatus {

// --- the status bar ----------------------------------------------------------

/// What a status line stands for. The panel's setStatus() takes it as a colour key:
/// "busy" and "notice" share the orange look, "red" is an error, every other key
/// ("green", "gray") has the calm look.
enum class Kind {
    Calm,   ///< idle, done or informational
    Busy,   ///< work in flight: a request, an agent step, a pending retry
    Notice, ///< a hint or a refusal: orange, but it starts nothing
    Error   ///< a failure
};

/// The kind behind a colour key. A bare "orange" counts as a notice: an orange line
/// that does not say it is work must never start the busy animation.
inline Kind kindFor(const QString &colorKey) {
    if (colorKey == QLatin1String("busy"))
        return Kind::Busy;
    if (colorKey == QLatin1String("notice") || colorKey == QLatin1String("orange"))
        return Kind::Notice;
    if (colorKey == QLatin1String("red"))
        return Kind::Error;
    return Kind::Calm;
}

/**
 * Whether the animated dots and the cycling "working" phrases run after a status line
 * of \a kind. They belong to work in flight only:
 *  - a Busy line declares that work starts or goes on (the request may not have been
 *    handed to the client yet when the line is set);
 *  - a Notice keeps the animation of work that is already running (a refused second
 *    submit) and is static otherwise, so it stays readable;
 *  - a calm or error line keeps it only while an agent run is in flight (the green
 *    "Step N: OK" flash between steps); every run clears \a agentRunning before its
 *    final status, so that status ends the animation.
 * \a workInFlight = a request of the client, an agent run or a pending retry.
 */
inline bool animates(Kind kind, bool agentRunning, bool workInFlight) {
    switch (kind) {
    case Kind::Busy:
        return true;
    case Kind::Notice:
        return workInFlight;
    case Kind::Calm:
    case Kind::Error:
        return agentRunning;
    }
    return false;
}

} // namespace MidiPilotStatus

#endif // MIDIPILOTAUTHHELPERS_H
