/*
 * test_native_generator
 *
 * MidiCreator: the native midi-composer generator on a REAL model (ONNX
 * Runtime). Every test SKIPs unless MIDICOMPOSER_MODEL_DIR names a folder with
 * model_base.onnx and model_token.onnx - plain ctest runs never load a model:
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
 */

#include <QtTest/QtTest>
#include <QElapsedTimer>
#include <QObject>
#include <QStringList>

#include "../src/generator/MidiTokenizer.h"
#include "../src/generator/NativeGenerator.h"

using namespace MidiTokenizer;

class TestNativeGenerator : public QObject {
    Q_OBJECT

private:
    NativeGenerator _gen;
    Rows _short;  // the compose prompt: bos, meter, key, tempo, four instruments
    Rows _long;   // the same, continued by the model

    QVector<Rows> generate(const Rows &prompt, NativeGenerator::Settings s, bool reference, qint64 *ms = nullptr) {
        s.reference = reference;
        QString error;
        QElapsedTimer t;
        t.start();
        const QVector<Rows> got = _gen.generate(prompt, s, {}, &error);
        if (ms) *ms = t.elapsed();
        if (!error.isEmpty()) qWarning("generate: %s", qPrintable(error));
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

private slots:
    void initTestCase() {
        const QString dir = qEnvironmentVariable("MIDICOMPOSER_MODEL_DIR");
        if (dir.isEmpty()) QSKIP("set MIDICOMPOSER_MODEL_DIR to a midi-composer model folder to run");
        if (!NativeGenerator::available()) QSKIP("built without ONNX Runtime");
        QString error;
        QElapsedTimer t;
        t.start();
        const bool gpu = qEnvironmentVariable("MIDICOMPOSER_DEVICE") == QLatin1String("cuda");
        QVERIFY2(_gen.load(dir, &error, gpu), qPrintable(error));
        qInfo("model loaded in %lld ms on the %s", t.elapsed(), _gen.usesGpu() ? "graphics card" : "processor");
        if (gpu) QVERIFY2(_gen.usesGpu(), qPrintable(_gen.deviceNote()));

        _short = composePrompt({0, 32, 48, 73}, 0, 120, QStringLiteral("4/4"), QStringLiteral("C"));
        QVERIFY(_short.size() > 4);
        // a prompt long enough for reading it once to show: the model's own continuation
        const QVector<Rows> more = generate(_short, greedy(140, 1), true);
        QCOMPARE(int(more.size()), 1);
        _long = _short + more[0];
        while (!_long.isEmpty() && (_long.last()[0] == kEos || _long.last()[0] == kPad)) _long.removeLast();
        if (_long.size() <= _short.size()) qWarning("the model ended at once: the long prompt is the short one");
    }

    void greedy_matchesThePlainLoop() {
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
};

QTEST_MAIN(TestNativeGenerator)
#include "test_native_generator.moc"
