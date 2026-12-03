/*
 * test_midi_tokenizer
 *
 * MidiCreator: the C++ port of midi-composer's v2
 * tokenizer against golden files from the Python original (tests/golden/
 * midi_tokenizer, made with the Python tokenizer and the Space's settings). The model must see exactly the tokens the Space
 * would make - every row is compared.
 *
 *  1. tokenize(): seven MIDI files (the examples, generated songs, a raw
 *     Orpheus output with all channels on one track).
 *  2. detokenize(): those tokens back to a score, every event compared.
 *  3. composePrompt(): meter, key, tempo, instruments and drum kit.
 *  4. writeScore()/readScore(): the notes survive the round trip.
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QObject>
#include <QTextStream>

#include "../src/generator/MidiTokenizer.h"

using namespace MidiTokenizer;

class TestMidiTokenizer : public QObject {
    Q_OBJECT

private:
    static QString dataDir() { return QStringLiteral(MIDITOKENIZER_GOLDEN_DIR); }

    static QByteArray read(const QString &path) {
        QFile f(path);
        return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
    }

    static Rows readRows(const QString &path) {
        Rows rows;
        const QList<QByteArray> lines = read(path).split('\n');
        for (int i = 1; i < lines.size(); ++i) {
            const QList<QByteArray> parts = lines[i].trimmed().split(' ');
            if (parts.size() != kRowSize) continue;
            Row row;
            for (int k = 0; k < kRowSize; ++k) row[k] = parts[k].toInt();
            rows << row;
        }
        return rows;
    }

    static QString rowText(const Row &r) {
        QStringList parts;
        for (int v : r) parts << QString::number(v);
        return parts.join(QLatin1Char(' '));
    }

    // MIDI.py's score as make_golden.py writes it
    static QStringList scoreLines(const Score &s) {
        QStringList out;
        out << QStringLiteral("ticks %1 tracks %2").arg(s.ticks).arg(s.tracks.size());
        for (int i = 0; i < s.tracks.size(); ++i) {
            out << QStringLiteral("track %1 %2").arg(i).arg(s.tracks[i].size());
            for (const ScoreEvent &e : s.tracks[i]) {
                const QString t = QString::number(e.time);
                switch (e.type) {
                case Type::Note:
                    out << QStringLiteral("note %1 %2 %3 %4 %5").arg(t).arg(e.v[0]).arg(e.v[1]).arg(e.v[2]).arg(e.v[3]);
                    break;
                case Type::PatchChange:
                    out << QStringLiteral("patch_change %1 %2 %3").arg(t).arg(e.v[0]).arg(e.v[1]);
                    break;
                case Type::ControlChange:
                    out << QStringLiteral("control_change %1 %2 %3 %4").arg(t).arg(e.v[0]).arg(e.v[1]).arg(e.v[2]);
                    break;
                case Type::SetTempo:
                    out << QStringLiteral("set_tempo %1 %2").arg(t).arg(e.v[0]);
                    break;
                case Type::TimeSignature:
                    out << QStringLiteral("time_signature %1 %2 %3 %4 %5").arg(t).arg(e.v[0]).arg(e.v[1]).arg(e.v[2]).arg(e.v[3]);
                    break;
                case Type::KeySignature:
                    out << QStringLiteral("key_signature %1 %2 %3").arg(t).arg(e.v[0]).arg(e.v[1]);
                    break;
                }
            }
        }
        return out;
    }

    static QStringList goldenNames() {
        // the MIDI files with midi-composer goldens (the folder also holds the
        // Orpheus tokenizer's, *.orpheus.*, and a file only it uses)
        QStringList names;
        const QDir dir(dataDir());
        for (const QString &f : dir.entryList({QStringLiteral("*.mid")}, QDir::Files, QDir::Name)) {
            if (QFileInfo::exists(dir.filePath(f.chopped(4) + QStringLiteral(".tokens.txt")))) names << f.chopped(4);
        }
        return names;
    }

private slots:
    void vocabulary() {
        QCOMPARE(eventId(Type::Note), 3);
        QCOMPARE(eventId(Type::KeySignature), 8);
        // the last parameter range ends at the vocabulary size (mi: 3404..3405)
        const ParamRange mi = paramsOf(Type::KeySignature).last();
        QCOMPARE(mi.first + mi.count, kVocab);
        QCOMPARE(paramsOf(Type::Note).size(), 7);
        QCOMPARE(paramsOf(Type::Note)[6].first, 153);  // duration
        Type t;
        QVERIFY(!typeOfId(kEos, &t));
        QVERIFY(typeOfId(5, &t) && t == Type::ControlChange);
    }

    void tokenize_matchesThePythonTokenizer_data() {
        QTest::addColumn<QString>("name");
        for (const QString &n : goldenNames()) QTest::newRow(qPrintable(n)) << n;
    }
    void tokenize_matchesThePythonTokenizer() {
        QFETCH(QString, name);
        const Score score = readScore(read(dataDir() + QLatin1Char('/') + name + QStringLiteral(".mid")));
        QVERIFY(score.ok);
        const Rows mine = tokenize(score);
        const Rows golden = readRows(dataDir() + QLatin1Char('/') + name + QStringLiteral(".tokens.txt"));
        QVERIFY(golden.size() > 10);
        for (int i = 0; i < qMin(mine.size(), golden.size()); ++i) {
            if (mine[i] != golden[i]) {
                QFAIL(qPrintable(QStringLiteral("row %1: %2 instead of %3").arg(i).arg(rowText(mine[i]), rowText(golden[i]))));
            }
        }
        QCOMPARE(mine.size(), golden.size());
    }

    void detokenize_matchesThePythonTokenizer_data() { tokenize_matchesThePythonTokenizer_data(); }
    void detokenize_matchesThePythonTokenizer() {
        QFETCH(QString, name);
        const Rows golden = readRows(dataDir() + QLatin1Char('/') + name + QStringLiteral(".tokens.txt"));
        const QStringList mine = scoreLines(detokenize(golden));
        QStringList expected;
        for (const QByteArray &line : read(dataDir() + QLatin1Char('/') + name + QStringLiteral(".score.txt")).split('\n')) {
            if (!line.trimmed().isEmpty()) expected << QString::fromUtf8(line.trimmed());
        }
        for (int i = 0; i < qMin(mine.size(), expected.size()); ++i) {
            if (mine[i] != expected[i]) {
                QFAIL(qPrintable(QStringLiteral("line %1: '%2' instead of '%3'").arg(i).arg(mine[i], expected[i])));
            }
        }
        QCOMPARE(mine.size(), expected.size());
    }

    void composePrompt_otherSpellingsAndWhatItCannotHold() {
        // the Space's own spellings are its list's
        QCOMPARE(composeKey(QStringLiteral("Dm")), 13);
        QCOMPARE(composeKey(QStringLiteral("Gb")), 2);
        QCOMPARE(composeKey(QStringLiteral("F#")), 26);
        QCOMPARE(composeKey(QString::fromUtf8("E\xe2\x99\xadm")), 3);  // E-flat minor, written with the flat sign
        // another spelling of a key the list has: the same key
        QCOMPARE(composeKey(QStringLiteral("G#")), 6);                  // Ab
        QCOMPARE(composeKey(QString::fromUtf8("G\xe2\x99\xaf")), 6);   // G sharp sign
        QCOMPARE(composeKey(QStringLiteral("D#")), 8);                  // Eb
        QCOMPARE(composeKey(QStringLiteral("A#")), 10);                 // Bb
        QCOMPARE(composeKey(QStringLiteral("Dbm")), 23);                // C#m
        QCOMPARE(composeKey(QStringLiteral("Gbm")), 21);                // F#m
        QCOMPARE(composeKey(QStringLiteral("E#")), 12);                 // F
        QCOMPARE(composeKey(QStringLiteral("F# minor")), 21);
        QCOMPARE(composeKey(QStringLiteral("cmaj")), 14);
        // no key at all
        QCOMPARE(composeKey(QStringLiteral("H")), -1);
        QCOMPARE(composeKey(QStringLiteral("C dorian")), -1);
        QCOMPARE(composeKey(QString()), -1);

        // G# gets Ab's signature; a meter over 16 cannot be told and is said so
        Unexpressed left;
        const Rows sharp = composePrompt({0}, -1, 0, QStringLiteral("7/16"), QStringLiteral("G#"), nullptr, &left);
        QCOMPARE(left.meter, QStringLiteral("7/16"));
        QVERIFY(left.key.isEmpty());
        QCOMPARE(sharp.size(), 3);  // bos, key, one patch
        QCOMPARE(sharp[1][0], eventId(Type::KeySignature));
        QCOMPARE(sharp[1][4] - paramsOf(Type::KeySignature)[3].first, -4 + 7);  // A flat major: sf -4
        const Rows unknown = composePrompt({0}, -1, 0, QStringLiteral("4/4"), QStringLiteral("H"), nullptr, &left);
        QCOMPARE(left.key, QStringLiteral("H"));
        QVERIFY(left.meter.isEmpty());
        QCOMPARE(unknown.size(), 3);  // bos, meter, one patch
        composePrompt({0}, -1, 0, QStringLiteral("3/4"), QStringLiteral("Dm"), nullptr, &left);
        QVERIFY(left.isEmpty());
    }

    void composePrompt_likeTheSpace() {
        QVector<int> channels;
        const Rows rows = composePrompt({21, 30, 34}, 16, 140, QStringLiteral("3/4"), QStringLiteral("Dm"), &channels);
        const Rows golden = readRows(dataDir() + QStringLiteral("/compose_prompt.tokens.txt"));
        QCOMPARE(rows.size(), golden.size());
        for (int i = 0; i < rows.size(); ++i) QCOMPARE(rowText(rows[i]), rowText(golden[i]));
        QCOMPARE(channels, QVector<int>({0, 1, 2, 9}));
        // the Space's spellings and "auto" / no drums
        const Rows flat = composePrompt({0}, -1, 0, QString(), QString::fromUtf8("B♭"));
        QCOMPARE(flat.size(), 3);                                        // bos, key, one patch
        QCOMPARE(flat[1][0], eventId(Type::KeySignature));
        QCOMPARE(flat[1][4] - paramsOf(Type::KeySignature)[3].first, -2 + 7);  // B flat major: sf -2
        // ten instruments skip channel 9
        QVector<int> ten;
        composePrompt({0, 1, 2, 3, 4, 5, 6, 7, 8, 9}, -1, 120, QString(), QString(), &ten);
        QCOMPARE(ten.last(), 10);
        QVERIFY(!ten.contains(9));
    }

    void composePrompt_atMostFifteenInstruments() {
        // channels 0-8 and 10-15: a sixteenth instrument has none, with drums or without
        QVector<int> programs;
        for (int p = 0; p < 17; ++p) programs << p;
        QVector<int> channels;
        const Rows rows = composePrompt(programs, 0, 0, QString(), QString(), &channels);
        QCOMPARE(channels.size(), 16);   // 15 instruments and the drums
        for (int c : channels) QVERIFY(c >= 0 && c <= 15);
        QCOMPARE(channels.last(), 9);
        int patches = 0;
        for (const Row &row : rows)
            if (row[0] == eventId(Type::PatchChange)) ++patches;
        QCOMPARE(patches, 16);
    }

    void writeScore_roundTrip() {
        const Rows golden = readRows(dataDir() + QStringLiteral("/e2e_storm_shanty.mcp.tokens.txt"));
        const Score s = detokenize(golden);
        const Score back = readScore(writeScore(s));
        QVERIFY(back.ok);
        QCOMPARE(back.ticks, 480);
        QCOMPARE(back.tracks.size(), s.tracks.size());
        auto notes = [](const Score &sc) {
            QStringList out;
            for (const auto &tr : sc.tracks)
                for (const ScoreEvent &e : tr)
                    if (e.type == Type::Note)
                        out << QStringLiteral("%1 %2 %3 %4 %5").arg(e.time).arg(e.v[0]).arg(e.v[1]).arg(e.v[2]).arg(e.v[3]);
            out.sort();
            return out;
        };
        QCOMPARE(notes(back), notes(s));
        // and the round trip tokenizes like the original's detokenized form
        QCOMPARE(tokenize(back).size(), tokenize(s).size());
    }
};

QTEST_GUILESS_MAIN(TestMidiTokenizer)
#include "test_midi_tokenizer.moc"
