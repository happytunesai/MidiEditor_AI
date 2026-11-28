// Unit tests for MidiDiff — pure JSON-in/JSON-out diff algorithm.
//
// MidiDiff has no dependencies on MidiFile, MidiChannel or any other
// project source beyond Qt's JSON / container types, so the test
// executable links only the single .cpp.
//
// Run from a build configured with -DBUILD_TESTING=ON:
//     ctest --test-dir build -V -R MidiDiff
// or directly:
//     build/tests/test_midi_diff.exe

#include "MidiDiff.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QtTest/QtTest>

class TestMidiDiff : public QObject {
    Q_OBJECT

private slots:
    // Identity tuples
    void identity_noteIncludesPitch();
    void identity_ccIncludesController();
    void identity_pitchBendIsTickAndChannel();
    void identity_unknownTypeReturnsEmpty();

    // Equality (id field ignored)
    void equality_idFieldIsIgnored();
    void equality_velocityChangeMakesUnequal();

    // Diff: empty / no changes
    void diff_identicalSnapshotsProduceNoHunks();
    void diff_emptyParentMakesEverythingAdded();
    void diff_emptyCurrentMakesEverythingRemoved();

    // Diff: single change types
    void diff_oneNoteAdded();
    void diff_oneNoteRemoved();
    void diff_oneNoteModifiedByVelocity();

    // Hunk grouping
    void grouping_eventsOnDifferentChannelsProduceSeparateHunks();
    void grouping_eventsOnDifferentTracksProduceSeparateHunks();
    void grouping_eventsCloseInTimeStayInOneHunk();
    void grouping_eventsAcrossLargeGapSplitIntoSeparateHunks();

    // Scope content
    void scope_includesMeasureNumbersFromTicksPerQuarter();
    void scope_tickRangeMatchesEarliestAndLatestChange();

    // Live-sync baseline (advanceBaseline)
    void baseline_localEditsSurviveAnIncomingApply();
    void baseline_unchangedWhenTheApplyChangedNothing();
    void baseline_sameNoteConflictEndsWithNothingToSend();
    void baseline_peerRemovalOfAnEventAlreadyGoneLocally();
    void baseline_displayLabelsDoNotBlockAMatch();

private:
    // Events (added + removed + modified) over all hunks.
    static int changeCount(const QJsonArray &hunks) {
        int n = 0;
        for (const QJsonValue &v : hunks) {
            const QJsonObject h = v.toObject();
            n += h.value(QStringLiteral("added")).toArray().size()
               + h.value(QStringLiteral("removed")).toArray().size()
               + h.value(QStringLiteral("modified")).toArray().size();
        }
        return n;
    }

    static QJsonObject hunkWith(const QJsonArray &removed, const QJsonArray &added,
                                const QJsonArray &modified = QJsonArray()) {
        QJsonObject h;
        h.insert(QStringLiteral("removed"), removed);
        h.insert(QStringLiteral("added"), added);
        h.insert(QStringLiteral("modified"), modified);
        return h;
    }

    static QJsonObject modifiedPair(const QJsonObject &before, const QJsonObject &after) {
        QJsonObject pair;
        pair.insert(QStringLiteral("before"), before);
        pair.insert(QStringLiteral("after"), after);
        return pair;
    }

    static QJsonObject makeNote(int channel, int track, int tick, int note,
                                int velocity = 80, int duration = 240) {
        QJsonObject o;
        o.insert(QStringLiteral("type"), QStringLiteral("note"));
        o.insert(QStringLiteral("channel"), channel);
        o.insert(QStringLiteral("track"), track);
        o.insert(QStringLiteral("tick"), tick);
        o.insert(QStringLiteral("note"), note);
        o.insert(QStringLiteral("velocity"), velocity);
        o.insert(QStringLiteral("duration"), duration);
        return o;
    }

    static QJsonObject makeCc(int channel, int track, int tick, int control, int value) {
        QJsonObject o;
        o.insert(QStringLiteral("type"), QStringLiteral("cc"));
        o.insert(QStringLiteral("channel"), channel);
        o.insert(QStringLiteral("track"), track);
        o.insert(QStringLiteral("tick"), tick);
        o.insert(QStringLiteral("control"), control);
        o.insert(QStringLiteral("value"), value);
        return o;
    }
};

// ---------------------------------------------------------------------
// Identity tuples
// ---------------------------------------------------------------------
void TestMidiDiff::identity_noteIncludesPitch() {
    QJsonObject n1 = makeNote(0, 1, 100, 60);
    QJsonObject n2 = makeNote(0, 1, 100, 61);
    QVERIFY(MidiDiff::identityKey(n1) != MidiDiff::identityKey(n2));
}

void TestMidiDiff::identity_ccIncludesController() {
    QJsonObject c1 = makeCc(0, 1, 100, 7, 80);
    QJsonObject c2 = makeCc(0, 1, 100, 11, 80);
    QVERIFY(MidiDiff::identityKey(c1) != MidiDiff::identityKey(c2));
}

void TestMidiDiff::identity_pitchBendIsTickAndChannel() {
    QJsonObject pb;
    pb.insert(QStringLiteral("type"), QStringLiteral("pitch_bend"));
    pb.insert(QStringLiteral("channel"), 2);
    pb.insert(QStringLiteral("track"), 3);
    pb.insert(QStringLiteral("tick"), 480);
    pb.insert(QStringLiteral("value"), 8000);
    QString key = MidiDiff::identityKey(pb);
    QVERIFY(!key.isEmpty());
    QVERIFY(key.contains(QStringLiteral("|2|3|480")));
}

void TestMidiDiff::identity_unknownTypeReturnsEmpty() {
    QJsonObject o;
    o.insert(QStringLiteral("type"), QStringLiteral("sysex"));
    QVERIFY(MidiDiff::identityKey(o).isEmpty());
}

// ---------------------------------------------------------------------
// Equality
// ---------------------------------------------------------------------
void TestMidiDiff::equality_idFieldIsIgnored() {
    QJsonObject a = makeNote(0, 1, 100, 60);
    QJsonObject b = makeNote(0, 1, 100, 60);
    a.insert(QStringLiteral("id"), 0);
    b.insert(QStringLiteral("id"), 999);
    QVERIFY(MidiDiff::eventsEqual(a, b));
}

void TestMidiDiff::equality_velocityChangeMakesUnequal() {
    QJsonObject a = makeNote(0, 1, 100, 60, 60);
    QJsonObject b = makeNote(0, 1, 100, 60, 100);
    QVERIFY(!MidiDiff::eventsEqual(a, b));
}

// ---------------------------------------------------------------------
// Diff: empty / no changes
// ---------------------------------------------------------------------
void TestMidiDiff::diff_identicalSnapshotsProduceNoHunks() {
    QJsonArray snap;
    snap.append(makeNote(0, 1, 0, 60));
    snap.append(makeNote(0, 1, 240, 64));
    QCOMPARE(MidiDiff::compute(snap, snap, 480).size(), 0);
}

void TestMidiDiff::diff_emptyParentMakesEverythingAdded() {
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60));
    current.append(makeNote(0, 1, 240, 64));
    QJsonArray hunks = MidiDiff::compute(QJsonArray(), current, 480);
    QCOMPARE(hunks.size(), 1);
    QJsonObject h = hunks.at(0).toObject();
    QCOMPARE(h.value(QStringLiteral("added")).toArray().size(), 2);
    QCOMPARE(h.value(QStringLiteral("removed")).toArray().size(), 0);
    QCOMPARE(h.value(QStringLiteral("modified")).toArray().size(), 0);
}

void TestMidiDiff::diff_emptyCurrentMakesEverythingRemoved() {
    QJsonArray parent;
    parent.append(makeNote(0, 1, 0, 60));
    QJsonArray hunks = MidiDiff::compute(parent, QJsonArray(), 480);
    QCOMPARE(hunks.size(), 1);
    QJsonObject h = hunks.at(0).toObject();
    QCOMPARE(h.value(QStringLiteral("removed")).toArray().size(), 1);
    QCOMPARE(h.value(QStringLiteral("added")).toArray().size(), 0);
}

// ---------------------------------------------------------------------
// Diff: single change types
// ---------------------------------------------------------------------
void TestMidiDiff::diff_oneNoteAdded() {
    QJsonArray parent;
    parent.append(makeNote(0, 1, 0, 60));
    QJsonArray current = parent;
    current.append(makeNote(0, 1, 240, 64));
    QJsonArray hunks = MidiDiff::compute(parent, current, 480);
    QCOMPARE(hunks.size(), 1);
    QJsonObject h = hunks.at(0).toObject();
    QCOMPARE(h.value(QStringLiteral("added")).toArray().size(), 1);
    QCOMPARE(h.value(QStringLiteral("removed")).toArray().size(), 0);
}

void TestMidiDiff::diff_oneNoteRemoved() {
    QJsonArray parent;
    parent.append(makeNote(0, 1, 0, 60));
    parent.append(makeNote(0, 1, 240, 64));
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60));
    QJsonArray hunks = MidiDiff::compute(parent, current, 480);
    QCOMPARE(hunks.size(), 1);
    QJsonObject h = hunks.at(0).toObject();
    QCOMPARE(h.value(QStringLiteral("removed")).toArray().size(), 1);
    QCOMPARE(h.value(QStringLiteral("added")).toArray().size(), 0);
}

void TestMidiDiff::diff_oneNoteModifiedByVelocity() {
    QJsonArray parent;
    parent.append(makeNote(0, 1, 0, 60, 60));
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60, 100));
    QJsonArray hunks = MidiDiff::compute(parent, current, 480);
    QCOMPARE(hunks.size(), 1);
    QJsonObject h = hunks.at(0).toObject();
    QCOMPARE(h.value(QStringLiteral("modified")).toArray().size(), 1);
    QCOMPARE(h.value(QStringLiteral("added")).toArray().size(), 0);
    QCOMPARE(h.value(QStringLiteral("removed")).toArray().size(), 0);
    // The modified entry carries before+after:
    QJsonObject m = h.value(QStringLiteral("modified")).toArray().at(0).toObject();
    QCOMPARE(m.value(QStringLiteral("before")).toObject().value(QStringLiteral("velocity")).toInt(), 60);
    QCOMPARE(m.value(QStringLiteral("after")).toObject().value(QStringLiteral("velocity")).toInt(), 100);
}

// ---------------------------------------------------------------------
// Hunk grouping
// ---------------------------------------------------------------------
void TestMidiDiff::grouping_eventsOnDifferentChannelsProduceSeparateHunks() {
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60));
    current.append(makeNote(1, 1, 0, 60));
    QJsonArray hunks = MidiDiff::compute(QJsonArray(), current, 480);
    QCOMPARE(hunks.size(), 2);
}

void TestMidiDiff::grouping_eventsOnDifferentTracksProduceSeparateHunks() {
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60));
    current.append(makeNote(0, 2, 0, 60));
    QJsonArray hunks = MidiDiff::compute(QJsonArray(), current, 480);
    QCOMPARE(hunks.size(), 2);
}

void TestMidiDiff::grouping_eventsCloseInTimeStayInOneHunk() {
    // Two notes on (ch 0, trk 1) within ~1 measure of 4/4 at PPQ=480 → one hunk.
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60));
    current.append(makeNote(0, 1, 480, 64));   // 1 quarter later
    current.append(makeNote(0, 1, 1920, 67));  // 4 quarters later (one full measure)
    QJsonArray hunks = MidiDiff::compute(QJsonArray(), current, 480);
    QCOMPARE(hunks.size(), 1);
}

void TestMidiDiff::grouping_eventsAcrossLargeGapSplitIntoSeparateHunks() {
    // gap of > 4 measures (= 16 quarters at PPQ 480 = 7680 ticks) → split.
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60));
    current.append(makeNote(0, 1, 8000, 60));  // 16+ quarters away
    QJsonArray hunks = MidiDiff::compute(QJsonArray(), current, 480);
    QCOMPARE(hunks.size(), 2);
}

// ---------------------------------------------------------------------
// Scope content
// ---------------------------------------------------------------------
void TestMidiDiff::scope_includesMeasureNumbersFromTicksPerQuarter() {
    // PPQ=480, 4/4 → 1920 ticks per measure.
    // Tick 1920 = start of measure 1 (zero-indexed); tick 0 = measure 0.
    QJsonArray current;
    current.append(makeNote(0, 1, 0, 60));
    QJsonArray hunks = MidiDiff::compute(QJsonArray(), current, 480);
    QJsonObject scope = hunks.at(0).toObject().value(QStringLiteral("scope")).toObject();
    QCOMPARE(scope.value(QStringLiteral("measureStart")).toInt(), 0);
    QCOMPARE(scope.value(QStringLiteral("measureEnd")).toInt(), 0);

    QJsonArray laterCurrent;
    laterCurrent.append(makeNote(0, 1, 1920, 60));   // measure 1
    laterCurrent.append(makeNote(0, 1, 1920 * 2, 60));  // measure 2
    QJsonArray laterHunks = MidiDiff::compute(QJsonArray(), laterCurrent, 480);
    QJsonObject laterScope = laterHunks.at(0).toObject().value(QStringLiteral("scope")).toObject();
    QCOMPARE(laterScope.value(QStringLiteral("measureStart")).toInt(), 1);
    QCOMPARE(laterScope.value(QStringLiteral("measureEnd")).toInt(), 2);
}

void TestMidiDiff::scope_tickRangeMatchesEarliestAndLatestChange() {
    QJsonArray current;
    current.append(makeNote(0, 1, 200, 60));
    current.append(makeNote(0, 1, 800, 64));
    current.append(makeNote(0, 1, 500, 62));
    QJsonArray hunks = MidiDiff::compute(QJsonArray(), current, 480);
    QCOMPARE(hunks.size(), 1);
    QJsonObject scope = hunks.at(0).toObject().value(QStringLiteral("scope")).toObject();
    QCOMPARE(scope.value(QStringLiteral("tickStart")).toInt(), 200);
    QCOMPARE(scope.value(QStringLiteral("tickEnd")).toInt(), 800);
}

// ---------------------------------------------------------------------
// Live-sync baseline (advanceBaseline)
// ---------------------------------------------------------------------

// A live session sends compute(baseline, document). A peer's frame applied
// between two sync ticks must not swallow the local edits made since the
// last tick: they are still what the next tick has to send.
void TestMidiDiff::baseline_localEditsSurviveAnIncomingApply() {
    QJsonArray baseline;
    baseline.append(makeNote(0, 1, 0, 60, 80));
    baseline.append(makeNote(0, 1, 480, 62));

    // Local edits, not sent yet: a new note and a velocity change.
    QJsonArray before;
    before.append(makeNote(0, 1, 0, 60, 50));
    before.append(makeNote(0, 1, 480, 62));
    before.append(makeNote(0, 1, 960, 64));

    // The peer's frame: removes 62, adds 67.
    QJsonArray peerHunks;
    peerHunks.append(hunkWith(QJsonArray{makeNote(0, 1, 480, 62)},
                              QJsonArray{makeNote(0, 1, 1440, 67)}));
    QJsonArray after;
    after.append(makeNote(0, 1, 0, 60, 50));
    after.append(makeNote(0, 1, 960, 64));
    after.append(makeNote(0, 1, 1440, 67));

    const QJsonArray advanced = MidiDiff::advanceBaseline(baseline, before, after, peerHunks, 480);
    const QJsonArray toSend = MidiDiff::compute(advanced, after, 480);
    QCOMPARE(changeCount(toSend), 2);
    QCOMPARE(toSend.size(), 1);
    const QJsonObject h = toSend.at(0).toObject();
    QCOMPARE(h.value(QStringLiteral("removed")).toArray().size(), 0);
    const QJsonArray added = h.value(QStringLiteral("added")).toArray();
    QCOMPARE(added.size(), 1);
    QCOMPARE(added.at(0).toObject().value(QStringLiteral("note")).toInt(), 64);
    const QJsonArray modified = h.value(QStringLiteral("modified")).toArray();
    QCOMPARE(modified.size(), 1);
    const QJsonObject pair = modified.at(0).toObject();
    QCOMPARE(pair.value(QStringLiteral("before")).toObject()
                 .value(QStringLiteral("velocity")).toInt(), 80);
    QCOMPARE(pair.value(QStringLiteral("after")).toObject()
                 .value(QStringLiteral("velocity")).toInt(), 50);

    // Taking the baseline from the document instead (the old behaviour)
    // leaves nothing to send - the two local edits would be lost.
    QVERIFY(MidiDiff::compute(after, after, 480).isEmpty());
}

void TestMidiDiff::baseline_unchangedWhenTheApplyChangedNothing() {
    QJsonArray baseline;
    baseline.append(makeNote(0, 1, 0, 60));
    QJsonArray doc;
    doc.append(makeNote(0, 1, 0, 60));
    doc.append(makeNote(0, 1, 480, 64));  // local, not sent yet
    // The peer removes an event nobody has: the apply skips it.
    QJsonArray peerHunks;
    peerHunks.append(hunkWith(QJsonArray{makeNote(0, 1, 2000, 70)}, QJsonArray()));

    const QJsonArray advanced = MidiDiff::advanceBaseline(baseline, doc, doc, peerHunks, 480);
    QVERIFY(advanced == baseline);
    QCOMPARE(changeCount(MidiDiff::compute(advanced, doc, 480)), 1);
}

// Both sides changed the same note within one sync interval. PrApply
// replaces the local version with the peer's (identity fallback); the
// baseline must then hold the peer's version, so nothing goes back out -
// a "remove the old velocity" hunk would delete the peer's note.
void TestMidiDiff::baseline_sameNoteConflictEndsWithNothingToSend() {
    QJsonArray baseline;
    baseline.append(makeNote(0, 1, 0, 60, 100));
    QJsonArray before;
    before.append(makeNote(0, 1, 0, 60, 80));    // local edit, not sent
    QJsonArray peerHunks;
    peerHunks.append(hunkWith(QJsonArray(), QJsonArray(),
                              QJsonArray{modifiedPair(makeNote(0, 1, 0, 60, 100),
                                                      makeNote(0, 1, 0, 60, 120))}));
    QJsonArray after;
    after.append(makeNote(0, 1, 0, 60, 120));

    const QJsonArray advanced = MidiDiff::advanceBaseline(baseline, before, after, peerHunks, 480);
    QVERIFY(MidiDiff::compute(advanced, after, 480).isEmpty());
}

void TestMidiDiff::baseline_peerRemovalOfAnEventAlreadyGoneLocally() {
    QJsonArray baseline;
    baseline.append(makeNote(0, 1, 0, 60));
    baseline.append(makeNote(0, 1, 480, 62));
    QJsonArray doc;
    doc.append(makeNote(0, 1, 480, 62));          // 60 deleted locally, not sent

    // The peer deleted 60 as well: the apply finds nothing, the peers no
    // longer have it - nothing left to send.
    QJsonArray peerRemoves60;
    peerRemoves60.append(hunkWith(QJsonArray{makeNote(0, 1, 0, 60)}, QJsonArray()));
    QJsonArray advanced = MidiDiff::advanceBaseline(baseline, doc, doc, peerRemoves60, 480);
    QCOMPARE(advanced.size(), 1);
    QVERIFY(MidiDiff::compute(advanced, doc, 480).isEmpty());

    // The peer did something else: the local deletion is still to be sent.
    QJsonArray peerAdds64;
    peerAdds64.append(hunkWith(QJsonArray(), QJsonArray{makeNote(0, 1, 960, 64)}));
    QJsonArray after = doc;
    after.append(makeNote(0, 1, 960, 64));
    advanced = MidiDiff::advanceBaseline(baseline, doc, after, peerAdds64, 480);
    const QJsonArray toSend = MidiDiff::compute(advanced, after, 480);
    QCOMPARE(changeCount(toSend), 1);
    const QJsonArray removed = toSend.at(0).toObject().value(QStringLiteral("removed")).toArray();
    QCOMPARE(removed.size(), 1);
    QCOMPARE(removed.at(0).toObject().value(QStringLiteral("note")).toInt(), 60);
}

// The serializer adds labels from each user's own instrument definitions;
// a peer's copy of an event must still match ours.
void TestMidiDiff::baseline_displayLabelsDoNotBlockAMatch() {
    auto program = [](const QString &label) {
        QJsonObject o;
        o.insert(QStringLiteral("type"), QStringLiteral("program_change"));
        o.insert(QStringLiteral("channel"), 0);
        o.insert(QStringLiteral("track"), 1);
        o.insert(QStringLiteral("tick"), 0);
        o.insert(QStringLiteral("program"), 5);
        o.insert(QStringLiteral("programName"), label);
        return o;
    };
    QJsonArray baseline;
    baseline.append(program(QStringLiteral("Electric Piano 2")));
    const QJsonArray doc;                         // deleted locally, not sent
    QJsonArray peerHunks;
    peerHunks.append(hunkWith(QJsonArray{program(QStringLiteral("E.Piano 2"))}, QJsonArray()));

    const QJsonArray advanced = MidiDiff::advanceBaseline(baseline, doc, doc, peerHunks, 480);
    QVERIFY(advanced.isEmpty());
}

QTEST_APPLESS_MAIN(TestMidiDiff)
#include "test_midi_diff.moc"
