/*
 * test_document_names
 *
 * Document content and mechanics stay English (Phase 54, the display bridge,
 * decisions D3, D4 and D5 of the REV-I18N map):
 *
 *  1. a new document's two tracks, the untitled fallback of MidiTrack::name()
 *     and a track copied into another document carry English names, while
 *     the placeholder a widget shows (TrackNames::shown()) is translated;
 *  2. the names the editor makes up for split, exploded, cloned and pasted
 *     tracks (src/midi/TrackNames.h) and for a generated continuation
 *     (GeneratedSplice) are English;
 *  3. General MIDI names for matching and the AI: ComposeFrame matches stored
 *     names and names from the AI against the English table, the list a
 *     person sees is translated; key names for the AI and the text event's
 *     type key stay English;
 *  4. a Space failure that names the GPU quota is a flag of GradioClient,
 *     not a word of the translated message.
 *
 * A translator of the test translates exactly the texts these sites used to
 * take from tr(), so a tr() that comes back fails here in the normal run too;
 * in the pseudo-language run the pseudo translator answers for the rest.
 *
 * Harness: the REAL MidiFile/MidiChannel/MidiTrack/Protocol/MidiEvent stack,
 * the GUI periphery ODR-shimmed as in test_midi_snippet.
 */

#include <QtTest/QtTest>
#include <QColor>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonObject>
#include <QObject>
#include <QTranslator>

#include "../src/generator/ComposeFrame.h"
#include "../src/generator/GeneratedSplice.h"
#include "../src/generator/GradioClient.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/midi/GmNames.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/midi/TrackNames.h"
#include "../src/protocol/Protocol.h"
#include "../src/MidiEvent/KeySignatureEvent.h"
#include "../src/MidiEvent/TextEvent.h"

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

using MidiSnippet::RawEvent;

namespace {

// Translates the texts the document-content sites used to take from tr() (and
// a few GM names), so that none of the English words survive a tr().
class Translator : public QTranslator {
public:
    QString translate(const char *context, const char *source, const char *, int) const override {
        const QByteArray ctx(context ? context : "");
        const QByteArray src(source ? source : "");
        if (ctx == "MidiTrack" && src == "Untitled track") return QStringLiteral("Unbenannte Spur");
        if (ctx == "MidiFile") {
            if (src == "Tempo Track") return QStringLiteral("Tempospur");
            if (src == "New Instrument") return QStringLiteral("Neues Instrument");
            if (src == "New Track") return QStringLiteral("Neue Spur");
            if (src == "Violin") return QStringLiteral("Violine");
            if (src == "Acoustic Grand Piano") return QStringLiteral("Konzertfluegel");
            if (src == "Electric Bass (finger)") return QStringLiteral("E-Bass (Finger)");
        }
        if (ctx == "MainWindow") {
            if (src == "Drums") return QStringLiteral("Schlagzeug");
            if (src == "Channel %1") return QStringLiteral("Kanal %1");
            if (src == " - Chord 1") return QStringLiteral(" - Akkord 1");
            if (src == " - Chord ") return QStringLiteral(" - Akkord ");
            if (src == "Drums (Other)") return QStringLiteral("Schlagzeug (Rest)");
            if (src == "Other Percussion") return QStringLiteral("Weiteres Schlagwerk");
            if (src == " (copy)") return QStringLiteral(" (Kopie)");
            if (src == "New Track") return QStringLiteral("Neue Spur");
        }
        if (ctx == "GeneratedSplice" && src == "Channel %1") return QStringLiteral("Kanal %1");
        if (ctx == "KeySignatureEvent") {
            if (src == "C major") return QStringLiteral("C-Dur");
            if (src == "a minor") return QStringLiteral("a-Moll");
            if (src == "E flat major") return QStringLiteral("Es-Dur");
            if (src == "a sharp minor") return QStringLiteral("ais-Moll");
        }
        if (ctx == "ComposeFrame") {
            if (src == "Standard") return QStringLiteral("Standardset");
            if (src == "auto") return QStringLiteral("automatisch");
        }
        if (ctx == "QObject") {
            if (src == "Pasted Track %1") return QStringLiteral("Eingefuegte Spur %1");
            if (src == "Pasted: %1") return QStringLiteral("Eingefuegt: %1");
            if (src == "Text Event") return QStringLiteral("Textereignis");
        }
        if (ctx == "GradioClient") {
            if (src == "The Space reported an error without a message (a wrong input or an exhausted GPU quota "
                       "are the usual causes).")
                return QStringLiteral("Der Space meldete einen Fehler ohne Nachricht.");
            if (src == "The Space reported an error. %1") return QStringLiteral("Fehler des Space. %1");
            if (src == "The Space reported an unexpected error. %1")
                return QStringLiteral("Unerwarteter Fehler des Space. %1");
        }
        return QString();
    }
    bool isEmpty() const override { return false; }
};

QByteArray note(int ch, int pitch, bool on) {
    QByteArray b;
    b.append(char((on ? 0x90 : 0x80) | ch)).append(char(pitch)).append(char(on ? 80 : 0));
    return b;
}

MidiFile *load(const QByteArray &bytes) {
    const QString path = QDir::temp().filePath(
        QStringLiteral("test_document_names_%1.mid").arg(QDateTime::currentMSecsSinceEpoch()));
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) return nullptr;
    file.write(bytes);
    file.close();
    bool ok = false;
    MidiFile *f = new MidiFile(path, &ok);
    QFile::remove(path);
    if (!ok) {
        delete f;
        return nullptr;
    }
    return f;
}

QJsonObject failedCompletion(const QString &error) {
    return QJsonObject{{"msg", "process_completed"},
                       {"event_id", "e1"},
                       {"success", false},
                       {"output", QJsonObject{{"error", error}}}};
}

} // namespace

class TestDocumentNames : public QObject {
    Q_OBJECT

private:
    Translator *_translator = nullptr;

private slots:
    void init() {
        _translator = new Translator;
        QVERIFY(QCoreApplication::installTranslator(_translator));
    }

    void cleanup() {
        QCoreApplication::removeTranslator(_translator);
        delete _translator;
        _translator = nullptr;
    }

    // ---- 1. new documents, the untitled fallback, copies ---------------------

    void newDocument_tracksHaveEnglishNames() {
        // the translator is really there: a GM name a widget shows is translated
        QCOMPARE(GmNames::instrumentDisplay(40), QStringLiteral("Violine"));
        MidiFile f;
        QCOMPARE(f.numTracks(), 2);
        QCOMPARE(f.track(0)->name(), QStringLiteral("Tempo Track"));
        QCOMPARE(f.track(1)->name(), QStringLiteral("New Instrument"));
        f.protocol()->startNewAction(QStringLiteral("add"));
        f.addTrack();
        f.protocol()->endAction();
        QCOMPARE(f.tracks()->last()->name(), QStringLiteral("New Track"));
    }

    void untitledTrack_nameIsEnglish_shownIsTranslated() {
        MidiFile f;
        f.protocol()->startNewAction(QStringLiteral("unname"));
        f.addTrack();
        MidiTrack *t = f.tracks()->last();
        t->setNameEvent(nullptr);
        f.protocol()->endAction();
        QVERIFY(!t->nameEvent());
        QCOMPARE(t->name(), QStringLiteral("Untitled track"));
        QCOMPARE(TrackNames::untitled(), QStringLiteral("Untitled track"));
        // (this test's translator is asked first, also in the pseudo-language run)
        QCOMPARE(TrackNames::shown(t), TrackNames::untitledDisplay());
        QCOMPARE(TrackNames::shown(t), QStringLiteral("Unbenannte Spur"));
        // a named track shows its own name
        QCOMPARE(TrackNames::shown(f.track(0)), QStringLiteral("Tempo Track"));
        QCOMPARE(TrackNames::shown(nullptr), QString());

        // copied into another document, the fallback becomes a real English name
        MidiFile other;
        other.protocol()->startNewAction(QStringLiteral("copy"));
        MidiTrack *copy = t->copyToFile(&other);
        other.protocol()->endAction();
        QVERIFY(copy);
        QVERIFY(copy->nameEvent());
        QCOMPARE(copy->name(), QStringLiteral("Untitled track"));
    }

    // ---- 2. names the editor makes up -----------------------------------------

    void madeUpNames_areEnglish() {
        QCOMPARE(TrackNames::tempoTrack(), QStringLiteral("Tempo Track"));
        QCOMPARE(TrackNames::newInstrument(), QStringLiteral("New Instrument"));
        QCOMPARE(TrackNames::newTrack(), QStringLiteral("New Track"));
        // Split Channels to Tracks
        QCOMPARE(TrackNames::forChannel(9, 0), QStringLiteral("Drums"));
        QCOMPARE(TrackNames::forChannel(0, 40), QStringLiteral("Violin"));
        QCOMPARE(TrackNames::forChannel(2, 33), QStringLiteral("Electric Bass (finger)"));
        QCOMPARE(TrackNames::forChannel(3, -1), QStringLiteral("Channel 3"));
        QCOMPARE(TrackNames::channel(12), QStringLiteral("Channel 12"));
        // drum splits
        QCOMPARE(TrackNames::drums(), QStringLiteral("Drums"));
        QCOMPARE(TrackNames::drumsOther(), QStringLiteral("Drums (Other)"));
        QCOMPARE(TrackNames::otherPercussion(), QStringLiteral("Other Percussion"));
        // Explode Chords, Clone Track
        QCOMPARE(TrackNames::chord(QStringLiteral("Lead"), 1), QStringLiteral("Lead - Chord 1"));
        QCOMPARE(TrackNames::chord(QStringLiteral("Lead"), 12), QStringLiteral("Lead - Chord 12"));
        QCOMPARE(TrackNames::copyOf(QStringLiteral("Harp")), QStringLiteral("Harp (copy)"));
        // paste into new tracks: also the key a later paste reuses the track by
        QCOMPARE(TrackNames::pastedTrack(4), QStringLiteral("Pasted Track 4"));
        QCOMPARE(TrackNames::pasted(QStringLiteral("Flute")), QStringLiteral("Pasted: Flute"));
        // a "%1" in a source name is kept as it is
        QCOMPARE(TrackNames::pasted(QStringLiteral("50%1 mix")), QStringLiteral("Pasted: 50%1 mix"));
    }

    void generatedContinuation_unnamedChannel_getsEnglishName() {
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.channels = {3};
        prompt.notes = {{0, 3, 60}}; // no track name for channel 3
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {960, 2, note(0, 64, true)}, {1400, 1, note(0, 64, false)}});
        MidiFile *generated = load(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(generated);
        const GeneratedSplice::Plan p = GeneratedSplice::plan(generated, prompt, QStringLiteral("v5"));
        delete generated;
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.tracks.size(), 1);
        QCOMPARE(p.tracks.value(0).name, QStringLiteral("Channel 3 - gen v5"));
    }

    // ---- 3. GM names for matching and the AI, key names, type keys ------------

    void composeFrame_matchesEnglish_showsTranslated() {
        const QStringList english = ComposeFrame::instruments();
        const QStringList shown = ComposeFrame::instrumentsDisplay();
        QCOMPARE(english.size(), 128);
        QCOMPARE(shown.size(), 128);
        QCOMPARE(english.at(40), QStringLiteral("Violin"));
        QCOMPARE(english.at(0), QStringLiteral("Acoustic Grand Piano"));
        QCOMPARE(shown.at(40), GmNames::instrumentDisplay(40));
        QVERIFY(shown.at(40) != QStringLiteral("Violin"));
        // stored names and names from the AI are English: they still resolve
        QCOMPARE(ComposeFrame::programOf(QStringLiteral("Violin")), 40);
        QCOMPARE(ComposeFrame::programOf(QStringLiteral("acoustic grand piano")), 0);
        QCOMPARE(ComposeFrame::programOf(QStringLiteral("Electric Bass(finger)")), 33);
        QStringList unknown;
        QCOMPARE(ComposeFrame::programsOf({QStringLiteral("Violin"), QStringLiteral("Acoustic Grand Piano"),
                                           QStringLiteral("No Such Instrument")},
                                          QStringList(), &unknown),
                 QList<int>({40, 0}));
        QCOMPARE(unknown, QStringList({QStringLiteral("No Such Instrument")}));
        // English accessors of MidiFile for files and the AI
        QCOMPARE(MidiFile::gmInstrumentNameEnglish(40), QStringLiteral("Violin"));
        QCOMPARE(MidiFile::instrumentNameEnglish(40), QStringLiteral("Violin"));
        // the drum kits, meters and keys are identifiers, never translated
        QVERIFY(ComposeFrame::drumKits().contains(QStringLiteral("None")));
        QVERIFY(ComposeFrame::drumKits().contains(QStringLiteral("Standard")));
        QCOMPARE(ComposeFrame::meters().value(0), QStringLiteral("auto"));
        QCOMPARE(ComposeFrame::keys().value(0), QStringLiteral("auto"));
    }

    void keyNames_andTypeKeys_stayEnglish() {
        QCOMPARE(KeySignatureEvent::englishName(0, false), QStringLiteral("C major"));
        QCOMPARE(KeySignatureEvent::englishName(2, false), QStringLiteral("D major"));
        QCOMPARE(KeySignatureEvent::englishName(0, true), QStringLiteral("a minor"));
        QCOMPARE(KeySignatureEvent::englishName(-3, false), QStringLiteral("E flat major"));
        MidiFile f;
        TextEvent text(16, f.track(0));
        QCOMPARE(text.typeString(), QStringLiteral("Text Event"));
    }

    void keyNames_andComposeValues_translatedOnlyOnDisplay() {
        // the English name for the AI, the translated one for the event list
        QCOMPARE(KeySignatureEvent::englishName(0, false), QStringLiteral("C major"));
        QCOMPARE(KeySignatureEvent::displayName(0, false), QStringLiteral("C-Dur"));
        QCOMPARE(KeySignatureEvent::displayName(0, true), QStringLiteral("a-Moll"));
        QCOMPARE(KeySignatureEvent::displayName(-3, false), QStringLiteral("Es-Dur"));
        QCOMPARE(KeySignatureEvent::shownKeyName(QStringLiteral("a sharp minor")), QStringLiteral("ais-Moll"));
        QCOMPARE(KeySignatureEvent::shownKeyName(QStringLiteral("no key")), QStringLiteral("no key"));
        // drum kit and "auto": the id is stored and sent, the list shows the translation
        QCOMPARE(ComposeFrame::drumKitDisplay(QStringLiteral("Standard")), QStringLiteral("Standardset"));
        QCOMPARE(ComposeFrame::valueDisplay(QStringLiteral("auto")), QStringLiteral("automatisch"));
        QCOMPARE(ComposeFrame::valueDisplay(QStringLiteral("4/4")), QStringLiteral("4/4"));
        QVERIFY(ComposeFrame::drumKits().contains(QStringLiteral("Standard")));
    }

    // ---- 4. the quota as a flag -------------------------------------------------

    void spaceFailure_quotaIsAFlag_notAWord() {
        // no message: the translated sentence no longer says "quota", the flag does
        GradioClient::Completion c = GradioClient::interpretMessage(failedCompletion(QString()), QStringLiteral("e1"));
        QVERIFY(c.finished);
        QVERIFY(!c.ok);
        QVERIFY(c.quota);
        QVERIFY(!c.error.display().contains(QLatin1String("quota"), Qt::CaseInsensitive));
        QCOMPARE(c.error.kind(), UiErrorKind::Quota);
        // the server's own words name the quota (they stay as the server wrote them)
        c = GradioClient::interpretMessage(
            failedCompletion(QStringLiteral("You have exceeded your GPU quota (60s requested vs. 0s left).")),
            QStringLiteral("e1"));
        QVERIFY(c.quota);
        // another error
        c = GradioClient::interpretMessage(failedCompletion(QStringLiteral("Bad input: bars")), QStringLiteral("e1"));
        QVERIFY(!c.quota);
        QVERIFY(c.finished);
        // an unexpected error whose message names the quota
        c = GradioClient::interpretMessage(
            QJsonObject{{"msg", "unexpected_error"}, {"message", "ZeroGPU quota exceeded"}}, QStringLiteral("e1"));
        QVERIFY(c.finished);
        QVERIFY(c.quota);
        c = GradioClient::interpretMessage(QJsonObject{{"msg", "server_stopped"}}, QStringLiteral("e1"));
        QVERIFY(c.finished);
        QVERIFY(!c.quota);
        QVERIFY(GradioClient::mentionsQuota(QStringLiteral("GPU QUOTA")));
        QVERIFY(GradioClient::mentionsQuota(QByteArray("{\"error\":\"quota exceeded\"}")));
        QVERIFY(!GradioClient::mentionsQuota(QStringLiteral("rate limit")));
    }
};

QTEST_GUILESS_MAIN(TestDocumentNames)
#include "test_document_names.moc"
