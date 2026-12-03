#include "TranscribeCheck.h"

#include "GeneratorLog.h"
#include "TranscribeCompare.h"
#include "TranscribeMidi.h"

#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/TextEvent.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../protocol/Protocol.h"
#include "../tool/Selection.h"

#include <QFileInfo>

#include <QHash>
#include <QJsonArray>
#include <QMap>
#include <QSet>

#include <algorithm>
#include <climits>
#include <cmath>
#include <iterator>
#include <utility>

using MuScriptorTokens::Note;

namespace TranscribeCheck {

namespace {

const QLatin1String kMarker("muscriptor:bar_offset=");
const QLatin1String kDelayMarker("muscriptor:onset_delay=");

/** Two starts of one pitch closer than this are one note heard twice - the window
 *  the readings are merged in: a note added there would only double the one written. */
constexpr double kSameNoteMs = 50.0;

struct Written {
    NoteOnEvent *on = nullptr;
    int channel = 0;
    int tick = 0;
    int track = 0;
    bool inScope = false;
    /** Every reading could have written this note's instrument: only then does
     *  "no reading has it" say something about it. */
    bool judged = true;
};

/** Where a note a reading heard would go: the document's channel and track of that instrument. */
struct Home {
    int channel = -1;
    MidiTrack *track = nullptr;
    int notes = 0;
};

double roundTo(double value, double unit) {
    return std::nearbyint(value / unit) * unit;
}

/** The instrument group a document's channel plays, by any program of the group: a
 *  track may play a group's other sound (steel instead of nylon guitar, a fixer's
 *  lute), which the readings write as the group's first program. Empty: none. */
QString instrumentOfProgram(int program, bool drum) {
    if (drum) return MuScriptorTokens::instrumentIdForProgram(MuScriptorTokens::kDrumProgram, true);
    for (const MuScriptorTokens::Instrument &i : MuScriptorTokens::instruments())
        if (i.program != MuScriptorTokens::kDrumProgram && (i.program == program || i.programs.contains(program)))
            return i.id;
    return QString();
}

/** \a tick moved \a strength of the way onto the nearest multiple of \a step ticks. */
double towardsGrid(double tick, double step, double strength) {
    if (step <= 0.0 || strength <= 0.0) return tick;
    return tick + strength * (std::nearbyint(tick / step) * step - tick);
}

} // namespace

QString noteName(int pitch) {
    static const char *const names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    pitch = qBound(0, pitch, 127);
    return QString::fromLatin1(names[pitch % 12]) + QString::number(pitch / 12 - 1);
}

double markedOffset(MidiFile *file, bool *found) {
    if (found) *found = false;
    if (!file || !file->channel(16)) return 0.0;
    const QMultiMap<int, MidiEvent *> *map = file->channel(16)->eventMap();
    double later = 0.0, lag = 0.0;
    bool hasLater = false, hasLag = false;
    for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
        TextEvent *text = dynamic_cast<TextEvent *>(it.value());
        if (!text) continue;
        const QString t = text->text();
        bool ok = false;
        if (!hasLater && t.startsWith(kMarker)) {
            const double seconds = t.mid(kMarker.size()).trimmed().toDouble(&ok);
            // (below zero too: the recording may start a moment before the file does - the
            // transcription's notes moved by their measured lag can put it there)
            if (ok && std::abs(seconds) <= 600.0) {
                later = seconds;
                hasLater = true;
            }
        } else if (!hasLag && t.startsWith(kDelayMarker)) {
            const double seconds = t.mid(kDelayMarker.size()).trimmed().toDouble(&ok);
            if (ok && std::abs(seconds) <= 1.0) {
                lag = seconds;
                hasLag = true;
            }
        }
    }
    if (found) *found = hasLater || hasLag;
    return later - lag;
}

bool markedSnap(MidiFile *file, int *subdivision, double *strength) {
    if (!file || !file->channel(16)) return false;
    const QMultiMap<int, MidiEvent *> *map = file->channel(16)->eventMap();
    for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
        TextEvent *text = dynamic_cast<TextEvent *>(it.value());
        if (text && TranscribeMidi::parseSnapMarker(text->text(), subdivision, strength)) return true;
    }
    return false;
}

QJsonObject run(MidiFile *file, const QList<QList<Note>> &readings, const Options &options, const UiText &actor,
                UiText *shown) {
    QJsonObject r;
    // a refusal: English in the answer, the same sentence translated for a person
    const auto refuse = [&r, shown](const UiText &why) {
        r[QStringLiteral("success")] = false;
        r[QStringLiteral("error")] = why.english();
        if (shown) *shown = why;
        return r;
    };
    if (!file) {
        return refuse(UiText::translate("TranscribeCheck", "No document is open."));
    }
    if (readings.isEmpty()) {
        return refuse(UiText::translate("TranscribeCheck", "There is no reading of the recording to compare with."));
    }
    const int readingCount = int(readings.size());
    const int startTick = options.fromMeasure > 0 ? file->startTickOfMeasure(options.fromMeasure) : 0;
    const int endTick = options.toMeasure > 0 ? file->startTickOfMeasure(options.toMeasure + 1) : INT_MAX;

    // ---- what each reading could write ----
    // A reading limited to a list cannot have a note of another instrument: it says
    // nothing about one, so such a note is judged only by readings free to write it.
    QList<QStringList> limits;
    QStringList limitedTo;
    bool anyLimited = false;
    for (int k = 0; k < readingCount; ++k) {
        const QStringList limit = options.readingLimits.value(k);
        limits << limit;
        anyLimited = anyLimited || !limit.isEmpty();
        for (const QString &id : limit)
            if (!limitedTo.contains(id)) limitedTo << id;
    }
    QHash<QString, bool> everyReadingHears;   // instrument -> every reading could write it
    const auto hearable = [&](const QString &id) {
        const auto known = everyReadingHears.constFind(id);
        if (known != everyReadingHears.constEnd()) return known.value();
        bool all = !id.isEmpty() || !anyLimited;
        for (const QStringList &limit : limits)
            if (!limit.isEmpty() && !limit.contains(id)) all = false;
        everyReadingHears.insert(id, all);
        return all;
    };

    // ---- the document's notes ----
    QList<Written> written;
    for (int c = 0; c < 16; ++c) {
        MidiChannel *channel = file->channel(c);
        if (!channel) continue;
        const QMultiMap<int, MidiEvent *> *map = channel->eventMap();
        // the program in effect from each tick on (as progAtTick() answers it, in one pass):
        // of several on one tick, the one inserted last - first in the map
        QMap<int, int> programFrom;
        if (anyLimited && c != 9) {
            for (auto it = map->constBegin(); it != map->constEnd(); ++it)
                if (ProgChangeEvent *pc = dynamic_cast<ProgChangeEvent *>(it.value()))
                    if (!programFrom.contains(it.key())) programFrom.insert(it.key(), pc->program());
        }
        for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (!on || !on->offEvent() || !on->track()) continue;
            Written w;
            w.on = on;
            w.channel = c;
            w.tick = on->midiTime();
            w.track = on->track()->number();
            w.inScope = w.tick >= startTick && w.tick < endTick
                        && (options.trackIndex < 0 || w.track == options.trackIndex);
            if (anyLimited) {
                int program = 0;
                const auto from = std::as_const(programFrom).upperBound(w.tick);
                if (from != programFrom.cbegin()) program = std::prev(from).value();
                w.judged = hearable(instrumentOfProgram(program, c == 9));
            }
            written << w;
        }
    }
    if (written.isEmpty()) {
        return refuse(UiText::translate("TranscribeCheck", "The document has no notes."));
    }

    // ---- a snapped transcription: its notes may sit half a grid step off ----
    int snapSteps = 0;
    double snapStrength = 0.0;
    const bool snapped = markedSnap(file, &snapSteps, &snapStrength);
    const double stepTicks = snapped ? double(file->ticksPerQuarter()) / snapSteps : 0.0;

    // ---- onto the recording's time ----
    QList<TranscribeCompare::DocumentNote> document;
    document.reserve(written.size());
    int widened = 0;
    for (const Written &w : written) {
        TranscribeCompare::DocumentNote d{w.channel == 9, w.on->note(), file->msOfTick(w.tick) / 1000.0};
        // A note on the grid of a snapped file was moved there by up to half a step (times
        // the strength): it may be that far from where it was heard. With less than full
        // strength no note sits on the grid, so every note may have moved.
        if (snapped) {
            const bool onGrid = std::abs(w.tick - std::nearbyint(w.tick / stepTicks) * stepTicks) <= 1.0;
            if (onGrid || snapStrength < 0.999) {
                const double half = stepTicks / 2.0 * snapStrength;
                const int before = std::max(0, int(std::floor(w.tick - half)));
                const int after = int(std::ceil(w.tick + half));
                const double moved = std::max(file->msOfTick(w.tick) - file->msOfTick(before),
                                              file->msOfTick(after) - file->msOfTick(w.tick)) / 1000.0;
                d.tolerance = options.toleranceSeconds + moved;
                ++widened;
            }
        }
        document.append(d);
    }
    double offset = 0.0;
    // codes, never tr(): the AI reads them and the dialog decides on them and
    // shows its own label (TranscribeCheckDialog, Phase 54)
    QString offsetFrom = QStringLiteral("none");
    bool unclearOffset = false;
    double unclearBest = 0.0;
    bool marked = false;
    const double markedSeconds = markedOffset(file, &marked);
    if (options.hasOffset) {
        offset = options.offsetSeconds;
        offsetFrom = QStringLiteral("argument");
    } else if (marked) {
        offset = markedSeconds;
        offsetFrom = QStringLiteral("the file's marker");
    } else {
        // nobody says: a shift that explains clearly more of the notes than none - and
        // clearly more than any other shift (in music that repeats every beat or bar, one
        // period off fits nearly as well: a guess like that must not decide edits)
        const TranscribeCompare::Offset likely = TranscribeCompare::likelyOffset(document, readings);
        if (std::abs(likely.seconds) > options.toleranceSeconds / 2.0 && likely.pairs >= 12
            && likely.pairs >= 2 * std::max(1, likely.pairsAtZero)) {
            if (TranscribeCompare::isClearOffset(likely)) {
                offset = likely.seconds;
                offsetFrom = QStringLiteral("estimated from the notes");
            } else {
                unclearOffset = true;
                unclearBest = likely.seconds;
                offsetFrom = QStringLiteral("unclear");
            }
        }
    }
    if (offset != 0.0)
        for (TranscribeCompare::DocumentNote &d : document) d.onset -= offset;

    TranscribeCompare::Options compareOptions;
    compareOptions.tolerance = options.toleranceSeconds;
    compareOptions.anyOctave = options.anyOctave;
    const TranscribeCompare::Result compared = TranscribeCompare::compare(document, readings, compareOptions);

    // ---- where a missing note would go: the channel and track that play its instrument ----
    QHash<QString, Home> homes;
    {
        QMap<int, QMap<int, int>> tracksOf;   // channel -> track number -> notes
        QMap<int, int> firstTick;
        for (const Written &w : written) {
            ++tracksOf[w.channel][w.track];
            if (!firstTick.contains(w.channel) || w.tick < firstTick[w.channel]) firstTick[w.channel] = w.tick;
        }
        for (auto it = tracksOf.constBegin(); it != tracksOf.constEnd(); ++it) {
            const int c = it.key();
            int notes = 0, bestTrack = -1, bestCount = 0;
            for (auto t = it->constBegin(); t != it->constEnd(); ++t) {
                notes += t.value();
                if (t.value() > bestCount) {
                    bestCount = t.value();
                    bestTrack = t.key();
                }
            }
            const QString id = instrumentOfProgram(c == 9 ? 0 : file->channel(c)->progAtTick(firstTick.value(c)), c == 9);
            if (id.isEmpty() || bestTrack < 0 || !file->track(bestTrack)) continue;
            if (homes.value(id).notes >= notes) continue;
            homes[id] = Home{c, file->track(bestTrack), notes};
        }
    }

    struct Lacking {
        Note note;
        int tick = 0;
        int endTick = 0;
        Home home;
        QString instrument;
    };
    QList<Lacking> lacking;
    for (const Note &n : compared.missing) {
        // Heard before the point of the recording the document begins at (a negative
        // shift): no place in it. Moved to its start, every such note would pile up on
        // the first tick.
        if (n.onset + offset < -options.toleranceSeconds) continue;
        Lacking l;
        l.note = n;
        double on = file->tick(int(std::lround(std::max(0.0, n.onset + offset) * 1000.0)));
        double off = file->tick(int(std::lround(std::max(0.0, n.offset + offset) * 1000.0)));
        if (snapped) {
            // onto the grid the file was snapped to, as the transcription put its own notes
            const double gridOn = towardsGrid(on, stepTicks, 1.0);
            const double gridOff = std::max(towardsGrid(off, stepTicks, 1.0), gridOn + stepTicks);
            on += snapStrength * (gridOn - on);
            off += snapStrength * (gridOff - off);
        }
        l.tick = std::max(0, int(std::lround(on)));
        // a drum hit as a transcription writes it (a 32nd), not the 10 ms a reading gives it
        l.endTick = n.drum ? l.tick + std::max(1, file->ticksPerQuarter() / 8)
                           : std::max(l.tick + 1, int(std::lround(off)));
        if (l.tick < startTick || l.tick >= endTick) continue;
        l.instrument = MuScriptorTokens::instrumentIdForProgram(n.program, n.drum);
        l.home = homes.value(l.instrument);
        if (options.trackIndex >= 0 && (!l.home.track || l.home.track->number() != options.trackIndex)) continue;
        lacking << l;
    }

    // ---- the report ----
    QList<int> byReadings(readingCount + 1, 0);
    QMap<int, QList<int>> perTrack;                 // track -> [notes, none, all, not judged]
    QMap<int, QList<int>> perMeasure;               // measure -> [notes, none, missing]
    QList<int> unheard;
    int inScope = 0, notJudged = 0;
    for (int i = 0; i < written.size(); ++i) {
        const Written &w = written[i];
        if (!w.inScope) continue;
        ++inScope;
        QList<int> &t = perTrack[w.track];
        if (t.isEmpty()) t = {0, 0, 0, 0};
        ++t[0];
        int s = 0, e = 0;
        QList<int> &m = perMeasure[file->measure(w.tick, &s, &e)];
        if (m.isEmpty()) m = {0, 0, 0};
        ++m[0];
        if (!w.judged) {
            // no reading free to write its instrument missed it: nothing to say about it
            ++notJudged;
            ++t[3];
            continue;
        }
        const int votes = qBound(0, compared.heardBy[i], readingCount);
        ++byReadings[votes];
        if (votes == 0) ++t[1];
        if (votes == readingCount) ++t[2];
        if (votes == 0) {
            ++m[1];
            unheard << i;
        }
    }
    // the list names the first ones of the song, whichever track they are on
    std::stable_sort(unheard.begin(), unheard.end(), [&](int a, int b) {
        if (written[a].tick != written[b].tick) return written[a].tick < written[b].tick;
        return written[a].track < written[b].track;
    });
    // a missing note counts for a measure when the readings agree on it as a transcription would ask
    const int sureVotes = readingCount >= 3 ? 2 : 1;
    QList<int> missingByReadings(readingCount + 1, 0);
    for (const Lacking &l : lacking) {
        ++missingByReadings[qBound(1, l.note.votes, readingCount)];
        if (l.note.votes < sureVotes) continue;
        int s = 0, e = 0;
        QList<int> &m = perMeasure[file->measure(l.tick, &s, &e)];
        if (m.isEmpty()) m = {0, 0, 0};
        ++m[2];
    }

    // Too many of the document's notes in no reading: not this recording's document (or
    // not lined up). Small documents get a check too - stricter, since a few notes say
    // little: more than half of them unheard is enough. Only judged notes count, and with
    // none of them there is nothing to tell by.
    int judgedAll = 0, unheardInAll = 0;
    for (int i = 0; i < written.size(); ++i) {
        if (!written[i].judged) continue;
        ++judgedAll;
        if (compared.heardBy[i] == 0) ++unheardInAll;
    }
    const bool linesUp = judgedAll > 0 && (judgedAll >= 20 ? unheardInAll * 10 <= judgedAll * 6
                                                           : unheardInAll * 2 <= judgedAll);
    const bool mayEdit = linesUp && !unclearOffset;

    r[QStringLiteral("success")] = true;
    r[QStringLiteral("documentName")] = file->path().isEmpty() ? QStringLiteral("(untitled)") : QFileInfo(file->path()).fileName();
    r[QStringLiteral("readings")] = readingCount;
    r[QStringLiteral("toleranceMs")] = roundTo(options.toleranceSeconds * 1000.0, 1.0);
    r[QStringLiteral("anyOctave")] = options.anyOctave;
    r[QStringLiteral("documentLaterBySeconds")] = roundTo(offset, 0.001);
    r[QStringLiteral("documentLaterFrom")] = offsetFrom;
    if (snapped) {
        QJsonObject snap;
        snap[QStringLiteral("stepsPerBeat")] = snapSteps;
        snap[QStringLiteral("strength")] = snapStrength;
        snap[QStringLiteral("notesWithWiderTolerance")] = widened;
        r[QStringLiteral("snappedTranscription")] = snap;
    }
    if (!limitedTo.isEmpty()) {
        QJsonArray list;
        for (const QString &id : limitedTo) list.append(id);
        r[QStringLiteral("readingsLimitedTo")] = list;
    }

    QJsonObject doc;
    doc[QStringLiteral("notes")] = inScope;
    doc[QStringLiteral("heardByAllReadings")] = byReadings[readingCount];
    doc[QStringLiteral("heardByNoReading")] = byReadings[0];
    QJsonObject by;
    for (int v = readingCount; v >= 0; --v) by[QString::number(v)] = byReadings[v];
    doc[QStringLiteral("byReadingsThatHaveThem")] = by;
    if (notJudged > 0) doc[QStringLiteral("notJudged")] = notJudged;
    r[QStringLiteral("document")] = doc;

    QJsonObject missing;
    missing[QStringLiteral("notes")] = int(lacking.size());
    QJsonObject missingBy;
    for (int v = readingCount; v >= 1; --v) missingBy[QString::number(v)] = missingByReadings[v];
    missing[QStringLiteral("byReadingsThatHeardThem")] = missingBy;
    r[QStringLiteral("missing")] = missing;

    QJsonArray tracks;
    for (auto it = perTrack.constBegin(); it != perTrack.constEnd(); ++it) {
        QJsonObject o;
        o[QStringLiteral("trackIndex")] = it.key();
        if (MidiTrack *track = file->track(it.key())) o[QStringLiteral("name")] = track->name();
        o[QStringLiteral("notes")] = it->at(0);
        o[QStringLiteral("heardByNoReading")] = it->at(1);
        o[QStringLiteral("heardByAllReadings")] = it->at(2);
        if (it->at(3) > 0) o[QStringLiteral("notJudged")] = it->at(3);
        tracks.append(o);
    }
    r[QStringLiteral("tracks")] = tracks;

    QList<int> measures = perMeasure.keys();
    std::stable_sort(measures.begin(), measures.end(), [&](int a, int b) {
        return perMeasure[a][1] + perMeasure[a][2] > perMeasure[b][1] + perMeasure[b][2];
    });
    QJsonArray worst;
    for (int m : measures) {
        if (worst.size() >= 12 || perMeasure[m][1] + perMeasure[m][2] == 0) break;
        QJsonObject o;
        o[QStringLiteral("measure")] = m;
        o[QStringLiteral("notes")] = perMeasure[m][0];
        o[QStringLiteral("heardByNoReading")] = perMeasure[m][1];
        o[QStringLiteral("missing")] = perMeasure[m][2];
        worst.append(o);
    }
    r[QStringLiteral("measuresThatFitWorst")] = worst;

    const int cap = std::max(0, options.listNotes);
    QJsonArray unheardList;
    for (int i : unheard) {
        if (unheardList.size() >= cap) break;
        const Written &w = written[i];
        int s = 0, e = 0;
        QJsonObject o;
        o[QStringLiteral("measure")] = file->measure(w.tick, &s, &e);
        o[QStringLiteral("tick")] = w.tick;
        o[QStringLiteral("trackIndex")] = w.track;
        o[QStringLiteral("channel")] = w.channel;
        o[QStringLiteral("pitch")] = w.on->note();
        if (w.channel != 9) o[QStringLiteral("note")] = noteName(w.on->note());
        unheardList.append(o);
    }
    if (cap > 0) {
        r[QStringLiteral("notesNoReadingHas")] = unheardList;
        if (unheard.size() > unheardList.size()) r[QStringLiteral("notesNoReadingHasNotListed")] = int(unheard.size() - unheardList.size());
    }
    // the missing ones: what most readings heard first
    QList<int> order;
    for (int i = 0; i < lacking.size(); ++i) order << i;
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return lacking[a].note.votes > lacking[b].note.votes; });
    QJsonArray missingList;
    for (int i : order) {
        if (missingList.size() >= cap) break;
        const Lacking &l = lacking[i];
        int s = 0, e = 0;
        QJsonObject o;
        o[QStringLiteral("measure")] = file->measure(l.tick, &s, &e);
        o[QStringLiteral("tick")] = l.tick;
        o[QStringLiteral("durationTicks")] = l.endTick - l.tick;
        o[QStringLiteral("pitch")] = l.note.pitch;
        if (!l.note.drum) o[QStringLiteral("note")] = noteName(l.note.pitch);
        o[QStringLiteral("heardBy")] = l.note.votes;
        o[QStringLiteral("instrument")] = l.instrument.isEmpty() ? QStringLiteral("program %1").arg(l.note.program) : l.instrument;
        if (l.instrument.isEmpty()) o[QStringLiteral("program")] = l.note.program;  // (the dialog says it in its own words)
        o[QStringLiteral("trackIndex")] = l.home.track ? QJsonValue(l.home.track->number()) : QJsonValue();
        missingList.append(o);
    }
    if (cap > 0) {
        r[QStringLiteral("notesMissing")] = missingList;
        if (lacking.size() > missingList.size()) r[QStringLiteral("notesMissingNotListed")] = int(lacking.size() - missingList.size());
    }

    // ---- the edits: one undo step ----
    const bool wantsEdit = options.removeHeardByFewerThan > 0 || options.addHeardByAtLeast > 0;
    QMap<int, QList<NoteOnEvent *>> removeByChannel;
    if (options.removeHeardByFewerThan > 0 && mayEdit) {
        const int need = std::min(options.removeHeardByFewerThan, readingCount);
        for (int i = 0; i < written.size(); ++i)
            if (written[i].inScope && written[i].judged && compared.heardBy[i] < need)
                removeByChannel[written[i].channel] << written[i].on;
    }
    QMap<int, QList<int>> addByChannel;   // channel -> indexes into lacking
    int notPlaced = 0;
    if (options.addHeardByAtLeast > 0 && mayEdit) {
        for (int i = 0; i < lacking.size(); ++i) {
            if (lacking[i].note.votes < options.addHeardByAtLeast) continue;
            if (!lacking[i].home.track) {
                ++notPlaced;
                continue;
            }
            addByChannel[lacking[i].home.channel] << i;
        }
    }

    // A note added where its pitch already sounds on that channel would stack on it: the
    // older note-off cuts the new note, or the new one cuts the held one. As the
    // transcription itself does it, a note held across the new start ends there, and the
    // new note ends where the next one of its pitch starts. A note of that pitch starting
    // (nearly) where the new one would is the same note: nothing is added.
    struct PlannedAdd {
        int lacking = 0;
        int channel = 0;
        int tick = 0;
        int endTick = 0;
    };
    QList<PlannedAdd> plannedAdds;
    QMap<int, QHash<NoteOnEvent *, int>> shortenByChannel;   // channel -> held note -> its new end
    int notAddedSamePitch = 0;
    for (auto it = addByChannel.constBegin(); it != addByChannel.constEnd(); ++it) {
        const int c = it.key();
        const QList<NoteOnEvent *> leaving = removeByChannel.value(c);
        const QSet<NoteOnEvent *> gone(leaving.begin(), leaving.end());
        struct Sounding {
            int on = 0;
            int off = 0;
            NoteOnEvent *event = nullptr;   ///< a note of the document, or
            int planned = -1;               ///< one this check adds
        };
        QHash<int, QList<Sounding>> byPitch;
        const QMultiMap<int, MidiEvent *> *map = file->channel(c)->eventMap();
        for (auto e = map->constBegin(); e != map->constEnd(); ++e) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(e.value());
            if (!on || !on->offEvent() || gone.contains(on)) continue;
            byPitch[on->note()].append({on->midiTime(), on->offEvent()->midiTime(), on, -1});
        }
        for (int i : it.value()) {
            const Lacking &l = lacking[i];
            QList<Sounding> &same = byPitch[qBound(0, l.note.pitch, 127)];
            const double at = file->msOfTick(l.tick);
            bool duplicate = false;
            for (const Sounding &s : same) {
                if (std::abs(file->msOfTick(s.on) - at) <= kSameNoteMs) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate) {
                ++notAddedSamePitch;
                continue;
            }
            int end = l.endTick;
            for (Sounding &s : same) {
                if (s.on < l.tick && s.off > l.tick) {
                    s.off = l.tick;
                    if (s.event) shortenByChannel[c][s.event] = l.tick;
                    else plannedAdds[s.planned].endTick = l.tick;
                } else if (s.on > l.tick && s.on < end) {
                    end = s.on;
                }
            }
            end = std::max(end, l.tick + 1);
            plannedAdds.append({i, c, l.tick, end});
            same.append({l.tick, end, nullptr, int(plannedAdds.size()) - 1});
        }
    }

    int removed = 0, shortened = 0;
    for (const QList<NoteOnEvent *> &list : removeByChannel) removed += int(list.size());
    for (const QHash<NoteOnEvent *, int> &held : shortenByChannel) shortened += int(held.size());
    const int added = int(plannedAdds.size());
    if (removed + added > 0) {
        file->protocol()->startNewAction(UiText::translate("TranscribeCheck", "%1: Check against the recording - %2 removed, %3 added")
                                             .arg(actor).arg(removed).arg(added));
        // Notes about to be removed must not stay in a selection - changed inside the
        // action, so that its undo brings the selection back with the notes.
        if (removed > 0) {
            if (Selection *selection = Selection::forFile(file)) {
                QList<MidiEvent *> kept = selection->selectedEvents();
                const qsizetype before = kept.size();
                for (const QList<NoteOnEvent *> &list : removeByChannel)
                    for (NoteOnEvent *on : list) kept.removeAll(on);
                if (kept.size() != before) selection->setSelection(kept);
            }
        }
        QList<int> channels = removeByChannel.keys();
        for (const PlannedAdd &a : plannedAdds)
            if (!channels.contains(a.channel)) channels << a.channel;
        TranscribeMidi::Options velocity;
        velocity.readings = readingCount;
        for (int c : channels) {
            MidiChannel *channel = file->channel(c);
            // one snapshot per touched channel (the bulk pattern)
            ProtocolEntry *before = channel->copy();
            for (NoteOnEvent *on : removeByChannel.value(c)) {
                channel->eventMap()->remove(on->midiTime(), on);
                if (on->offEvent()) channel->eventMap()->remove(on->offEvent()->midiTime(), on->offEvent());
            }
            const QHash<NoteOnEvent *, int> held = shortenByChannel.value(c);
            for (auto h = held.constBegin(); h != held.constEnd(); ++h)
                // with its own undo item: the channel snapshot restores the map, the
                // item the note-off's tick (as TrackImport does)
                if (h.key()->offEvent()) h.key()->offEvent()->setMidiTime(h.value(), true);
            for (const PlannedAdd &a : plannedAdds) {
                if (a.channel != c) continue;
                const Lacking &l = lacking[a.lacking];
                channel->insertNote(qBound(0, l.note.pitch, 127), a.tick, a.endTick,
                                    TranscribeMidi::velocityFor(l.note.votes, velocity), l.home.track, /*toProtocol=*/false);
            }
            channel->protocol(before, channel);
        }
        file->protocol()->endAction();
        qCInfo(generatorLog) << "check against the recording:" << removed << "removed," << added << "added,"
                             << shortened << "held notes ended at an added one";
    }
    if (options.removeHeardByFewerThan > 0) r[QStringLiteral("removed")] = removed;
    if (options.addHeardByAtLeast > 0) {
        r[QStringLiteral("added")] = added;
        if (notPlaced > 0) r[QStringLiteral("notAddedNoTrackForTheirInstrument")] = notPlaced;
        if (notAddedSamePitch > 0) r[QStringLiteral("notAddedSamePitchStartsThere")] = notAddedSamePitch;
        if (shortened > 0) r[QStringLiteral("heldNotesEndedAtAnAddedOne")] = shortened;
    }
    if (wantsEdit && !mayEdit) {
        // Two wordings of one reason (I18N-106): the answer names the tool's
        // parameters for the AI, the check dialog's person gets the reason
        // without them, translated.
        QString why;
        UiText forPerson;
        if (unclearOffset) {
            why = QStringLiteral("Nothing was changed: the document has no marker of its shift against the recording, "
                                 "and the shift that fits best (%1 s) fits hardly better than another one - music that "
                                 "repeats every beat or bar does that. Give documentLaterBySeconds.")
                      .arg(roundTo(unclearBest, 0.01));
            forPerson = UiText::translate("TranscribeCheck", "Nothing was changed: the document has no marker of its shift against the "
                                          "recording, and the shift that fits best (%1 s) fits hardly better than "
                                          "another one - music that repeats every beat or bar does that.")
                            .arg(roundTo(unclearBest, 0.01));
        } else if (judgedAll == 0) {
            why = QStringLiteral("Nothing was changed: none of the document's notes is of an instrument every reading "
                                 "could write (readingsLimitedTo), so nothing tells whether it lines up with the "
                                 "recording.");
            forPerson = UiText::translate("TranscribeCheck", "Nothing was changed: none of the document's notes is of an instrument "
                                          "every reading could write, so nothing tells whether it lines up with the "
                                          "recording.");
        } else {
            why = QStringLiteral("Nothing was changed: %1 of this document's %2 notes are in no reading, so it is not a "
                                 "transcription of this recording as it stands (the wrong document is bound, or it does "
                                 "not line up).")
                      .arg(unheardInAll)
                      .arg(judgedAll);
            forPerson = UiText::translate("TranscribeCheck", "Nothing was changed: %1 of this document's %2 notes are in no reading, "
                                          "so it is not a transcription of this recording as it stands (the wrong "
                                          "document, or it does not line up).")
                            .arg(unheardInAll)
                            .arg(judgedAll);
        }
        if (shown) *shown = forPerson;
        r[QStringLiteral("notEdited")] = why;
        qCInfo(generatorLog).noquote() << "check against the recording: edits refused -" << why;
    }

    QJsonArray hints;
    if (readingCount == 1) {
        hints.append(QStringLiteral("One reading only: it misses about half of what is played, so \"no reading has it\" "
                                    "means little. Compare again with readings = 3."));
    }
    if (notJudged > 0) {
        hints.append(QStringLiteral("%1 note(s) in scope are of instruments not every reading was allowed to write "
                                    "(the readings were limited to readingsLimitedTo - drums too, unless listed): they "
                                    "are left out of the counts and never removed. To check them, transcribe again "
                                    "without an instrument list, or with them listed.")
                         .arg(notJudged));
    }
    if (unclearOffset) {
        hints.append(QStringLiteral("The document's shift against the recording is unclear: %1 s fits best, but another "
                                    "shift fits nearly as well, so the numbers above use none. Give "
                                    "documentLaterBySeconds if you know it.")
                         .arg(roundTo(unclearBest, 0.01)));
    }
    if (judgedAll > 0 && (!linesUp || (inScope - notJudged >= 20 && byReadings[0] * 10 > (inScope - notJudged) * 6))) {
        hints.append(QStringLiteral("Most notes are in no reading. Is this the right document (documentName)? After "
                                    "transcribe_audio the new tab must be bound first (MidiPilot: switch_document; MCP: "
                                    "get_editor_state). Otherwise the "
                                    "document does not line up with this recording (another tempo, a shift, or an "
                                    "arrangement in other octaves): try anyOctave, a larger toleranceMs or "
                                    "documentLaterBySeconds before trusting this."));
    }
    if (snapped) {
        hints.append(QStringLiteral("The transcription was snapped to a grid (snappedTranscription): a note on it may be "
                                    "up to half a step from where it was heard, so it is compared with that much more "
                                    "tolerance, and notes added are snapped the same way."));
    }
    if (notAddedSamePitch > 0) {
        hints.append(QStringLiteral("%1 missing note(s) were not added: a note of that pitch already starts there on "
                                    "the track's channel (notAddedSamePitchStartsThere).")
                         .arg(notAddedSamePitch));
    }
    if (removed + added > 0) {
        hints.append(QStringLiteral("The edit is one undo step. The numbers above describe the document before it - "
                                    "compare again to see where it stands now."));
    } else {
        hints.append(QStringLiteral("A note no reading has is probably not in the recording - but a reading misses "
                                    "notes too: keep one that the harmony, the rhythm or a repeat of the passage "
                                    "asks for. A missing note several readings heard is probably played."));
    }
    r[QStringLiteral("hints")] = hints;
    return r;
}

} // namespace TranscribeCheck
