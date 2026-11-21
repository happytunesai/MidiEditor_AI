#include "TranscribeCheck.h"

#include "TranscribeCompare.h"
#include "TranscribeMidi.h"

#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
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

#include <algorithm>
#include <climits>
#include <cmath>

using MuScriptorTokens::Note;

namespace TranscribeCheck {

namespace {

const QLatin1String kMarker("muscriptor:bar_offset=");
const QLatin1String kDelayMarker("muscriptor:onset_delay=");

struct Written {
    NoteOnEvent *on = nullptr;
    int channel = 0;
    int tick = 0;
    int track = 0;
    bool inScope = false;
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
            if (ok && seconds >= 0.0 && seconds <= 600.0) {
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

QJsonObject run(MidiFile *file, const QList<QList<Note>> &readings, const Options &options, const QString &actor) {
    QJsonObject r;
    if (!file) {
        r[QStringLiteral("success")] = false;
        r[QStringLiteral("error")] = QStringLiteral("No document is open.");
        return r;
    }
    if (readings.isEmpty()) {
        r[QStringLiteral("success")] = false;
        r[QStringLiteral("error")] = QStringLiteral("There is no reading of the recording to compare with.");
        return r;
    }
    const int readingCount = int(readings.size());
    const int startTick = options.fromMeasure > 0 ? file->startTickOfMeasure(options.fromMeasure) : 0;
    const int endTick = options.toMeasure > 0 ? file->startTickOfMeasure(options.toMeasure + 1) : INT_MAX;

    // ---- the document's notes ----
    QList<Written> written;
    for (int c = 0; c < 16; ++c) {
        MidiChannel *channel = file->channel(c);
        if (!channel) continue;
        const QMultiMap<int, MidiEvent *> *map = channel->eventMap();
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
            written << w;
        }
    }
    if (written.isEmpty()) {
        r[QStringLiteral("success")] = false;
        r[QStringLiteral("error")] = QStringLiteral("The document has no notes.");
        return r;
    }

    // ---- onto the recording's time ----
    QList<TranscribeCompare::DocumentNote> document;
    document.reserve(written.size());
    for (const Written &w : written)
        document.append({w.channel == 9, w.on->note(), file->msOfTick(w.tick) / 1000.0});
    double offset = 0.0;
    QString offsetFrom = QStringLiteral("none");
    bool marked = false;
    const double markedSeconds = markedOffset(file, &marked);
    if (options.hasOffset) {
        offset = options.offsetSeconds;
        offsetFrom = QStringLiteral("argument");
    } else if (marked) {
        offset = markedSeconds;
        offsetFrom = QStringLiteral("the file's marker");
    } else {
        // nobody says: a shift that explains clearly more of the notes than none
        const TranscribeCompare::Offset likely = TranscribeCompare::likelyOffset(document, readings);
        if (std::abs(likely.seconds) > options.toleranceSeconds / 2.0 && likely.pairs >= 12
            && likely.pairs >= 2 * std::max(1, likely.pairsAtZero)) {
            offset = likely.seconds;
            offsetFrom = QStringLiteral("estimated from the notes");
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
            const QString id = MuScriptorTokens::instrumentIdForProgram(
                c == 9 ? MuScriptorTokens::kDrumProgram : file->channel(c)->progAtTick(firstTick.value(c)), c == 9);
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
        Lacking l;
        l.note = n;
        l.tick = file->tick(int(std::lround(std::max(0.0, n.onset + offset) * 1000.0)));
        // a drum hit as a transcription writes it (a 32nd), not the 10 ms a reading gives it
        l.endTick = n.drum ? l.tick + std::max(1, file->ticksPerQuarter() / 8)
                           : std::max(l.tick + 1, file->tick(int(std::lround(std::max(0.0, n.offset + offset) * 1000.0))));
        if (l.tick < startTick || l.tick >= endTick) continue;
        l.instrument = MuScriptorTokens::instrumentIdForProgram(n.program, n.drum);
        l.home = homes.value(l.instrument);
        if (options.trackIndex >= 0 && (!l.home.track || l.home.track->number() != options.trackIndex)) continue;
        lacking << l;
    }

    // ---- the report ----
    QList<int> byReadings(readingCount + 1, 0);
    QMap<int, QList<int>> perTrack;                 // track -> [notes, none, all]
    QMap<int, QList<int>> perMeasure;               // measure -> [notes, none, missing]
    QList<int> unheard;
    int inScope = 0;
    for (int i = 0; i < written.size(); ++i) {
        const Written &w = written[i];
        if (!w.inScope) continue;
        ++inScope;
        const int votes = qBound(0, compared.heardBy[i], readingCount);
        ++byReadings[votes];
        QList<int> &t = perTrack[w.track];
        if (t.isEmpty()) t = {0, 0, 0};
        ++t[0];
        if (votes == 0) ++t[1];
        if (votes == readingCount) ++t[2];
        int s = 0, e = 0;
        QList<int> &m = perMeasure[file->measure(w.tick, &s, &e)];
        if (m.isEmpty()) m = {0, 0, 0};
        ++m[0];
        if (votes == 0) {
            ++m[1];
            unheard << i;
        }
    }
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

    // most of the document in no reading: not this recording's document (or not lined up)
    int unheardInAll = 0;
    for (int votes : compared.heardBy)
        if (votes == 0) ++unheardInAll;
    const bool linesUp = !(written.size() >= 20 && unheardInAll * 10 > int(written.size()) * 6);

    r[QStringLiteral("success")] = true;
    r[QStringLiteral("documentName")] = file->path().isEmpty() ? QStringLiteral("(untitled)") : QFileInfo(file->path()).fileName();
    r[QStringLiteral("readings")] = readingCount;
    r[QStringLiteral("toleranceMs")] = roundTo(options.toleranceSeconds * 1000.0, 1.0);
    r[QStringLiteral("anyOctave")] = options.anyOctave;
    r[QStringLiteral("documentLaterBySeconds")] = roundTo(offset, 0.001);
    r[QStringLiteral("documentLaterFrom")] = offsetFrom;

    QJsonObject doc;
    doc[QStringLiteral("notes")] = inScope;
    doc[QStringLiteral("heardByAllReadings")] = byReadings[readingCount];
    doc[QStringLiteral("heardByNoReading")] = byReadings[0];
    QJsonObject by;
    for (int v = readingCount; v >= 0; --v) by[QString::number(v)] = byReadings[v];
    doc[QStringLiteral("byReadingsThatHaveThem")] = by;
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
    if (options.removeHeardByFewerThan > 0 && linesUp) {
        const int need = std::min(options.removeHeardByFewerThan, readingCount);
        for (int i = 0; i < written.size(); ++i)
            if (written[i].inScope && compared.heardBy[i] < need) removeByChannel[written[i].channel] << written[i].on;
    }
    QMap<int, QList<int>> addByChannel;   // channel -> indexes into lacking
    int notPlaced = 0;
    if (options.addHeardByAtLeast > 0 && linesUp) {
        for (int i = 0; i < lacking.size(); ++i) {
            if (lacking[i].note.votes < options.addHeardByAtLeast) continue;
            if (!lacking[i].home.track) {
                ++notPlaced;
                continue;
            }
            addByChannel[lacking[i].home.channel] << i;
        }
    }
    int removed = 0, added = 0;
    for (const QList<NoteOnEvent *> &list : removeByChannel) removed += int(list.size());
    for (const QList<int> &list : addByChannel) added += int(list.size());
    if (removed > 0) {
        // notes about to be removed must not stay in a selection
        if (Selection *selection = Selection::forFile(file)) {
            QList<MidiEvent *> kept = selection->selectedEvents();
            const qsizetype before = kept.size();
            for (const QList<NoteOnEvent *> &list : removeByChannel)
                for (NoteOnEvent *on : list) kept.removeAll(on);
            if (kept.size() != before) selection->setSelection(kept);
        }
    }
    if (removed + added > 0) {
        file->protocol()->startNewAction(
            QStringLiteral("%1: Check against the recording - %2 removed, %3 added").arg(actor).arg(removed).arg(added));
        QList<int> channels = removeByChannel.keys();
        for (int c : addByChannel.keys())
            if (!channels.contains(c)) channels << c;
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
            for (int i : addByChannel.value(c)) {
                const Lacking &l = lacking[i];
                channel->insertNote(qBound(0, l.note.pitch, 127), l.tick, l.endTick,
                                    TranscribeMidi::velocityFor(l.note.votes, velocity), l.home.track, /*toProtocol=*/false);
            }
            channel->protocol(before, channel);
        }
        file->protocol()->endAction();
    }
    if (options.removeHeardByFewerThan > 0) r[QStringLiteral("removed")] = removed;
    if (options.addHeardByAtLeast > 0) {
        r[QStringLiteral("added")] = added;
        if (notPlaced > 0) r[QStringLiteral("notAddedNoTrackForTheirInstrument")] = notPlaced;
    }
    if (wantsEdit && !linesUp) {
        r[QStringLiteral("notEdited")] = QStringLiteral(
            "Nothing was changed: %1 of this document's %2 notes are in no reading, so it is not a transcription of "
            "this recording as it stands (the wrong document is bound, or it does not line up).")
                                             .arg(unheardInAll).arg(written.size());
    }

    QJsonArray hints;
    if (readingCount == 1) {
        hints.append(QStringLiteral("One reading only: it misses about half of what is played, so \"no reading has it\" "
                                    "means little. Compare again with readings = 3."));
    }
    if (!linesUp || (inScope >= 20 && byReadings[0] * 10 > inScope * 6)) {
        hints.append(QStringLiteral("Most notes are in no reading. Is this the right document (documentName)? After "
                                    "transcribe_audio the new tab must be bound first (MidiPilot: switch_document; MCP: "
                                    "get_editor_state). Otherwise the "
                                    "document does not line up with this recording (another tempo, a shift, or an "
                                    "arrangement in other octaves): try anyOctave, a larger toleranceMs or "
                                    "documentLaterBySeconds before trusting this."));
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
