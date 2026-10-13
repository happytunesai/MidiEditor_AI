/*
 * test_midicreator_live
 *
 * Experimental MidiCreator (playground): the whole pipeline against the REAL
 * skytnt/midi-composer Space - prompt export, upload, queue session, SSE,
 * download, splice and import. Uses GPU quota of the Space (anonymous, or the
 * account of HF_TOKEN), so it is SKIPPED unless MIDICREATOR_LIVE=1:
 *
 *   set MIDICREATOR_LIVE=1
 *   ctest --test-dir build -R MidiCreatorLive --output-on-failure
 *
 *  1. Continue: a 4-bar melody + chords (192 tpq, G major, 100 BPM) -> 8
 *     variants; every prompt note is found again in variant 1, the new notes
 *     map back to the document's channels 0 and 3, the import adds them after
 *     the prompt as one undo step.
 *  2. Compose: two instruments + drums, 3/4, D major -> 8 variants that carry
 *     the requested meter.
 */

#include <QtTest/QtTest>
#include <QColor>
#include <QDir>
#include <QFile>
#include <QObject>
#include <QSignalSpy>

#include "../src/generator/GeneratedSplice.h"
#include "../src/generator/MidiComposerBackend.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/midi/TrackImport.h"
#include "../src/protocol/Protocol.h"
#include "../src/MidiEvent/KeySignatureEvent.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/MidiEvent/OffEvent.h"
#include "../src/MidiEvent/ProgChangeEvent.h"
#include "../src/MidiEvent/TempoChangeEvent.h"
#include "../src/MidiEvent/TimeSignatureEvent.h"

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

class TestMidiCreatorLive : public QObject {
    Q_OBJECT

private:
    static bool live() { return qEnvironmentVariableIntValue("MIDICREATOR_LIVE") == 1; }

    static MidiFile *load(const QByteArray &bytes) {
        const QString path = QDir::temp().filePath(
            QStringLiteral("test_midicreator_live_%1.mid").arg(QDateTime::currentMSecsSinceEpoch()));
        QFile file(path);
        file.open(QIODevice::WriteOnly);
        file.write(bytes);
        file.close();
        bool ok = false;
        MidiFile *f = new MidiFile(path, &ok);
        QFile::remove(path);
        return ok ? f : nullptr;
    }

    static QList<NoteOnEvent *> notesOn(MidiFile *f, int ch) {
        QList<NoteOnEvent *> out;
        QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *on = dynamic_cast<NoteOnEvent *>(it.value())) out << on;
        }
        return out;
    }

    static void configure(MidiComposerBackend &backend) {
        backend.setToken(qEnvironmentVariable("HF_TOKEN"));
    }

private slots:

    void continue_endToEnd() {
        if (!live()) QSKIP("live Space test - set MIDICREATOR_LIVE=1 to run it");

        // 192 tpq, 100 BPM, G major; melody on ch 0, strings (48) on ch 3.
        MidiFile *f = new MidiFile();
        MidiTrack *melody = f->track(1);
        melody->setName(QStringLiteral("Melody"));
        melody->assignChannel(0);
        f->addTrack();
        MidiTrack *strings = f->tracks()->last();
        strings->setName(QStringLiteral("Strings"));
        strings->assignChannel(3);
        for (MidiEvent *ev : f->channel(17)->eventMap()->values()) {
            if (auto *t = dynamic_cast<TempoChangeEvent *>(ev)) t->setBeats(100);
        }
        auto *key = new KeySignatureEvent(16, 1, false, melody);
        key->setFile(f);
        f->channel(16)->insertEvent(key, 0, false);
        auto *pc = new ProgChangeEvent(3, 48, strings);
        pc->setFile(f);
        f->channel(3)->insertEvent(pc, 0, false);
        const int melodyPitches[] = {67, 71, 74, 72, 71, 69, 67, 66, 67, 71, 74, 79, 78, 76, 74, 72};
        for (int beat = 0; beat < 16; ++beat) {
            f->channel(0)->insertNote(melodyPitches[beat], beat * 192, beat * 192 + 180, 90, melody, false);
        }
        const int chords[4][3] = {{55, 59, 62}, {60, 64, 67}, {55, 59, 62}, {62, 66, 69}};
        for (int bar = 0; bar < 4; ++bar) {
            for (int p : chords[bar]) {
                f->channel(3)->insertNote(p, bar * 768, bar * 768 + 760, 70, strings, false);
            }
        }

        MidiSnippet::Options o;
        o.startTick = 0;
        o.endTick = 4 * 768;
        const MidiSnippet::Result prompt = MidiSnippet::build(f, o);
        QVERIFY2(prompt.ok, qPrintable(prompt.error));
        QCOMPARE(prompt.notes.size(), 28);

        MidiComposerBackend backend;
        configure(backend);
        QSignalSpy finished(&backend, &MidiComposerBackend::finished);
        QSignalSpy failed(&backend, &MidiComposerBackend::failed);
        MidiComposerBackend::Request r;
        r.mode = MidiComposerBackend::Mode::Continue;
        r.promptSmf = prompt.smf;
        r.generateEvents = 64;
        r.seed = 42;
        backend.start(r);
        QTRY_VERIFY_WITH_TIMEOUT(finished.count() + failed.count() > 0, 300000);
        if (failed.count() > 0) {
            QFAIL(qPrintable(failed.first().first().toString()));
        }
        const QList<QByteArray> variants = finished.first().first().value<QList<QByteArray>>();
        qInfo("8 variants in %lld ms, seed %lld", finished.first().at(1).toLongLong(),
              finished.first().at(2).toLongLong());
        QCOMPARE(variants.size(), 8);
        // The Space reports the seed it used - here the one requested.
        QCOMPARE(finished.first().at(2).toLongLong(), qint64(42));

        MidiFile *generated = load(variants[0]);
        QVERIFY(generated);
        const GeneratedSplice::Plan plan = GeneratedSplice::plan(generated, prompt, QStringLiteral("v1"));
        qInfo("v1: %d prompt notes found, %d missing, %d new, %d dropped, first new tick %d",
              plan.promptNotesFound, plan.promptNotesMissing, plan.newNotes, plan.droppedNotes,
              plan.firstNewTick);
        QVERIFY2(plan.ok, qPrintable(plan.error));
        QCOMPARE(plan.promptNotesFound, 28);
        QVERIFY(plan.newNotes > 0);
        for (const TrackImport::Track &t : plan.tracks) {
            QVERIFY2(t.assignedChannel == 0 || t.assignedChannel == 3,
                     qPrintable(QStringLiteral("unexpected channel %1").arg(t.assignedChannel)));
        }

        const int tracksBefore = f->numTracks();
        const int notesBefore = notesOn(f, 0).size() + notesOn(f, 3).size();
        const QHash<MidiEvent *, int> channelOf = plan.channelOf;
        const int genTpq = plan.generatedTpq;
        TrackImport::apply(
            f, plan.tracks, QStringLiteral("MidiCreator: insert v1"),
            [genTpq](int tick) { return GeneratedSplice::targetTick(tick, genTpq, 192, 0); },
            [channelOf](MidiEvent *ev) { return channelOf.value(ev, ev->channel()); });
        QCOMPARE(f->numTracks(), tracksBefore + plan.tracks.size());
        QCOMPARE(notesOn(f, 0).size() + notesOn(f, 3).size(), notesBefore + plan.newNotes);
        f->protocol()->undo(false);
        QCOMPARE(f->numTracks(), tracksBefore);
        QCOMPARE(notesOn(f, 0).size() + notesOn(f, 3).size(), notesBefore);
    }

    void compose_endToEnd() {
        if (!live()) QSKIP("live Space test - set MIDICREATOR_LIVE=1 to run it");
        MidiComposerBackend backend;
        configure(backend);
        QSignalSpy finished(&backend, &MidiComposerBackend::finished);
        QSignalSpy failed(&backend, &MidiComposerBackend::failed);
        MidiComposerBackend::Request r;
        r.mode = MidiComposerBackend::Mode::Compose;
        r.instruments = {QStringLiteral("Acoustic Grand"), QStringLiteral("Flute")};
        r.drumKit = QStringLiteral("Standard");
        r.bpm = 110;
        r.timeSignature = QStringLiteral("3/4");
        r.keySignature = QStringLiteral("D");
        r.generateEvents = 48;
        r.seed = 7;
        backend.start(r);
        QTRY_VERIFY_WITH_TIMEOUT(finished.count() + failed.count() > 0, 300000);
        if (failed.count() > 0) {
            QFAIL(qPrintable(failed.first().first().toString()));
        }
        const QList<QByteArray> variants = finished.first().first().value<QList<QByteArray>>();
        QCOMPARE(variants.size(), 8);
        QCOMPARE(finished.first().at(2).toLongLong(), qint64(7));
        MidiFile *generated = load(variants[0]);
        QVERIFY(generated);
        int num = 0, denum = 0;
        generated->meterAt(0, &num, &denum);
        QCOMPARE(num, 3);
        int notes = 0;
        for (int ch = 0; ch < 16; ++ch) notes += notesOn(generated, ch).size();
        QVERIFY(notes > 0);
        qInfo("compose v1: %d notes", notes);
    }
};

QTEST_GUILESS_MAIN(TestMidiCreatorLive)
#include "test_midicreator_live.moc"
