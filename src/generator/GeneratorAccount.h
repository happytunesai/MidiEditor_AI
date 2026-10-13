#ifndef GENERATORACCOUNT_H
#define GENERATORACCOUNT_H

/*
 * Experimental MidiCreator (issue #16, playground): which token the generator
 * runs use. Tokens live in the Settings like every other key (Settings >
 * MidiPilot AI, provider profiles) - the MidiCreator has no key field of its
 * own. A profile on a host that also serves the generator (huggingface.co:
 * the HF router for MidiPilot, the Spaces for the MidiCreator) can share its
 * token with the MidiCreator; with several such profiles the shared one makes
 * the choice explicit.
 */

#include <QString>
#include <QStringList>

namespace GeneratorAccount {

/** True when a connection with \a baseUrl can carry the generator's token
 *  (a huggingface.co host - e.g. https://router.huggingface.co/v1). */
bool canShare(const QString &baseUrl);

/** The provider profile chosen in the Settings to share its token with the
 *  MidiCreator; empty = automatic. */
QString sharedProfile();
/** Chooses \a name as the shared profile; empty clears the choice. */
void setSharedProfile(const QString &name);

/** Stored provider profiles that could share their token. */
QStringList candidateProfiles();

/** The token the runs use: the shared profile, else MidiPilot's active
 *  connection when it points at huggingface.co, else the first profile that
 *  does. \a source names it for the user. Empty = anonymous (the small
 *  shared GPU quota). */
QString token(QString *source = nullptr);

} // namespace GeneratorAccount

#endif // GENERATORACCOUNT_H
