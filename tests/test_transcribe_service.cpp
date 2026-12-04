/*
 * test_transcribe_service
 *
 * Audio transcription: the job service.
 *
 * Always: the sample conversion of every decoder format to one channel, the
 * audio file check, the formats an installation reads (from what its Qt
 * Multimedia backend names), the paths a tool may give, the refusal of a
 * recording that says it is too long, the refusals of start() (no model, no
 * file, a blocker), and which readings of the evidence a comparison takes
 * again instead of making them anew, and which it compares with.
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
#include <QMediaFormat>
#include <QObject>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTimer>

#include <cmath>
#include <initializer_list>
#include <limits>
#include <vector>

#include "support/ScramblingTranslator.h"

#include "../src/generator/MuScriptorGenerator.h"
#include "../src/generator/TranscribeService.h"

namespace {
/** A reading of one note, as the evidence holds them. */
QList<MuScriptorTokens::Note> heard(int pitch) {
    return {MuScriptorTokens::Note{false, 0, pitch, 1.0, 1.5, 0}};
}
} // namespace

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
        // a damaged float file: a sample that is not a finite number is silence, so it cannot
        // spread through the resampler into a whole chunk the model reads as not-a-number
        const float broken[6] = {std::nanf(""), 0.5f, INFINITY, -INFINITY, std::numeric_limits<float>::max(),
                                 std::numeric_limits<float>::max()};
        TranscribeService::appendMono(broken, 3, 2, 4, &mono);
        QCOMPARE(int(mono.size()), 12);
        QCOMPARE(mono[9], 0.25f);   // the other channel's half
        QCOMPARE(mono[10], 0.0f);
        QCOMPARE(mono[11], 0.0f);   // two finite ones whose sum is not
        mono.resize(9);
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

    void readingsAComparisonReuses() {
        // A free transcription of one reading (shift 0), then a comparison with three: the
        // one reading cut at 0 s is taken again, the two others (1.67 s, 3.33 s) are made.
        TranscribeService::Evidence one;
        one.readings = {heard(60)};
        one.shifts = {0.0};
        one.limits = {QStringList()};
        QCOMPARE(TranscribeService::reusableReadings(one, 3), (QList<int>{0, -1, -1}));
        // two free readings (0 and 2.5 s), then four (0, 1.25, 2.5, 3.75 s): half of them exist
        TranscribeService::Evidence two;
        two.readings = {heard(60), heard(62)};
        two.shifts = {0.0, 2.5};
        two.limits = {QStringList(), QStringList()};
        QCOMPARE(TranscribeService::reusableReadings(two, 4), (QList<int>{0, -1, 1, -1}));
        // a scouted transcription: the limited reading (2.5 s) cannot stand in for a free
        // one, the scout (the free first reading, stored last) can
        TranscribeService::Evidence scouted;
        scouted.readings = {heard(60), heard(62)};
        scouted.shifts = {2.5, 0.0};
        scouted.limits = {QStringList{QStringLiteral("acoustic_piano")}, QStringList()};
        QCOMPARE(TranscribeService::reusableReadings(scouted, 2), (QList<int>{1, -1}));
        // nothing of the right cut, and evidence without shifts (older), gives nothing
        QCOMPARE(TranscribeService::reusableReadings(scouted, 3), (QList<int>{1, -1, -1}));
        TranscribeService::Evidence unknown;
        unknown.readings = {heard(60)};
        QCOMPARE(TranscribeService::reusableReadings(unknown, 1), (QList<int>{-1}));
        // a transcription limited to a list ("Only these"): none of its readings is free
        TranscribeService::Evidence limited;
        limited.readings = {heard(60)};
        limited.shifts = {0.0};
        limited.limits = {QStringList{QStringLiteral("acoustic_piano")}};
        QCOMPARE(TranscribeService::reusableReadings(limited, 1), (QList<int>{-1}));
    }

    void readingsAComparisonUses() {
        // the free readings first: they could hear every instrument; then the limited ones
        TranscribeService::Evidence scouted;
        scouted.readings = {heard(60), heard(62), heard(64)};
        scouted.limits = {QStringList{QStringLiteral("drums")}, QStringList{QStringLiteral("drums")}, QStringList()};
        QCOMPARE(TranscribeService::readingsToCompare(scouted, 3), (QList<int>{2, 0, 1}));
        QCOMPARE(TranscribeService::readingsToCompare(scouted, 1), (QList<int>{2}));
        QCOMPARE(TranscribeService::readingsToCompare(scouted, 2), (QList<int>{2, 0}));
        // limits that are not known count as free, in their order
        TranscribeService::Evidence older;
        older.readings = {heard(60), heard(62)};
        QCOMPARE(TranscribeService::readingsToCompare(older, 4), (QList<int>{0, 1}));
    }

    void evidenceOfTheSameRecording() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("song.wav"));
        {
            QFile f(path);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(QByteArray(64, '\0'));
        }
        TranscribeService::Evidence evidence;
        evidence.audioPath = path;
        evidence.size = QFileInfo(path).size();
        evidence.modified = QFileInfo(path).lastModified();
        evidence.modelFolder = dir.filePath(QStringLiteral("model"));
        evidence.readings = {heard(60)};
        QVERIFY(TranscribeService::sameRecording(evidence, path, QString()));
        QVERIFY(TranscribeService::sameRecording(evidence, path, dir.filePath(QStringLiteral("model"))));
        QVERIFY(!TranscribeService::sameRecording(evidence, path, dir.filePath(QStringLiteral("other"))));
        QVERIFY(!TranscribeService::sameRecording(evidence, dir.filePath(QStringLiteral("other.wav")), QString()));
        // another file under the same name is not this one
        evidence.size += 1;
        QVERIFY(!TranscribeService::sameRecording(evidence, path, QString()));
        evidence.size -= 1;
        // and evidence without readings is no evidence
        evidence.readings.clear();
        QVERIFY(!TranscribeService::sameRecording(evidence, path, QString()));
    }

    void gridOptionsOfARequest() {
        // what a request asks of the beat grid; nothing asked = the grid as tracked
        TranscribeService::Request request;
        BeatGrid::Options options = TranscribeService::gridOptionsFor(request);
        QCOMPARE(options.tempoMap, -1);
        QCOMPARE(options.beatsPerBar, 0);
        QCOMPARE(options.beatScale, 1.0);
        QCOMPARE(options.barShift, 0);
        QVERIFY(!options.quantize);
        QVERIFY(!options.hasFirstDownbeat);
        QCOMPARE(options.bpm, 0.0);   // the request's bpm is the tempo of "fixed", not a correction of the grid
        // every lever of the tab and of transcribe_audio reaches the grid
        request.tempoMap = 0;
        request.quantize = true;
        request.quantizeStrength = 1.7;
        request.beatsPerBar = 3;
        request.beatScale = 0.5;
        request.barShift = -2;
        options = TranscribeService::gridOptionsFor(request);
        QCOMPARE(options.tempoMap, 0);
        QVERIFY(options.quantize);
        QCOMPARE(options.strength, 1.0);
        QCOMPARE(options.beatsPerBar, 3);
        QCOMPARE(options.beatScale, 0.5);
        QCOMPARE(options.barShift, -2);
        request.beatScale = 2.0;
        QCOMPARE(TranscribeService::gridOptionsFor(request).beatScale, 2.0);
        // only half and double; a bar shift stays within what a bar can need
        for (double scale : {0.0, 0.25, 3.0, -2.0}) {
            request.beatScale = scale;
            QCOMPARE(TranscribeService::gridOptionsFor(request).beatScale, 1.0);
        }
        request.barShift = 99;
        QCOMPARE(TranscribeService::gridOptionsFor(request).barShift, BeatGrid::kMaxBarShift);
        request.barShift = -99;
        QCOMPARE(TranscribeService::gridOptionsFor(request).barShift, -BeatGrid::kMaxBarShift);
    }

    void barShiftsInWords() {
        // the bars the grid gave another length, as the summary names them. The
        // expected text is built from the same translatable texts, so the test
        // holds in any interface language (Phase 54, the pseudo-language run).
        const auto bar = [](int number, const char *at, int beats) {
            const QString clock = QString::fromLatin1(at);
            return TranscribeService::tr("bar %1 (at %2:%3) in %4/4")
                .arg(number)
                .arg(clock.section(QLatin1Char(':'), 0, 0))
                .arg(clock.section(QLatin1Char(':'), 1, 1))
                .arg(beats);
        };
        const auto summary = [](int count, const QString &list) {
            return TranscribeService::tr("%n bar(s) got another length, because the downbeats moved to another "
                                         "beat of the bar there and the bar lines follow them: %1.",
                                         nullptr, count)
                .arg(list);
        };
        QVERIFY(TranscribeService::barShiftSummary({}).isEmpty());
        const std::vector<BeatGrid::BarShift> two{{92, 5, 169.14}, {143, 2, 264.83}};
        const QString text = TranscribeService::barShiftSummary(two);
        QCOMPARE(text, summary(2, bar(92, "2:49", 5) + QStringLiteral(", ") + bar(143, "4:25", 2)));
        // many: the first twenty by name, the rest as a number - every one is counted
        std::vector<BeatGrid::BarShift> many;
        for (int i = 0; i < 25; ++i) many.push_back({4 * i + 1, 3, 8.0 * i});
        const QString longText = TranscribeService::barShiftSummary(many);
        QVERIFY(longText.contains(bar(1, "0:00", 3)));
        QVERIFY(longText.contains(bar(77, "2:32", 3)));   // the twentieth
        QVERIFY(!longText.contains(bar(81, "2:40", 3)));
        QStringList twenty;
        for (int i = 0; i < 20; ++i) {
            const QByteArray at = QStringLiteral("%1:%2").arg(8 * i / 60).arg(8 * i % 60, 2, 10, QLatin1Char('0')).toLatin1();
            twenty << bar(4 * i + 1, at.constData(), 3);
        }
        QCOMPARE(longText, summary(25, TranscribeService::tr("%1 and %n more",
                                                             "bars in a list: the listed ones, how many are not listed", 5)
                                           .arg(twenty.join(QStringLiteral(", ")))));
        QVERIFY(longText.startsWith(summary(25, QString()).section(QLatin1Char(':'), 0, 0)));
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
        // the document it was opened as is kept only while it exists - and the tab hears of
        // every change, also when a tool opened it after the tab had shown the result
        TranscribeService *service = TranscribeService::instance();
        QSignalSpy changed(service, &TranscribeService::resultDocumentChanged);
        {
            QObject document;
            service->setResultDocument(&document);
            QCOMPARE(service->resultDocument(), &document);
            QCOMPARE(int(changed.size()), 1);
            service->setResultDocument(&document);   // the same: no news
            QCOMPARE(int(changed.size()), 1);
        }
        QVERIFY(!service->resultDocument());
        service->setResultDocument(nullptr);   // already gone: no news either
        QCOMPARE(int(changed.size()), 1);
        // ... but that it went is news of its own, once it is gone (a closed tab turns
        // "Select Unsure" off at once)
        QTRY_COMPARE(int(changed.size()), 2);
        QVERIFY(!service->resultDocument());
    }

    void audioFiles() {
        // what is a recording by its name - whether or not this installation reads it
        QVERIFY(TranscribeService::isAudioFile(QStringLiteral("C:/music/Song.WAV")));
        QVERIFY(TranscribeService::isAudioFile(QStringLiteral("take 3.mp3")));
        QVERIFY(TranscribeService::isAudioFile(QStringLiteral("a.flac")));
        QVERIFY(TranscribeService::isAudioFile(QStringLiteral("a.opus")));
        QVERIFY(!TranscribeService::isAudioFile(QStringLiteral("song.mid")));
        QVERIFY(!TranscribeService::isAudioFile(QStringLiteral("wav")));
    }

    void formatsOfTheInstallation() {
        const auto formats = [](std::initializer_list<QMediaFormat::FileFormat> list) {
            QList<int> out;
            for (QMediaFormat::FileFormat f : list) out << int(f);
            return out;
        };
        const QStringList oggAndAiff{QStringLiteral("ogg"), QStringLiteral("oga"), QStringLiteral("opus"),
                                     QStringLiteral("aiff"), QStringLiteral("aif")};
        // no backend at all (or one without a single codec): uncompressed audio only
        QCOMPARE(TranscribeService::endingsFor(QList<int>()), (QStringList{QStringLiteral("wav")}));
        // the backend that hands files to the codecs of Windows: what it names, and WAV,
        // which it reads without naming it - but no Ogg, no Opus and no AIFF
        const QStringList windows = TranscribeService::endingsFor(
            formats({QMediaFormat::MPEG4, QMediaFormat::Matroska, QMediaFormat::WebM, QMediaFormat::QuickTime,
                     QMediaFormat::AAC, QMediaFormat::MP3, QMediaFormat::FLAC, QMediaFormat::Mpeg4Audio,
                     QMediaFormat::WMA, QMediaFormat::WMV}));
        QCOMPARE(windows, (QStringList{QStringLiteral("wav"), QStringLiteral("mp3"), QStringLiteral("flac"),
                                       QStringLiteral("m4a"), QStringLiteral("aac"), QStringLiteral("wma")}));
        for (const QString &ending : oggAndAiff) QVERIFY2(!windows.contains(ending), qPrintable(ending));
        // ... and only the codecs that are there: without one for FLAC, no FLAC
        QCOMPARE(TranscribeService::endingsFor(formats({QMediaFormat::MP3, QMediaFormat::Mpeg4Audio})),
                 (QStringList{QStringLiteral("wav"), QStringLiteral("mp3"), QStringLiteral("m4a")}));
        // a backend with decoders of its own names WAV and Ogg; it lists what it can also
        // write, so MP3 may be missing from its list although it reads it, and AIFF has
        // no entry to be listed with
        const QStringList own = TranscribeService::endingsFor(
            formats({QMediaFormat::Wave, QMediaFormat::Ogg, QMediaFormat::FLAC, QMediaFormat::AAC, QMediaFormat::MPEG4,
                     QMediaFormat::Mpeg4Audio, QMediaFormat::WMA, QMediaFormat::WMV, QMediaFormat::Matroska}));
        for (const char *ending : {"wav", "mp3", "flac", "ogg", "oga", "opus", "m4a", "aac", "wma", "aiff", "aif"})
            QVERIFY2(own.contains(QLatin1String(ending)), ending);
        QCOMPARE(int(own.size()), 11);

        // this installation, whatever its backend is: WAV at least, the file dialog offers
        // what it reads and nothing else, and every ending it reads is a recording by its name
        const QStringList here = TranscribeService::readableEndings();
        QVERIFY(here.contains(QStringLiteral("wav")));
        const QString filter = TranscribeService::fileFilter();
        // the catch-all entry: its pattern, not its (translatable) words
        QVERIFY(filter.contains(QStringLiteral(" (*)")));
        for (const QString &ending : here) {
            QVERIFY2(filter.contains(QStringLiteral("*.") + ending), qPrintable(ending));
            QVERIFY(TranscribeService::isAudioFile(QStringLiteral("a.") + ending));
            QVERIFY(TranscribeService::isReadableAudioFile(QStringLiteral("C:/music/Take 1.") + ending.toUpper()));
        }
        for (const QString &ending : oggAndAiff)
            QCOMPARE(filter.contains(QStringLiteral("*.") + ending + QLatin1Char(' '))
                         || filter.contains(QStringLiteral("*.") + ending + QLatin1Char(')')),
                     here.contains(ending));
        // a file it reads has nothing against it; any other is answered with the formats that work
        QVERIFY(TranscribeService::unreadableReason(QStringLiteral("C:/music/song.wav")).isEmpty());
        for (const QString &path : {QStringLiteral("C:/music/song.xyz"), QStringLiteral("C:/music/song")}) {
            QVERIFY(!TranscribeService::isReadableAudioFile(path));
            const QString reason = TranscribeService::unreadableReason(path).english();
            QVERIFY2(reason.contains(here.join(QStringLiteral(", "))), qPrintable(reason));
        }
        QVERIFY(TranscribeService::unreadableReason(QStringLiteral("C:/music/song.xyz")).english().contains(QStringLiteral(".xyz")));

        // Phase 54: the reason is the transcribe tool's error (English) and the
        // drop overlay's text (translated); the same files are refused under a
        // translator that alters every sentence
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        QVERIFY(TranscribeService::unreadableReason(QStringLiteral("C:/music/song.wav")).isEmpty());
        const UiText reason = TranscribeService::unreadableReason(QStringLiteral("C:/music/song.xyz"));
        QVERIFY(!reason.isEmpty());
        QVERIFY2(reason.english().contains(QStringLiteral(".xyz")) && reason.english().contains(here.join(QStringLiteral(", "))),
                 qPrintable(reason.english()));
        QVERIFY(reason.display() != reason.english());
        QVERIFY2(reason.display().contains(QStringLiteral(".xyz")), qPrintable(reason.display()));  // the file's ending stays
    }

    void foundInstrumentsOfAResult() {
        TranscribeService::Result r;
        // a free run: the instruments that came out, drums included, each once
        TranscribeMidi::Track organ;
        organ.program = 16;
        TranscribeMidi::Track drums;
        drums.drums = true;
        drums.channel = 9;
        r.tracks = {organ, drums, organ};
        QCOMPARE(TranscribeService::foundInstruments(r), (QStringList{QStringLiteral("organ"), QStringLiteral("drums")}));
        // the first reading's list wins over what the limited readings wrote
        r.instrumentsFound = {QStringLiteral("electric_bass"), QStringLiteral("organ")};
        QCOMPARE(TranscribeService::foundInstruments(r), r.instrumentsFound);
        // a run limited to a list names nothing new
        r.request.instruments = {QStringLiteral("flutes")};
        QVERIFY(TranscribeService::foundInstruments(r).isEmpty());
    }

    void pathsOfATool() {
        // what a tool's caller may name: an audio file by an absolute path on a drive of this PC
        QVERIFY(TranscribeService::toolPathError(QStringLiteral("C:/music/song.mp3")).isEmpty());
        QVERIFY(TranscribeService::toolPathError(QStringLiteral("D:\\takes\\take 3.WAV")).isEmpty());
        // another machine or a device: refused by the look of the path, and said so
        for (const QString &path :
             {QStringLiteral("\\\\server\\share\\a.wav"), QStringLiteral("//server/share/a.wav"),
              QStringLiteral("\\\\?\\C:\\music\\a.wav"), QStringLiteral("\\\\.\\C:\\music\\a.wav"),
              QStringLiteral("\\\\?\\UNC\\server\\share\\a.wav"), QStringLiteral("/\\server/share/a.wav"),
              QStringLiteral("\\/server\\share\\a.wav"), QStringLiteral("//./pipe/a.wav")}) {
            const QString error = TranscribeService::toolPathError(path);
            QVERIFY2(error.contains(QStringLiteral("network")), qPrintable(path + QStringLiteral(": ") + error));
            QVERIFY(!error.contains(QStringLiteral("absolute")));
        }
        // a relative path, and a file that is no recording
        QVERIFY(TranscribeService::toolPathError(QStringLiteral("song.wav")).contains(QStringLiteral("absolute")));
        QVERIFY(TranscribeService::toolPathError(QStringLiteral("music/song.wav")).contains(QStringLiteral("absolute")));
        for (const QString &path : {QStringLiteral("C:/Users/me/notes.txt"), QStringLiteral("C:/Windows/system.ini"),
                                    QStringLiteral("C:/music/song.mid"), QStringLiteral("C:/music/song")}) {
            const QString error = TranscribeService::toolPathError(path);
            QVERIFY2(error.contains(QStringLiteral("audio file")), qPrintable(path + QStringLiteral(": ") + error));
        }
    }

    void longRecordings() {
        // a file that says it is longer than the limit is refused before it is decoded only
        // when it claims more than twice the limit: a file may only estimate its length (a VBR
        // MP3 without a header), and the count of the decoded samples decides the rest
        const qint64 minute = 60 * 1000;
        const qint64 limit = TranscribeService::kMaxMinutes * minute;
        QVERIFY(!TranscribeService::isTooLong(0));
        QVERIFY(!TranscribeService::isTooLong(-1));               // not known
        QVERIFY(!TranscribeService::isTooLong(4 * minute));
        QVERIFY(!TranscribeService::isTooLong(limit));
        QVERIFY(!TranscribeService::isTooLong(limit + minute));
        QVERIFY(!TranscribeService::isTooLong(limit + limit / 2));   // an estimate far off is read
        QVERIFY(!TranscribeService::isTooLong(2 * limit));
        QVERIFY(TranscribeService::isTooLong(2 * limit + 1000));
        QVERIFY(TranscribeService::isTooLong(5 * limit));
        // the room made for a recording at once: its length and a little more ...
        QCOMPARE(TranscribeService::samplesToReserve(10 * 1000, 44100), size_t(12) * 44100);
        QCOMPARE(TranscribeService::samplesToReserve(10 * 1000 + 999, 48000), size_t(12) * 48000);
        // ... nothing when the length or the sample rate is not known ...
        QCOMPARE(TranscribeService::samplesToReserve(0, 44100), size_t(0));
        QCOMPARE(TranscribeService::samplesToReserve(-1, 44100), size_t(0));
        QCOMPARE(TranscribeService::samplesToReserve(10 * 1000, 0), size_t(0));
        // ... and never more than ten minutes of it, whatever a file claims: a longer
        // recording grows the buffer as it is read
        const size_t most = size_t(10) * 60 * 96000;
        QCOMPARE(TranscribeService::samplesToReserve(10 * minute, 96000), most);
        QCOMPARE(TranscribeService::samplesToReserve(limit, 96000), most);
        QCOMPARE(TranscribeService::samplesToReserve(50 * limit, 96000), most);
        QVERIFY(TranscribeService::samplesToReserve(9 * minute, 96000) < most);
    }

    void sampleRatesOfARecording() {
        // every rate a recording format uses ...
        for (int hertz : {8000, 11025, 16000, 22050, 32000, 44100, 48000, 88200, 96000, 176400, 192000, 352800, 384000})
            QVERIFY2(TranscribeService::isUsableSampleRate(hertz), qPrintable(QString::number(hertz)));
        QVERIFY(TranscribeService::isUsableSampleRate(TranscribeService::kMinSampleRate));
        // ... but none a damaged header makes up: it would cost the resampler minutes
        QVERIFY(!TranscribeService::isUsableSampleRate(0));
        QVERIFY(!TranscribeService::isUsableSampleRate(-44100));
        QVERIFY(!TranscribeService::isUsableSampleRate(TranscribeService::kMinSampleRate - 1));
        QVERIFY(!TranscribeService::isUsableSampleRate(TranscribeService::kMaxSampleRate + 1));
        QVERIFY(!TranscribeService::isUsableSampleRate(2000000000));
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
        UiText error;
        QVERIFY(!service->start(request, &error));
        QVERIFY(!error.isEmpty());
        QVERIFY(!service->isBusy());

        // a blocker's reason comes back as it is - asked before anything else
        service->setBlocker([]() { return UiText::verbatim(QStringLiteral("busy elsewhere")); });
        error = UiText();
        QVERIFY(!service->start(request, &error));
        QCOMPARE(error.english(), QStringLiteral("busy elsewhere"));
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
        UiText error;
        QVERIFY(!TranscribeService::instance()->start(request, &error));
        QVERIFY(error.english().contains(QStringLiteral("recording.wav")));
        QVERIFY(!TranscribeService::instance()->isBusy());
    }

    // The failure paths of a job that did start, without a real model: a file
    // the decoder cannot read, one it reports an error for from inside its own
    // start (an MP3 with a cover picture), and a recording that decodes but whose model
    // folder (the three files exist, their content is no model) does not
    // load. Each ends with exactly one failed() - never finished() - after
    // start() returned, and the service is free again.
    void startedJobFailures_endInOneFailedSignal() {
        if (!MuScriptorGenerator::available()) QSKIP("this build has no ONNX Runtime");
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        for (const char *name : {"frontend.onnx", "decoder.onnx", "muscriptor.json"}) {
            QFile f(dir.filePath(QLatin1String(name)));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("not a model");
        }
        QVERIFY(MuScriptorGenerator::isModelFolder(dir.path()));
        // half a second of a 440 Hz tone: 16 kHz, mono, 16 bit
        const int rate = 16000, samples = rate / 2;
        QByteArray pcm;
        for (int i = 0; i < samples; ++i) {
            const qint16 v = qint16(8000.0 * std::sin(2.0 * 3.14159265358979 * 440.0 * i / rate));
            pcm.append(char(v & 0xFF)).append(char((v >> 8) & 0xFF));
        }
        auto le32 = [](quint32 v) {
            QByteArray b;
            for (int i = 0; i < 4; ++i) b.append(char((v >> (8 * i)) & 0xFF));
            return b;
        };
        auto le16 = [](quint16 v) { return QByteArray(1, char(v & 0xFF)) + QByteArray(1, char(v >> 8)); };
        const QByteArray wav = "RIFF" + le32(36 + pcm.size()) + "WAVE" + "fmt " + le32(16) + le16(1) + le16(1)
                               + le32(rate) + le32(rate * 2) + le16(2) + le16(16) + "data" + le32(pcm.size()) + pcm;
        QFile tone(dir.filePath(QStringLiteral("tone.wav")));
        QVERIFY(tone.open(QIODevice::WriteOnly));
        tone.write(wav);
        tone.close();
        QFile broken(dir.filePath(QStringLiteral("broken.wav")));
        QVERIFY(broken.open(QIODevice::WriteOnly));
        broken.write(QByteArray(4096, char(0x5A)));
        broken.close();
        // An MP3 with an embedded cover picture (0.4 s of a tone, a 2x2 PNG): Qt's FFmpeg
        // decoder reports "Cannot create codec" for the picture from inside start(), and a
        // decoder that was stopped inside that signal crashed the editor. Whichever backend
        // decodes it here: the job ends in one failed() - the model folder is no model.
        QFile cover(dir.filePath(QStringLiteral("cover.mp3")));
        QVERIFY(cover.open(QIODevice::WriteOnly));
        cover.write(QByteArray::fromBase64(
            "SUQzAwAAAAABGFRTU0UAAAAPAAAATGF2ZjYwLjIwLjEwMABBUElDAAAAawAAAGltYWdlL3BuZwAAAIlQTkcNChoKAAAADUlIRFIA"
            "AAACAAAAAggCAAAA/dSacwAAAAlwSFlzAAAAAAAAAAEAhHkXcwAAABBJREFUeJxjOGEjAkQMEAoAIX4EYeZCrD8AAAAASUVORK5C"
            "YIIAAAAAAAAAAAAA//MoxAALwALNv0EYAqkAZLh/+AAD4Pg+D58EIPg+CDjkuD4Pg/wQdg+f/5QP8HDmIAf1g4cyAP8CO5/oaUoF"
            "//4NAE9feP39//MoxAwQMOaIAZuQADCi84RmBhkcYogUUPHFQHyDeEPhAcYt6ADqHcxAhzhzij/kVIqZF4vf+iiYiI99YKiI9/BV"
            "///7kadq//MoxAYOaHY4Ad4QAG5AXCMAUCYBA1GBsC6YWA8ppwDDG/6QMYr4uhhzBXmEkJGFwdTAuAFR9ep+rUyKu////0qld5dp"
            "f0Kg//MoxAcNYGowAAe2LAgIATMAMC4wFgbzBZFuMmryg1QR5jBGBdMdBDhrMys1BSMiK06Kzwxv//////6q///9yh+3tYSIgIYB"
            "//MoxAwOmG4sAOf4gA2YUHRjlDmlM8YaChKGN6BGRgZ4FqZnNJqaAGOSIBiegY09+JfSAn////0f/r2V///9yRsrSlLiYFHi//Mo"
            "xAwOcG4sAN+4gLDFwBY5+QoapoTx2mAfGI2C+ZFQZhDUBdEEgTVSbDJJuoGXf//////s/////6H///3TP6zpIYtyCQUY//MoxA0M"
            "sGo0AOe2gBBCYbKxmCVmULkyauwxpgrgfGECZtN4Y8bAoxTWcWLWR7P///+9///9U8UgZmSHMKA4wKKzDhmMs0ky//MoxBULsG40"
            "AOe2gRDW00dRvzCECENGQDgZ0yYjDjRSbyReWWwx///9R96HRZKi2HDgCSzUhI9FXNJw6M52QjTD2BgMgHIx//MoxCENGG4wAN+4"
            "gC28AHMUBS23oj8xXD3////R//0K///9UrtM5SFLhAADmCQ0YkJpnOJGXBd0bHItRg4AWgUgNc2zGUEB//MoxCcLkG40AOe2gRUn"
            "S40VtcpqsSN+WQpOCMAsEARGAaCyYGwlBix4aGYIMgYLoN5t1p8MRoRg0rW5C5y3YCP////T//21//MoxDMMmG44AAe0LAY5Lt/w"
            "B+888/w59SkjEshsVAm1RHkDKWS5eEBSyk5vP3AwMDfAwAAHB+Yefg4AEdH5h78HAAjo/MP+//MoxDsVaIKMf1oYAQeAO6fmH+AO"
            "AHZn5j/geAO/8z//wD//M//8QhIghBACyoqErWv8EhzEipTV/zITz3e+Vf8GygEIY0MU//MoxCAUiZaAM5qAABLh8oekKTGaSevx"
            "Zo6CdIER//mxFSgxeLP/7l04xsd//5dOKNjFZqZM/ywuMIi4xn/01UxBTUUzLjEw//MoxAgAAANIAcAAADBVVVVVVVVVVVVVVVVV"
            "VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV"));
        cover.close();

        TranscribeService *service = TranscribeService::instance();
        for (const QString &file : {broken.fileName(), cover.fileName(), tone.fileName()}) {
            QSignalSpy finished(service, &TranscribeService::finished);
            QSignalSpy failed(service, &TranscribeService::failed);
            QSignalSpy cancelled(service, &TranscribeService::cancelled);
            TranscribeService::Request request;
            request.audioPath = file;
            request.modelFolder = dir.path();
            // a caller learns that its job started before it hears how it ended
            bool insideStart = true;
            int failedInsideStart = 0;
            const QMetaObject::Connection watch = connect(service, &TranscribeService::failed, this, [&]() {
                if (insideStart) ++failedInsideStart;
            });
            UiText error;
            const bool accepted = service->start(request, &error);
            insideStart = false;
            disconnect(watch);
            QVERIFY2(accepted, qPrintable(error.english()));
            QCOMPARE(failedInsideStart, 0);
            QTRY_COMPARE_WITH_TIMEOUT(int(failed.size()), 1, 30000);
            QVERIFY2(!failed.first().first().value<UiText>().isEmpty(), qPrintable(file));
            QTRY_VERIFY_WITH_TIMEOUT(!service->isBusy() && !service->isWindingDown(), 30000);
            QTest::qWait(100);
            QCOMPARE(int(failed.size()), 1);
            QCOMPARE(int(finished.size()), 0);
            QCOMPARE(int(cancelled.size()), 0);
        }
    }

    // Phase 54 (I18N-085): a model folder that does not load fails the job with the
    // transcriber's own sentence - English in what the tool hands the AI (english()),
    // translated on the tab (display()), the file's path unchanged in both.
    void displayBridge_aModelThatDoesNotLoad_englishForTheToolTranslatedOnDisplay() {
        if (!MuScriptorGenerator::available()) QSKIP("this build has no ONNX Runtime");
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        for (const char *name : {"frontend.onnx", "decoder.onnx", "muscriptor.json"}) {
            QFile f(dir.filePath(QLatin1String(name)));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("not a model");
        }
        // half a second of a 440 Hz tone: 16 kHz, mono, 16 bit
        const int rate = 16000, samples = rate / 2;
        QByteArray pcm;
        for (int i = 0; i < samples; ++i) {
            const qint16 v = qint16(8000.0 * std::sin(2.0 * 3.14159265358979 * 440.0 * i / rate));
            pcm.append(char(v & 0xFF)).append(char((v >> 8) & 0xFF));
        }
        auto le32 = [](quint32 v) {
            QByteArray b;
            for (int i = 0; i < 4; ++i) b.append(char((v >> (8 * i)) & 0xFF));
            return b;
        };
        auto le16 = [](quint16 v) { return QByteArray(1, char(v & 0xFF)) + QByteArray(1, char(v >> 8)); };
        QFile tone(dir.filePath(QStringLiteral("tone.wav")));
        QVERIFY(tone.open(QIODevice::WriteOnly));
        tone.write("RIFF" + le32(36 + pcm.size()) + "WAVE" + "fmt " + le32(16) + le16(1) + le16(1) + le32(rate)
                   + le32(rate * 2) + le16(2) + le16(16) + "data" + le32(pcm.size()) + pcm);
        tone.close();

        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        TranscribeService *service = TranscribeService::instance();
        QSignalSpy failed(service, &TranscribeService::failed);
        TranscribeService::Request request;
        request.audioPath = tone.fileName();
        request.modelFolder = dir.path();
        UiText error;
        QVERIFY2(service->start(request, &error), qPrintable(error.english()));
        QTRY_COMPARE_WITH_TIMEOUT(int(failed.size()), 1, 30000);
        QTRY_VERIFY_WITH_TIMEOUT(!service->isBusy() && !service->isWindingDown(), 30000);
        const UiText why = failed.first().first().value<UiText>();
        const QString english = why.english();
        const QString sentence = QStringLiteral("\" does not describe a MuScriptor export for the editor.");
        QVERIFY2(english.startsWith(QLatin1Char('"')) && english.endsWith(sentence), qPrintable(english));
        const QString config = english.mid(1, english.size() - 1 - sentence.size());   // the file, as the model was asked for it
        QVERIFY2(config.endsWith(QStringLiteral("muscriptor.json")), qPrintable(config));
        QCOMPARE(why.display(),
                 ScramblingTranslator::scramble(QStringLiteral("\"%1\" does not describe a MuScriptor export for the editor."))
                     .arg(config));
        QVERIFY(!why.display().contains(QStringLiteral("does not describe")));
        QVERIFY(why.display().contains(config));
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
        UiText error;

        // a cancel while it works: one signal, free again, and no late result
        QSignalSpy cancelled(service, &TranscribeService::cancelled);
        QSignalSpy finished(service, &TranscribeService::finished);
        QSignalSpy failed(service, &TranscribeService::failed);
        QVERIFY2(service->start(request, &error), qPrintable(error.english()));
        QVERIFY(service->isBusy());
        QTest::qWait(1500);
        service->cancel();
        QCOMPARE(int(cancelled.size()), 1);
        QVERIFY(!service->isBusy());
        // while the cancelled worker is at its last step nothing new starts, and no
        // late result of it arrives - neither as a result nor as a failure
        if (service->isWindingDown()) {
            QVERIFY(!service->start(request, &error));
            QVERIFY(error.english().contains(QStringLiteral("still finishing")));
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
        connect(service, &TranscribeService::statusChanged, this, [&clock](const UiText &text) {
            static int n = 0;
            if (n++ % 10 == 0 || !text.english().startsWith(QLatin1String("Transcribing")))
                qInfo("%6.1f s  %s", clock.elapsed() / 1000.0, qPrintable(text.english()));
        });
        QVERIFY2(service->start(request, &error), qPrintable(error.english()));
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
        QVERIFY2(failed.isEmpty(), failed.isEmpty() ? "" : qPrintable(failed.first().first().value<UiText>().english()));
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
            qInfo("   %s", qPrintable(r.tempoNote.english()));
        }
        if (!request.beatFolder.isEmpty()) QVERIFY2(r.tempoDetected, qPrintable(r.tempoNote.english()));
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
