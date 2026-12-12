#ifndef GENERATORACCOUNT_H
#define GENERATORACCOUNT_H

/*
 * MidiCreator (issue #16): which token the generator
 * runs use. Tokens live in the Settings like every other key (Settings >
 * MidiPilot AI: the provider "Hugging Face" and provider profiles) - the
 * MidiCreator has no key field of its own. That provider, or a profile on a
 * host that also serves the generator (huggingface.co: the HF router for
 * MidiPilot, the Spaces for the MidiCreator), can share its token with the
 * MidiCreator. Sharing is an explicit choice: a Space is a third party's
 * program, so no key reaches it unless the user chose it in Settings > MIDI
 * Models. Without a choice the runs are anonymous.
 */

#include <QString>
#include <QStringList>

namespace GeneratorAccount {

/** True when a connection with \a baseUrl can carry the generator's token
 *  (a huggingface.co host - e.g. https://router.huggingface.co/v1). */
bool canShare(const QString &baseUrl);

/** The provider profile chosen in the Settings to share its token with the
 *  MidiCreator; empty = none (anonymous runs). */
QString sharedProfile();
/** Chooses \a name as the shared profile; empty clears the choice, also that
 *  of the provider entry. */
void setSharedProfile(const QString &name);

/** Stored provider profiles that could share their token. */
QStringList candidateProfiles();

/** True when a usable token is kept for MidiPilot's "Hugging Face" provider. */
bool hasProviderToken();
/** True when the user chose that provider's token for the runs. */
bool providerShared();
/** Chooses that provider's token instead of a profile's. */
void shareProvider();

/** The token the runs use: the chosen profile's or the chosen provider's, and
 *  only that one - no other Hugging Face connection is taken in its place. \a source names it
 *  for the user (left untouched when there is no token). Empty = anonymous
 *  (the small shared GPU quota). */
QString token(QString *source = nullptr);

} // namespace GeneratorAccount

#endif // GENERATORACCOUNT_H
