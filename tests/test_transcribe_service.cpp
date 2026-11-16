/*
 * test_transcribe_service
 *
 * Audio transcription: the job service.
 *
 * Always: the sample conversion of every decoder format to one channel, the
 * audio file check, the refusals of start() (no model, no file, a blocker).
 *
 * Only with a real model and a real recording (both SKIP otherwise):
 *   MUSCRIPTOR_MODEL_DIR   a folder with a MuScriptor export
 *   MUSCRIPTOR_AUDIO_FILE  any audio file (wav, mp3, ...)
 * the whole path - Qt Multimedia's decoder, the resampler, the model, the MIDI
 * writer - and a cancel in the middle. MUSCRIPTOR_DUMP_DIR gets the MIDI,
 * MUSCRIPTOR_INSTRUMENTS a comma-separated instrument list.
 *
 *   set MUSCRIPTOR_MODEL_DIR=... & set MUSCRIPTOR_AUDIO_FILE=... & ctest --test-dir build -R TranscribeService -V
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QObject>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTimer>

#include <vector>

#include "../src/generator/TranscribeService.h"

class TestTranscribeService : public QObject {
    Q_OBJECT

private slots:
    void monoFromEveryFormat() {
        std::vector<float> mono;
        // QAudioFormat::SampleFormat: 1 UInt8, 2 Int16, 3 Int32, 4 Float
        const quint8 u8[4] = {128, 255, 0, 128};
        TranscribeService::appendMono(u8, 2, 2, 1, &mono);
        QCOMPARE(int(mono.size()), 2);
        QVERIFY(qAbs(mono[0] - (0.0f + 127.0f / 128.0f) / 2.0f) < 1e-6f);
        QCOMPARE(mono[1], -0.5f);
        const qint16 i16[4] = {16384, -16384, 32767, 32767};
        TranscribeService::appendMono(i16, 2, 2, 2, &mono);
        QCOMPARE(int(mono.size()), 4);
        QCOMPARE(mono[2], 0.0f);
        QVERIFY(qAbs(mono[3] - 32767.0f / 32768.0f) < 1e-6f);
        const qint32 i32[3] = {1073741824, -2147483647 - 1, 0};
        TranscribeService::appendMono(i32, 3, 1, 3, &mono);
        QCOMPARE(mono[4], 0.5f);
        QCOMPARE(mono[5], -1.0f);
        QCOMPARE(mono[6], 0.0f);
        const float f32[6] = {0.25f, 0.75f, -0.5f, -1.0f, 1.0f, 0.0f};
        TranscribeService::appendMono(f32, 2, 3, 4, &mono);
        QVERIFY(qAbs(mono[7] - (0.25f + 0.75f - 0.5f) / 3.0f) < 1e-6f);
        QCOMPARE(mono[8], 0.0f);
        // an unknown format and empty input add nothing
        const size_t before = mono.size();
        TranscribeService::appendMono(f32, 2, 2, 0, &mono);
        TranscribeService::appendMono(nullptr, 2, 2, 4, &mono);
        TranscribeService::appendMono(f32, 0, 2, 4, &mono);
        QCOMPARE(mono.size(), before);
    }

    void readings() {
        // where the chunks of reading k of n are cut: spread evenly over the 5 s
        QCOMPARE(TranscribeService::readingShift(0, 1), 0.0);
        QCOMPARE(TranscribeService::readingShift(0, 3), 0.0);
        QCOMPARE(TranscribeService::readingShift(1, 2), 2.5);
        QCOMPARE(TranscribeService::readingShift(1, 4), 1.25);
        QCOMPARE(TranscribeService::readingShift(3, 4), 3.75);
        QVERIFY(qAbs(TranscribeService::readingShift(2, 3) - 10.0 / 3.0) < 1e-12);
        // how many readings must have a note: the caller's wish when it can be met, else the measured best
        QCOMPARE(TranscribeService::agreementFor(1, 0), 1);
        QCOMPARE(TranscribeService::agreementFor(2, 0), 1);
        QCOMPARE(TranscribeService::agreementFor(3, 0), 2);
        QCOMPARE(TranscribeService::agreementFor(4, 0), 2);
        QCOMPARE(TranscribeService::agreementFor(4, 4), 4);
        QCOMPARE(TranscribeService::agreementFor(4, 1), 1);
        QCOMPARE(TranscribeService::agreementFor(3, 4), 2);   // more than there are readings: the default
        QCOMPARE(TranscribeService::agreementFor(1, 3), 1);
        QCOMPARE(TranscribeService::agreementFor(9, 0), 2);   // readings are capped at four
        // drum hits: any reading's, unless the caller asks for more
        for (int n = 1; n <= 4; ++n) QCOMPARE(TranscribeService::drumAgreementFor(n, 0), 1);
        QCOMPARE(TranscribeService::drumAgreementFor(4, 3), 3);
        QCOMPARE(TranscribeService::drumAgreementFor(2, 3), 1);
    }

    void votingReadings_theScoutCannotBringBackWhatItLeftOut() {
        using MuScriptorTokens::Note;
        QList<MuScriptorTokens::Instrument> groups;
        for (const MuScriptorTokens::Instrument &i : MuScriptorTokens::instruments())
            if (i.program != MuScriptorTokens::kDrumProgram && groups.size() < 2) groups << i;
        QCOMPARE(int(groups.size()), 2);
        const int main = groups[0].program, other = groups[1].program;
        const int drum = MuScriptorTokens::kDrumProgram;
        // the scout heard freely: 100 notes of one instrument, one stray note of another, two stray
        // drum hits - under 2 % each, so it found the one instrument only
        QList<Note> scout;
        for (int i = 0; i < 100; ++i) scout.append({false, main, 60, double(i), i + 0.5});
        scout.append({false, other, 72, 200.0, 200.5});
        // (a hit has the length the collector gives it - without one the merge drops it anyway)
        scout.append({true, drum, 36, 300.0, 300.01});
        scout.append({true, drum, 38, 301.0, 301.01});
        const QStringList found = MuScriptorTokens::foundInstruments(scout);
        QCOMPARE(found, QStringList{groups[0].id});
        // a reading limited to it can only have written that instrument
        QList<Note> limited;
        for (int i = 0; i < 100; ++i) limited.append({false, main, 60, double(i), i + 0.5});

        // three readings: the two limited ones, then the scout - with what they could have written too
        const QList<QList<Note>> three = TranscribeService::votingReadings({limited, limited}, scout, found, 3);
        QCOMPARE(int(three.size()), 3);
        QCOMPARE(int(three[0].size()), 100);
        QCOMPARE(int(three[2].size()), 100);   // the scout is last, without its three stray notes
        for (const Note &n : three[2]) QVERIFY(!n.drum && n.program == main);
        // merged the way the service does by default (two of three, a drum hit from any reading):
        // no drum hit and no other instrument comes back on the scout's word alone
        QList<Note> notes = MuScriptorTokens::mergeReadings(three, TranscribeService::agreementFor(3, 0), 0.05,
                                                            TranscribeService::drumAgreementFor(3, 0));
        QCOMPARE(int(notes.size()), 100);
        for (const Note &n : notes) QVERIFY(!n.drum && n.program == main && n.votes == 3);
        // ... nor when one reading is enough for a pitched note
        notes = MuScriptorTokens::mergeReadings(three, 1, 0.05, 1);
        QCOMPARE(int(notes.size()), 100);

        // four readings: the same, the scout fourth
        const QList<QList<Note>> four = TranscribeService::votingReadings({limited, limited, limited}, scout, found, 4);
        QCOMPARE(int(four.size()), 4);
        QCOMPARE(int(four[3].size()), 100);
        // two readings: the limited one alone is the result
        QCOMPARE(int(TranscribeService::votingReadings({limited}, scout, found, 2).size()), 1);
        // no scout (nothing found, a list given, or turned off): the readings as they are
        QCOMPARE(int(TranscribeService::votingReadings({scout, limited, limited}, {}, {}, 3).size()), 3);
        QCOMPARE(int(TranscribeService::votingReadings({scout, limited, limited}, {}, {}, 3)[0].size()), 103);

        // what the scout found does vote: with drums found, its hits count
        QList<Note> withDrums = scout;
        for (int i = 0; i < 10; ++i) withDrums.append({true, drum, 36, 400.0 + i, 400.01 + i});
        const QStringList foundDrums = MuScriptorTokens::foundInstruments(withDrums);
        QVERIFY(foundDrums.contains(QStringLiteral("drums")));
        const QList<QList<Note>> drums = TranscribeService::votingReadings({limited, limited}, withDrums, foundDrums, 3);
        QCOMPARE(int(drums[2].size()), 112);   // 100 notes and all 12 hits; the stray pitched note is still out
        notes = MuScriptorTokens::mergeReadings(drums, 2, 0.05, 1);
        int hits = 0;
        for (const Note &n : notes) hits += n.drum ? 1 : 0;
        QCOMPARE(hits, 12);
        QCOMPARE(int(notes.size()), 112);
    }

    void unsureNotes_counted() {
        // the notes not every reading had - what "Select Unsure" picks
        TranscribeService::Result r;
        r.mergedReadings = 3;
        r.request.markUnsure = true;
        r.notesByVotes = {5, 25, 70};
        QCOMPARE(TranscribeService::unsureNotes(r), 30);
        r.request.markUnsure = false;   // written at one velocity: nothing to pick out
        QCOMPARE(TranscribeService::unsureNotes(r), 0);
        r.request.markUnsure = true;
        r.mergedReadings = 1;           // one reading: every note is as sure as the next
        r.notesByVotes.clear();
        QCOMPARE(TranscribeService::unsureNotes(r), 0);
        r.mergedReadings = 4;
        r.notesByVotes = {0, 12, 3, 40};
        QCOMPARE(TranscribeService::unsureNotes(r), 15);
        // the document it was opened as is kept only while it exists
        TranscribeService *service = TranscribeService::instance();
        {
            QObject document;
            service->setResultDocument(&document);
            QCOMPARE(service->resultDocument(), &document);
        }
        QVERIFY(!service->resultDocument());
    }

    void audioFiles() {
        QVERIFY(TranscribeService::isAudioFile(QStringLiteral("C:/music/Song.WAV")));
        QVERIFY(TranscribeService::isAudioFile(QStringLiteral("take 3.mp3")));
        QVERIFY(TranscribeService::isAudioFile(QStringLiteral("a.flac")));
        QVERIFY(!TranscribeService::isAudioFile(QStringLiteral("song.mid")));
        QVERIFY(!TranscribeService::isAudioFile(QStringLiteral("wav")));
        QVERIFY(TranscribeService::fileFilter().contains(QStringLiteral("*.mp3")));
    }

    void startRefusals() {
        TranscribeService *service = TranscribeService::instance();
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QFile audio(dir.filePath(QStringLiteral("a.wav")));
        QVERIFY(audio.open(QIODevice::WriteOnly));
        audio.close();
        TranscribeService::Request request;
        request.audioPath = audio.fileName();
        request.modelFolder = dir.path();  // no export in it
        QSignalSpy started(service, &TranscribeService::started);
        QSignalSpy failed(service, &TranscribeService::failed);
        QSignalSpy cancelled(service, &TranscribeService::cancelled);
        QString error;
        QVERIFY(!service->start(request, &error));
        QVERIFY(!error.isEmpty());
        QVERIFY(!service->isBusy());

        // a blocker's reason comes back as it is - asked before anything else
        service->setBlocker([]() { return QStringLiteral("busy elsewhere"); });
        error.clear();
        QVERIFY(!service->start(request, &error));
        QCOMPARE(error, QStringLiteral("busy elsewhere"));
        service->setBlocker({});
        service->cancel();  // nothing runs
        QTest::qWait(50);
        // a refusal is an answer, not a job: no signal at all
        QCOMPARE(int(started.size()) + int(failed.size()) + int(cancelled.size()), 0);
        QVERIFY(!service->isWindingDown());
    }

    void startRefusesAMissingFile() {
        const QString modelDir = qEnvironmentVariable("MUSCRIPTOR_MODEL_DIR");
        if (modelDir.isEmpty()) QSKIP("set MUSCRIPTOR_MODEL_DIR (the file is checked after the model)");
        TranscribeService::Request request;
        request.audioPath = QStringLiteral("C:/no/such/recording.wav");
        request.modelFolder = modelDir;
        QString error;
        QVERIFY(!TranscribeService::instance()->start(request, &error));
        QVERIFY(error.contains(QStringLiteral("recording.wav")));
        QVERIFY(!TranscribeService::instance()->isBusy());
    }

    void realRecording() {
        const QString modelDir = qEnvironmentVariable("MUSCRIPTOR_MODEL_DIR");
        const QString audio = qEnvironmentVariable("MUSCRIPTOR_AUDIO_FILE");
        if (modelDir.isEmpty() || audio.isEmpty()) QSKIP("set MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_AUDIO_FILE");
        TranscribeService *service = TranscribeService::instance();
        TranscribeService::Request request;
        request.audioPath = audio;
        request.modelFolder = modelDir;
        // MUSCRIPTOR_BEAT_DIR: tempo and bars from the beat tracker; without it one tempo
        request.beatFolder = qEnvironmentVariable("MUSCRIPTOR_BEAT_DIR");
        request.tempo = request.beatFolder.isEmpty() ? TranscribeService::Request::Tempo::Fixed
                                                     : TranscribeService::Request::Tempo::Detect;
        request.quantize = qEnvironmentVariable("MUSCRIPTOR_QUANTIZE") == QLatin1String("1");
        const QString list = qEnvironmentVariable("MUSCRIPTOR_INSTRUMENTS");
        if (!list.isEmpty()) request.instruments = list.split(QLatin1Char(','), Qt::SkipEmptyParts);
        // MUSCRIPTOR_READINGS (1-4) and MUSCRIPTOR_AGREEMENT: several readings, merged
        request.readings = qMax(1, qEnvironmentVariableIntValue("MUSCRIPTOR_READINGS"));
        request.agreement = qEnvironmentVariableIntValue("MUSCRIPTOR_AGREEMENT");
        // MUSCRIPTOR_FIND_INSTRUMENTS=0: every reading free (default: the first finds the instruments)
        request.findInstruments = qEnvironmentVariable("MUSCRIPTOR_FIND_INSTRUMENTS") != QLatin1String("0");
        QString error;

        // a cancel while it works: one signal, free again, and no late result
        QSignalSpy cancelled(service, &TranscribeService::cancelled);
        QSignalSpy finished(service, &TranscribeService::finished);
        QSignalSpy failed(service, &TranscribeService::failed);
        QVERIFY2(service->start(request, &error), qPrintable(error));
        QVERIFY(service->isBusy());
        QTest::qWait(1500);
        service->cancel();
        QCOMPARE(int(cancelled.size()), 1);
        QVERIFY(!service->isBusy());
        // while the cancelled worker is at its last step nothing new starts, and no
        // late result of it arrives - neither as a result nor as a failure
        if (service->isWindingDown()) {
            QVERIFY(!service->start(request, &error));
            QVERIFY(error.contains(QStringLiteral("still finishing")));
        }
        QTRY_VERIFY_WITH_TIMEOUT(!service->isWindingDown(), 120000);
        QTest::qWait(300);
        QCOMPARE(int(finished.size()), 0);
        QCOMPARE(int(failed.size()), 0);
        QCOMPARE(int(cancelled.size()), 1);

        // the whole run (QTEST_FUNCTION_TIMEOUT must allow it: a long recording on
        // the processor takes longer than QtTest's five minutes)
        QSignalSpy status(service, &TranscribeService::statusChanged);
        QElapsedTimer clock;
        clock.start();
        connect(service, &TranscribeService::statusChanged, this, [&clock](const QString &text) {
            static int n = 0;
            if (n++ % 10 == 0 || !text.startsWith(QLatin1String("Transcribing")))
                qInfo("%6.1f s  %s", clock.elapsed() / 1000.0, qPrintable(text));
        });
        QVERIFY2(service->start(request, &error), qPrintable(error));
        {
            // a real event loop, as in the editor: the decoder hands over one buffer
            // per turn of the loop, and QTRY_*'s polling would slow it to a crawl
            QEventLoop loop;
            connect(service, &TranscribeService::finished, &loop, &QEventLoop::quit);
            connect(service, &TranscribeService::failed, &loop, &QEventLoop::quit);
            QTimer::singleShot(1800000, &loop, &QEventLoop::quit);
            loop.exec();
        }
        QVERIFY(finished.size() + failed.size() > 0);
        QVERIFY2(failed.isEmpty(), failed.isEmpty() ? "" : qPrintable(failed.first().first().toString()));
        const TranscribeService::Result &r = service->lastResult();
        qInfo("%s: %d notes on %d tracks, %d tokens, %.0f s of audio in %.1f s on the %s%s", qPrintable(r.title),
              r.notes, int(r.tracks.size()), r.tokens, r.audioSeconds, r.elapsedSeconds,
              r.gpu ? "graphics card" : "processor", r.unfinishedChunks ? " (unfinished chunks!)" : "");
        for (const TranscribeMidi::Track &t : r.tracks)
            qInfo("   %-28s channel %2d  %5d notes", qPrintable(t.name), t.channel + 1, t.notes);
        if (r.tempoDetected) {
            qInfo("   %.2f BPM, %d/4 (%s, %.0f %% of the bars), %s, %d tempo change(s), the music %.3f s later, "
                  "notes moved back %.1f ms, subdivision %d%s", r.bpm, r.beatsPerBar, r.meterSure ? "sure" : "likely",
                  100.0 * r.meterAgreement, r.steady ? "steady" : "follows the performance",
                  r.tempoChanges, r.barOffset, 1000.0 * r.onsetDelay, r.subdivision, r.quantized ? ", snapped" : "");
        } else if (!r.tempoNote.isEmpty()) {
            qInfo("   %s", qPrintable(r.tempoNote));
        }
        if (!request.beatFolder.isEmpty()) QVERIFY2(r.tempoDetected, qPrintable(r.tempoNote));
        QCOMPARE(r.readings, qMin(request.readings, TranscribeService::kMaxReadings));
        // the first of several readings finds the instruments unless a list was given or it was turned off
        const bool scouted = r.readings > 1 && request.findInstruments && request.instruments.isEmpty();
        // of two readings with a scout the limited one alone is the result; of more, all vote.
        // A scout that finds nothing to limit to is an ordinary reading: then every reading votes.
        const bool limited = scouted && !r.instrumentsFound.isEmpty();
        QCOMPARE(r.mergedReadings, limited && r.readings == 2 ? 1 : r.readings);
        if (!scouted) QVERIFY(r.instrumentsFound.isEmpty());
        if (limited) qInfo("   the first reading found: %s", qPrintable(r.instrumentsFound.join(QStringLiteral(", "))));
        QCOMPARE(int(service->evidence().readings.size()), r.readings);   // every reading made is kept as evidence
        QCOMPARE(r.agreement, TranscribeService::agreementFor(r.mergedReadings, request.agreement));
        QCOMPARE(r.drumAgreement, TranscribeService::drumAgreementFor(r.mergedReadings, request.agreement));
        if (r.mergedReadings > 1) {
            // every note says how many readings had it, and none has fewer than asked for
            int counted = 0;
            QStringList shares;
            for (int v = 1; v <= r.mergedReadings; ++v) {
                counted += r.notesByVotes.value(v - 1);
                shares << QStringLiteral("%1 in %2").arg(r.notesByVotes.value(v - 1)).arg(v);
                if (v < qMin(r.agreement, r.drumAgreement)) QCOMPARE(r.notesByVotes.value(v - 1), 0);
            }
            qInfo("   %d readings merged, at least %d had to agree: %s", r.mergedReadings, r.agreement, qPrintable(shares.join(QStringLiteral(", "))));
            QCOMPARE(counted, r.notes);
            QVERIFY(r.notesByVotes.value(r.mergedReadings - 1) > 0);
        } else {
            QVERIFY(r.notesByVotes.isEmpty());
        }
        QVERIFY(r.notes > 0);
        QVERIFY(!r.tracks.isEmpty());
        QVERIFY(r.midi.startsWith("MThd"));
        QVERIFY(r.audioSeconds > 1.0);
        QCOMPARE(r.title, QFileInfo(audio).completeBaseName());
        QVERIFY(status.size() >= 3);
        QVERIFY(!service->isBusy());

        const QString dump = qEnvironmentVariable("MUSCRIPTOR_DUMP_DIR");
        if (!dump.isEmpty()) {
            const QString readings = r.readings > 1 ? QStringLiteral(".%1of%2").arg(r.agreement).arg(r.readings) : QString();
            QFile f(QDir(dump).filePath(r.title + readings + (r.tempoDetected ? QStringLiteral(".native.tempo.mid")
                                                                               : QStringLiteral(".native.mid"))));
            if (f.open(QIODevice::WriteOnly)) f.write(r.midi);
        }
    }
};

QTEST_MAIN(TestTranscribeService)
#include "test_transcribe_service.moc"
