#ifndef GENERATORGUIDE_H
#define GENERATORGUIDE_H

/*
 * MidiCreator (issue #16): how a language model
 * steers the MIDI-generation model through the generator tools. ONE text for
 * both consumers, read in two ways: MCP clients read all of it as the resource
 * midi://midicreator-guide; MidiPilot's agent has a short primer in its system
 * prompt (GeneratorTools::primer()) and reads the part it needs with its
 * get_midicreator_guide tool - the whole text in the system prompt was sent
 * again with every step of every run, whatever the request.
 */

#include <QString>
#include <QStringList>

namespace GeneratorGuide {

/** The whole guide (markdown). */
QString markdown();
/** The guide's parts for the agent's reader: generate, songs, models, transcribe. */
QStringList topics();
/** One part of the guide; empty for a topic that is not in topics(). */
QString section(const QString &topic);
/** The native models installed right now, as a guide line. */
QString installedNative();
/** The guide's part on transcribing recordings (transcribe_audio). */
QString transcription();

} // namespace GeneratorGuide

#endif // GENERATORGUIDE_H
