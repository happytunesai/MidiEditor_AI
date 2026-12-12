#include "FfxivPlayabilityValidator.h"

#include "FFXIVChannelFixer.h"
#include "../UiTextJoin.h"
#include "../midi/GmNames.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../midi/MidiChannel.h"
#include "../MidiEvent/ControlChangeEvent.h"
#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/OnEvent.h"
#include "../MidiEvent/PitchBendEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/SysExEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"

#include <QHash>
#include <QLocale>
#include <QMap>
#include <QPair>
#include <QSet>
#include <QStringList>

#include <climits>

namespace {

QString noteName(int note) {
    static const char *names[] = {"C", "C#", "D", "D#", "E", "F",
                                  "F#", "G", "G#", "A", "A#", "B"};
    return QStringLiteral("%1%2").arg(QLatin1String(names[note % 12]))
                                 .arg(note / 12 - 1);
}

/** Thousands separators for a headless string: QLocale::c() omits the group
 *  separator by default, and "12871 events" reads like a serial number. */
QString groupedNumber(int n) {
    QLocale locale = QLocale::c();
    locale.setNumberOptions(locale.numberOptions() & ~QLocale::OmitGroupSeparator);
    return locale.toString(n);
}

/** What the tempo map LOOKS like, in the words the finding uses. Two facts,
 *  because together they say where the events came from: the DIRECTION (a
 *  one-way ramp is a DAW export artefact, anything else is automation) and
 *  how many DISTINCT tempos there actually are - a ramp exported as thousands
 *  of events usually holds a few dozen values, and seeing "1,201 events, 30
 *  distinct tempos" is what makes the redundancy obvious. */
UiText tempoMapShape(const QList<int> &bpmInOrder) {
    int ups = 0;
    int downs = 0;
    QSet<int> distinct;
    for (int i = 0; i < bpmInOrder.size(); ++i) {
        distinct.insert(bpmInOrder.at(i));
        if (i == 0) continue;
        const int delta = bpmInOrder.at(i) - bpmInOrder.at(i - 1);
        if (delta > 0) ++ups;
        else if (delta < 0) ++downs;
    }
    const int moves = ups + downs;
    if (moves == 0) {
        return UiText::translate("FfxivPlayabilityValidator", "one tempo, repeated over and over");
    }
    UiText direction;
    const int dominant = qMax(ups, downs);
    if (dominant * 5 >= moves * 4) {
        direction = ups >= downs
            ? UiText::translate("FfxivPlayabilityValidator", "continuous ramp up")
            : UiText::translate("FfxivPlayabilityValidator", "continuous ramp down");
    } else {
        direction = UiText::translate("FfxivPlayabilityValidator", "dense automation");
    }
    return UiText::translate("FfxivPlayabilityValidator", "%1, %2 distinct tempos")
        .arg(direction).arg(int(distinct.size()));
}

} // namespace

int FfxivPlayabilityReport::countOf(FfxivPlayabilityIssue::Type t) const {
    int n = 0;
    for (const FfxivPlayabilityIssue &i : issues) {
        if (i.type == t) ++n;
    }
    return n;
}

QList<MidiEvent *> FfxivPlayabilityReport::offendingNotes() const {
    QSet<MidiEvent *> seen;
    QList<MidiEvent *> out;
    for (const FfxivPlayabilityIssue &i : issues) {
        for (MidiEvent *ev : i.events) {
            if (ev && !seen.contains(ev)) {
                seen.insert(ev);
                out.append(ev);
            }
        }
    }
    return out;
}

QList<MidiEvent *> ffxivCollisionSurplus(
    const QList<FfxivPlayabilityIssue> &issues, const QList<int> &indices) {
    // Survivor per collision group: highest pitch (the melody rule Auto-Fit
    // documents), among equal pitches the louder note, among equally loud
    // ones the longer note. A note may survive
    // one issue and be a victim of another (C+C+E: the chord keeps E, the
    // duplicate pair contributes both Cs) - the victim UNION handles that
    // correctly.
    QList<MidiEvent *> victims;
    QSet<MidiEvent *> seen;
    for (int idx : indices) {
        if (idx < 0 || idx >= issues.size()) continue;
        const FfxivPlayabilityIssue &i = issues.at(idx);
        if (i.type != FfxivPlayabilityIssue::Type::Overlap
            && i.type != FfxivPlayabilityIssue::Type::DuplicateNote)
            continue;
        NoteOnEvent *survivor = nullptr;
        auto length = [](NoteOnEvent *on) {
            return on->offEvent() ? on->offEvent()->midiTime() - on->midiTime() : 0;
        };
        for (MidiEvent *ev : i.events) {
            auto *on = dynamic_cast<NoteOnEvent *>(ev);
            if (!on) continue;
            if (!survivor || on->note() > survivor->note()
                || (on->note() == survivor->note()
                    && (on->velocity() > survivor->velocity()
                        || (on->velocity() == survivor->velocity()
                            && length(on) > length(survivor))))) {
                survivor = on;
            }
        }
        for (MidiEvent *ev : i.events) {
            if (ev && ev != survivor && !seen.contains(ev)) {
                seen.insert(ev);
                victims.append(ev);
            }
        }
    }
    return victims;
}

void ffxivRemoveNotes(MidiFile *file, const QList<MidiEvent *> &notes) {
    if (!file) return;
    QMap<int, QList<MidiEvent *>> byChannel;
    for (MidiEvent *ev : notes) {
        if (ev) byChannel[ev->channel()].append(ev);
    }
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        MidiChannel *channel = file->channel(it.key());
        if (!channel) continue;
        ProtocolEntry *toCopy = channel->copy();
        for (MidiEvent *ev : it.value()) {
            channel->eventMap()->remove(ev->midiTime(), ev);
            if (OnEvent *on = dynamic_cast<OnEvent *>(ev)) {
                if (on->offEvent()) {
                    channel->eventMap()->remove(on->offEvent()->midiTime(), on->offEvent());
                }
            }
        }
        channel->protocol(toCopy, channel);
    }
}

FfxivPlayabilityReport FfxivPlayabilityValidator::validate(
    MidiFile *file, const FfxivPlayabilityChecks &checks) {
    FfxivPlayabilityReport report;
    if (!file) {
        report.error = UiText::translate("FfxivPlayabilityValidator", "No file loaded.");
        return report;
    }
    report.ok = true;

    const int trackCount = file->numTracks();
    report.checkedTracks = trackCount;
    // The editor-only findings speak to FFXIV files: a plain GM file has a
    // use for its controllers and SysEx.
    bool anyInstrumentWithNotes = false;

    for (int t = 0; t < trackCount; ++t) {
        MidiTrack *track = file->track(t);
        if (!track) continue;
        const QString name = track->name();
        const QString baseName = FFXIVChannelFixer::stripSuffix(name);
        const bool isInstrument = FFXIVChannelFixer::programNumber(baseName) >= 0;

        const bool trackIsGuitar = FFXIVChannelFixer::isGuitar(baseName);

        // Collect this track's notes (with their channel - guitars spread
        // over several channels for variant switches).
        struct NoteInfo {
            int tick;
            int note;
            int channel;
            NoteOnEvent *ev;
        };
        QList<NoteInfo> notes;

        for (int ch = 0; ch < 16; ++ch) {
            MidiChannel *channel = file->channel(ch);
            if (!channel) continue;
            QMultiMap<int, MidiEvent *> *map = channel->eventMap();
            for (auto it = map->begin(); it != map->end(); ++it) {
                MidiEvent *ev = it.value();
                if (!ev || ev->track() != track) continue;
                if (auto *noteOn = dynamic_cast<NoteOnEvent *>(ev)) {
                    notes.append({noteOn->midiTime(), noteOn->note(), ch, noteOn});
                }
            }
        }
        report.checkedNotes += notes.size();
        if (isInstrument && !notes.isEmpty()) anyInstrumentWithNotes = true;

        // Track-name check, only for tracks that HAVE notes: a silent track
        // occupies no performer, so its name is irrelevant to playability -
        // without this rule every file's "Tempo Track" (the app's own
        // default) would be flagged and the report would cry wolf on every
        // check. (Deliberate sharpening over the old AI-tool rule, which
        // flagged any non-empty non-instrument name.)
        if (checks.trackNames && !notes.isEmpty() && !baseName.isEmpty()
            && !isInstrument) {
            FfxivPlayabilityIssue issue;
            issue.type = FfxivPlayabilityIssue::Type::TrackName;
            issue.track = t;
            issue.details = UiText::translate("FfxivPlayabilityValidator",
                "Track name '%1' doesn't match any FFXIV instrument").arg(name);
            report.issues.append(issue);
        }

        // Empty instrument track: named like a performer, but nothing to
        // play. Informational - it wastes one of the eight slots and is
        // usually a leftover from experimenting.
        if (checks.emptyTracks && notes.isEmpty() && isInstrument) {
            FfxivPlayabilityIssue issue;
            issue.type = FfxivPlayabilityIssue::Type::EmptyTrack;
            issue.track = t;
            issue.details = UiText::translate("FfxivPlayabilityValidator",
                "Track '%1' is named like an instrument but has no notes").arg(name);
            report.issues.append(issue);
        }

        // Channel spread - EDITOR playback only (in game the track name
        // selects the instrument): a non-guitar track whose notes sit on
        // several channels plays as several instruments in the editor's
        // SoundFont preview. The channel fixer is the repair. Deliberately
        // NOT a program-change comparison: shared channels and stacked
        // tick-0 PCs made that produce false findings on real octets.
        if (checks.channelSpread && isInstrument && !trackIsGuitar
            && !notes.isEmpty()) {
            QSet<int> usedChannels;
            for (const NoteInfo &n : notes) usedChannels.insert(n.channel);
            if (usedChannels.size() > 1) {
                FfxivPlayabilityIssue issue;
                issue.type = FfxivPlayabilityIssue::Type::ChannelSpread;
                issue.track = t;
                issue.tick = notes.first().tick;
                for (const NoteInfo &n : notes) issue.events.append(n.ev);
                issue.details = UiText::translate("FfxivPlayabilityValidator",
                    "Track '%1' has notes on %n channel(s) - editor playback "
                    "will use different sounds for them (in game the track "
                    "name decides; run the channel fixer to tidy up)", nullptr, int(usedChannels.size()))
                        .arg(name);
                report.issues.append(issue);
            }
        }

        // Range check: C3-C6 = MIDI 48-84.
        if (checks.range) {
            for (const NoteInfo &n : notes) {
                if (n.note < 48 || n.note > 84) {
                    FfxivPlayabilityIssue issue;
                    issue.type = FfxivPlayabilityIssue::Type::OutOfRange;
                    issue.track = t;
                    issue.tick = n.tick;
                    issue.details = UiText::translate("FfxivPlayabilityValidator",
                        "Note %1 (%2) outside C3-C6 (MIDI 48-84) at tick %3")
                            .arg(noteName(n.note)).arg(n.note).arg(n.tick);
                    issue.events.append(n.ev);
                    report.issues.append(issue);
                }
            }
        }

        if (!checks.simultaneousNotes && !checks.stackedDuplicates) {
            continue;
        }

        // Monophony - user-verified in-game rule (2026-07-27): a held note
        // overlapped by later staccato notes is inaudible at speed and
        // nobody fixes it, so hold-overlaps are NOT flagged. What really
        // collides on a monophonic performer are notes STARTING on the same
        // tick. Group note starts by tick (guitars: per channel, because
        // different channels are variant switches and legal):
        //   - one pitch appearing twice in a group -> stacked duplicate
        //     (checks.stackedDuplicates)
        //   - two or more distinct pitches in a group -> simultaneous notes
        //     (checks.simultaneousNotes; a chord the performer cannot play -
        //     one issue per group, not per pair, so a triad counts once)
        // The two are separately switchable because they mean opposite
        // things: chords are often intentional (the game rolls them as a
        // fast arpeggio), a stacked duplicate is almost always a defect.
        // The grouping is shared - it is computed once for both.
        QMap<QPair<int, int>, QList<int>> groups; // (channel|0, tick) -> idx
        for (int i = 0; i < notes.size(); ++i) {
            const int chKey = trackIsGuitar ? notes[i].channel : 0;
            groups[qMakePair(chKey, notes[i].tick)].append(i);
        }
        for (auto it = groups.constBegin(); it != groups.constEnd(); ++it) {
            const QList<int> &idx = it.value();
            if (idx.size() < 2) continue;
            const int tick = it.key().second;

            // Grouping by pitch serves BOTH findings - computed once.
            QMap<int, QList<int>> byPitch;
            for (int i : idx) byPitch[notes[i].note].append(i);

            // Per-pitch duplicate detection inside the group.
            if (checks.stackedDuplicates) {
                for (auto p = byPitch.constBegin(); p != byPitch.constEnd(); ++p) {
                    if (p.value().size() < 2) continue;
                    FfxivPlayabilityIssue issue;
                    issue.type = FfxivPlayabilityIssue::Type::DuplicateNote;
                    issue.track = t;
                    issue.tick = tick;
                    for (int i : p.value()) issue.events.append(notes[i].ev);
                    issue.details = p.value().size() == 2
                        ? UiText::translate("FfxivPlayabilityValidator", "Duplicate %1 stacked on tick %2")
                              .arg(noteName(p.key())).arg(tick)
                        : UiText::translate("FfxivPlayabilityValidator", "%1 x%2 stacked on tick %3")
                              .arg(noteName(p.key())).arg(int(p.value().size())).arg(tick);
                    report.issues.append(issue);
                }
            }

            // Distinct pitches sounding at once.
            if (checks.simultaneousNotes && byPitch.size() >= 2) {
                FfxivPlayabilityIssue issue;
                issue.type = FfxivPlayabilityIssue::Type::Overlap;
                issue.track = t;
                issue.tick = tick;
                QStringList pitchNames;
                for (auto p = byPitch.constBegin(); p != byPitch.constEnd(); ++p)
                    pitchNames.append(noteName(p.key()));
                for (int i : idx) issue.events.append(notes[i].ev);
                issue.details = UiText::translate("FfxivPlayabilityValidator",
                    "%n simultaneous note(s) at tick %1 (%2)", nullptr, int(idx.size()))
                        .arg(tick)
                        .arg(pitchNames.join(QStringLiteral(", ")));
                report.issues.append(issue);
            }
        }
    }

    // Tempo map (Phase 49) - a FILE-level finding, so it carries track -1.
    // MidiBard pays for every event in the file just like the editor does, so
    // a DAW ramp exported as one tempo event every few ticks is an FFXIV
    // problem and not only an editor performance one. Everything about the
    // rule lives in FfxivTempoMapRule so a normal file stays quiet: a
    // hand-written accelerando has a handful of events, this fires on maps
    // whose density is a property of the EXPORT.
    if (checks.tempoMap) {
        QList<int> bpmInOrder;
        MidiChannel *tempoChannel = file->channel(17);
        if (tempoChannel) {
            QMultiMap<int, MidiEvent *> *map = tempoChannel->eventMap();
            for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
                if (auto *tempo = dynamic_cast<TempoChangeEvent *>(it.value())) {
                    bpmInOrder.append(tempo->beatsPerQuarter());
                }
            }
        }
        const int count = bpmInOrder.size();
        // A nominal 4/4 bar: the meter map is irrelevant here (the question is
        // "how crowded is this map", not "which bar are we in"), and reading it
        // would drag the validator into the time-signature walk for nothing.
        const int barTicks = qMax(1, file->ticksPerQuarter() * 4);
        const double bars = qMax(1.0, double(file->endTick()) / barTicks);
        const double perBar = count / bars;
        const bool dense =
            count > FfxivTempoMapRule::kTempoMapAbsoluteLimit
            || (count >= FfxivTempoMapRule::kTempoMapDenseFloor
                && perBar > FfxivTempoMapRule::kTempoMapEventsPerBar);
        if (dense) {
            FfxivPlayabilityIssue issue;
            issue.type = FfxivPlayabilityIssue::Type::TempoMap;
            issue.track = -1;
            issue.tick = 0;
            issue.details = UiText::translate("FfxivPlayabilityValidator",
                "Tempo map: %1 event(s) (%2), about %3 per bar - every one of "
                "them costs time in the editor and in game; Thin Tempo Map "
                "reduces the map while keeping the timing", nullptr, count)
                    .arg(groupedNumber(count))
                    .arg(tempoMapShape(bpmInOrder))
                    .arg(perBar, 'f', perBar < 10 ? 1 : 0);
            report.issues.append(issue);
        }
    }

    if (checks.editorOnlyEvents && anyInstrumentWithNotes) {
        QHash<MidiTrack *, int> trackIndex;
        for (int t = 0; t < trackCount; ++t) trackIndex.insert(file->track(t), t);

        // Events FFXIV ignores and the editor plays - per track, the same
        // predicates Fix X|V Channels removes them by.
        struct Counts {
            int controllers = 0;
            int bankSelects = 0;
            int pitchBends = 0;
            int other = 0;        // key / channel aftertouch
            int sysEx = 0;
            int resets = 0;
            int firstTick = INT_MAX;
        };
        QMap<int, Counts> perTrack;
        for (int ch = 0; ch < 17; ++ch) {
            MidiChannel *channel = file->channel(ch);
            if (!channel) continue;
            QMultiMap<int, MidiEvent *> *map = channel->eventMap();
            for (auto it = map->begin(); it != map->end(); ++it) {
                MidiEvent *ev = it.value();
                const int t = trackIndex.value(ev ? ev->track() : nullptr, -1);
                if (t < 0) continue;
                if (ch == 16) {
                    auto *sx = dynamic_cast<SysExEvent *>(ev);
                    if (!sx) continue;
                    Counts &c = perTrack[t];
                    c.sysEx++;
                    if (FFXIVChannelFixer::isSystemResetSysEx(sx->data())) c.resets++;
                    c.firstTick = qMin(c.firstTick, it.key());
                    continue;
                }
                if (!FFXIVChannelFixer::isEditorOnlyChannelEvent(ev)) continue;
                Counts &c = perTrack[t];
                if (auto *cc = dynamic_cast<ControlChangeEvent *>(ev)) {
                    c.controllers++;
                    if (cc->control() == 0 || cc->control() == 32) c.bankSelects++;
                } else if (dynamic_cast<PitchBendEvent *>(ev)) {
                    c.pitchBends++;
                } else {
                    c.other++;
                }
                c.firstTick = qMin(c.firstTick, it.key());
            }
        }
        // The counted parts of an editor-only finding, each a text with a count
        // of its own ("3 controllers (1 bank select)"), listed with UiTextJoin.
        for (auto it = perTrack.constBegin(); it != perTrack.constEnd(); ++it) {
            const Counts &c = it.value();
            UiText parts;
            if (c.sysEx > 0) {
                parts = UiTextJoin::listed(parts, c.resets > 0
                    ? UiText::translate("FfxivPlayabilityValidator",
                          "%n SysEx (%1 - played from the start, every channel becomes a piano)", "editor-only events of a track", c.sysEx)
                          .arg(UiText::translate("FfxivPlayabilityValidator", "%n GM/GS/XG reset(s)", "editor-only events of a track", c.resets))
                    : UiText::translate("FfxivPlayabilityValidator", "%n SysEx", "editor-only events of a track", c.sysEx));
            }
            if (c.controllers > 0) {
                parts = UiTextJoin::listed(parts, c.bankSelects > 0
                    ? UiText::translate("FfxivPlayabilityValidator", "%n controller(s) (%1)", "editor-only events of a track", c.controllers)
                          .arg(UiText::translate("FfxivPlayabilityValidator", "%n bank select(s)", "editor-only events of a track", c.bankSelects))
                    : UiText::translate("FfxivPlayabilityValidator", "%n controller(s)", "editor-only events of a track", c.controllers));
            }
            if (c.pitchBends > 0)
                parts = UiTextJoin::listed(parts,
                    UiText::translate("FfxivPlayabilityValidator", "%n pitch bend(s)", "editor-only events of a track", c.pitchBends));
            if (c.other > 0)
                parts = UiTextJoin::listed(parts,
                    UiText::translate("FfxivPlayabilityValidator", "%n aftertouch event(s)", "editor-only events of a track", c.other));
            FfxivPlayabilityIssue issue;
            issue.type = FfxivPlayabilityIssue::Type::EditorOnlyEvents;
            issue.track = it.key();
            issue.tick = c.firstTick == INT_MAX ? 0 : c.firstTick;
            issue.details = UiText::translate("FfxivPlayabilityValidator",
                "%1 - FFXIV ignores them, the editor plays them; Fix X|V Channels "
                "removes them").arg(parts);
            report.issues.append(issue);
        }

        // Program changes after tick 0 on a non-guitar channel: the editor
        // switches the sound there, in game the track name stays the
        // instrument. Guitar channels switch on purpose (the variant
        // switches), channel 9 belongs to the drums. Only a change of the
        // program in effect counts - a repeated program plays the same - and
        // only after the channel's first note: a program change up to that
        // note (an export that puts it on the first note) sets the sound the
        // channel starts with, nothing plays under the old one.
        for (int ch = 0; ch < 16; ++ch) {
            if (ch == 9) continue;
            MidiChannel *channel = file->channel(ch);
            if (!channel) continue;
            const int startProgram = channel->progAtTick(0);
            if (startProgram >= 27 && startProgram <= 31) continue;
            QMultiMap<int, MidiEvent *> *map = channel->eventMap();
            bool guitarNotes = false;
            int firstNoteTick = INT_MAX;
            QList<int> pcTicks;
            for (auto it = map->begin(); it != map->end(); ++it) {
                MidiEvent *ev = it.value();
                if (auto *on = dynamic_cast<NoteOnEvent *>(ev)) {
                    if (on->track() && FFXIVChannelFixer::isGuitar(
                            FFXIVChannelFixer::stripSuffix(on->track()->name()))) {
                        guitarNotes = true;
                        break;
                    }
                    firstNoteTick = qMin(firstNoteTick, it.key());
                } else if (dynamic_cast<ProgChangeEvent *>(ev) && it.key() > 0
                           && (pcTicks.isEmpty() || pcTicks.last() != it.key())) {
                    pcTicks.append(it.key());
                }
            }
            if (guitarNotes) continue;
            for (int tick : pcTicks) {
                if (tick <= firstNoteTick) continue;
                const int before = channel->progAtTick(tick - 1);
                const int after = channel->progAtTick(tick);
                if (before == after) continue;
                // Whose sound changes: the first track that plays on the
                // channel from here on, else the program change's own track.
                MidiTrack *owner = nullptr;
                for (auto it = map->lowerBound(tick); it != map->end(); ++it) {
                    if (dynamic_cast<NoteOnEvent *>(it.value())) {
                        owner = it.value()->track();
                        break;
                    }
                }
                if (!owner) {
                    const QList<MidiEvent *> atTick = map->values(tick);
                    for (MidiEvent *ev : atTick) {
                        if (dynamic_cast<ProgChangeEvent *>(ev)) {
                            owner = ev->track();
                            break;
                        }
                    }
                }
                const int t = trackIndex.value(owner, -1);
                FfxivPlayabilityIssue issue;
                issue.type = FfxivPlayabilityIssue::Type::MidSongProgram;
                issue.track = t;
                issue.tick = tick;
                // the GM name: English for the AI, translated in the dialog
                // (an instrument definition's own name stays as written)
                const QString englishName = MidiFile::gmInstrumentNameEnglish(after);
                const UiText programName = englishName == GmNames::instrumentEnglish(after)
                    ? UiText::translate(GmNames::context(), GmNames::instrumentSource(after))
                    : UiText::verbatim(englishName);
                issue.details = UiText::translate("FfxivPlayabilityValidator",
                    "Program change to %1 (%2) at tick %3 on CH%4 - the editor plays "
                    "it from here, in game the track name stays the instrument")
                        .arg(programName).arg(after)
                        .arg(tick).arg(ch);
                report.issues.append(issue);
            }
        }
    }

    return report;
}
