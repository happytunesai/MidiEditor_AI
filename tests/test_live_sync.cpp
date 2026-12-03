// Tests for the live-sync engine (src/collab/LanLiveSession) at the seams it
// is built from. LanLiveSession itself is a networked singleton that cannot
// exist twice in one process, so the two-peer cases below replay what it does
// with two real MidiFile documents: a sync tick is MidiDiff::compute(baseline,
// document); an incoming frame is PrApply::apply (silent) followed by
// MidiDiff::advanceBaseline - the same calls handleIncomingHunks makes.
//
// Covered:
//   - a local edit made between two sync ticks survives a peer frame that
//     arrives in between (it used to be absorbed into the baseline and never
//     sent), and a same-note conflict ends with nothing echoed back;
//   - with skipPresent (a returning peer's merge result) PrApply does not
//     insert an addition whose exact event is already there, while stacked
//     identical additions keep their count; live frames stay deltas;
//   - a joining peer gets the live document, unsaved edits included
//     (MidiFile::toSmf), not the file as last saved;
//   - the end-tick rules for a peer's frame (LiveSession::decideRemoteEndTick):
//     a stale length never cuts the file below the last event;
//   - undo step names (Phase 54): only the steps made here label the next
//     frame (LiveSession::actionLabelFor decides on the step's origin, not on
//     its name), the label and the shared history file are English while a
//     translator changes every name the Protocol list shows.
//
// The target compiles the midi core with the same ODR shims as
// test_collab_history_file; QSettings are sandboxed via the AppPaths seam.
//
// Run from a build configured with -DBUILD_TESTING=ON:
//     ctest --test-dir build -V -R LiveSync

#include "LiveSyncRules.h"
#include "MidiDiff.h"
#include "MidiSnapshot.h"
#include "PrApply.h"

#include "CollabService.h"

#include "../src/AppPaths.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/UiText.h"
#include "../src/ai/MidiEventSerializer.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/protocol/Protocol.h"
#include "../src/protocol/ProtocolStep.h"

#include <QFile>
#include <QTranslator>
#include <QJsonArray>
#include <QJsonObject>
#include <QLoggingCategory>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QtTest/QtTest>

#include <functional>

// PrApply logs into the LAN category, which LanDiscovery.cpp defines; this
// target does not build the transport layer.
Q_LOGGING_CATEGORY(lanLog, "midieditor.collab.lan")

// ---- ODR shims (same set as test_collab_history_file): the midi core
// references Appearance colors and the EventWidget singleton, which live in
// GUI TUs this target deliberately does not compile. ----------------------
#include "../src/gui/Appearance.h"
QColor Appearance::borderColor() { return QColor(); }
QColor *Appearance::channelColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}
QColor *Appearance::trackColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}

#include "../src/gui/EventWidget.h"
void EventWidget::setEvents(QList<MidiEvent *>) {}
void EventWidget::reload() {}
QList<MidiEvent *> EventWidget::events() { return {}; }

namespace {

// Changes the wording of the undo step names these tests make; in the
// pseudo-language run the pseudo translator answers for every other text.
class LabelTranslator : public QTranslator {
public:
    QString translate(const char *context, const char *source, const char *, int) const override {
        const QByteArray ctx(context ? context : "");
        const QByteArray src(source ? source : "");
        if (ctx == "PrApply") {
            if (src == "Merge PR from %1: %2") return QStringLiteral("PR von %1 übernommen: %2");
            if (src == "Merge PR: %1") return QStringLiteral("PR übernommen: %1");
            if (src == "Revert from %1: %2") return QStringLiteral("Zurückgenommen von %1: %2");
            if (src == "Revert: %1") return QStringLiteral("Zurückgenommen: %1");
        }
        if (ctx == "LanLiveSession" && src == "Sync: extend file length")
            return QStringLiteral("Abgleich: Datei verlängert");
        if (ctx == "PrReviewDialog" && src == "revert all AI changes")
            return QStringLiteral("alle KI-Änderungen zurücknehmen");
        if (ctx == "TestLiveSync" && src == "Explode chords")
            return QStringLiteral("Akkorde aufteilen");
        return QString();
    }
    bool isEmpty() const override { return false; }
};

} // namespace

class TestLiveSync : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    // Baseline across an incoming frame
    void sync_localEditsSurviveAFrameArrivingBeforeTheTick();
    void sync_sameNoteConflictLeavesNothingToSend();

    // PrApply: additions that are already there
    void apply_additionAlreadyPresentIsNotInsertedAgain();
    void apply_liveDeltaStillAddsADeliberateSecondCopy();
    void apply_reapplyingOwnCommitsChangesNothing();
    void apply_stackedIdenticalAdditionsKeepTheirCount();
    void apply_modificationAlreadyAppliedKeepsTheOtherStackedNote();

    // Join: the live document
    void join_documentBytesCarryUnsavedEdits();

    // End tick of a peer's frame
    void endTick_frameThatDidNotChangeTheLengthIsIgnored();
    void endTick_unsentLocalLengthChangeIsKept();
    void endTick_staleShrinkNeverCutsBelowTheLastEvent();
    void endTick_peerMeasureDeletionStillShrinks();
    void endTick_growEqualAndInvalid();

    // Undo step names: origin, English label, shared file (keep these last:
    // the second one switches the collaboration service on)
    void labels_onlyStepsMadeHereLabelTheNextFrame();
    void labels_mergedPrIsEnglishInTheSharedFile();

private:
    static ProtocolStep *lastStep(MidiFile *f) {
        const int n = f->protocol()->stepsBack();
        return n > 0 ? f->protocol()->undoStep(n - 1) : nullptr;
    }

    // A hunk that adds one note (made in a scratch document).
    static QJsonArray addNoteHunk(int note, int tick) {
        MidiFile scratch;
        NoteOnEvent *n = nullptr;
        edit(&scratch, [&] { n = scratch.channel(0)->insertNote(note, tick, tick + 240, 100, scratch.track(1)); });
        QJsonArray hunks;
        hunks.append(hunkWith(QJsonArray(), QJsonArray{serialized(&scratch, n)}));
        return hunks;
    }

    // One undoable edit, as the editor makes it.
    static void edit(MidiFile *f, const std::function<void()> &change) {
        f->protocol()->startNewAction(QStringLiteral("Test edit"));
        change();
        f->protocol()->endAction();
    }

    static QList<QJsonObject> toList(const QJsonArray &hunks) {
        QList<QJsonObject> out;
        for (const QJsonValue &v : hunks) out.append(v.toObject());
        return out;
    }

    // What LanLiveSession does with an incoming hunks frame.
    static PrApply::Result applyFrame(MidiFile *f, const QJsonArray &hunks,
                                      QJsonArray &baseline) {
        const QJsonArray before = MidiSnapshot::ofFile(f);
        PrApply::Result r = PrApply::apply(f, toList(hunks), QString(),
                                           QStringLiteral("Live sync"), /*silent=*/true);
        baseline = MidiDiff::advanceBaseline(baseline, before, MidiSnapshot::ofFile(f),
                                             hunks, f->ticksPerQuarter());
        return r;
    }

    // What LanLiveSession's sync tick sends; moves the baseline like a
    // successful send.
    static QJsonArray tick(MidiFile *f, QJsonArray &baseline) {
        const QJsonArray now = MidiSnapshot::ofFile(f);
        const QJsonArray hunks = MidiDiff::compute(baseline, now, f->ticksPerQuarter());
        baseline = now;
        return hunks;
    }

    static bool sameEvents(MidiFile *a, MidiFile *b) {
        return MidiDiff::compute(MidiSnapshot::ofFile(a), MidiSnapshot::ofFile(b),
                                 a->ticksPerQuarter()).isEmpty();
    }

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

    static QList<NoteOnEvent *> notesAt(MidiFile *f, int channel, int tick, int note) {
        QList<NoteOnEvent *> out;
        QMultiMap<int, MidiEvent *> *map = f->channel(channel)->eventMap();
        for (auto it = map->find(tick); it != map->end() && it.key() == tick; ++it) {
            NoteOnEvent *n = dynamic_cast<NoteOnEvent *>(it.value());
            if (n && n->note() == note) out.append(n);
        }
        return out;
    }

    static int countNotes(MidiFile *f, int channel, int tick, int note) {
        return notesAt(f, channel, tick, note).size();
    }

    static int countNotesWithVelocity(MidiFile *f, int channel, int tick, int note,
                                      int velocity) {
        int n = 0;
        for (NoteOnEvent *e : notesAt(f, channel, tick, note)) {
            if (e->velocity() == velocity) ++n;
        }
        return n;
    }

    static QJsonObject serialized(MidiFile *f, MidiEvent *ev) {
        QList<MidiEvent *> one;
        one.append(ev);
        return MidiEventSerializer::serialize(one, f).first().toObject();
    }

    static QJsonObject hunkWith(const QJsonArray &removed, const QJsonArray &added,
                                const QJsonArray &modified = QJsonArray()) {
        QJsonObject h;
        h.insert(QStringLiteral("removed"), removed);
        h.insert(QStringLiteral("added"), added);
        h.insert(QStringLiteral("modified"), modified);
        return h;
    }
};

void TestLiveSync::initTestCase() {
    QStandardPaths::setTestModeEnabled(true);
    AppPaths::setSettingsScopeForTests(QStringLiteral("MidiEditorTest"),
                                       QStringLiteral("LiveSyncTest"));
}

void TestLiveSync::cleanupTestCase() {
    QSettings(QStringLiteral("MidiEditorTest"), QStringLiteral("LiveSyncTest")).clear();
    AppPaths::setSettingsScopeForTests(QString(), QString());
}

// ---------------------------------------------------------------------
// Baseline across an incoming frame
// ---------------------------------------------------------------------

// Peer A edits between two of its sync ticks; peer B's frame arrives in
// that window. A's next tick must still carry A's edits, and both
// documents must end equal with nothing left to send.
void TestLiveSync::sync_localEditsSurviveAFrameArrivingBeforeTheTick() {
    MidiFile *a = new MidiFile();
    NoteOnEvent *first = nullptr;
    edit(a, [&] {
        first = a->channel(0)->insertNote(60, 0, 240, 100, a->track(1));
        a->channel(0)->insertNote(62, 480, 720, 100, a->track(1));
    });
    MidiFile *b = MidiFile::fromSmf(a->toSmf());
    QVERIFY(b);
    QVERIFY(sameEvents(a, b));
    QJsonArray baseA = MidiSnapshot::ofFile(a);
    QJsonArray baseB = MidiSnapshot::ofFile(b);

    // A: a new note and a velocity change, not sent yet.
    edit(a, [&] {
        a->channel(0)->insertNote(64, 960, 1200, 90, a->track(1));
        first->setVelocity(50);
    });
    // B: removes 62, adds 67 - and its tick sends that.
    const QList<NoteOnEvent *> n62 = notesAt(b, 0, 480, 62);
    QCOMPARE(n62.size(), 1);
    edit(b, [&] {
        b->channel(0)->removeEvent(n62.first());
        b->channel(0)->insertNote(67, 1440, 1680, 90, b->track(1));
    });
    const QJsonArray fromB = tick(b, baseB);
    QCOMPARE(changeCount(fromB), 2);

    // B's frame reaches A before A's tick.
    applyFrame(a, fromB, baseA);

    // A's tick carries exactly A's two edits.
    const QJsonArray fromA = tick(a, baseA);
    QCOMPARE(changeCount(fromA), 2);

    applyFrame(b, fromA, baseB);

    QVERIFY(sameEvents(a, b));
    QCOMPARE(countNotes(b, 0, 960, 64), 1);
    QCOMPARE(countNotesWithVelocity(b, 0, 0, 60, 50), 1);
    QCOMPARE(countNotes(a, 0, 480, 62), 0);
    QCOMPARE(countNotes(a, 0, 1440, 67), 1);
    QVERIFY(tick(a, baseA).isEmpty());
    QVERIFY(tick(b, baseB).isEmpty());

    delete a;
    delete b;
}

// Both peers change the velocity of the same note within one interval. The
// incoming frame replaces A's version (identity fallback); A must then not
// send a "remove velocity 100" hunk, which would delete B's note.
void TestLiveSync::sync_sameNoteConflictLeavesNothingToSend() {
    MidiFile *a = new MidiFile();
    NoteOnEvent *na = nullptr;
    edit(a, [&] { na = a->channel(0)->insertNote(60, 0, 240, 100, a->track(1)); });
    MidiFile *b = MidiFile::fromSmf(a->toSmf());
    QVERIFY(b);
    QJsonArray baseA = MidiSnapshot::ofFile(a);
    QJsonArray baseB = MidiSnapshot::ofFile(b);

    edit(a, [&] { na->setVelocity(80); });
    const QList<NoteOnEvent *> nb = notesAt(b, 0, 0, 60);
    QCOMPARE(nb.size(), 1);
    edit(b, [&] { nb.first()->setVelocity(120); });
    const QJsonArray fromB = tick(b, baseB);
    applyFrame(a, fromB, baseA);

    QVERIFY(tick(a, baseA).isEmpty());
    QVERIFY(sameEvents(a, b));
    QCOMPARE(countNotesWithVelocity(a, 0, 0, 60, 120), 1);
    QCOMPARE(countNotes(a, 0, 0, 60), 1);

    delete a;
    delete b;
}

// ---------------------------------------------------------------------
// PrApply: additions that are already there
// ---------------------------------------------------------------------

void TestLiveSync::apply_additionAlreadyPresentIsNotInsertedAgain() {
    MidiFile *f = new MidiFile();
    NoteOnEvent *n = nullptr;
    edit(f, [&] { n = f->channel(0)->insertNote(60, 480, 720, 100, f->track(1)); });
    QJsonArray hunks;
    hunks.append(hunkWith(QJsonArray(), QJsonArray{serialized(f, n)}));

    const PrApply::Result r = PrApply::apply(f, toList(hunks), QString(),
                                             QStringLiteral("again"), /*silent=*/true,
                                             /*skipPresent=*/true);
    QVERIFY(r.success);
    QCOMPARE(countNotes(f, 0, 480, 60), 1);
    QCOMPARE(r.addedCount, 0);
    QCOMPARE(r.alreadyPresentCount, 1);
    QCOMPARE(r.skippedCount, 0);
    delete f;
}

// Live frames are deltas: a peer that put a second identical note on top of
// an existing one sends exactly that addition, and it has to arrive. Only the
// merge result (skipPresent) treats an identical event as already applied.
void TestLiveSync::apply_liveDeltaStillAddsADeliberateSecondCopy() {
    MidiFile *f = new MidiFile();
    NoteOnEvent *n = nullptr;
    edit(f, [&] { n = f->channel(0)->insertNote(60, 480, 720, 100, f->track(1)); });
    QJsonArray hunks;
    hunks.append(hunkWith(QJsonArray(), QJsonArray{serialized(f, n)}));

    const PrApply::Result r = PrApply::apply(f, toList(hunks), QString(),
                                             QStringLiteral("Live sync"), /*silent=*/true);
    QCOMPARE(r.addedCount, 1);
    QCOMPARE(r.alreadyPresentCount, 0);
    QCOMPARE(countNotes(f, 0, 480, 60), 2);
    delete f;
}

// A returning peer gets its own offline commits back in the merge result
// and applies them to a document that already holds them.
void TestLiveSync::apply_reapplyingOwnCommitsChangesNothing() {
    MidiFile *peer = new MidiFile();
    NoteOnEvent *base = nullptr;
    edit(peer, [&] {
        base = peer->channel(0)->insertNote(60, 0, 240, 100, peer->track(1));
        peer->channel(0)->insertNote(62, 480, 720, 100, peer->track(1));
    });
    const QJsonArray forkPoint = MidiSnapshot::ofFile(peer);

    // Offline work: three new notes, one velocity change, one deletion.
    const QList<NoteOnEvent *> n62 = notesAt(peer, 0, 480, 62);
    QCOMPARE(n62.size(), 1);
    edit(peer, [&] {
        peer->channel(0)->insertNote(64, 960, 1200, 90, peer->track(1));
        peer->channel(0)->insertNote(67, 1440, 1680, 90, peer->track(1));
        peer->channel(0)->insertNote(72, 1920, 2160, 90, peer->track(1));
        base->setVelocity(70);
        peer->channel(0)->removeEvent(n62.first());
    });
    const QJsonArray ownCommit = MidiDiff::compute(forkPoint, MidiSnapshot::ofFile(peer),
                                                   peer->ticksPerQuarter());
    QCOMPARE(changeCount(ownCommit), 5);

    const QJsonArray beforeMerge = MidiSnapshot::ofFile(peer);
    const PrApply::Result r = PrApply::apply(peer, toList(ownCommit), QString(),
                                             QStringLiteral("Merge result"), /*silent=*/true,
                                             /*skipPresent=*/true);
    QVERIFY(MidiDiff::compute(beforeMerge, MidiSnapshot::ofFile(peer),
                              peer->ticksPerQuarter()).isEmpty());
    QCOMPARE(countNotes(peer, 0, 960, 64), 1);
    QCOMPARE(countNotes(peer, 0, 1440, 67), 1);
    QCOMPARE(countNotes(peer, 0, 1920, 72), 1);
    QCOMPARE(countNotes(peer, 0, 0, 60), 1);
    QCOMPARE(r.addedCount, 0);
    QCOMPARE(r.modifiedCount, 0);
    QCOMPARE(r.alreadyPresentCount, 4);
    QCOMPARE(r.skippedCount, 1);  // the deletion: nothing left to remove
    delete peer;
}

// Each event already in the file stands in for one addition only: a hunk
// that adds two identical stacked notes ends with two, also when applied
// a second time.
void TestLiveSync::apply_stackedIdenticalAdditionsKeepTheirCount() {
    MidiFile *scratch = new MidiFile();
    NoteOnEvent *n = nullptr;
    edit(scratch, [&] { n = scratch->channel(0)->insertNote(60, 0, 240, 100, scratch->track(1)); });
    const QJsonObject je = serialized(scratch, n);
    QJsonArray hunks;
    hunks.append(hunkWith(QJsonArray(), QJsonArray{je, je}));

    MidiFile *f = new MidiFile();
    const PrApply::Result first = PrApply::apply(f, toList(hunks), QString(),
                                                 QStringLiteral("stack"), /*silent=*/true,
                                                 /*skipPresent=*/true);
    QCOMPARE(first.addedCount, 2);
    QCOMPARE(countNotes(f, 0, 0, 60), 2);

    const PrApply::Result second = PrApply::apply(f, toList(hunks), QString(),
                                                  QStringLiteral("stack again"), /*silent=*/true,
                                                  /*skipPresent=*/true);
    QCOMPARE(second.addedCount, 0);
    QCOMPARE(second.alreadyPresentCount, 2);
    QCOMPARE(countNotes(f, 0, 0, 60), 2);
    delete scratch;
    delete f;
}

// The exact "before" of a modification is gone and its "after" is already
// there: re-inserting it used to duplicate the note and drop whatever other
// note the identity fallback picked.
void TestLiveSync::apply_modificationAlreadyAppliedKeepsTheOtherStackedNote() {
    MidiFile *f = new MidiFile();
    NoteOnEvent *v80 = nullptr;
    NoteOnEvent *v50 = nullptr;
    edit(f, [&] {
        v80 = f->channel(0)->insertNote(60, 0, 240, 80, f->track(1));
        v50 = f->channel(0)->insertNote(60, 0, 240, 50, f->track(1));
    });
    QJsonObject before = serialized(f, v80);
    before.insert(QStringLiteral("velocity"), 100);
    QJsonObject pair;
    pair.insert(QStringLiteral("before"), before);
    pair.insert(QStringLiteral("after"), serialized(f, v80));
    QJsonArray hunks;
    hunks.append(hunkWith(QJsonArray(), QJsonArray(), QJsonArray{pair}));

    const PrApply::Result r = PrApply::apply(f, toList(hunks), QString(),
                                             QStringLiteral("again"), /*silent=*/true,
                                             /*skipPresent=*/true);
    QCOMPARE(r.alreadyPresentCount, 1);
    QCOMPARE(r.modifiedCount, 0);
    QCOMPARE(countNotesWithVelocity(f, 0, 0, 60, 80), 1);
    QCOMPARE(countNotesWithVelocity(f, 0, 0, 60, 50), 1);
    Q_UNUSED(v50);
    delete f;
}

// ---------------------------------------------------------------------
// Join: the live document
// ---------------------------------------------------------------------

// The host ships its document to a joining peer. Nothing saves during a
// session, so the copy must come from memory: the file on disk lacks every
// edit made since the last save.
void TestLiveSync::join_documentBytesCarryUnsavedEdits() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(QStringLiteral("song.mid"));

    MidiFile *host = new MidiFile();
    edit(host, [&] { host->channel(0)->insertNote(60, 0, 240, 100, host->track(1)); });
    QVERIFY(host->save(path));
    edit(host, [&] {
        host->channel(0)->insertNote(64, 960, 1200, 90, host->track(1));
        host->channel(0)->insertNote(67, 1440, 1680, 90, host->track(1));
    });

    const bool savedBefore = host->saved();
    const QByteArray live = host->toSmf();
    QCOMPARE(host->saved(), savedBefore);  // building the bytes saves nothing

    MidiFile *joiner = MidiFile::fromSmf(live);
    QVERIFY(joiner);
    QVERIFY(sameEvents(host, joiner));
    QCOMPARE(countNotes(joiner, 0, 960, 64), 1);
    QCOMPARE(countNotes(joiner, 0, 1440, 67), 1);

    // What used to be shipped: the file as last saved.
    QFile disk(path);
    QVERIFY(disk.open(QIODevice::ReadOnly));
    MidiFile *stale = MidiFile::fromSmf(disk.readAll());
    disk.close();
    QVERIFY(stale);
    QCOMPARE(countNotes(stale, 0, 960, 64), 0);

    // save() writes exactly the bytes toSmf() builds.
    const QString copyPath = dir.filePath(QStringLiteral("copy.mid"));
    QVERIFY(host->save(copyPath, false, QHash<QString, int>(), /*markSaved=*/false));
    QFile copy(copyPath);
    QVERIFY(copy.open(QIODevice::ReadOnly));
    QCOMPARE(copy.readAll(), live);

    MidiFile::destroyDetached(joiner);
    MidiFile::destroyDetached(stale);
    delete host;
}

// ---------------------------------------------------------------------
// End tick of a peer's frame
// ---------------------------------------------------------------------

// A frame that only carries note edits repeats the sender's length, which
// may predate our extension: with fileMaxTickPrev == fileMaxTick it does not
// touch our length at all.
void TestLiveSync::endTick_frameThatDidNotChangeTheLengthIsIgnored() {
    const LiveSession::RemoteEndTick d =
        LiveSession::decideRemoteEndTick(7680, 7680, /*local=*/9600, /*synced=*/7680,
                                         /*lastEvent=*/9500);
    QCOMPARE(d.setTo, -1);
    QVERIFY(!d.adoptAsSynced);
}

// Older senders carry no fileMaxTickPrev. While our own length change has
// not gone out yet, their (possibly stale) value is not applied - in either
// direction; ours goes out with the next tick.
void TestLiveSync::endTick_unsentLocalLengthChangeIsKept() {
    LiveSession::RemoteEndTick d =
        LiveSession::decideRemoteEndTick(7680, -1, /*local=*/9600, /*synced=*/7680,
                                         /*lastEvent=*/9500);
    QCOMPARE(d.setTo, -1);
    QVERIFY(!d.adoptAsSynced);

    // Our measure deletion at the end, not sent yet, against a stale longer value.
    d = LiveSession::decideRemoteEndTick(9600, -1, /*local=*/7680, /*synced=*/9600,
                                         /*lastEvent=*/7000);
    QCOMPARE(d.setTo, -1);
    QVERIFY(!d.adoptAsSynced);
}

// Frames crossed on the wire: our extension already went out, the older
// sender's frame still says the old end. The file never gets shorter than
// its last event, so the notes written past the old end stay.
void TestLiveSync::endTick_staleShrinkNeverCutsBelowTheLastEvent() {
    LiveSession::RemoteEndTick d =
        LiveSession::decideRemoteEndTick(7680, -1, /*local=*/9700, /*synced=*/9700,
                                         /*lastEvent=*/9600);
    QCOMPARE(d.setTo, 9600);
    QVERIFY(d.adoptAsSynced);  // our next tick then sends 9600 back

    d = LiveSession::decideRemoteEndTick(7680, 7000, /*local=*/9600, /*synced=*/9600,
                                         /*lastEvent=*/9600);
    QCOMPARE(d.setTo, -1);
    QVERIFY(d.adoptAsSynced);
}

// A peer that deleted the last measures removed their events with the same
// frame's hunks: nothing past the new end is left, the file follows.
void TestLiveSync::endTick_peerMeasureDeletionStillShrinks() {
    LiveSession::RemoteEndTick d =
        LiveSession::decideRemoteEndTick(5760, 7680, /*local=*/7680, /*synced=*/7680,
                                         /*lastEvent=*/5000);
    QCOMPARE(d.setTo, 5760);
    QVERIFY(d.adoptAsSynced);

    d = LiveSession::decideRemoteEndTick(5760, -1, /*local=*/7680, /*synced=*/7680,
                                         /*lastEvent=*/5000);
    QCOMPARE(d.setTo, 5760);

    // Nothing synced yet (first frame of the session): no local change to keep.
    d = LiveSession::decideRemoteEndTick(5760, -1, /*local=*/7680, /*synced=*/-1,
                                         /*lastEvent=*/5000);
    QCOMPARE(d.setTo, 5760);
}

void TestLiveSync::endTick_growEqualAndInvalid() {
    LiveSession::RemoteEndTick d =
        LiveSession::decideRemoteEndTick(9600, 7680, /*local=*/7680, /*synced=*/7680,
                                         /*lastEvent=*/7000);
    QCOMPARE(d.setTo, 9600);
    QVERIFY(d.adoptAsSynced);

    d = LiveSession::decideRemoteEndTick(7680, 5760, /*local=*/7680, /*synced=*/5760,
                                         /*lastEvent=*/0);
    QCOMPARE(d.setTo, -1);
    QVERIFY(d.adoptAsSynced);

    d = LiveSession::decideRemoteEndTick(-1, -1, /*local=*/7680, /*synced=*/7680,
                                         /*lastEvent=*/0);
    QCOMPARE(d.setTo, -1);
    QVERIFY(!d.adoptAsSynced);
}

// ---------------------------------------------------------------------
// Undo step names (Phase 54)
// ---------------------------------------------------------------------

// rewireProtocolListener takes the label of the next frame from the last
// finished step through LiveSession::actionLabelFor. A step made here gives
// its English name, however the Protocol list shows it; every step the
// collaboration side recorded (a peer's frame, a merge, the mirrored file
// length, the host's revert) gives none - also when its name is translated,
// which the old prefix match ("Sync:", "Merge PR", "Live") did not survive.
void TestLiveSync::labels_onlyStepsMadeHereLabelTheNextFrame() {
    LabelTranslator translator;
    QVERIFY(QCoreApplication::installTranslator(&translator));
    MidiFile *f = new MidiFile();

    // An edit made here, with a translatable name.
    f->protocol()->startNewAction(UiText::translate("TestLiveSync", "Explode chords"));
    f->channel(0)->insertNote(60, 0, 240, 100, f->track(1));
    f->protocol()->endAction();
    ProtocolStep *local = lastStep(f);
    QVERIFY(local);
    QCOMPARE(local->origin(), ProtocolOrigin::Local);
    QCOMPARE(local->name().display(), QStringLiteral("Akkorde aufteilen")); // the Protocol list
    const QString label = LiveSession::actionLabelFor(local->origin(), local->name());
    QCOMPARE(label, QStringLiteral("Explode chords")); // the wire
    QCOMPARE(LiveSession::liveCommitMessage(label, 3),
             QStringLiteral("Explode chords - 3 change(s)")); // the shared history file
    QCOMPARE(LiveSession::liveCommitMessage(QString(), 1), QStringLiteral("Live: 1 change(s)"));

    // A peer's live frame, applied as handleIncomingHunks applies it.
    PrApply::Result r = PrApply::apply(f, toList(addNoteHunk(62, 480)), QStringLiteral("Peer"),
                                       UiText::verbatim(QStringLiteral("Live sync from Peer")),
                                       /*silent=*/true, /*skipPresent=*/false,
                                       ProtocolOrigin::CollabLive);
    QVERIFY(r.success);
    QCOMPARE(r.addedCount, 1);
    ProtocolStep *live = lastStep(f);
    QCOMPARE(live->origin(), ProtocolOrigin::CollabLive);
    QCOMPARE(live->description(), QStringLiteral("Merge PR from Peer: Live sync from Peer"));
    QCOMPARE(live->name().display(), QStringLiteral("PR von Peer übernommen: Live sync from Peer"));
    QVERIFY(LiveSession::actionLabelFor(live->origin(), live->name()).isEmpty());

    // A merge through the plain-text overload (a PR's or a commit's message).
    r = PrApply::apply(f, toList(addNoteHunk(64, 960)), QString(), QStringLiteral("fast-forward"),
                       /*silent=*/true);
    QVERIFY(r.success);
    ProtocolStep *merge = lastStep(f);
    QCOMPARE(merge->origin(), ProtocolOrigin::CollabMerge);
    QCOMPARE(merge->description(), QStringLiteral("Merge PR: fast-forward"));
    QVERIFY(LiveSession::actionLabelFor(merge->origin(), merge->name()).isEmpty());

    // The file length mirrored from a peer.
    f->protocol()->startNewAction(UiText::translate("LanLiveSession", "Sync: extend file length"),
                                  nullptr, ProtocolOrigin::CollabSync);
    f->channel(0)->insertNote(65, 1440, 1680, 100, f->track(1));
    f->protocol()->endAction();
    ProtocolStep *sync = lastStep(f);
    QCOMPARE(sync->origin(), ProtocolOrigin::CollabSync);
    QVERIFY(sync->name().display() != sync->description()); // translated on the screen
    QVERIFY(LiveSession::actionLabelFor(sync->origin(), sync->name()).isEmpty());

    // The user's own revert (Review AI changes) is a local edit: it goes to
    // the peers, labelled in English.
    r = PrApply::applyInverted(f, toList(addNoteHunk(64, 960)), QStringLiteral("MidiPilot"),
                               UiText::translate("PrReviewDialog", "revert all AI changes"));
    QVERIFY(r.success);
    ProtocolStep *revert = lastStep(f);
    QCOMPARE(revert->origin(), ProtocolOrigin::Local);
    QCOMPARE(revert->name().display(),
             QStringLiteral("Zurückgenommen von MidiPilot: alle KI-Änderungen zurücknehmen"));
    QCOMPARE(LiveSession::actionLabelFor(revert->origin(), revert->name()),
             QStringLiteral("Revert from MidiPilot: revert all AI changes"));

    // The host's revert of a returning peer's rejected edits is not.
    r = PrApply::applyInverted(f, toList(addNoteHunk(62, 480)), QStringLiteral("host"),
                               UiText::verbatim(QStringLiteral("Reverted by merge: host rejected 1 hunk(s)")),
                               ProtocolOrigin::CollabMerge);
    QVERIFY(r.success);
    QCOMPARE(lastStep(f)->origin(), ProtocolOrigin::CollabMerge);
    QVERIFY(LiveSession::actionLabelFor(lastStep(f)->origin(), lastStep(f)->name()).isEmpty());

    // Undo and redo keep the origin: an undone-and-redone peer step still
    // gives no label.
    f->protocol()->undo();
    f->protocol()->redo();
    QCOMPARE(lastStep(f)->origin(), ProtocolOrigin::CollabMerge);

    delete f;
}

// An accepted PR is written into the shared history file as
// "Merged from <author>: <message>" - in English, with the English rendering
// of a translatable message.
void TestLiveSync::labels_mergedPrIsEnglishInTheSharedFile() {
    LabelTranslator translator;
    QVERIFY(QCoreApplication::installTranslator(&translator));
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    CollabService *svc = CollabService::instance();
    svc->setEnabled(true);

    MidiFile *f = new MidiFile();
    edit(f, [&] { f->channel(0)->insertNote(60, 0, 240, 100, f->track(1)); });
    const QString path = dir.filePath(QStringLiteral("song.mid"));
    QVERIFY(f->save(path));
    f->setPath(path);
    svc->onFileLoaded(f, path);
    QVERIFY(svc->initializeCurrentFile(f, QStringLiteral("init")));
    const int before = int(svc->history().size());

    const PrApply::Result r = PrApply::apply(f, toList(addNoteHunk(62, 480)), QStringLiteral("Peer"),
                                             UiText::translate("TestLiveSync", "Explode chords"));
    QVERIFY(r.success);
    QVERIFY(r.warnings.isEmpty());
    QCOMPARE(lastStep(f)->name().display(), QStringLiteral("PR von Peer übernommen: Akkorde aufteilen"));
    const QJsonArray history = svc->history();
    QCOMPARE(int(history.size()), before + 1);
    const QJsonObject commit = history.last().toObject();
    QCOMPARE(commit.value(QStringLiteral("message")).toString(),
             QStringLiteral("Merged from Peer: Explode chords"));
    QCOMPARE(commit.value(QStringLiteral("author")).toString(), QStringLiteral("Peer"));

    svc->onFileLoaded(nullptr, QString());
    svc->setEnabled(false);
    delete f;
}

QTEST_GUILESS_MAIN(TestLiveSync)
#include "test_live_sync.moc"
