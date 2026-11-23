#include "SongPlan.h"

#include "MidiComposerBackend.h"

#include "../midi/MidiFile.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>

#include <algorithm>
#include <cmath>

namespace {

const QStringList kTimeSignatures = {"4/4", "2/4", "3/4", "6/4", "7/4", "2/2", "3/2", "4/2",
                                     "3/8", "5/8", "6/8", "7/8", "9/8", "12/8"};
const QStringList kDrumKits = {"None", "Standard", "Room", "Power", "Electric", "TR-808",
                               "Jazz", "Blush", "Orchestra"};
constexpr int kMaxSections = 24;
constexpr int kMaxBand = 8;
constexpr int kMaxTotalBars = 400;

QString sourceName(SongPlan::Source s) {
    switch (s) {
    case SongPlan::Source::Continue: return QStringLiteral("continue");
    case SongPlan::Source::Repeat: return QStringLiteral("repeat");
    case SongPlan::Source::Vary: return QStringLiteral("vary");
    default: return QStringLiteral("compose");
    }
}

QString instrumentName(int program) {
    return MidiFile::gmInstrumentName(program);
}

int tonicPitchClass(const QString &key) {
    if (key.isEmpty()) {
        return -1;
    }
    static const QHash<QChar, int> letters = {{'C', 0}, {'D', 2}, {'E', 4}, {'F', 5},
                                              {'G', 7}, {'A', 9}, {'B', 11}};
    if (!letters.contains(key.at(0))) {
        return -1;
    }
    int pc = letters.value(key.at(0));
    if (key.size() > 1 && key.at(1) == QChar(0x266F)) {
        pc += 1;
    } else if (key.size() > 1 && key.at(1) == QChar(0x266D)) {
        pc -= 1;
    }
    return (pc + 12) % 12;
}

} // namespace

// ---- Plan --------------------------------------------------------------------

int SongPlan::Plan::numerator() const {
    return timeSignature.section(QLatin1Char('/'), 0, 0).toInt();
}

int SongPlan::Plan::denominator() const {
    return timeSignature.section(QLatin1Char('/'), 1, 1).toInt();
}

double SongPlan::Plan::quartersPerBar() const {
    const int den = qMax(1, denominator());
    return double(qMax(1, numerator())) * 4.0 / double(den);
}

int SongPlan::Plan::totalBars() const {
    int n = 0;
    for (const Section &s : sections) {
        n += s.bars;
    }
    return n;
}

double SongPlan::Plan::seconds() const {
    return double(totalBars()) * quartersPerBar() * 60.0 / double(qMax(1, bpm));
}

bool SongPlan::Plan::hasDrums() const {
    return drumKit != QLatin1String("None");
}

// ---- parse / serialise ---------------------------------------------------------

SongPlan::Plan SongPlan::parse(const QString &text) {
    Plan p;
    const int open = text.indexOf(QLatin1Char('{'));
    const int close = text.lastIndexOf(QLatin1Char('}'));
    if (open < 0 || close <= open) {
        p.error = QStringLiteral("No JSON object found in the plan.");
        return p;
    }
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(text.mid(open, close - open + 1).toUtf8(), &parseError);
    if (!doc.isObject()) {
        p.error = QStringLiteral("The plan is not valid JSON: %1").arg(parseError.errorString());
        return p;
    }
    const QJsonObject o = doc.object();

    p.title = o.value(QStringLiteral("title")).toString().trimmed();
    if (p.title.isEmpty()) {
        p.title = QStringLiteral("Untitled song");
    }
    const int bpm = o.value(QStringLiteral("bpm")).toInt(120);
    p.bpm = qBound(40, bpm, 240);
    if (p.bpm != bpm) {
        p.warnings << QStringLiteral("bpm %1 clamped to %2").arg(bpm).arg(p.bpm);
    }
    const QString meter = o.value(QStringLiteral("timeSignature")).toString(QStringLiteral("4/4")).trimmed();
    if (kTimeSignatures.contains(meter)) {
        p.timeSignature = meter;
    } else {
        p.warnings << QStringLiteral("time signature \"%1\" not available - 4/4").arg(meter);
    }
    const QString key = MidiComposerBackend::normalizeKey(o.value(QStringLiteral("key")).toString());
    int sharps = 0;
    bool minor = false;
    if (key == QLatin1String("auto") || keySignature(key, &sharps, &minor)) {
        p.key = key;
    } else {
        p.warnings << QStringLiteral("key \"%1\" not understood - auto").arg(key);
    }

    for (const QJsonValue &v : o.value(QStringLiteral("band")).toArray()) {
        const int program = v.toInt(-1);
        if (!v.isDouble() || program < 0 || program > 127) {
            p.warnings << QStringLiteral("band entry %1 is not a GM program 0-127 - dropped")
                              .arg(v.toVariant().toString());
            continue;
        }
        if (p.band.contains(program)) {
            p.warnings << QStringLiteral("instrument %1 listed twice - once is kept").arg(program);
            continue;
        }
        if (p.band.size() >= kMaxBand) {
            p.warnings << QStringLiteral("more than %1 band instruments - the rest dropped").arg(kMaxBand);
            break;
        }
        p.band.append(program);
    }
    if (p.band.isEmpty()) {
        p.error = QStringLiteral("The plan needs a band: \"band\": [GM program numbers].");
        return p;
    }
    const QJsonValue leadValue = o.value(QStringLiteral("lead"));
    if (leadValue.isDouble()) {
        const int lead = leadValue.toInt(-1);
        if (lead < 0 || lead > 127) {
            p.warnings << QStringLiteral("lead %1 is not a GM program 0-127 - no lead").arg(lead);
        } else if (p.band.contains(lead)) {
            p.lead = lead;
        } else if (p.band.size() < kMaxBand) {
            p.band.append(lead);
            p.lead = lead;
            p.warnings << QStringLiteral("lead %1 was not in the band - added").arg(lead);
        } else {
            p.warnings << QStringLiteral("lead %1 is not in the full band - no lead").arg(lead);
        }
    }
    const QString kit = o.value(QStringLiteral("drumKit")).toString(QStringLiteral("None")).trimmed();
    bool kitFound = false;
    for (const QString &k : kDrumKits) {
        if (k.compare(kit, Qt::CaseInsensitive) == 0) {
            p.drumKit = k;
            kitFound = true;
        }
    }
    if (!kitFound) {
        p.drumKit = QStringLiteral("Standard");
        p.warnings << QStringLiteral("drum kit \"%1\" not available - Standard").arg(kit);
    }
    p.model = o.value(QStringLiteral("model")).toString().trimmed();

    const QJsonArray sections = o.value(QStringLiteral("sections")).toArray();
    if (sections.isEmpty()) {
        p.error = QStringLiteral("The plan has no sections.");
        return p;
    }
    QStringList names;
    for (int i = 0; i < sections.size(); ++i) {
        if (p.sections.size() >= kMaxSections) {
            p.warnings << QStringLiteral("more than %1 sections - the rest dropped").arg(kMaxSections);
            break;
        }
        const QJsonObject so = sections.at(i).toObject();
        Section s;
        s.name = so.value(QStringLiteral("name")).toString().trimmed();
        if (s.name.isEmpty()) {
            s.name = QStringLiteral("Section %1").arg(i + 1);
        }
        QString unique = s.name;
        for (int n = 2; names.contains(unique, Qt::CaseInsensitive); ++n) {
            unique = QStringLiteral("%1 (%2)").arg(s.name).arg(n);
        }
        s.name = unique;
        const QString source = so.value(QStringLiteral("source")).toString(QStringLiteral("compose"))
                                   .trimmed().toLower();
        if (source == QLatin1String("continue")) {
            s.source = Source::Continue;
        } else if (source == QLatin1String("repeat")) {
            s.source = Source::Repeat;
        } else if (source == QLatin1String("vary") || source == QLatin1String("variation")) {
            s.source = Source::Vary;
        } else {
            if (source != QLatin1String("compose")) {
                p.warnings << QStringLiteral("%1: source \"%2\" unknown - compose").arg(s.name, source);
            }
            s.source = Source::Compose;
        }
        s.bars = qBound(1, so.value(QStringLiteral("bars")).toInt(8), 64);
        for (const QJsonValue &v : so.value(QStringLiteral("instruments")).toArray()) {
            const int program = v.toInt(-1);
            if (p.band.contains(program)) {
                if (!s.instruments.contains(program)) {
                    s.instruments.append(program);
                }
            } else {
                p.warnings << QStringLiteral("%1: instrument %2 is not in the band - dropped")
                                  .arg(s.name).arg(v.toVariant().toString());
            }
        }
        s.drums = so.contains(QStringLiteral("drums")) ? so.value(QStringLiteral("drums")).toBool()
                                                       : p.hasDrums();
        if (!p.hasDrums()) {
            s.drums = false;
        }
        s.temperature = qBound(0.1, so.value(QStringLiteral("temperature")).toDouble(0.95), 1.2);
        const int length = so.value(QStringLiteral("length")).toInt(0);
        s.length = length > 0 ? qBound(16, length, 1024) : 0;
        s.transpose = qBound(-12, so.value(QStringLiteral("transpose")).toInt(0), 12);
        s.intent = so.value(QStringLiteral("intent")).toString().trimmed();
        if (s.source == Source::Repeat || s.source == Source::Vary) {
            const QString of = so.value(QStringLiteral("of")).toString().trimmed();
            const Section *earlier = nullptr;
            for (const Section &e : p.sections) {
                if (e.name.compare(of, Qt::CaseInsensitive) == 0) {
                    earlier = &e;
                }
            }
            if (earlier && s.source == Source::Repeat) {
                s.repeatOf = earlier->name;
                s.bars = earlier->bars;
            } else if (earlier) {
                // vary: its own length (default the original's), at least
                // one bar of new material after the bars taken over
                s.repeatOf = earlier->name;
                s.bars = qMax(2, so.contains(QStringLiteral("bars")) ? s.bars : earlier->bars);
                s.keep = qBound(1, so.value(QStringLiteral("keep")).toInt(2),
                                qMin(earlier->bars, s.bars - 1));
            } else {
                p.warnings << QStringLiteral("%1 %2 \"%3\", which is no earlier section - continue")
                                  .arg(s.name, s.source == Source::Repeat ? QStringLiteral("repeats")
                                                                          : QStringLiteral("varies"),
                                       of);
                s.source = Source::Continue;
            }
        }
        if (p.sections.isEmpty() && s.source != Source::Compose) {
            p.warnings << QStringLiteral("%1 is the first section - compose (nothing to continue yet)")
                              .arg(s.name);
            s.source = Source::Compose;
            s.repeatOf.clear();
        }
        names << s.name;
        p.sections.append(s);
    }
    if (p.totalBars() > kMaxTotalBars) {
        p.error = QStringLiteral("The plan has %1 bars - at most %2.").arg(p.totalBars()).arg(kMaxTotalBars);
        return p;
    }
    p.ok = true;
    return p;
}

SongPlan::Plan SongPlan::parsePartial(const QString &text, QStringList *fieldsRead) {
    if (fieldsRead) {
        fieldsRead->clear();
    }
    const int open = text.indexOf(QLatin1Char('{'));
    if (open < 0) {
        return Plan();
    }
    // Walk the JSON as far as it goes; after every closed object or array the
    // text so far, with the containers still open closed behind it, is valid.
    // Only cuts after a value of the plan itself or a whole element of one of
    // its lists (a section) count.
    QString stack;            // '{' / '[' still open
    bool inString = false;
    bool escaped = false;
    int cut = -1;
    QString closers;
    for (int i = open; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (inString) {
            if (escaped) {
                escaped = false;
            } else if (c == QLatin1Char('\\')) {
                escaped = true;
            } else if (c == QLatin1Char('"')) {
                inString = false;
            }
            continue;
        }
        if (c == QLatin1Char('"')) {
            inString = true;
        } else if (c == QLatin1Char('{') || c == QLatin1Char('[')) {
            stack.append(c);
        } else if (c == QLatin1Char('}') || c == QLatin1Char(']')) {
            if (stack.isEmpty()) {
                break;
            }
            stack.chop(1);
            if (stack.size() > 2) {
                continue; // e.g. a section's instrument list: the section itself is not done
            }
            cut = i + 1;
            closers.clear();
            for (int k = int(stack.size()) - 1; k >= 0; --k) {
                closers.append(stack.at(k) == QLatin1Char('{') ? QLatin1Char('}') : QLatin1Char(']'));
            }
            if (stack.isEmpty()) {
                break; // the whole plan
            }
        }
    }
    if (cut < 0) {
        return Plan();
    }
    const QString complete = text.mid(open, cut - open) + closers;
    if (fieldsRead) {
        // what the cut really holds: a field after the last closed container
        // is not in it, and parse() gives it its default
        *fieldsRead = QJsonDocument::fromJson(complete.toUtf8()).object().keys();
    }
    return parse(complete);
}

namespace {

// The fields of a plan's header line (parse() defaults each one).
const QStringList kHeaderFields = {"title", "bpm", "timeSignature", "key", "band", "drumKit", "lead"};

} // namespace

bool SongPlan::headerReadable(const QStringList &fieldsRead, bool complete) {
    if (complete) {
        return true;
    }
    return std::all_of(kHeaderFields.cbegin(), kHeaderFields.cend(),
                       [&fieldsRead](const QString &field) { return fieldsRead.contains(field); });
}

bool SongPlan::headerDiffers(const Plan &plan, const Plan &before) {
    return plan.title != before.title || plan.bpm != before.bpm || plan.key != before.key
           || plan.timeSignature != before.timeSignature || plan.band != before.band
           || plan.drumKit != before.drumKit || plan.lead != before.lead;
}

SongPlan::SectionBand SongPlan::sectionBand(const Plan &plan, int index) {
    SectionBand band;
    if (index < 0 || index >= plan.sections.size()) {
        return band;
    }
    const Section &s = plan.sections.at(index);
    if (s.source == Source::Compose
        || (s.source != Source::Repeat && !s.instruments.isEmpty())) {
        band.programs = s.instruments.isEmpty() ? plan.band : s.instruments;
        band.drums = s.drums && plan.hasDrums();
        band.keepsOnly = true;
        return band;
    }
    if (s.source == Source::Continue) {
        return band; // whoever plays goes on
    }
    // repeat / vary: the original's band (parse() made sure it is earlier)
    int original = -1;
    for (int i = 0; i < index; ++i) {
        if (plan.sections.at(i).name == s.repeatOf) original = i;
    }
    if (original < 0) {
        return band; // no original: it goes on like a continue
    }
    band = sectionBand(plan, original);
    if (!band.keepsOnly) {
        // an original that let whoever played go on: the whole band
        band.programs = plan.band;
        band.drums = plan.sections.at(original).drums && plan.hasDrums();
        band.keepsOnly = true;
    }
    return band;
}

QString SongPlan::toJson(const Plan &plan) {
    QJsonObject o;
    o[QStringLiteral("title")] = plan.title;
    o[QStringLiteral("bpm")] = plan.bpm;
    o[QStringLiteral("timeSignature")] = plan.timeSignature;
    o[QStringLiteral("key")] = plan.key;
    QJsonArray band;
    for (int p : plan.band) band.append(p);
    o[QStringLiteral("band")] = band;
    o[QStringLiteral("drumKit")] = plan.drumKit;
    o[QStringLiteral("lead")] = plan.lead >= 0 ? QJsonValue(plan.lead) : QJsonValue();
    o[QStringLiteral("model")] = plan.model.isEmpty() ? QJsonValue() : QJsonValue(plan.model);
    QJsonArray sections;
    for (const Section &s : plan.sections) {
        QJsonObject so;
        so[QStringLiteral("name")] = s.name;
        so[QStringLiteral("source")] = sourceName(s.source);
        if (s.source == Source::Repeat) {
            so[QStringLiteral("of")] = s.repeatOf;
            if (s.transpose != 0) so[QStringLiteral("transpose")] = s.transpose;
        } else {
            if (s.source == Source::Vary) {
                so[QStringLiteral("of")] = s.repeatOf;
                so[QStringLiteral("keep")] = s.keep;
            }
            so[QStringLiteral("bars")] = s.bars;
            // a variation's own band too: the builder plays it, so a plan that
            // went through here builds as the one written by hand
            if (s.source == Source::Compose || !s.instruments.isEmpty()) {
                QJsonArray instruments;
                for (int p : s.instruments) instruments.append(p);
                so[QStringLiteral("instruments")] = instruments;
                so[QStringLiteral("drums")] = s.drums;
            }
            so[QStringLiteral("temperature")] = s.temperature;
            if (s.length > 0) so[QStringLiteral("length")] = s.length;
        }
        if (!s.intent.isEmpty()) so[QStringLiteral("intent")] = s.intent;
        sections.append(so);
    }
    o[QStringLiteral("sections")] = sections;
    return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Indented));
}

QString SongPlan::describe(const Plan &plan) {
    const int seconds = int(std::lround(plan.seconds()));
    QString out = QStringLiteral("%1: %2 BPM, %3, key %4, %5 bars, about %6:%7\n")
                      .arg(plan.title).arg(plan.bpm).arg(plan.timeSignature, plan.key)
                      .arg(plan.totalBars()).arg(seconds / 60).arg(seconds % 60, 2, 10, QLatin1Char('0'));
    QStringList bandNames;
    for (int p : plan.band) bandNames << instrumentName(p);
    out += QStringLiteral("Band: %1%2%3\n").arg(bandNames.join(QStringLiteral(", ")),
                                               plan.hasDrums() ? QStringLiteral(" + drums (%1)").arg(plan.drumKit)
                                                               : QString(),
                                               plan.lead >= 0 ? QStringLiteral("; lead: %1").arg(instrumentName(plan.lead))
                                                              : QString());
    for (int i = 0; i < plan.sections.size(); ++i) {
        const Section &s = plan.sections.at(i);
        QString line = QStringLiteral("%1. %2 - %3 bars - ").arg(i + 1).arg(s.name).arg(s.bars);
        if (s.source == Source::Repeat) {
            line += QStringLiteral("repeat of %1").arg(s.repeatOf);
            if (s.transpose) {
                line += QStringLiteral(" (%1%2)")
                            .arg(s.transpose > 0 ? QStringLiteral("+") : QString())
                            .arg(s.transpose);
            }
        } else if (s.source == Source::Continue) {
            line += QStringLiteral("continue");
            if (!s.instruments.isEmpty()) {
                QStringList names;
                for (int p : s.instruments) names << instrumentName(p);
                line += QStringLiteral(" with %1%2").arg(names.join(QStringLiteral(", ")),
                                                        s.drums ? QStringLiteral(" + drums") : QString());
            }
        } else if (s.source == Source::Vary) {
            line += QStringLiteral("variation of %1 (its first %2 bars, then new)").arg(s.repeatOf).arg(s.keep);
            if (!s.instruments.isEmpty()) {
                QStringList names;
                for (int p : s.instruments) names << instrumentName(p);
                line += QStringLiteral(" with %1%2").arg(names.join(QStringLiteral(", ")),
                                                        s.drums ? QStringLiteral(" + drums") : QString());
            }
        } else {
            QStringList names;
            for (int p : (s.instruments.isEmpty() ? plan.band : s.instruments)) names << instrumentName(p);
            line += QStringLiteral("compose: %1%2").arg(names.join(QStringLiteral(", ")),
                                                       s.drums ? QStringLiteral(" + drums") : QString());
        }
        out += line + QLatin1Char('\n');
    }
    return out.trimmed();
}

// ---- language model prompt ---------------------------------------------------

QString SongPlan::plannerSystemPrompt() {
    return QStringLiteral(R"PLAN(You plan songs for a MIDI-generation model (skytnt/midi-composer). It composes
the notes itself but has NO text input - it is steered by the instruments, drum
kit, tempo, meter and key of a section (compose), or by continuing the music
written so far (continue). Your plan is executed section by section into one
MIDI document.

Answer with ONE JSON object and nothing else:
{
  "title": "short title",
  "bpm": 40-240 (quarter notes per minute),
  "timeSignature": one of "4/4","3/4","2/4","6/8","9/8","12/8","2/2","6/4","7/4","3/8","5/8","7/8",
  "key": e.g. "Dm", "E", "F#m", "Bb",
  "band": [General MIDI program numbers 0-127, 2-8 instruments, no duplicates],
  "drumKit": one of "None","Standard","Room","Power","Electric","TR-808","Jazz","Blush","Orchestra",
  "lead": the GM program of the instrument that carries the tune (one of the band),
  "model": null,
  "sections": [
    {"name": "Intro", "bars": 8, "source": "compose", "instruments": [subset of band],
     "drums": false, "temperature": 0.9, "intent": "what it should sound like"},
    {"name": "Verse 1", "bars": 8, "source": "continue", "instruments": [...], "drums": true,
     "intent": "the band joins the intro theme"},
    {"name": "Pre-Chorus", "bars": 4, "source": "continue", "temperature": 0.95, "intent": "..."},
    {"name": "Chorus", "bars": 8, "source": "continue", "instruments": [...], "drums": true,
     "temperature": 1.0, "intent": "..."},
    {"name": "Verse 2", "bars": 8, "source": "vary", "of": "Verse 1", "keep": 2, "intent": "..."},
    {"name": "Chorus 2", "source": "repeat", "of": "Chorus", "transpose": 0}
  ]
}

How the sources work:
- compose: new material from nothing - the model does NOT hear the song so far,
  so a compose section sounds like another piece. Use it for the first section
  and at most once more for a deliberate contrast.
- continue: the model hears the last bars of the song and goes on from there -
  this is what makes the parts belong together. Give a continue section its own
  "instruments" (and "drums") to change the band: new instruments are
  announced to the model and join, the others fall silent. Without
  "instruments" everybody playing goes on - so after a section with fewer
  instruments (a breakdown) the next section MUST list the ones that come back,
  the lead included, or they stay silent. Use continue for nearly every new
  part: verses, pre-choruses, choruses, breakdowns, solos, outros; a higher
  "temperature" (1.0-1.1) makes a continue section depart further.
- repeat: copies an earlier section ("of" = its name), optionally transposed
  ("transpose" semitones, e.g. 2 for a last chorus a tone higher). Use it for
  every recurring chorus - it costs no generation.
- vary: a variation of an earlier section ("of"): its first "keep" bars (1-4,
  default 2) are taken over, then the model develops them anew - same
  instruments, same opening, a different continuation. For verse 2, a later
  chorus with a new ending, a reprise in the bridge or the outro.

A red thread - the song must sound like ONE piece, not a medley:
- Build it from FEW ideas: compose only the first section (and at most one
  contrast), let everything new grow with continue, and make every later
  appearance of a part a repeat or a vary of its first appearance.
- Keep a core band (bass, drums, the harmony instrument) and ONE lead
  instrument through most sections; change the instrumentation step by step,
  never a completely new set of instruments from one section to the next.
- The tune: a song needs a melody line on top - the part a singer would sing.
  Name it in "lead": a melodic instrument (flute 73, whistle 78, fiddle 110,
  violin 40, oboe 68, clarinet 71, trumpet 56, alto sax 65, lead synth 80/81,
  accordion 21) - not the bass, not a pad, not the rhythm guitar - and put it in
  every verse, chorus and bridge. The other instruments accompany it.
- Stay in the key; only a repeat may transpose (a last chorus a tone higher).
- A typical form: Intro (compose) - Verse 1 (continue, the band joins) -
  Pre-Chorus (continue) - Chorus (continue, full band) - Verse 2 (vary of
  Verse 1) - Chorus 2 (repeat) - Bridge (continue with fewer instruments) -
  Chorus 3 (repeat, maybe +2) - Outro (continue, the band thins out).

Rules:
- Sum the bars so the song reaches the requested length:
  bars = minutes * bpm / quarter notes per bar (4/4 = 4, 3/4 = 3, 6/8 = 3, 12/8 = 6).
- 6-14 sections; sections of 4-16 bars (generations get unreliable beyond 16);
  a section with 5 or more instruments (drums count as two) at most 8 bars -
  the generator runs out of notes for a longer one.
- Choose instruments that carry the genre (GM program numbers):
  folk/celtic: 78 whistle, 110 fiddle, 109 bagpipe, 21 accordion, 73 flute, 46 harp;
  metal/rock: 30 distortion guitar, 29 overdriven guitar, 34 electric bass (pick),
  33 electric bass (finger), drum kit "Power"; orchestral: 48 strings, 60 french horn,
  56 trumpet, 57 trombone, 47 timpani, kit "Orchestra"; piano 0, organ 19, choir 52,
  synth lead 80/81, synth pad 88-95, nylon guitar 24, steel guitar 25.
- Pirate/folk metal: accordion + fiddle/whistle over distortion guitar, bass, Power kit,
  minor keys, 150-190 bpm; jig parts in 6/8 are possible but keep ONE meter per song.
- temperature 0.8-0.9 for calm or tight sections, 0.95-1.05 for energetic ones.
- "intent" describes the musical role in a few words (it is used to choose
  between the variants the MIDI model generates).
- Never invent other keys or fields.)PLAN");
}

QString SongPlan::plannerUserMessage(const Brief &b) {
    QString m;
    if (!b.style.trimmed().isEmpty()) {
        m += QStringLiteral("Style: %1\n").arg(b.style.trimmed());
    }
    if (!b.description.trimmed().isEmpty()) {
        m += QStringLiteral("Song: %1\n").arg(b.description.trimmed());
    }
    if (!b.exclude.trimmed().isEmpty()) {
        m += QStringLiteral("Exclude (never use these instruments, parts or moods): %1\n")
                 .arg(b.exclude.trimmed());
    }
    m += QStringLiteral("Length: at least %1 minutes.\n").arg(b.minutes, 0, 'f', 1);
    m += QStringLiteral("Weirdness %1 (0 = conventional structure, familiar instrument choices "
                        "and temperatures 0.8-0.9; 1 = unusual combinations and section order, "
                        "temperatures up to 1.1).\n").arg(b.weirdness, 0, 'f', 2);
    m += QStringLiteral("Accuracy %1 (how strictly every section follows the style words).\n")
             .arg(b.accuracy, 0, 'f', 2);
    m += QStringLiteral("Return the plan JSON.");
    return m;
}

QString SongPlan::refineUserMessage(const QString &planJson, const QString &instruction) {
    return QStringLiteral("Current plan:\n%1\n\nChange request: %2\n\nReturn the COMPLETE updated "
                          "plan JSON (same format), changing only what the request asks for. The "
                          "request wins over the default rules (number of sections, bars per "
                          "section, length) wherever they conflict.")
        .arg(planJson.trimmed(), instruction.trimmed());
}

double SongPlan::effectiveTemperature(double sectionTemperature, double weirdness) {
    return qBound(0.5, sectionTemperature + (qBound(0.0, weirdness, 1.0) - 0.5) * 0.4, 1.2);
}

double SongPlan::effectiveTopP(double weirdness) {
    return qBound(0.8, 0.88 + qBound(0.0, weirdness, 1.0) * 0.1, 0.99);
}

int SongPlan::effectiveTopK(double weirdness) {
    return qBound(5, int(std::lround(10.0 + qBound(0.0, weirdness, 1.0) * 30.0)), 128);
}

// ---- budgets, keys, scores ---------------------------------------------------------

QList<int> SongPlan::candidates(const QList<Score> &scores, int max, double minCoverage) {
    QList<int> order;
    for (int i = 0; i < scores.size(); ++i) order.append(i);
    std::stable_sort(order.begin(), order.end(),
                     [&scores](int a, int b) { return scores.at(a).total > scores.at(b).total; });
    const bool someFill = std::any_of(order.cbegin(), order.cend(),
                                      [&](int i) { return scores.at(i).coverage >= minCoverage; });
    if (someFill) {
        order.erase(std::remove_if(order.begin(), order.end(),
                                   [&](int i) { return scores.at(i).coverage < minCoverage; }),
                    order.end());
    }
    while (order.size() > qMax(1, max)) order.removeLast();
    return order;
}

namespace {

// A learned density is asked for with this much slack: one run writes more or
// less than the average, and a budget that is short ends the section early.
constexpr double kLearnedSlack = 1.2;
// Weight of a new sample in a model's moving average: a few runs settle it,
// one odd run does not throw it off.
constexpr double kDensityWeight = 0.3;
// Densities outside this range are a measuring error, not a model.
constexpr double kMinPlausibleDensity = 0.3;
constexpr double kMaxPlausibleDensity = 20.0;

} // namespace

int SongPlan::eventsFor(int bars, double quartersPerBar, int voices, int maxEvents, double density) {
    // one bar more for a compose variant's count-in (or a continuation that starts late)
    const double perVoiceQuarter = density > 0.0 ? density : kBudgetPerVoiceQuarter;
    const double events = double(qMax(1, bars) + 1) * quartersPerBar * double(qMax(1, voices)) * perVoiceQuarter;
    const int most = qMax(128, maxEvents);
    return qBound(128, int(std::lround(qMin(events, double(most)))), most);
}

int SongPlan::continuedVoices(const QList<int> &promptChannels) {
    return qMax(2, int(promptChannels.size()) + (promptChannels.contains(9) ? 1 : 0));
}

int SongPlan::barsFor(int maxEvents, double quartersPerBar, int voices, double density) {
    const double perVoiceQuarter = density > 0.0 ? density : kEventsPerVoiceQuarter;
    const double perBar = quartersPerBar * double(qMax(1, voices)) * perVoiceQuarter;
    return perBar > 0.0 ? qMax(1, int(std::floor(double(qMax(0, maxEvents)) / perBar))) : 1;
}

double SongPlan::budgetDensity(double learned) {
    return learned > 0.0 ? qMax(learned * kLearnedSlack, kBudgetPerVoiceQuarter) : kBudgetPerVoiceQuarter;
}

double SongPlan::writtenDensity(double learned) {
    return learned > 0.0 ? qMax(learned, kEventsPerVoiceQuarter) : kEventsPerVoiceQuarter;
}

double SongPlan::densitySample(int notes, int coveredBars, int windowBars, double quartersPerBar, int voices,
                               int askedEvents) {
    if (notes < kMinDensityNotes || voices < 1 || windowBars < 1 || quartersPerBar <= 0.0) {
        return -1.0;
    }
    // A run that covered only a few bars of its window may have stopped for a
    // reason of its own (the model ended the piece): that says little about
    // how densely the model writes. One that used up its budget did not - it
    // is exactly the run that shows the density, however short it fell. The
    // bars it covered are the measure either way.
    const int covered = qMin(coveredBars, windowBars);
    const bool budgetUsed = askedEvents > 0 && double(notes) >= 0.6 * double(askedEvents);
    if (covered < 1 || (covered * 2 < windowBars && !budgetUsed)) {
        return -1.0;
    }
    const double density = double(notes) / (double(covered) * quartersPerBar * double(voices));
    return density >= kMinPlausibleDensity && density <= kMaxPlausibleDensity ? density : -1.0;
}

double SongPlan::nextDensity(double previous, double sample) {
    if (sample <= 0.0) {
        return previous;
    }
    return previous > 0.0 ? previous + kDensityWeight * (sample - previous) : sample;
}

SongPlan::FillStep SongPlan::nextFill(int sectionStart, int sectionEnd, int ticksPerBar, int emptyBarsAtEnd,
                                      int fillsDone, int lastFillNotes, int maxFills) {
    FillStep f;
    if (ticksPerBar <= 0 || sectionEnd <= sectionStart || emptyBarsAtEnd < 1 || fillsDone >= maxFills) {
        return f;
    }
    if (fillsDone > 0 && lastFillNotes <= 0) {
        return f; // the run before gained nothing: another one would not either
    }
    const int bars = qMax(1, int(std::lround(double(sectionEnd - sectionStart) / double(ticksPerBar))));
    const int empty = qMin(emptyBarsAtEnd, bars);
    if (empty >= bars) {
        return f; // nothing of the section is there to continue from
    }
    // counted from the section's start, as the empty bars are
    f.fromTick = sectionStart + (bars - empty) * ticksPerBar;
    if (f.fromTick >= sectionEnd) {
        return FillStep();
    }
    f.bars = empty;
    return f;
}

int SongPlan::defaultLength(const Plan &plan, const Section &section, int promptVoices, int maxEvents,
                            double density) {
    const int most = qMax(128, maxEvents);
    if (section.length > 0) {
        return qBound(16, section.length, most);
    }
    int voices = 0;
    int bars = section.bars;
    if (section.source == Source::Vary) {
        bars = qMax(1, section.bars - section.keep); // only the new bars are generated
    }
    if (section.source == Source::Compose) {
        voices = int((section.instruments.isEmpty() ? plan.band : section.instruments).size())
                 + (section.drums && plan.hasDrums() ? 2 : 0);
    } else if (promptVoices > 0) {
        // The model continues what it hears, not the plan: after an intro of
        // one instrument a budget for the whole band is several times what
        // gets written - generated, paid for with time and quota, then cut.
        voices = promptVoices;
    } else {
        voices = int(plan.band.size()) + (plan.hasDrums() ? 2 : 0);
    }
    return eventsFor(bars, plan.quartersPerBar(), voices, most, density);
}

bool SongPlan::keySignature(const QString &key, int *sharps, bool *minor) {
    static const QMap<QString, int> majors = {
        {"C", 0}, {"G", 1}, {"D", 2}, {"A", 3}, {"E", 4}, {"B", 5},
        {QStringLiteral("F") + QChar(0x266F), 6}, {QStringLiteral("C") + QChar(0x266F), 7},
        {"F", -1}, {QStringLiteral("B") + QChar(0x266D), -2}, {QStringLiteral("E") + QChar(0x266D), -3},
        {QStringLiteral("A") + QChar(0x266D), -4}, {QStringLiteral("D") + QChar(0x266D), -5},
        {QStringLiteral("G") + QChar(0x266D), -6}, {QStringLiteral("C") + QChar(0x266D), -7}};
    static const QMap<QString, int> minors = {
        {"A", 0}, {"E", 1}, {"B", 2}, {QStringLiteral("F") + QChar(0x266F), 3},
        {QStringLiteral("C") + QChar(0x266F), 4}, {QStringLiteral("G") + QChar(0x266F), 5},
        {QStringLiteral("D") + QChar(0x266F), 6}, {QStringLiteral("A") + QChar(0x266F), 7},
        {"D", -1}, {"G", -2}, {"C", -3}, {"F", -4}, {QStringLiteral("B") + QChar(0x266D), -5},
        {QStringLiteral("E") + QChar(0x266D), -6}, {QStringLiteral("A") + QChar(0x266D), -7}};
    const QString k = MidiComposerBackend::normalizeKey(key);
    if (k.endsWith(QLatin1Char('m'))) {
        const QString tonic = k.left(k.size() - 1);
        if (minors.contains(tonic)) {
            if (sharps) *sharps = minors.value(tonic);
            if (minor) *minor = true;
            return true;
        }
        return false;
    }
    if (majors.contains(k)) {
        if (sharps) *sharps = majors.value(k);
        if (minor) *minor = false;
        return true;
    }
    return false;
}

QSet<int> SongPlan::scalePitchClasses(const QString &key) {
    int sharps = 0;
    bool minor = false;
    if (!keySignature(key, &sharps, &minor)) {
        return {};
    }
    const QString k = MidiComposerBackend::normalizeKey(key);
    const int tonic = tonicPitchClass(minor ? k.left(k.size() - 1) : k);
    if (tonic < 0) {
        return {};
    }
    static const int majorSteps[] = {0, 2, 4, 5, 7, 9, 11};
    static const int minorSteps[] = {0, 2, 3, 5, 7, 8, 10};
    QSet<int> out;
    for (int i = 0; i < 7; ++i) {
        out.insert((tonic + (minor ? minorSteps[i] : majorSteps[i])) % 12);
    }
    return out;
}

SongPlan::Score SongPlan::scoreVariant(const GeneratedSplice::Analysis &a, const ScoreInput &in) {
    Score s;
    if (!a.ok || a.notes.isEmpty() || in.sectionBars <= 0 || in.ticksPerBar <= 0) {
        s.reason = QStringLiteral("no notes");
        return s;
    }
    const int start = in.sectionStartTick;
    const int end = start + in.sectionBars * in.ticksPerBar;
    // Only what is placed is judged: the notes that start in the section, on
    // the channels that are kept. A continuation carries every instrument the
    // model heard - the ones the placement drops (the vocal line next to a
    // new part, the full band before a breakdown) would fill the bars, be the
    // "lead" and set the harmony of a variant whose kept part stops early.
    GeneratedSplice::MetricsScope scope;
    scope.startTick = start;
    scope.endTick = end;
    scope.placedOnly = in.placedOnly;
    scope.channels = in.placedChannels;
    s.metrics = GeneratedSplice::metrics(a, scope);
    const QMap<int, QList<GeneratedSplice::NoteInfo>> &byChannel = s.metrics.voices;
    if (byChannel.isEmpty()) {
        s.emptyTailBars = in.sectionBars;
        s.reason = QStringLiteral("no notes for the section's instruments");
        return s;
    }
    // A bar counts as covered when a pitched note sounds in it (a held chord
    // covers the bars it spans); a count-in of drums alone does not - only
    // when the variant has no pitched notes at all, the drums count.
    QSet<int> pitchedBars, drumBars;
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        for (const GeneratedSplice::NoteInfo &n : it.value()) {
            if (it.key() == 9) {
                drumBars.insert((n.tick - start) / in.ticksPerBar);
                continue;
            }
            const int last = qMin(end, n.tick + qMax(1, n.duration)) - 1;
            for (int bar = (n.tick - start) / in.ticksPerBar; bar <= (last - start) / in.ticksPerBar; ++bar) {
                pitchedBars.insert(bar);
            }
        }
    }
    const QSet<int> &bars = pitchedBars.isEmpty() ? drumBars : pitchedBars;
    const double coverage = double(bars.size()) / double(in.sectionBars);
    int lastCoveredBar = -1;
    for (int bar : bars) {
        lastCoveredBar = qMax(lastCoveredBar, bar);
    }

    int wanted = 0, present = 0;
    if (!in.wantedPrograms.isEmpty()) {
        for (int program : in.wantedPrograms) {
            ++wanted;
            for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
                if (it.key() != 9 && a.programs.value(it.key(), -1) == program && it.value().size() >= 4) {
                    ++present;
                    break;
                }
            }
        }
    } else {
        for (int ch : in.wantedChannels) {
            if (ch == 9) continue;
            ++wanted;
            if (byChannel.value(ch).size() >= 4) ++present;
        }
    }
    const double instruments = wanted ? double(present) / double(wanted) : 1.0;
    // Drums that are neither wanted nor placed say nothing about the variant:
    // the model continued the beat it heard, and the placement drops it.
    const bool drumsJudged = in.wantDrums || !in.placedOnly || in.placedChannels.contains(9);
    const bool drumsPresent = byChannel.value(9).size() >= 8;
    // a beat needs its backbone (kick, snare or clap) AND something keeping time
    // (hats or cymbals): hats alone or kick and snare alone are thin
    const GeneratedSplice::DrumParts &drumParts = s.metrics.drums;
    const bool hasKick = drumParts.kick >= 2;
    const bool hasSnare = drumParts.snare >= 2;
    const bool timeKept = drumParts.hats + drumParts.cymbals >= 4;
    const double beat = 0.4 * (hasKick ? 1.0 : 0.0) + 0.3 * (hasSnare ? 1.0 : 0.0) + 0.3 * (timeKept ? 1.0 : 0.0);
    const double drums = in.wantDrums ? (drumsPresent ? beat : 0.0) : (drumsPresent ? 0.5 : 1.0);
    QString drumsText = QStringLiteral("no");
    if (drumsPresent) {
        QStringList missing;
        if (!hasKick) missing << QStringLiteral("no kick");
        if (!hasSnare) missing << QStringLiteral("no snare");
        if (!timeKept) missing << QStringLiteral("no hats/cymbals");
        drumsText = missing.isEmpty() ? QStringLiteral("yes") : missing.join(QStringLiteral(", "));
    }

    // independent voices: an instrument doubling another's line (unison or
    // octaves) adds no line of its own - and costs a performer. The pairs come
    // from the metrics, the same ones the summaries report.
    const double maxDoubling = s.metrics.strongestDoubling.share;
    QString doublingText;
    if (maxDoubling >= 0.5) {
        // (the programs are keyed like the notes: document channels in a continuation)
        auto name = [&a](int ch) {
            return a.programs.contains(ch) ? MidiFile::gmInstrumentName(a.programs.value(ch))
                                           : QStringLiteral("channel %1").arg(ch);
        };
        doublingText = QStringLiteral("%1 doubles %2 %3%")
                           .arg(name(s.metrics.strongestDoubling.upper), name(s.metrics.strongestDoubling.lower))
                           .arg(int(std::lround(maxDoubling * 100.0)));
    }
    const double independence = maxDoubling >= 0.5 ? 1.0 - maxDoubling : 1.0;

    // The lead. Requested (the plan's lead instrument): THAT voice is judged
    // as a tune - one note at a time, varied pitches, a singing register, a
    // singable density; chords or a missing lead score low (the model likes
    // to give a "flute" chord pads - a backing track without a tune). Not
    // requested: the busiest pitched channel, judged leniently.
    const bool leadRequested = in.leadChannel >= 0 || in.leadProgram >= 0;
    int lead = in.leadChannel;
    if (lead < 0 && in.leadProgram >= 0) {
        for (auto it = a.programs.constBegin(); it != a.programs.constEnd(); ++it) {
            if (it.key() != 9 && it.value() == in.leadProgram && byChannel.contains(it.key())) {
                lead = it.key();
                break;
            }
        }
    }
    if (!leadRequested) {
        for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
            if (it.key() != 9 && (lead < 0 || it.value().size() > byChannel.value(lead).size())) {
                lead = it.key();
            }
        }
    }
    if (!byChannel.contains(lead) || lead == 9) {
        lead = -1;
    }
    double melody = 0.0;
    int leadPitches = 0;
    QString leadText = leadRequested ? QStringLiteral("lead missing") : QStringLiteral("no lead");
    if (lead >= 0) {
        const QList<GeneratedSplice::NoteInfo> ln = byChannel.value(lead);
        QSet<int> pitches;
        QHash<int, int> starts;
        QList<int> sortedPitches;
        int overlapping = 0, repeats = 0, alone = 0;
        for (const GeneratedSplice::NoteInfo &n : ln) {
            starts[n.tick]++;
        }
        for (int i = 0; i < ln.size(); ++i) {
            pitches.insert(ln[i].pitch);
            sortedPitches.append(ln[i].pitch);
            if (starts.value(ln[i].tick) == 1) {
                ++alone;
            }
            if (i > 0 && ln[i].tick < ln[i - 1].tick + ln[i - 1].duration && ln[i].tick != ln[i - 1].tick) {
                ++overlapping;
            }
            if (i > 0 && ln[i].pitch == ln[i - 1].pitch) {
                ++repeats;
            }
        }
        const double n = ln.isEmpty() ? 1.0 : double(ln.size());
        const double variety = qMin(1.0, double(pitches.size()) / 7.0);
        const double repetition = double(repeats) / n;
        // a short figure over and over is a loop, not a tune - and the model
        // keeps continuing what it hears, so a looping first section loops on
        const int loop = GeneratedSplice::loopPeriod(GeneratedSplice::melodyLine(ln));
        leadPitches = int(pitches.size());
        // the first section is what the rest grows from: stricter there
        const double loopFactor = (loop >= 1 && loop <= 4) ? (in.foundation ? 0.4 : 0.6) : 1.0;
        const QString loopText = loop >= 1 && loop <= 4 ? QStringLiteral(", loops a %1-note figure").arg(loop) : QString();
        if (leadRequested) {
            std::sort(sortedPitches.begin(), sortedPitches.end());
            const int median = sortedPitches.at(sortedPitches.size() / 2);
            const double single = double(alone) / n;
            const double mono = single * (1.0 - double(overlapping) / n);
            const double reg = qBound(0.0, double(median - 52) / 8.0, 1.0);
            const double perBar = n / double(qMax(1, in.sectionBars));
            const double density = perBar <= 10.0 ? 1.0 : qMax(0.0, 1.0 - (perBar - 10.0) / 8.0);
            melody = (0.45 * mono + 0.25 * variety + 0.15 * reg + 0.15 * density) * loopFactor;
            leadText = single < 0.5 ? QStringLiteral("lead plays chords")
                                    : QStringLiteral("lead tune %1% (%2 pitches%3)")
                                          .arg(int(std::lround(melody * 100.0))).arg(pitches.size()).arg(loopText);
        } else {
            const double mono = 1.0 - double(overlapping) / n;
            melody = (0.4 * mono + 0.4 * variety + 0.2 * (1.0 - repetition)) * loopFactor;
            leadText = QStringLiteral("lead %1 pitches%2%3").arg(pitches.size())
                           .arg(repetition > 0.5 ? QStringLiteral(", repetitive") : QString(), loopText);
        }
    }
    double scale = 1.0;
    if (!in.scale.isEmpty()) {
        int pitched = 0, inKey = 0;
        for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
            if (it.key() == 9) continue;
            for (const GeneratedSplice::NoteInfo &n : it.value()) {
                ++pitched;
                if (in.scale.contains(n.pitch % 12)) ++inKey;
            }
        }
        scale = pitched ? double(inKey) / double(pitched) : 1.0;
    }
    // Accuracy shifts weight to "the wanted instruments, in key" (at 0.5 the
    // weights are 0.35 / 0.25 / 0.10 / 0.15 / 0.15).
    const double acc = qBound(0.0, in.accuracy, 1.0);
    const double wCoverage = 0.35, wDrums = drumsJudged ? 0.10 : 0.0;
    const double wMelody = leadRequested ? 0.40 : 0.15; // the tune is what a song needs most
    const double wInstruments = 0.15 + 0.2 * acc;
    const double wScale = 0.05 + 0.2 * acc;
    // The red thread: how close the variant's pitch classes are to the song so
    // far (key centre and harmony - a section that drifts to another key
    // scores low). Only from the second section on.
    double continuity = -1.0;
    if (in.songProfile.size() == 12) {
        QVector<double> profile(12, 0.0);
        for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
            if (it.key() == 9) continue;
            for (const GeneratedSplice::NoteInfo &n : it.value()) {
                profile[n.pitch % 12] += double(qMax(1, n.duration));
            }
        }
        continuity = profileSimilarity(profile, in.songProfile);
    }
    const double wContinuity = continuity >= 0.0 ? 0.25 : 0.0;
    const double wIndependence = 0.15;
    // on the song's grid: notes between the steps sound sloppy and drift
    QList<int> onsets;
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        for (const GeneratedSplice::NoteInfo &n : it.value()) onsets << n.tick;
    }
    const double offGrid = MidiSnippet::offGrid(onsets, a.ticksPerQuarter, in.gridPerQuarter);
    const double wTiming = 0.10;
    const double sum = wCoverage + wInstruments + wDrums + wMelody + wScale + wContinuity + wIndependence + wTiming;
    s.total = (wCoverage * coverage + wInstruments * instruments + wDrums * drums + wMelody * melody
               + wScale * scale + wContinuity * qMax(0.0, continuity) + wIndependence * independence
               + wTiming * (1.0 - offGrid)) / sum;
    // the first section: a lead of 4 or fewer pitches cannot carry a song
    const bool thinFoundation = in.foundation && lead >= 0 && leadPitches <= 4;
    if (thinFoundation) {
        s.total *= 0.6;
    }
    s.coverage = coverage;
    s.coveredBars = int(bars.size());
    s.emptyTailBars = qBound(0, in.sectionBars - 1 - lastCoveredBar, in.sectionBars);
    s.reason = QStringLiteral("covers %1/%2 bars, %3/%4 instruments")
                   .arg(bars.size()).arg(in.sectionBars).arg(present).arg(wanted);
    if (drumsJudged) {
        s.reason += QStringLiteral(", drums %1").arg(drumsText);
    }
    s.reason += QStringLiteral(", %1, %2% in key").arg(leadText, QString::number(int(std::lround(scale * 100.0))));
    if (continuity >= 0.0) {
        s.reason += QStringLiteral(", fits the song %1%").arg(int(std::lround(continuity * 100.0)));
    }
    if (maxDoubling >= 0.5) {
        s.reason += QStringLiteral(", ") + doublingText;
    }
    if (offGrid >= 0.1) {
        s.reason += QStringLiteral(", %1% off the grid").arg(int(std::lround(offGrid * 100.0)));
    }
    if (thinFoundation) {
        s.reason += QStringLiteral(", first section: the lead has only %1 pitches").arg(leadPitches);
    }
    return s;
}

QList<int> SongPlan::composeInstruments(const Plan &plan, const Section &section) {
    QList<int> programs = section.instruments.isEmpty() ? plan.band : section.instruments;
    const int at = programs.indexOf(plan.lead);
    if (at > 0) {
        programs.move(at, 0);
    }
    return programs;
}

double SongPlan::profileSimilarity(const QVector<double> &a, const QVector<double> &b) {
    if (a.size() != 12 || b.size() != 12) {
        return 0.0;
    }
    double dot = 0.0, na = 0.0, nb = 0.0;
    for (int i = 0; i < 12; ++i) {
        dot += a[i] * b[i];
        na += a[i] * a[i];
        nb += b[i] * b[i];
    }
    return na > 0.0 && nb > 0.0 ? dot / std::sqrt(na * nb) : 0.0;
}

int SongPlan::entryTick(const GeneratedSplice::Analysis &a, int ticksPerBar) {
    if (ticksPerBar <= 0) {
        return 0;
    }
    for (const GeneratedSplice::NoteInfo &n : a.notes) { // sorted by tick
        if (n.channel != 9) {
            return (n.tick / ticksPerBar) * ticksPerBar;
        }
    }
    return 0;
}
