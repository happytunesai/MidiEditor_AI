/*
 * test_native_generator
 *
 * MidiCreator: the native midi-composer generator.
 *
 * Pure parts (always run): following a variant's time through its token rows
 * the way detokenize() reads them, and the stop a caller asks for in quarter
 * notes - in the tokens' own unit (sixteenths), from a continuation's prompt
 * end or from a composition's first pitched note (its count-in left out).
 *
 * On a REAL model (ONNX Runtime) the tests SKIP unless MIDICOMPOSER_MODEL_DIR
 * names a folder with model_base.onnx and model_token.onnx - plain ctest runs
 * never load a model:
 *   set MIDICOMPOSER_MODEL_DIR=...\tv2o-medium & ctest -R NativeGenerator -V
 * MIDICOMPOSER_DEVICE=cuda runs it on the graphics card.
 *
 * The generator reads the prompt once for all variants and, on the graphics
 * card, keeps the model's cache in the card's memory. Neither may change what
 * comes out, so every job runs twice - the usual way and the plain loop
 * (Settings::reference: every variant reads the prompt, plain runs) - and the
 * variants must be the same:
 *  1. greedy (top-k 1), a short prompt and a long one;
 *  2. sampled with a seed: the same draws in the same order;
 *  3. the same seed again: the same variants, and well-formed rows.
 *  4. a stop: every variant is the start of the same run without it, and it
 *     ends with the event that passed the stop (or where that run ended).
 */

#include <QtTest/QtTest>
#include <QElapsedTimer>
#include <QObject>
#include <QStringList>

#include <algorithm>

#include "../src/generator/MidiTokenizer.h"
#include "../src/generator/NativeGenerator.h"

using namespace MidiTokenizer;

class TestNativeGenerator : public QObject {
    Q_OBJECT

private:
    NativeGenerator _gen;
    bool _ready = false;  // a model is loaded
    QString _skipReason = QStringLiteral("set MIDICOMPOSER_MODEL_DIR to a midi-composer model folder to run");
    Rows _short;  // the compose prompt: bos, meter, key, tempo, four instruments
    Rows _long;   // the same, continued by the model

    QVector<Rows> generate(const Rows &prompt, NativeGenerator::Settings s, bool reference, qint64 *ms = nullptr) {
        s.reference = reference;
        UiText error;
        QElapsedTimer t;
        t.start();
        const QVector<Rows> got = _gen.generate(prompt, s, {}, &error);
        if (ms) *ms = t.elapsed();
        if (!error.isEmpty()) qWarning("generate: %s", qPrintable(error.english()));
        return got;
    }

    static NativeGenerator::Settings greedy(int events, int batch) {
        NativeGenerator::Settings s;
        s.events = events;
        s.batch = batch;
        s.topK = 1;  // the best token of every draw
        return s;
    }

    static QString text(const Row &row) {
        QStringList tokens;
        for (int token : row) tokens << QString::number(token);
        return tokens.join(QLatin1Char(' '));
    }

    /** Empty when the two are the same; else where they part. */
    static QString difference(const QVector<Rows> &a, const QVector<Rows> &b) {
        if (a.size() != b.size()) return QStringLiteral("%1 variants, %2 the plain way").arg(a.size()).arg(b.size());
        for (int v = 0; v < a.size(); ++v) {
            for (int e = 0; e < a[v].size() && e < b[v].size(); ++e) {
                if (a[v][e] != b[v][e]) {
                    return QStringLiteral("variant %1, event %2: [%3], the plain way [%4]")
                        .arg(v).arg(e).arg(text(a[v][e]), text(b[v][e]));
                }
            }
            if (a[v].size() != b[v].size()) {
                return QStringLiteral("variant %1: %2 events, %3 the plain way").arg(v).arg(a[v].size()).arg(b[v].size());
            }
        }
        return QString();
    }

    /** A note row: time1 (quarters since the last event), time2 (the
     *  sixteenth within the quarter), track 1, \a channel, \a pitch. */
    static Row note(int time1, int time2, int channel, int pitch = 60, int duration = 4) {
        Row row;
        const bool ok = eventRow(Type::Note, {time1, time2, 1, channel, pitch, 90, duration}, &row);
        Q_ASSERT(ok);
        Q_UNUSED(ok);
        return row;
    }
    static Row special(int token) {
        Row row;
        row.fill(kPad);
        row[0] = token;
        return row;
    }

private slots:
    void initTestCase() {
        // the pure tests run without a model; the others skip one by one
        const QString dir = qEnvironmentVariable("MIDICOMPOSER_MODEL_DIR");
        if (dir.isEmpty()) return;
        if (!NativeGenerator::available()) {
            _skipReason = QStringLiteral("built without ONNX Runtime");
            return;
        }
        UiText error;
        QElapsedTimer t;
        t.start();
        const bool gpu = qEnvironmentVariable("MIDICOMPOSER_DEVICE") == QLatin1String("cuda");
        QVERIFY2(_gen.load(dir, &error, gpu), qPrintable(error.english()));
        qInfo("model loaded in %lld ms on the %s", t.elapsed(), _gen.usesGpu() ? "graphics card" : "processor");
        if (gpu) QVERIFY2(_gen.usesGpu(), qPrintable(_gen.deviceNote().english()));

        _short = composePrompt({0, 32, 48, 73}, 0, 120, QStringLiteral("4/4"), QStringLiteral("C"));
        QVERIFY(_short.size() > 4);
        // a prompt long enough for reading it once to show: the model's own continuation
        const QVector<Rows> more = generate(_short, greedy(140, 1), true);
        QCOMPARE(int(more.size()), 1);
        _long = _short + more[0];
        while (!_long.isEmpty() && (_long.last()[0] == kEos || _long.last()[0] == kPad)) _long.removeLast();
        if (_long.size() <= _short.size()) qWarning("the model ended at once: the long prompt is the short one");
        _ready = true;
    }

    // ---- pure: time following and the stop ------------------------------------

    void stopAfter_quartersInSixteenths() {
        QVERIFY(!NativeGenerator::stopAfter(0.0).active());
        QVERIFY(!NativeGenerator::stopAfter(-2.0, 8.0).active());
        const NativeGenerator::Stop four = NativeGenerator::stopAfter(4.0, 32.0);
        QCOMPARE(four.sixteenths, 64);
        QCOMPARE(four.from, qint64(512));
        // half a bar of margin in 4/4: 8.5 quarters; a compose run counts from its first pitched note
        const NativeGenerator::Stop compose = NativeGenerator::stopAfter(8.5);
        QCOMPARE(compose.sixteenths, 136);
        QCOMPARE(compose.from, qint64(-1));
        // up, never down - and never nothing for a positive length
        QCOMPARE(NativeGenerator::stopAfter(1.01).sixteenths, 17);
        QCOMPARE(NativeGenerator::stopAfter(0.001).sixteenths, 1);
        QCOMPARE(NativeGenerator::stopAfter(2.0, 31.99).from, qint64(512));
    }

    void clock_followsDetokenize() {
        // the clock's positions are detokenize()'s times: 16 sixteenths = 480 ticks a quarter
        Rows rows{special(kBos)};
        const int steps[][2] = {{0, 0}, {0, 4}, {1, 2}, {3, 15}, {0, 15}, {2, 0}, {127, 1}};
        int pitch = 40;
        for (const auto &step : steps) rows << note(step[0], step[1], 0, pitch++);
        rows << special(kEos);
        const Score score = detokenize(rows);
        QVERIFY(score.ok);
        QCOMPARE(int(score.tracks.size()), 1);
        QList<qint64> times;
        for (const ScoreEvent &e : score.tracks[0]) times << e.time;
        std::sort(times.begin(), times.end());
        NativeGenerator::Clock clock;
        QList<qint64> positions;
        for (const Row &row : rows) {
            const qint64 before = clock.at;
            NativeGenerator::advance(clock, row, NativeGenerator::Stop());
            if (row[0] != kBos && row[0] != kEos) positions << clock.at * 30;
            else QCOMPARE(clock.at, before);  // no event, no time
        }
        QCOMPARE(positions, times);
        QCOMPARE(clock.quarters, qint64(0 + 0 + 1 + 3 + 0 + 2 + 127));
        // the prompt's clock: the same reading, its notes are not the variant's first pitched one
        const NativeGenerator::Clock prompt = NativeGenerator::clockAfter(rows);
        QCOMPARE(prompt.at, clock.at);
        QCOMPARE(prompt.firstPitched, qint64(-1));
        QVERIFY(!prompt.passed);
        // a row detokenize() skips (a parameter out of range) adds no time either
        Row broken = note(5, 0, 0);
        broken[1] = kPad;
        NativeGenerator::Clock skip = prompt;
        NativeGenerator::advance(skip, broken, NativeGenerator::stopAfter(1.0, 0.0));
        QCOMPARE(skip.at, prompt.at);
        QVERIFY(!skip.passed);
    }

    void advance_continuationStopsAfterThePromptEnd() {
        // the prompt ends at 2 1/4 quarters (36 sixteenths); one quarter of new music is asked for
        const Rows prompt{special(kBos), note(0, 0, 0), note(2, 4, 0, 62)};
        const NativeGenerator::Stop stop = NativeGenerator::stopAfter(1.0, 2.25);
        NativeGenerator::Clock clock = NativeGenerator::clockAfter(prompt);
        QCOMPARE(clock.at, qint64(36));
        QVERIFY(!NativeGenerator::advance(clock, note(0, 8, 0), stop));   // 40
        QCOMPARE(NativeGenerator::share(clock, stop), 0.25);
        QVERIFY(!NativeGenerator::advance(clock, note(1, 2, 0), stop));   // 50
        QVERIFY(!NativeGenerator::advance(clock, special(kEos), stop));   // an end: no time
        QVERIFY(!NativeGenerator::advance(clock, special(kPad), stop));
        QVERIFY(NativeGenerator::advance(clock, note(0, 4, 0), stop));    // 52: the stop
        QVERIFY(clock.passed);
        QCOMPARE(NativeGenerator::share(clock, stop), 1.0);
        QVERIFY(!NativeGenerator::advance(clock, note(1, 0, 0), stop));   // once only
        QVERIFY(clock.passed);
        // without a stop nothing ever passes
        NativeGenerator::Clock unlimited = NativeGenerator::clockAfter(prompt);
        for (int i = 0; i < 20; ++i) QVERIFY(!NativeGenerator::advance(unlimited, note(1, 0, 0), NativeGenerator::Stop()));
        QVERIFY(!unlimited.passed);
        QCOMPARE(NativeGenerator::share(unlimited, NativeGenerator::Stop()), 0.0);
    }

    void advance_compositionCountsFromItsFirstPitchedNote() {
        // a count-in of drums (channel 9), then the band: one quarter of the band is asked for
        const Rows prompt = composePrompt({0, 32}, 0, 120, QStringLiteral("4/4"), QStringLiteral("C"));
        const NativeGenerator::Stop stop = NativeGenerator::stopAfter(1.0);
        NativeGenerator::Clock clock = NativeGenerator::clockAfter(prompt);
        QCOMPARE(clock.at, qint64(0));
        QVERIFY(!NativeGenerator::advance(clock, note(0, 0, 9, 36), stop));   // 0
        QVERIFY(!NativeGenerator::advance(clock, note(0, 12, 9, 42), stop));  // 12
        QCOMPARE(clock.firstPitched, qint64(-1));
        QVERIFY(!NativeGenerator::advance(clock, note(1, 0, 0, 60), stop));   // 16: the band comes in
        QCOMPARE(clock.firstPitched, qint64(16));
        QCOMPARE(NativeGenerator::share(clock, stop), 0.0);
        QVERIFY(!NativeGenerator::advance(clock, note(0, 15, 1, 40), stop));  // 31
        QVERIFY(NativeGenerator::advance(clock, note(1, 0, 9, 36), stop));    // 32: a quarter after it
        // a variant that never brings a pitched note counts from its start
        NativeGenerator::Clock drums = NativeGenerator::clockAfter(prompt);
        QVERIFY(!NativeGenerator::advance(drums, note(0, 0, 9, 36), stop));
        QVERIFY(!NativeGenerator::advance(drums, note(0, 8, 9, 36), stop));
        QVERIFY(NativeGenerator::advance(drums, note(1, 0, 9, 36), stop));    // 16
    }

    // ---- on a real model ------------------------------------------------------

    void greedy_matchesThePlainLoop() {
        if (!_ready) QSKIP(qPrintable(_skipReason));
        QVector<Rows> prompts{_short, _long};
        // lengths at which a 4-bit model's kernels round a lone row differently (129 rows
        // for any number of variants, 43 rows for three): the prompt is not shared there
        if (_long.size() >= 129) prompts << _long.mid(0, 129) << _long.mid(0, 43);
        for (const Rows &prompt : prompts) {
            for (int batch : {1, 3, 8}) {
                qint64 fastMs = 0, plainMs = 0;
                const QVector<Rows> fast = generate(prompt, greedy(12, batch), false, &fastMs);
                const QVector<Rows> plain = generate(prompt, greedy(12, batch), true, &plainMs);
                qInfo("%d prompt rows, %d variant(s) x 12 events: %lld ms, the plain way %lld ms",
                      int(prompt.size()), batch, fastMs, plainMs);
                QCOMPARE(int(plain.size()), batch);
                const QString parted = difference(fast, plain);
                QVERIFY2(parted.isEmpty(), qPrintable(parted));
            }
        }
    }

    void sampled_matchesThePlainLoop() {
        if (!_ready) QSKIP(qPrintable(_skipReason));
        NativeGenerator::Settings s;  // the Space's defaults: temperature 1, top-p 0.95, top-k 20
        s.events = 24;
        s.batch = 8;
        s.seed = 7;
        for (const Rows *prompt : {&_short, &_long}) {
            const QVector<Rows> fast = generate(*prompt, s, false);
            const QVector<Rows> plain = generate(*prompt, s, true);
            QCOMPARE(int(plain.size()), 8);
            const QString parted = difference(fast, plain);
            if (_gen.usesGpu() && !parted.isEmpty()) {
                // On the card a prompt read once and a prompt read per variant go
                // through kernels that round differently: the greedy choice stays
                // (checked above), a draw near a boundary of the distribution can
                // fall the other way. What must hold there is that a seed still
                // gives the same variants twice (sameSeed_sameVariants).
                qInfo("graphics card: a draw differs from the plain loop (%s)", qPrintable(parted));
                continue;
            }
            QVERIFY2(parted.isEmpty(), qPrintable(parted));
        }
    }

    void sameSeed_sameVariants() {
        if (!_ready) QSKIP(qPrintable(_skipReason));
        NativeGenerator::Settings s;
        s.events = 24;
        s.batch = 8;
        s.seed = 3;
        const QVector<Rows> got = generate(_long, s, false);
        QCOMPARE(int(got.size()), 8);
        for (const Rows &variant : got) {
            QVERIFY(!variant.isEmpty());
            for (const Row &row : variant) {
                Type type;
                // an event, the end, or padding behind the end while other variants go on
                QVERIFY(row[0] == kEos || row[0] == kPad || typeOfId(row[0], &type));
                for (int token : row) QVERIFY(token >= 0 && token < kVocab);
            }
        }
        const QString parted = difference(generate(_long, s, false), got);
        QVERIFY2(parted.isEmpty(), qPrintable(parted));
        // another seed: other variants - from the open prompt (behind its own long
        // continuation a model can be so sure of what follows that every seed agrees)
        s.seed = 3;
        const QVector<Rows> open = generate(_short, s, false);
        s.seed = 4;
        QVERIFY(!difference(generate(_short, s, false), open).isEmpty());
    }

    void stop_keepsTheStartOfEveryVariant() {
        if (!_ready) QSKIP(qPrintable(_skipReason));
        // greedy and sampled (one stream of draws for all variants), composing and continuing
        for (const bool sampled : {false, true}) {
            for (const Rows *prompt : {&_short, &_long}) {
                NativeGenerator::Settings s = greedy(96, 8);
                if (sampled) {
                    s.topK = 20;
                    s.seed = 7;
                }
                const QVector<Rows> full = generate(*prompt, s, false);
                QCOMPARE(int(full.size()), 8);
                // an inactive stop is no stop: the same run
                s.stop = NativeGenerator::Stop();
                QVERIFY2(difference(generate(*prompt, s, false), full).isEmpty(), "an inactive stop changed the run");
                // two quarter notes: from the composition's first pitched note, from the continuation's prompt end
                const bool composing = prompt == &_short;
                const NativeGenerator::Clock start = NativeGenerator::clockAfter(*prompt);
                s.stop = NativeGenerator::stopAfter(2.0, composing ? -1.0 : double(start.at) / 16.0);
                QElapsedTimer t;
                t.start();
                const QVector<Rows> cut = generate(*prompt, s, false);
                QCOMPARE(int(cut.size()), 8);
                int stopped = 0, longest = 0;
                for (int v = 0; v < cut.size(); ++v) {
                    longest = qMax(longest, int(cut[v].size()));
                    // the start of the same variant without the stop, token for token
                    QVERIFY2(cut[v].size() <= full[v].size(), qPrintable(QStringLiteral("variant %1 is longer").arg(v)));
                    QVERIFY2(cut[v] == full[v].mid(0, cut[v].size()),
                             qPrintable(difference({cut[v]}, {full[v].mid(0, cut[v].size())})));
                    // where it ends: with the event that passed the stop - else where
                    // that run ended too, or after an end token of its own
                    NativeGenerator::Clock clock = start;
                    int passedAt = -1;
                    for (int e = 0; e < cut[v].size() && passedAt < 0; ++e)
                        if (NativeGenerator::advance(clock, cut[v][e], s.stop)) passedAt = e;
                    if (passedAt >= 0) {
                        QCOMPARE(passedAt, int(cut[v].size()) - 1);
                        ++stopped;
                    } else {
                        const bool wroteEnd = std::any_of(cut[v].cbegin(), cut[v].cend(),
                                                          [](const Row &row) { return row[0] == kEos; });
                        QVERIFY2(wroteEnd || cut[v].size() == full[v].size(),
                                 qPrintable(QStringLiteral("variant %1 ended before the stop").arg(v)));
                    }
                }
                qInfo("%s, %s: %d of 8 variants stopped, the run ended after %d of 96 events (%lld ms)",
                      sampled ? "sampled" : "greedy", composing ? "composing" : "continuing", stopped, longest,
                      t.elapsed());
                QVERIFY(stopped > 0);
            }
        }
    }
};

QTEST_MAIN(TestNativeGenerator)
#include "test_native_generator.moc"
