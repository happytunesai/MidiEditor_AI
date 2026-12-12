#include "GeneratorGuide.h"

#include "NativeBackend.h"
#include "NativeModels.h"

#include <QStringList>

// The guide in parts. MCP clients read all of it as one resource (markdown());
// MidiPilot's agent reads one topic at a time (section()), because a system
// prompt goes out with every step of every run and the whole text is several
// thousand tokens. Raw-string chunks: MSVC limits a single string literal's
// length.
namespace {

// What the generator is, the rule on who writes notes, cost - up to the last
// line every reader needs.
QString introAndCost() {
    return QStringLiteral(R"GUIDE(
## MidiCreator - steering the MIDI generator

MidiCreator runs a MIDI-generation model (midi-composer or Orpheus, on a
Hugging Face Space or on this PC). It composes the notes itself - but it has
NO text input: words like "sad", "chorus" or "metal" mean nothing to it. You
steer it with the levers below, judge the results with your own analysis, and
arrange them with the editing tools. Same settings + same seed + same prompt
give the same variants, so you can refine deliberately (the Orpheus Space
takes no seed).

The rule for everything here: the MIDI model writes every note. You plan,
steer and pick. Never write a motif, a melody or missing notes yourself
(insert_events, replace_events) to feed a generation or to finish one - an idea
comes from the model (mode compose) or from notes the user played or selected,
and a part that should sound different is generated again. The editing tools
arrange what the model wrote: move, copy, transpose, delete, rename, bring
tracks into another document.

### Cost and etiquette
- A generate_midi call on a Space takes about 6-60 s and spends the user's
  daily GPU quota on Hugging Face (anonymous use allows only a few runs per
  day). A model on this PC spends no quota but can take minutes on the
  processor. One call returns 8 variants (Orpheus: 10) - inspect them before
  you generate again.
- Never loop generations on your own: at most 2 calls per user request unless
  the user asks for more. Say what you are about to try.
- One generation runs at a time (the MidiCreator tab may be running one).
)GUIDE");
}

// Only an MCP client can be told "running" and has get_job_status: MidiPilot's
// agent waits for a tool inside its run and does not get this bullet.
QString longJobsOverMcp() {
    return QStringLiteral(R"GUIDE(- MCP clients: a long job (a transcription, a comparison, a song build) can
  outlast one tool call. The tool then answers with status "running", a taskId and the progress -
  that is not an error and the job goes on. Do not start it again: call
  get_job_status (it waits for the end up to waitSeconds) until the status is
  "done"; its answer then holds the tool's result. cancel_job stops such a job.
  Both see only this session's own jobs. The same after a tool call
  timed out on your side. Tell the user the progress while you wait.
)GUIDE");
}

QString toolsAndLevers() {
    return QStringLiteral(R"GUIDE(
### The tools
1. generate_midi - one run, 8 variants (Orpheus: 10). Returns the jobId, the
   seed that was used, and per variant the new notes, first/last bar and per
   channel the note count, lowest/highest note, the maximum polyphony, distinctPitches and
   repeatsFigureOfNotes (the channel repeats a figure of that many notes all
   the time: 1-4 is a loop/ostinato, not a melody), for the drums drumParts
   (kick, snare, hats, cymbals, toms); octaveDoublings (a line copied in
   unison or octaves - shared chords do not count) and sameRhythm name
   channels that are not independent; offGridPercent the onsets between the
   song's grid steps. lengthAsked / lengthPerRunMaximum say when one run
   cannot write as much as was asked. A section one run did not fill is
   continued by up to two more runs (filledBars, fillRuns); emptyBarsAtEnd says
   how many bars at its end stayed empty even so - tell the user instead of
   guessing. Judge variants by these numbers, not by guesses - the
   model continues what it hears, so a looping variant loops on. Be strictest
   with the first section of a song: everything after grows from it.
2. get_generated_variant - the notes of one variant (bar, tick, channel,
   pitch name, velocity, duration): check it against the user's wish first.
3. apply_generated_variant - mode "insert" (continue jobs: the new notes go into
   the tracks that play the prompt's channels, ONE undo step, the
   instruments stay as they are; they go into the document the job was started
   on - the result's documentIndex, and the result says so when that is not
   the document you are bound to) or "new_document" (any job: the variant opens
   as a new tab; see "A result in a new tab").
4. build_song - a WHOLE song from a plan (see "Whole songs: build_song" -
   for MidiPilot the guide's topic "songs").
5. plan_song / change_song_plan - the editor's own planner (the Song Plan
   tab's language model and rules) writes or changes such a plan from a
   description (style, song, exclude, minutes) - the plan also shows in the
   Song Plan tab.

### A result in a new tab
apply_generated_variant "new_document", build_song and transcribe_audio open
their result as a new tab and return its documentIndex. That tab is the active
one in the editor, but you are still bound to the document you had: your reads
and edits go there until you move. MidiPilot: call switch_document with the
documentIndex. MCP clients: call get_editor_state - it binds the session to
the active tab (switch_document only activates a tab). get_document_overview
with the documentIndex reads the new tab without moving.
)GUIDE")
    + QStringLiteral(R"GUIDE(
### Lever 1 - Continue: the prompt IS the music (the strongest lever)
The model continues the notes you give it and keeps their key, meter, tempo,
instruments, rhythm and density.
- promptSource "bars_before" (default): the `bars` bars (default 8) before
  `atTick` (default: the cursor). "selection": the selected notes. "range":
  startTick..endTick.
- trackIndexes limits the prompt to some tracks - only those instruments are
  continued (e.g. melody + bass only).
- 4-8 characteristic bars work best. The prompt is trimmed from the FRONT to
  about 480 events (whole bars), so a busy arrangement fits fewer bars.
- The continuation starts after the prompt's last note, normally on the next
  bar line: to fill bars 17-24, prompt with the bars before bar 17.
- Developing an idea: the idea is the model's or the user's, never yours. Let
  the model compose a short one (mode "compose", length 64-128, the instruments
  it should have), open the variant that fits as a new document and continue
  it there - or continue a motif the user played or selected (promptSource
  "selection", or "range" with trackIndexes = its track).

### Lever 2 - Compose: the frame
- instruments: General MIDI program numbers 0-127 (0 piano, 24 nylon guitar,
  32 acoustic bass, 40 violin, 42 cello, 46 harp, 48 strings, 56 trumpet,
  68 oboe, 71 clarinet, 73 flute, ...), at most 15. Their number sets the
  number of voices. Empty = the model chooses.
- drumKit: None, Standard, Room, Power, Electric, TR-808, Jazz, Blush,
  Orchestra.
- bpm (0 = auto), timeSignature ("4/4", "3/4", "6/8", "12/8", ...), key ("C",
  "Am", "Bb", "F#m", ...; "auto" lets the model pick).
- model: a rough genre knob. "generic pretrain model (tv2o-medium) by skytnt"
  (default, broad), "... by skytnt with jpop lora" (J-pop), "... by skytnt with
  touhou lora" (Touhou game music), "generic pretrain model (tv2o-large) by
  asigalov61", "generic pretrain model (tv2o-medium) by asigalov61",
  "generic pretrain model (tv1-medium) by skytnt" (older). Unknown names are
  refused with the current list.
)GUIDE")
    + QStringLiteral(R"GUIDE(
### Lever 3 - Randomness
- temperature 0.8-0.9: close to the prompt and the style, safer, repeats more;
  1.0 is the default; 1.05-1.2: more surprising, more mistakes.
- topP (0.9-0.98) and topK (10-40): smaller = more conventional choices.
- length (events): 128 = a few bars of a full band, 256 = roughly 8-16 bars
  for 2-3 voices, at most 1024. More events = longer result, more GPU time.
- seed: every result reports the seed used. Re-run with the SAME seed and
  change ONE lever to compare; null = random.

### Lever 4 - Choose and curate
Read the summaries, then get_generated_variant for the one to three most
promising variants. Check range, density, polyphony, repetition, rhythm and
whether it starts where expected (firstBar). Apply the best one; the user can
listen and undo it in one step. Grow a piece in steps: apply, then continue
again from the new end.

### Recipes
- Continue the user's song: generate_midi(mode "continue", promptSource
  "bars_before", bars 8, atTick = the end of the music) -> compare -> apply
  "insert" -> repeat for more length.
- New piece from a description: translate the description into instruments,
  drumKit, bpm, timeSignature, key, model and temperature -> generate_midi(mode
  "compose") -> apply "new_document" for the best variant -> to continue it,
  move to that document first (MidiPilot: switch_document with the
  documentIndex; MCP: get_editor_state), then continue in 8-bar steps.
- Variation of a part: same prompt, another seed - or a lower temperature for
  a tighter variation.
- FFXIV: the model writes polyphonic, multi-instrument music. Prefer prompts
  and instrument sets with one voice per track (at most 8 tracks), then follow
  the FFXIV rules: fit the ranges (C3-C6), one voice per track, run the FFXIV
  tools (validation, channel fixer).
)GUIDE");
}

QString wholeSongs() {
    return QStringLiteral(R"GUIDE(
### Whole songs: build_song
When the user asks for a complete song ("an upbeat pirate metal song, at least
4 minutes"), let the editor's planner write the plan (plan_song with style,
song, exclude, minutes - it uses the Song Plan tab's language model and rules,
and the user sees it in that tab), or plan it yourself; show the user the
sections, then call build_song ONCE with the plan as JSON text. A plan looks
like this:
{"title": "...", "bpm": 170, "timeSignature": "4/4", "key": "Dm",
 "band": [21, 110, 78, 30, 34], "drumKit": "Power", "lead": 110, "model": null,
 "sections": [
  {"name": "Intro", "bars": 8, "source": "compose", "instruments": [21, 78],
   "drums": false, "temperature": 0.9, "intent": "lonely shanty theme"},
  {"name": "Verse 1", "bars": 8, "source": "continue", "instruments": [21, 30, 34],
   "drums": true, "intent": "band kicks in under the accordion"},
  {"name": "Chorus", "bars": 8, "source": "continue", "instruments": [110, 30, 34],
   "drums": true, "temperature": 1.0, "intent": "singalong anthem melody on the fiddle"},
  {"name": "Verse 2", "bars": 16, "source": "vary", "of": "Verse 1", "keep": 2,
   "intent": "verse 1's opening, a new continuation"},
  {"name": "Chorus 2", "source": "repeat", "of": "Chorus", "transpose": 0}]}
- compose = new material from nothing (it does not hear the song - the first
  section, at most one contrast); continue = the model hears the last bars and
  goes on: the default for every new part; its "instruments"/"drums" change the
  band (new ones are announced to the model and join, the others fall silent);
  repeat = copies an earlier section (every recurring chorus; "transpose" 2 = a
  tone higher) and costs no generation; vary = an earlier section's first
  "keep" bars (default 2), then developed anew (verse 2, a reprise in the
  outro). The first section must be compose.
- A red thread: compose only the first section, grow everything new with
  continue, every later appearance of a part is a repeat or vary, keep a core
  band and one lead instrument, change instruments step by step, stay in the
  key. The variant picker also scores how well each variant fits the song.
- "lead" names the instrument that carries the tune (what a singer would sing:
  flute, whistle, fiddle, violin, lead synth ...); put it in every verse, chorus
  and bridge. The picker then demands a real melody from it - variants where
  it plays chords or is missing lose. Without a lead the result tends to sound
  like a backing track.
- bars = minutes * bpm / quarter notes per bar (4/4 = 4, 6/8 = 3); 6-14
  sections of 4-16 bars (at most 8 with 5 or more instruments, drums count as
  two); one meter for the whole song; band of 2-8 GM programs.
- Every compose, continue and vary section is one generator run (a repeat
  costs none) - tell the user how many before you start; the call takes
  minutes. "weirdness" (0-1) sets the
  generator's randomness, "accuracy" (0-1) how strictly variants must match.
  aiPicks lets the editor's language model pick each section's variant (style
  and exclude guide it); userPicks makes the build wait for the user to listen
  and pick in the editor - only when they ask for it and sit at the editor.
- The song opens as a new tab (the result's documentIndex): one track per band
  instrument, section markers, each section one undo step (its fills included).
  You are still bound to the document
  you had - move to the song first (MidiPilot: switch_document with that index;
  MCP: get_editor_state), then inspect it (get_document_overview, query_events)
  and arrange it with the editing tools. A part that should sound different is
  generated again (generate_midi, mode continue), not rewritten by you.
)GUIDE");
}

QString limitNotes() {
    return QStringLiteral(R"GUIDE(
### Limits
- No text conditioning, and generate_midi does not regenerate bars in the
  middle: it only continues forward from the end of the prompt. To rewrite bars
  in place, point the user to MidiPilot's Creator mode (right-click the bars:
  Regenerate These Bars with MidiPilot...); for new pitches on the same rhythm,
  to Re-pitch in the MidiCreator tab (a native Orpheus model).
- Long outputs drift in style - prefer several shorter steps.
- A compose result has the model's own tempo, meter and key; bring parts into
  another document with import_tracks_from_document.
- The Space can be asleep (the first run is slower) or out of quota (the error
  says so) - tell the user; the token of the provider "Hugging Face" or of a
  Hugging Face provider profile (Settings > MidiPilot AI, base URL
  https://router.huggingface.co/v1) chosen under "Use the token of" in
  Settings > MIDI Models gives them their own account's quota. With "Nobody"
  there the runs are anonymous.
)GUIDE");
}

QString modelNotes() {
    return QStringLiteral(R"GUIDE(
### Two models: midi-composer and Orpheus
- model "Orpheus Large Fine-Tuned Model" (best quality), "Orpheus Large Base
  Model" or "Orpheus Medium Base Model" (faster) selects the Orpheus Music
  Transformer by asigalov61 (2.3M training MIDIs) instead of midi-composer.
  Orpheus is a continuation model: it reads up to about 16 bars of the song
  (2000 prompt events) and continues them in the same tempo, instruments and
  style - the strongest choice for continuing a song and for whole songs
  (build_song: "model": "Orpheus Large Fine-Tuned Model" in the plan; its
  compose sections then come from midi-composer, everything else from
  Orpheus).
- One run returns 10 variants (midi-composer: 8); about 20-50 s.
- compose with Orpheus starts from a seed on the requested bpm,
  timeSignature, key, instruments and drums (a count-in bar and a chord - not
  part of the result); at least one pitched instrument (drums alone are not
  enough, also for continue). Its drum kits are not chosen - the drums are
  General MIDI drums.
- Instruments a continue section brings in are announced to Orpheus with
  one note each (not part of the result).
- Levers: temperature 0.1-1.0 (null = 1.0; a higher value counts as 1.0),
  topP; length in notes, at most about 460 per run. No topK; no seed on the
  Space (results are not reproducible) - a native Orpheus model takes one.
- Prefer midi-composer for quick compose ideas with a chosen drum kit, exact
  key/meter tokens and reproducible seeds.

### Models on this PC (native)
- Models named "<name> (native)" or "<folder> (native, own)" run inside the
  editor (no Python, no server, no Hugging Face quota, nothing leaves the
  machine): midi-composer-family models the user downloaded or added in
  MidiCreator > Models... - the same prompts and settings as the Space, 8
  variants on the processor, about 10-20 s for 256 events (the large
  Music-Llama about twice as long).
- A native model of the Orpheus family (marked below) is Orpheus on this PC:
  everything said about Orpheus above holds (10 variants, continuation,
  compose from a seed), it reads the last ~2000 tokens of the prompt (about
  900 notes) and takes a seed; about 20-60 s. In build_song its compose
  sections come from a native midi-composer model when one is installed - the
  whole song stays on this PC.
- Everything else (compose, continue, insert, build_song) works the same; in a
  build_song plan put the exact name in "model".
)GUIDE")
           + GeneratorGuide::installedNative();
}

const QString kTopicGenerate = QStringLiteral("generate");
const QString kTopicSongs = QStringLiteral("songs");
const QString kTopicModels = QStringLiteral("models");
const QString kTopicTranscribe = QStringLiteral("transcribe");

} // namespace

QString GeneratorGuide::markdown() {
    return introAndCost() + longJobsOverMcp() + toolsAndLevers() + wholeSongs() + limitNotes() + modelNotes()
           + transcription();
}

QStringList GeneratorGuide::topics() {
    return {kTopicGenerate, kTopicSongs, kTopicModels, kTopicTranscribe};
}

QString GeneratorGuide::section(const QString &topic) {
    if (topic == kTopicGenerate) {
        return introAndCost() + toolsAndLevers() + limitNotes();
    }
    if (topic == kTopicSongs) {
        return wholeSongs();
    }
    if (topic == kTopicModels) {
        return modelNotes();
    }
    if (topic == kTopicTranscribe) {
        return transcription();
    }
    return QString();
}

QString GeneratorGuide::transcription() {
    QStringList names;
    for (const NativeModels::Model &m : NativeModels::transcribers()) names << QStringLiteral("\"%1\"").arg(m.name);
    return QString::fromUtf8(R"GUIDE(
## Transcribing a recording (transcribe_audio)

A different kind of model: it LISTENS. `transcribe_audio` turns an audio file on this
PC (wav, mp3, flac ...) into MIDI - one track per instrument - and opens it as a new
tab. It runs on this PC only (no network, no quota), about a seventh of the
recording's length on a graphics card, about its length on the processor.

- Call `get_transcription_options` first: the installed models, the instrument
  names, whether the beat tracker is installed, whether a job is running.
- The strongest lever is `instruments`: a list of the instruments that really play
  is a hard limit on what can come out. Without it a dense mix can come out as one
  piano track - then ask the user what plays and transcribe again with the list.
- `tempo: "detect"` (default) writes the song's tempo, a time signature and bar
  lines on the downbeats; for that the music starts a part of a bar later than in
  the recording (the result says by how much) and a tempo map follows a band that
  drifts. `tempo: "fixed"` keeps the recording's own time at `bpm` - use it when
  the MIDI must stay in sync with the audio file.
- The time signature can come back as only "likely" or not at all: check the
  result's hints and give `beatsPerBar` when the user knows the meter.
- The tracked tempo is twice or half the song's: `tempoScale` "half" or "double".
  The bars start on the wrong beat: `barShift` (-3..3 beats). The result lists
  `tempo.barsWithAnotherLength` (bars the grid made longer or shorter to stay on
  the downbeats) - tell the user about them.
- `get_transcription_options` returns `audioFormats`, the file types this
  installation can read. Network paths are refused: the file must be on this PC.
- `quantize` snaps the notes to the beat's subdivision - tidy, less feel.
- `readings` (1-4) is the lever for accuracy: the model reads the recording that
  many times, each time cut into its 5 s pieces at other places. One reading misses
  about half of the notes and makes some up; the readings differ in which. Measured
  on real songs: a note all of three readings have is right three times in four, a
  note only one has once in three. With two readings or more and no `instruments`,
  the first reading finds out which instruments play and the others are
  limited to them (`findInstruments`, on by default): two readings this way found
  clearly more of the notes and far more of the drum hits than one - as many notes
  as four free readings merged, and more of the drums; with three or four readings
  the first one votes along (with its notes of the instruments it found) and there
  are fewer wrong notes again. The result names the instruments found; if one the user knows is
  missing, transcribe again with `instruments`. Each reading costs the full time -
  say so, and offer 2 or 3 when the user wants it accurate. `agreement` moves the line: 1 keeps whatever any reading heard (most
  notes, most wrong ones), all readings keeps only what is nearly certain.
- With several readings the VELOCITY of a note is a mark, not loudness: 100 = every
  reading heard it, lower = fewer did (the result lists the values). Cleaning up a
  transcription, look at the quieter notes first: keep one that fits the harmony,
  the rhythm or a pattern that repeats elsewhere in the song, delete one that
  sticks out. Set the velocities to one value afterwards if the user wants that.
- `compare_with_recording` is how a transcription is cleaned up against its
  recording. It lets the model read the recording several times (when enough
  readings of the file exist from this session they are reused - right after a
  transcription with `readings: 3` the answer comes at once) and says for the
  document you are BOUND to how many readings have each note, and what several
  readings heard that is not there. Work like this:
  0. after `transcribe_audio`, move to the new tab first - MidiPilot:
     `switch_document` with the `documentIndex` it returned; MCP clients:
     `get_editor_state`, which binds the session to the active tab - otherwise
     you check and edit the document you had before; the answer's `documentName`
     says which one it was;
  1. call it without edit arguments; read the totals, the numbers per track and
     the measures that fit worst;
  2. if most notes are in no reading, the document does not line up with the
     recording - settle that first (`anyOctave`, `toleranceMs`,
     `documentLaterBySeconds`), nothing below means anything before;
  3. remove what no reading has (`removeHeardByFewerThan: 1`) and add what the
     readings agree on (`addHeardByAtLeast: 2` of three) - on the whole song, or
     measure range by measure range, track by track when the user wants care;
  4. the notes that stay unsure (the lists; the quieter ones) are yours to judge
     with the music around them: harmony, rhythm, a repeat of the passage;
  5. compare again and tell the user the numbers before and after.
  It judges pitch and start only - not instruments, lengths, or whether a part is
  musically right; and it cannot hear what the model cannot hear.
- What a transcription is NOT: dynamics, pitch bends, lyrics, a clean score. Expect
  wrong, missing and doubled notes; the small model misses more of the bass and
  drums than the medium one. Treat the result as a draft to clean up with the
  editing tools (remove stray tracks, merge doubled parts, fix octaves).
- Only recordings the user has the rights to; the model's weights are for
  non-commercial use.
)GUIDE")
           + (names.isEmpty() ? QStringLiteral("- No transcription model is installed.\n")
                              : QStringLiteral("- Installed transcription models: %1.\n").arg(names.join(QStringLiteral(", "))));
}

QString GeneratorGuide::installedNative() {
    if (!NativeBackend::available()) {
        return QStringLiteral("- This build has no native generator.\n");
    }
    const QList<NativeModels::Model> models = NativeModels::generators();
    if (models.isEmpty()) {
        return QStringLiteral("- No native model is installed - the user can download one in "
                              "MidiCreator > Models....\n");
    }
    QStringList names;
    for (const NativeModels::Model &m : models) {
        names << QStringLiteral("\"%1\" (%2)").arg(m.name, m.family == NativeModels::Family::Orpheus
                                                                   ? QStringLiteral("Orpheus")
                                                                   : QStringLiteral("midi-composer"));
    }
    return QStringLiteral("- Installed now: %1.\n").arg(names.join(QStringLiteral(", ")));
}
