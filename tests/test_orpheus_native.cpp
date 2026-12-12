/*
 * test_orpheus_native
 *
 * MidiCreator: the native Orpheus generator on a
 * REAL model (ONNX Runtime, CPU) against references from the same model in
 * Python (check_orpheus_onnx.py writes them into the model folder). Every
 * test SKIPs unless ORPHEUS_MODEL_DIR names such a folder - plain ctest runs
 * never load a model:
 *   set ORPHEUS_MODEL_DIR=...\orpheus-medium-4bit & ctest -R OrpheusNative -V
 * ORPHEUS_DEVICE=cuda runs it on the graphics card (the references come from
 * the processor: float16 attention may round a near tie differently, so the
 * greedy runs there are compared for their first tokens only).
 *
 *  1. greedy continuation of prompt.txt = greedy_ort.txt (and a batch's rows agree);
 *  2. inpainting: greedy choice of the masked pitches = infill_ort.txt;
 *  3. one reading of the prompt shared by all variants against every variant
 *     reading it: the same tokens, greedy and sampled, composing and inpainting;
 *  4. ten sampled variants of 256 tokens: time and well-formed tokens;
 *  5. a stop: every variant is the start of the same run without it, ending
 *     with the time token that passed the stop - or that run's own variant.
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QObject>

#include <algorithm>

#include "../src/generator/OrpheusGenerator.h"
#include "../src/generator/OrpheusTokenizer.h"

using namespace OrpheusTokenizer;

class TestOrpheusNative : public QObject {
    Q_OBJECT

private:
    QString _dir;
    OrpheusGenerator _gen;

    static QVector<QVector<int>> readRows(const QString &path) {
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) return {};
        const QList<QByteArray> lines = f.readAll().split('\n');
        QVector<QVector<int>> rows;
        const int n = lines.value(0).trimmed().toInt();
        for (int i = 1; i <= n && i < lines.size(); ++i) {
            QVector<int> row;
            for (const QByteArray &p : lines[i].trimmed().split(' '))
                if (!p.isEmpty()) row << p.toInt();
            rows << row;
        }
        return rows;
    }

private slots:
    void initTestCase() {
        _dir = qEnvironmentVariable("ORPHEUS_MODEL_DIR");
        if (_dir.isEmpty()) QSKIP("set ORPHEUS_MODEL_DIR to an Orpheus model folder to run");
        if (!OrpheusGenerator::available()) QSKIP("built without ONNX Runtime");
        UiText error;
        QElapsedTimer t;
        t.start();
        const bool gpu = qEnvironmentVariable("ORPHEUS_DEVICE") == QLatin1String("cuda");
        QVERIFY2(_gen.load(_dir, &error, gpu), qPrintable(error.english()));
        qInfo("model loaded in %lld ms on the %s", t.elapsed(), _gen.usesGpu() ? "graphics card" : "processor");
        if (gpu) QVERIFY2(_gen.usesGpu(), qPrintable(_gen.deviceNote().english()));
    }

    void greedy_matchesPython() {
        const QVector<int> prompt = readRows(QDir(_dir).filePath(QStringLiteral("prompt.txt"))).value(0);
        const QVector<int> want = readRows(QDir(_dir).filePath(QStringLiteral("greedy_ort.txt"))).value(0);
        QVERIFY(!prompt.isEmpty() && !want.isEmpty());
        OrpheusGenerator::Settings s;
        s.tokens = int(want.size());
        s.batch = 1;
        s.temperature = 0.0f;
        UiText error;
        const QVector<QVector<int>> got = _gen.generate(prompt, s, {}, &error);
        QVERIFY2(got.size() == 1, qPrintable(error.english()));
        if (_gen.usesGpu()) {
            int same = 0;
            while (same < want.size() && same < got[0].size() && got[0][same] == want[same]) ++same;
            qInfo("graphics card: greedy identical to the processor reference for %d of %d tokens", same, int(want.size()));
            QVERIFY(same >= 8);
        } else {
            QCOMPARE(got[0], want);
        }
        // a batch: every row the same (one prefill, copied)
        s.batch = 3;
        s.tokens = 16;
        const QVector<QVector<int>> rows = _gen.generate(prompt, s, {}, &error);
        QCOMPARE(rows.size(), 3);
        for (const QVector<int> &r : rows) QCOMPARE(r, rows[0]);  // one prefill, every row alike
        if (!_gen.usesGpu()) QCOMPARE(rows[0], want.mid(0, 16));
    }

    void infill_matchesPython() {
        const QVector<QVector<int>> ref = readRows(QDir(_dir).filePath(QStringLiteral("infill_ort.txt")));
        QCOMPARE(ref.size(), 4);
        const QVector<int> &prompt = ref[0];
        QVector<OrpheusGenerator::Masked> masked;
        for (int index : ref[1]) masked << OrpheusGenerator::Masked{index, ref[2][0], ref[2][1]};
        OrpheusGenerator::Settings s;
        s.batch = 1;  // the reference ran one row (4-bit kernels may round a batch differently)
        s.temperature = 0.0f;
        UiText error;
        int lastDone = 0, total = 0;
        const QVector<QVector<int>> got = _gen.infill(prompt, masked, s, [&](int done, int all) {
            lastDone = done;
            total = all;
            return true;
        }, &error);
        QVERIFY2(got.size() == 1, qPrintable(error.english()));
        QCOMPARE(lastDone, total);
        const int end = masked.last().index + 1;
        QCOMPARE(got[0].size(), prompt.size());
        if (_gen.usesGpu()) {
            int same = 0;
            for (const OrpheusGenerator::Masked &m : masked) same += got[0][m.index] == ref[3][m.index] ? 1 : 0;
            qInfo("graphics card: %d of %d inpainted pitches as on the processor", same, int(masked.size()));
            QVERIFY(same * 2 >= masked.size());
        } else {
            QCOMPARE(got[0].mid(0, end), ref[3].mid(0, end));
        }
        QCOMPARE(got[0].mid(end), prompt.mid(end));  // behind the last masked token: as it was
        // sampled, a batch: only the masked tokens change, each within its range
        s.batch = 3;
        s.temperature = 1.0f;
        s.topP = 0.96f;
        const QVector<QVector<int>> rows = _gen.infill(prompt, masked, s, {}, &error);
        QCOMPARE(rows.size(), 3);
        for (const QVector<int> &row : rows) {
            for (int i = 0; i < row.size(); ++i) {
                const bool isMasked = std::any_of(masked.cbegin(), masked.cend(),
                                                  [i](const OrpheusGenerator::Masked &m) { return m.index == i; });
                if (isMasked) QVERIFY(row[i] >= ref[2][0] && row[i] <= ref[2][1]);
                else QCOMPARE(row[i], prompt[i]);
            }
        }
    }

    void sharedPrefill_matchesEveryRowReadingThePrompt() {
        // The variants share one reading of the prompt (row 0 reads it, the others get
        // copies of its cache - on the graphics card too). That must not change what
        // comes out: the same jobs with every variant reading the prompt itself give
        // the same tokens. (The lengths read here - prompt.txt, and infill_ort.txt up
        // to its first mask - are none of those at which the processor's 4-bit kernels
        // round a single last row of a block of 128 on its own.)
        const QVector<int> prompt = readRows(QDir(_dir).filePath(QStringLiteral("prompt.txt"))).value(0);
        QVERIFY(!prompt.isEmpty());
        UiText error;
        QElapsedTimer t;
        OrpheusGenerator::Settings fast;
        fast.tokens = 32;
        fast.batch = 3;
        fast.temperature = 0.0f;
        OrpheusGenerator::Settings plain = fast;
        plain.reference = true;
        t.start();
        const QVector<QVector<int>> greedyFast = _gen.generate(prompt, fast, {}, &error);
        const qint64 fastMs = t.restart();
        QVERIFY2(greedyFast.size() == 3, qPrintable(error.english()));
        const QVector<QVector<int>> greedyPlain = _gen.generate(prompt, plain, {}, &error);
        const qint64 plainMs = t.elapsed();
        QVERIFY2(greedyPlain.size() == 3, qPrintable(error.english()));
        qInfo("3 variants x 32 tokens after %d prompt tokens: %lld ms, every row reading the prompt %lld ms",
              int(prompt.size()), fastMs, plainMs);
        QCOMPARE(greedyFast, greedyPlain);
        // sampled: the same draws in the same order
        fast.temperature = plain.temperature = 0.9f;
        fast.topP = plain.topP = 0.96f;
        fast.seed = plain.seed = 11;
        const QVector<QVector<int>> sampledFast = _gen.generate(prompt, fast, {}, &error);
        QVERIFY2(sampledFast.size() == 3, qPrintable(error.english()));
        QCOMPARE(sampledFast, _gen.generate(prompt, plain, {}, &error));

        // inpainting starts from the same shared reading
        const QVector<QVector<int>> ref = readRows(QDir(_dir).filePath(QStringLiteral("infill_ort.txt")));
        QCOMPARE(ref.size(), 4);
        QVector<OrpheusGenerator::Masked> masked;
        for (int index : ref[1]) masked << OrpheusGenerator::Masked{index, ref[2][0], ref[2][1]};
        OrpheusGenerator::Settings s;
        s.batch = 3;
        s.temperature = 0.0f;
        OrpheusGenerator::Settings p = s;
        p.reference = true;
        const QVector<QVector<int>> pitches = _gen.infill(ref[0], masked, s, {}, &error);
        QVERIFY2(pitches.size() == 3, qPrintable(error.english()));
        QCOMPARE(pitches, _gen.infill(ref[0], masked, p, {}, &error));
        s.temperature = p.temperature = 1.0f;
        s.topP = p.topP = 0.96f;
        s.seed = p.seed = 5;
        const QVector<QVector<int>> drawn = _gen.infill(ref[0], masked, s, {}, &error);
        QVERIFY2(drawn.size() == 3, qPrintable(error.english()));
        QCOMPARE(drawn, _gen.infill(ref[0], masked, p, {}, &error));
    }

    void sampledVariants_areWellFormed() {
        const QVector<int> prompt = readRows(QDir(_dir).filePath(QStringLiteral("prompt.txt"))).value(0);
        OrpheusGenerator::Settings s;
        s.tokens = 256;
        s.batch = 10;
        s.temperature = 0.9f;
        s.topP = 0.96f;
        s.seed = 7;
        UiText error;
        QElapsedTimer t;
        t.start();
        const QVector<QVector<int>> got = _gen.generate(prompt, s, {}, &error);
        qInfo("10 variants x 256 tokens after %d prompt tokens: %lld ms", int(prompt.size()), t.elapsed());
        QVERIFY2(got.size() == 10, qPrintable(error.english()));
        int notes = 0;
        for (const QVector<int> &v : got) {
            QVERIFY(!v.isEmpty());
            for (int tok : v) QVERIFY(tok >= 0 && tok < kVocab && tok != kEos);  // cut at the end token
            notes += int(notesOf(sanitize(v)).size());
        }
        QVERIFY(notes > 10 * 30);
        // the same seed again: the same variants
        const QVector<QVector<int>> again = _gen.generate(prompt, s, {}, &error);
        QCOMPARE(again, got);
    }

    void stop_keepsTheStartOfEveryVariant() {
        // A variant that passes the stop ends there like one that wrote its end
        // token; it is drawn for as before, so every variant is the start of the
        // same run without the stop - and one that did not pass it is that run's.
        const QVector<int> prompt = readRows(QDir(_dir).filePath(QStringLiteral("prompt.txt"))).value(0);
        QVERIFY(!prompt.isEmpty());
        for (const float temperature : {0.0f, 0.9f}) {
            OrpheusGenerator::Settings s;
            s.tokens = 192;
            s.batch = 4;
            s.temperature = temperature;
            s.topP = 0.96f;
            s.seed = 7;
            UiText error;
            const QVector<QVector<int>> full = _gen.generate(prompt, s, {}, &error);
            QVERIFY2(full.size() == 4, qPrintable(error.english()));
            // a stop the variants reach: half the time the first one writes
            qint64 written = 0;
            for (int tok : full[0]) written += isTime(tok) ? tok : 0;
            QVERIFY2(written >= 2, "the first variant wrote no time");
            s.stopAfterSteps = int(written / 2);
            QElapsedTimer t;
            t.start();
            const QVector<QVector<int>> cut = _gen.generate(prompt, s, {}, &error);
            QVERIFY2(cut.size() == 4, qPrintable(error.english()));
            int stopped = 0, longest = 0;
            for (int v = 0; v < cut.size(); ++v) {
                longest = qMax(longest, int(cut[v].size()));
                QVERIFY(cut[v].size() <= full[v].size());
                QCOMPARE(cut[v], full[v].mid(0, cut[v].size()));
                qint64 elapsed = 0;
                int passedAt = -1;
                for (int i = 0; i < cut[v].size() && passedAt < 0; ++i)
                    if (OrpheusGenerator::passesStop(cut[v][i], &elapsed, s.stopAfterSteps)) passedAt = i;
                if (passedAt >= 0) {
                    QCOMPARE(passedAt, int(cut[v].size()) - 1);  // the time token that passed it is the last
                    ++stopped;
                } else {
                    QCOMPARE(cut[v], full[v]);  // ended by its end token or the budget, as without the stop
                }
            }
            qInfo("temperature %.1f: %d of 4 variants stopped at %d steps, the longest after %d of 192 tokens (%lld ms)",
                  double(temperature), stopped, s.stopAfterSteps, longest, t.elapsed());
            QVERIFY(stopped > 0);
        }
    }
};

QTEST_MAIN(TestOrpheusNative)
#include "test_orpheus_native.moc"
