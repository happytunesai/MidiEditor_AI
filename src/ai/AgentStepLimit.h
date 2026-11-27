#ifndef AGENTSTEPLIMIT_H
#define AGENTSTEPLIMIT_H

#include <QSettings>
#include <QtGlobal>

/**
 * \brief How many steps (tool-call rounds) one Agent request may take.
 *
 * Off by default: a model that works on a task step after step is the normal
 * case now, and the panel's Stop ends a run at any time. With the limit on,
 * the run asks whether to go on when it reaches the number set.
 */
namespace AgentStepLimit {

inline const char *enabledKey() { return "AI/agent_limit_steps"; }
inline const char *stepsKey() { return "AI/agent_max_steps"; }

constexpr int kMinSteps = 1;
constexpr int kMaxSteps = 999;
constexpr int kDefaultSteps = 50;
/** The ceiling a run reaches by "Continue" at the limit (each one adds the limit again). */
constexpr int kMaxAfterContinue = 9999;

/** The number set (also while the limit is off - the field keeps it). */
inline int steps(const QSettings &settings) {
    return qBound(kMinSteps, settings.value(stepsKey(), kDefaultSteps).toInt(), kMaxSteps);
}

inline bool enabled(const QSettings &settings) {
    return settings.value(enabledKey(), false).toBool();
}

/** The limit a run starts with: 0 = none. */
inline int configured(const QSettings &settings) {
    return enabled(settings) ? steps(settings) : 0;
}

} // namespace AgentStepLimit

#endif // AGENTSTEPLIMIT_H
