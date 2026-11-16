#ifndef GENERATORGUIDE_H
#define GENERATORGUIDE_H

/*
 * Experimental MidiCreator (issue #16, playground): how a language model
 * steers the MIDI-generation model through the generator tools. ONE text for
 * both consumers, like the FFXIV guide (EditorContext::ffxivContext()):
 * MidiPilot's agent gets it in the system prompt while the tools are enabled,
 * MCP clients read it as the resource midi://midicreator-guide.
 */

#include <QString>

namespace GeneratorGuide {

/** The guide (markdown). */
QString markdown();
/** The native models installed right now, as a guide line. */
QString installedNative();
/** The guide's part on transcribing recordings (transcribe_audio). */
QString transcription();

} // namespace GeneratorGuide

#endif // GENERATORGUIDE_H
