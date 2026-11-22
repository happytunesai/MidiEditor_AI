#ifndef SONGPLAN_H
#define SONGPLAN_H

/*
 * MidiCreator (issue #16): the plan of a whole song
 * for the Song Builder - "describe a song, get a song", the language model
 * plans, the MIDI model composes.
 *
 * A plan is JSON (written by the language model or by hand, editable in the
 * MidiCreator tab, also the argument of the build_song tool):
 *   { "title", "bpm", "timeSignature", "key", "band": [GM programs],
 *     "drumKit", "model",
 *     "sections": [ { "name", "bars", "source": "compose"|"continue"|"repeat",
 *                     "instruments", "drums", "temperature", "length",
 *                     "of", "transpose", "intent" } ] }
 * parse() is tolerant (code fences, missing optionals) but validates and
 * clamps everything; what it had to change is listed in warnings.
 *
 * Also here, pure and unit-tested: the planner prompt, key -> key signature,
 * the default event budget of a section and the variant score the builder
 * uses when no language model picks.
 */

#include "GeneratedSplice.h"

#include <QHash>
#include <QList>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QVector>

namespace SongPlan {

/** compose = new material; continue = the bars before go on; repeat = a copy
 *  of an earlier section; vary = an earlier section's first bars, then the
 *  model develops them anew (the red thread: a verse 2 that starts like
 *  verse 1). */
enum class Source { Compose, Continue, Repeat, Vary };

struct Section {
    QString name;
    Source source = Source::Compose;
    int bars = 8;
    /** compose: GM programs out of the band, empty = whole band; continue:
     *  the section's own band (new ones are announced to the model, the
     *  others fall silent), empty = whoever plays on */
    QList<int> instruments;
    bool drums = true;       ///< compose / continue with instruments: with the plan's drum kit
    double temperature = 0.95;
    int length = 0;          ///< events to generate; 0 = defaultLength()
    QString repeatOf;        ///< repeat / vary: name of an EARLIER section
    int transpose = 0;       ///< repeat: semitones for the pitched notes
    int keep = 2;            ///< vary: bars of the original taken over before it develops
    QString intent;          ///< what the section should sound like (for picking)
};

struct Plan {
    bool ok = false;
    QString error;
    QStringList warnings;    ///< what parse() had to correct
    QString title;
    int bpm = 120;
    QString timeSignature = QStringLiteral("4/4");
    QString key = QStringLiteral("auto");  ///< the Space's spelling (normalizeKey)
    QList<int> band;         ///< GM programs, 1-8, no duplicates; drums come from drumKit
    QString drumKit = QStringLiteral("None");
    /** GM program of the instrument that carries the tune (the sung line):
     *  always in the band; -1 = none. The variant pick then demands a real
     *  melody from it - one note at a time, not chords. */
    int lead = -1;
    QString model;           ///< empty = the Space's default
    QList<Section> sections;

    int numerator() const;
    int denominator() const;
    /** Length of one bar in quarter notes (6/8 = 3). */
    double quartersPerBar() const;
    int totalBars() const;
    double seconds() const;
    bool hasDrums() const;
};

/** Parses and validates a plan (code fences and text around the JSON object
 *  are tolerated). */
Plan parse(const QString &text);
/** A plan the language model is still writing: its text up to the last
 *  complete object or array (e.g. the last finished section), closed and
 *  parsed. ok once the band and one section are there; from the band on the
 *  fields read so far (title, bpm, band ...) are filled in also when not ok. */
Plan parsePartial(const QString &text);
/** The plan as indented JSON (for the plan editor). */
QString toJson(const Plan &plan);
/** One line per section: "Intro 8 bars compose (accordion, whistle)". */
QString describe(const Plan &plan);

/** What the user asks for - the Suno-style brief of the Song Plan tab. */
struct Brief {
    QString style;        ///< "pirate metal, accordion, fast shanty feel"
    QString description;  ///< what the song is, structure wishes
    QString exclude;      ///< negative prompt: instruments / parts to avoid
    double minutes = 3.0;
    double weirdness = 0.5;  ///< 0 conventional .. 1 experimental
    double accuracy = 0.5;   ///< 0 loose .. 1 strictly on style
};

/** System prompt for the planning language model. */
QString plannerSystemPrompt();
/** The user message for a new plan. */
QString plannerUserMessage(const Brief &brief);
/** The user message to change an existing plan. */
QString refineUserMessage(const QString &planJson, const QString &instruction);

/** Weirdness -> the generator's randomness: temperature shifted around the
 *  section's own value, top-p and top-k widened. */
double effectiveTemperature(double sectionTemperature, double weirdness);
double effectiveTopP(double weirdness);
int effectiveTopK(double weirdness);

/** Events a section should generate (bars x voices x density), from 128 to
 *  \a maxEvents - what one run of the model writes at most on its backend and
 *  device (GeneratorService::runBudget). A continuation writes the voices of
 *  its PROMPT, not the plan's band: \a promptVoices (continuedVoices()) when
 *  the prompt is known, 0 = the whole band. */
int defaultLength(const Plan &plan, const Section &section, int promptVoices = 0, int maxEvents = 1024);

/** Events to ask for so that \a bars bars of \a voices voices (drums count as
 *  two) get written: the measured density with some slack and one bar more (a
 *  count-in, a late start), from 128 to \a maxEvents. */
int eventsFor(int bars, double quartersPerBar, int voices, int maxEvents = 1024);
/** The voices a continuation writes: every channel of the prompt (announced
 *  ones are among them), the drums as two. At least two: the density was
 *  measured on full bands, and one instrument alone that plays chords or
 *  sixteenths writes about twice as much. */
int continuedVoices(const QList<int> &promptChannels);
/** Whole bars that one run of \a maxEvents events fills for \a voices voices,
 *  at the measured density without slack; at least 1. A range longer than
 *  that ends in silence, whatever is asked for. */
int barsFor(int maxEvents, double quartersPerBar, int voices);

/** Key signature of a key in the Space's spelling: sharps (>0) / flats (<0)
 *  and minor. False for "auto" and unknown keys. */
bool keySignature(const QString &key, int *sharps, bool *minor);
/** Pitch classes of the key's natural scale; empty for "auto"/unknown. */
QSet<int> scalePitchClasses(const QString &key);

struct ScoreInput {
    int ticksPerBar = 1920;       ///< in the variant's ticks
    /** The tune's voice, judged as a melody (monophonic, varied, singable):
     *  a channel of the variant, or the program to find it by (compose).
     *  Both -1 = the busiest pitched channel, judged leniently. */
    int leadChannel = -1;
    int leadProgram = -1;
    /** The song so far: pitch-class weights 0-11 (SongAssembly::
     *  pitchClassProfile); empty = the first section, no continuity term. */
    QVector<double> songProfile;
    int sectionStartTick = 0;     ///< where the section starts in the variant
    int sectionBars = 8;
    /** The song's grid in steps per quarter (MidiSnippet::gridOf of the prompt):
     *  4 sixteenths, 8 thirty-seconds; 0 = sixteenths or sixteenth triplets. */
    int gridPerQuarter = 0;
    /** The first section: everything after it continues it - a lead with 4
     *  or fewer pitches, or one looping a short figure, loses. */
    bool foundation = false;
    QList<int> wantedChannels;    ///< continue: channels that should keep playing
    QList<int> wantedPrograms;    ///< compose: GM programs that should play
    bool wantDrums = false;
    /** The channels that are placed, numbered like the analysis' notes (a
     *  continuation: document channels; a composition: the variant's own -
     *  SongAssembly::composedChannels). With \a placedOnly every other channel
     *  of the variant is thrown away by the placement and is left out of every
     *  term; without it all channels are placed. */
    bool placedOnly = false;
    QSet<int> placedChannels;
    QSet<int> scale;              ///< pitch classes; empty = no check
    double accuracy = 0.5;        ///< weight of instruments and key against the rest
};

struct Score {
    double total = 0.0;           ///< 0..1
    double coverage = 0.0;        ///< share of the section's bars it fills, 0..1
    int coveredBars = 0;          ///< the bars a placed note sounds in
    int emptyTailBars = 0;        ///< bars at the section's end after its last note
    QString reason;
    /** The numbers behind the score: the placed channels in the section's
     *  window. The summaries for a language model's pick are made from them. */
    GeneratedSplice::Metrics metrics;
};

/** Heuristic quality of one variant for a section, judged on what is placed
 *  of it (the section's window, the placed channels): bars covered (by pitched
 *  notes; drums only when nothing else plays), wanted instruments present,
 *  drums as wanted (left out when no drums are wanted and channel 9 is not
 *  placed), a melodic lead voice, scale fit. */
Score scoreVariant(const GeneratedSplice::Analysis &analysis, const ScoreInput &input);

/** The variants to choose from, best score first, at most \a max: when some
 *  fill at least \a minCoverage of the section, the ones that do not are left
 *  out - a short variant leaves the section's last bars silent, whatever else
 *  speaks for it. */
QList<int> candidates(const QList<Score> &scores, int max, double minCoverage = 0.75);

/** Where a COMPOSE variant's section begins: the start of the bar in which
 *  the first pitched note (not channel 9) starts. Full-band output usually
 *  opens with a drum count-in or an empty bar - placed from tick 0, every
 *  composed section would begin with a gap. 0 when nothing pitched plays. */
int entryTick(const GeneratedSplice::Analysis &analysis, int ticksPerBar);

/** The GM programs a compose section asks the model for: its instruments
 *  (the whole band when it names none), the lead first - channel 0, where
 *  the melody sits in most MIDI files. */
QList<int> composeInstruments(const Plan &plan, const Section &section);

/** Cosine similarity of two pitch-class profiles (12 weights); 0 when one
 *  is empty. 1 = the same distribution (key centre and harmony). */
double profileSimilarity(const QVector<double> &a, const QVector<double> &b);

} // namespace SongPlan

#endif // SONGPLAN_H
