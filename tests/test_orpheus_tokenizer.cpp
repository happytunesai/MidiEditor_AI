/*
 * test_orpheus_tokenizer
 *
 * MidiCreator: the C++ port of the Orpheus Music
 * Transformer's tokens (app.py's load_midi / save_midi / sanitize_tokens with
 * TMIDIX) against golden files from the Python original (tests/golden/
 * midi_tokenizer/*.orpheus.*, made by make_orpheus_golden.py). The native
 * generator must see exactly the tokens the Space would make.
 *
 *  1. tokenize(): seven songs plus orpheus_quirks.mid (no tempo event, sustain,
 *     running status, two tempo changes, open and duplicate notes, a CC that
 *     looks like a duplicate note to TMIDIX, ...).
 *  2. notesOf(): those tokens back to notes as save_midi() keeps them.
 *  3. sanitize(): 40 random token rows.
 *  4. writeMidi() -> tokenize(): the tokens of the seven songs survive.
 *  5. Each note knows its note-on in the file (sources) - for inpainting.
 *  6. The generator's sampling: top-p on raw logits (the token crossing the
 *     threshold stays), top-k of 10 % without it, allowed tokens; the window.
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QFile>
#include <QObject>

#include <limits>

#include "../src/generator/OrpheusGenerator.h"
#include "../src/generator/OrpheusTokenizer.h"

using namespace OrpheusTokenizer;

class TestOrpheusTokenizer : public QObject {
    Q_OBJECT

private:
    static QString dataDir() { return QStringLiteral(MIDITOKENIZER_GOLDEN_DIR); }

    static QByteArray read(const QString &path) {
        QFile f(path);
        return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
    }

    // "<n>\n" then n rows of numbers
    static QVector<QVector<qint64>> readRows(const QString &path) {
        QVector<QVector<qint64>> rows;
        const QList<QByteArray> lines = read(path).split('\n');
        const int n = lines.isEmpty() ? 0 : lines[0].trimmed().toInt();
        for (int i = 1; i <= n && i < lines.size(); ++i) {
            QVector<qint64> row;
            for (const QByteArray &p : lines[i].trimmed().split(' '))
                if (!p.isEmpty()) row << p.toLongLong();
            rows << row;
        }
        return rows;
    }

    static QVector<int> toInts(const QVector<qint64> &v) {
        QVector<int> out;
        for (qint64 x : v) out << int(x);
        return out;
    }

    static QStringList songs() {
        return {QStringLiteral("MidiEditro_AI-lo-fi"), QStringLiteral("Mozart_by_gemini_agent"),
                QStringLiteral("Mozart_by_gemini_agent_FFXIV"), QStringLiteral("e2e_storm_shanty.mcp"),
                QStringLiteral("orpheus_check_v3_hybrid.mcp"), QStringLiteral("orpheus_raw"),
                QStringLiteral("vary_check.mcp")};
    }

    static void addFiles(bool withQuirks) {
        QTest::addColumn<QString>("name");
        QStringList names = songs();
        if (withQuirks) names << QStringLiteral("orpheus_quirks");
        for (const QString &n : names) QTest::newRow(qPrintable(n)) << n;
    }

    static QString firstDifference(const QVector<int> &got, const QVector<int> &want) {
        const int n = qMin(got.size(), want.size());
        for (int i = 0; i < n; ++i) {
            if (got[i] != want[i]) {
                QStringList g, w;
                for (int k = qMax(0, i - 3); k < qMin(n, i + 6); ++k) {
                    g << QString::number(got[k]);
                    w << QString::number(want[k]);
                }
                return QStringLiteral("token %1: got [%2], want [%3]").arg(i).arg(g.join(' '), w.join(' '));
            }
        }
        return got.size() == want.size() ? QString()
                                          : QStringLiteral("length %1, want %2").arg(got.size()).arg(want.size());
    }

private slots:
    void tokenize_matchesPython_data() { addFiles(true); }
    void tokenize_matchesPython() {
        QFETCH(QString, name);
        const QByteArray smf = read(QDir(dataDir()).filePath(name + QStringLiteral(".mid")));
        QVERIFY2(!smf.isEmpty(), "golden MIDI file missing");
        const QVector<QVector<qint64>> want = readRows(QDir(dataDir()).filePath(name + QStringLiteral(".orpheus.tokens.txt")));
        QCOMPARE(want.size(), 1);
        const Tokenized t = tokenize(smf);
        QVERIFY(t.ok);
        const QString diff = firstDifference(t.tokens, toInts(want[0]));
        QVERIFY2(diff.isEmpty(), qPrintable(diff));
        QCOMPARE(t.noteOfToken.size(), t.tokens.size());
    }

    void notesOf_matchesPython_data() { addFiles(true); }
    void notesOf_matchesPython() {
        QFETCH(QString, name);
        const QVector<int> tokens = toInts(readRows(QDir(dataDir()).filePath(name + QStringLiteral(".orpheus.tokens.txt"))).value(0));
        const QVector<QVector<qint64>> want = readRows(QDir(dataDir()).filePath(name + QStringLiteral(".orpheus.notes.txt")));
        const QVector<Note> got = notesOf(tokens);
        QCOMPARE(got.size(), want.size());
        for (int i = 0; i < got.size(); ++i) {
            const Note &n = got[i];
            const QVector<qint64> g{n.time, n.dur, n.channel, n.pitch, n.velocity, n.patch};
            if (g != want[i]) {
                QStringList gs, ws;
                for (qint64 v : g) gs << QString::number(v);
                for (qint64 v : want[i]) ws << QString::number(v);
                QFAIL(qPrintable(QStringLiteral("note %1: got %2, want %3").arg(i).arg(gs.join(' '), ws.join(' '))));
            }
        }
    }

    void sanitize_matchesPython() {
        const QList<QByteArray> lines = read(QDir(dataDir()).filePath(QStringLiteral("orpheus_sanitize.txt"))).split('\n');
        const int n = lines.value(0).trimmed().toInt();
        QCOMPARE(n, 40);
        auto ints = [](const QByteArray &line) {
            QVector<int> out;
            for (const QByteArray &p : line.trimmed().split(' '))
                if (!p.isEmpty()) out << p.toInt();
            return out;
        };
        for (int i = 0; i < n; ++i) {
            const QVector<int> in = ints(lines.value(1 + 2 * i));
            const QVector<int> want = ints(lines.value(2 + 2 * i));
            const QString diff = firstDifference(sanitize(in), want);
            QVERIFY2(diff.isEmpty(), qPrintable(QStringLiteral("row %1: %2").arg(i).arg(diff)));
        }
    }

    void writeMidi_roundTrip_data() { addFiles(false); }
    void writeMidi_roundTrip() {
        QFETCH(QString, name);
        const QVector<int> tokens = toInts(readRows(QDir(dataDir()).filePath(name + QStringLiteral(".orpheus.tokens.txt"))).value(0));
        const QByteArray smf = writeMidi(tokens);
        QVERIFY(smf.startsWith("MThd"));
        // save_midi drops pitched notes over 4 s: compare with the tokens of the
        // notes it keeps (the songs have none that long, so: the same tokens)
        const Tokenized again = tokenize(smf);
        const QString diff = firstDifference(again.tokens, tokens);
        QVERIFY2(diff.isEmpty(), qPrintable(diff));
    }

    void sources_pointBackToTheFile() {
        const QByteArray smf = read(QDir(dataDir()).filePath(QStringLiteral("orpheus_quirks.mid")));
        const Tokenized t = tokenize(smf);
        QVERIFY(t.ok);
        // 14 note-ons with a velocity (track 1: 12, track 2: drums 4 + crash 1,
        // minus the duplicate 36 that is one note-on more) - every kept note maps to one
        QVERIFY(t.sources.size() >= t.notes.size());
        for (const Note &n : t.notes) {
            QVERIFY(n.source >= 0 && n.source < t.sources.size());
            const Source &s = t.sources[n.source];
            QCOMPARE(s.pitch, n.pitch);
            QCOMPARE(n.channel == 9, s.channel == 9);
        }
        // the violin at tick 432 + 20 (track 1): patch 40, from its note-on
        bool violin = false;
        for (const Note &n : t.notes) {
            if (n.patch == 40 && n.pitch == 55) {
                violin = true;
                QCOMPARE(t.sources[n.source].track, 1);
                QCOMPARE(t.sources[n.source].channel, 0);
            }
        }
        QVERIFY(violin);
        // every pitch token points at a note with that pitch
        for (int i = 0; i < t.tokens.size(); ++i) {
            if (!isNote(t.tokens[i])) continue;
            const int k = t.noteOfToken[i];
            QVERIFY(k >= 0);
            QCOMPARE(pitchOf(t.tokens[i]), t.notes[k].pitch);
            QCOMPARE(patchOf(t.tokens[i]), qMin(t.notes[k].patch, 128));
            QCOMPARE(t.noteOfToken[i + 1], k);
        }
    }

    void smpteTiming_isNoQuarterNoteTiming() {
        // one note in format 0; the division as ticks per quarter, then as SMPTE (25 fps, 40 ticks)
        const auto file = [](const char *division) {
            return QByteArray::fromHex(QByteArray("4d5468640000000600000001") + division
                                       + "4d54726b0000000c00903c4060803c0000ff2f00");
        };
        QVERIFY(tokenize(file("01e0")).ok);
        const Tokenized smpte = tokenize(file("e728"));
        QVERIFY(!smpte.ok);
        QCOMPARE(smpte.tokens, QVector<int>{kStart});
    }

    void noNotes_givesTheStartToken() {
        const Tokenized t = tokenize(QByteArray("not a midi file"));
        QVERIFY(!t.ok);
        QCOMPARE(t.tokens, QVector<int>{kStart});
    }

    // ---- the generator's sampling (x-transformers' generate) -----------------

    void sample_topP_keepsTheTokenThatCrossesTheThreshold() {
        // probabilities ~ 0.643, 0.237, 0.087, 0.032 (logits 3, 2, 1, 0)
        const float logits[4] = {1.0f, 3.0f, 0.0f, 2.0f};
        // top-p 0.7: 0.643 is below, so the second (0.237) is kept too; the rest goes
        QCOMPARE(OrpheusGenerator::sample(logits, 4, 1.0f, 0.7f, 0.0), 1);
        QCOMPARE(OrpheusGenerator::sample(logits, 4, 1.0f, 0.7f, 0.999), 3);
        // top-p 0.5: only the first
        QCOMPARE(OrpheusGenerator::sample(logits, 4, 1.0f, 0.5f, 0.999), 1);
        // temperature 0: greedy
        QCOMPARE(OrpheusGenerator::sample(logits, 4, 0.0f, 0.9f, 0.999), 1);
    }

    void sample_withoutTopP_usesTopKOfTenPercent() {
        // 20 tokens: top-k = ceil(2.0) = 2 - a draw near 1 lands on the second best
        float logits[20];
        for (int i = 0; i < 20; ++i) logits[i] = float(i);
        QCOMPARE(OrpheusGenerator::sample(logits, 20, 1.0f, 1.0f, 0.999), 18);
        QCOMPARE(OrpheusGenerator::sample(logits, 20, 1.0f, 1.0f, 0.0), 19);
    }

    void sample_allowedRestrictsTheChoice() {
        const float logits[6] = {9.0f, 0.0f, 1.0f, 2.0f, 8.0f, 0.5f};
        const std::vector<int> allowed{1, 2, 3};
        for (double u : {0.0, 0.3, 0.6, 0.999}) {
            const int t = OrpheusGenerator::sample(logits, 6, 1.0f, 0.99f, u, allowed);
            QVERIFY(t >= 1 && t <= 3);
        }
        QCOMPARE(OrpheusGenerator::sample(logits, 6, 1.0f, 0.99f, 0.0, allowed), 3);
    }

    void infill_tokensOutsideTheVocabularyAreNeverAskedFor() {
        // a range outside the vocabulary is no position to draw: without one the
        // tokens come back as they are, without a model being needed
        const QVector<int> tokens{kStart, 0, 1, 2, 3};
        OrpheusGenerator::Settings settings;
        settings.batch = 2;
        OrpheusGenerator::Masked negative;
        negative.index = 2;
        negative.first = -5;
        negative.last = 10;
        OrpheusGenerator::Masked beyond;
        beyond.index = 3;
        beyond.first = kVocab - 2;
        beyond.last = kVocab;
        OrpheusGenerator gen;
        QString error;
        const QVector<QVector<int>> rows = gen.infill(tokens, {negative, beyond}, settings, {}, &error);
        QCOMPARE(rows, QVector<QVector<int>>(2, tokens));
        QVERIFY(error.isEmpty());
    }

    void sample_nonFiniteLogits_neverDrawNaNAndTakeInfinity() {
        const float nan = std::numeric_limits<float>::quiet_NaN();
        const float inf = std::numeric_limits<float>::infinity();
        // a token that is not a number is never drawn, by top-p or by top-k
        float logits[20];
        for (int i = 0; i < 20; ++i) logits[i] = float(i % 5);
        logits[3] = nan;
        logits[7] = nan;
        for (double u : {0.0, 0.5, 0.999}) {
            for (float topP : {0.9f, 1.0f}) {
                const int t = OrpheusGenerator::sample(logits, 20, 1.0f, topP, u);
                QVERIFY(t >= 0 && t < 20);
                QVERIFY(t != 3 && t != 7);
            }
        }
        // only NaN: still a token of the vocabulary
        float allNaN[4] = {nan, nan, nan, nan};
        const int any = OrpheusGenerator::sample(allNaN, 4, 1.0f, 0.9f, 0.5);
        QVERIFY(any >= 0 && any < 4);
        // an infinitely likely token is taken, also among the allowed ones only
        const float withInf[6] = {1.0f, nan, 2.0f, inf, 0.5f, 3.0f};
        for (double u : {0.0, 0.999}) QCOMPARE(OrpheusGenerator::sample(withInf, 6, 1.0f, 0.9f, u), 3);
        QCOMPARE(OrpheusGenerator::sample(withInf, 6, 1.0f, 1.0f, 0.5, {0, 2, 3}), 3);
        const int allowedOnly = OrpheusGenerator::sample(withInf, 6, 1.0f, 0.99f, 0.999, {0, 1, 2});
        QVERIFY(allowedOnly == 0 || allowedOnly == 2);
    }

    void windowed_keepsTheStartAndTheEnd() {
        QVector<int> prime{kStart};
        for (int i = 0; i < 100; ++i) prime << i;
        QCOMPARE(OrpheusGenerator::windowed(prime, 200), prime);
        const QVector<int> w = OrpheusGenerator::windowed(prime, 10);
        QCOMPARE(w.size(), 10);
        QCOMPARE(w.first(), kStart);
        QCOMPARE(w.last(), 99);
        QCOMPARE(w[1], 91);
    }
};

QTEST_MAIN(TestOrpheusTokenizer)
#include "test_orpheus_tokenizer.moc"
