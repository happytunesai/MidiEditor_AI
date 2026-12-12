// Tests for the first users of the display bridge (Phase 54, src/UiText.h):
//
//  a) an error family by kind: the WAN connection test's failure stage is an
//     enum, the "no response" timeout a kind (src/collab/WanTestFailure) - the
//     hint and the traffic-light colour do not change when the wording is
//     translated, and the English wording is the one the page always showed;
//  b) a name consumer: the GM name tables (src/midi/GmNames) - English for
//     files and the AI, translated for widgets, one table;
//  c) lists that keep identity in item data: the export format setting
//     (src/gui/ExportFormatSetting.h, also reads what older versions stored)
//     and the track list of the Event properties table (src/gui/TrackChoice.h,
//     selects by track number, never by comparing shown texts).
//
// A translator class of the test changes the wording; in the pseudo-language
// run the pseudo translator answers for everything else. Widgets are created
// (a QComboBox) but never shown; the target runs on the offscreen platform.

#include <QApplication>
#include <QComboBox>
#include <QTest>
#include <QTranslator>

#include "../src/UiText.h"
#include "../src/collab/WanTestFailure.h"
#include "../src/gui/ExportFormatSetting.h"
#include "../src/gui/TrackChoice.h"
#include "../src/midi/GmNames.h"

namespace {

// Translates the texts of these families so that none of the English words
// survive.
class Translator : public QTranslator {
public:
    QString translate(const char *context, const char *source, const char *, int) const override {
        const QByteArray ctx(context ? context : "");
        const QByteArray src(source ? source : "");
        if (ctx == "RtcRendezvousClient") {
            if (src == "Timed out after %1 ms (no response)") return QStringLiteral("Zeitüberschreitung nach %1 ms (keine Antwort)");
            if (src == "Timed out after %1 ms \xe2\x80\x94 %2") return QStringLiteral("Zeitüberschreitung nach %1 ms: %2");
        }
        if (ctx == "WanConnectionTest") {
            if (src == "rendezvous (health)") return QStringLiteral("Treffpunkt (Gesundheit)");
            if (src == "rendezvous (host %1)") return QStringLiteral("Treffpunkt (Gastgeber %1)");
        }
        if (ctx == "MidiFile") {
            if (src == "Violin") return QStringLiteral("Violine");
            if (src == "Channel Volume (MSB)") return QStringLiteral("Kanallautstärke (MSB)");
            if (src == "Acoustic Snare") return QStringLiteral("Akustische Snare");
            if (src == "undefined") return QStringLiteral("nicht belegt");
        }
        return QString();
    }
    bool isEmpty() const override { return false; }
};

} // namespace

class TestDisplayBridge : public QObject {
    Q_OBJECT

private:
    Translator *_translator = nullptr;

    void install() {
        _translator = new Translator;
        QVERIFY(QCoreApplication::installTranslator(_translator));
    }

private slots:
    void cleanup() {
        if (_translator) {
            QCoreApplication::removeTranslator(_translator);
            delete _translator;
            _translator = nullptr;
        }
    }

    // ---- a) WAN connection test ----------------------------------------------

    void stageWordingIsUnchanged() {
        using WanTestFailure::Stage;
        using WanTestFailure::stageText;
        QVERIFY(stageText(Stage::None).isEmpty());
        QCOMPARE(stageText(Stage::OverallTimeout).english(), QStringLiteral("timeout"));
        QCOMPARE(stageText(Stage::RendezvousHealth).english(), QStringLiteral("rendezvous (health)"));
        QCOMPARE(stageText(Stage::RendezvousHost, QStringLiteral("postSession")).english(),
                 QStringLiteral("rendezvous (host postSession)"));
        QCOMPARE(stageText(Stage::RendezvousPeer, QStringLiteral("verifyCode")).english(),
                 QStringLiteral("rendezvous (peer verifyCode)"));
        QCOMPARE(stageText(Stage::TransportHost).english(), QStringLiteral("transport (host)"));
        QCOMPARE(stageText(Stage::TransportPeer).english(), QStringLiteral("transport (peer)"));
        QCOMPARE(stageText(Stage::Aborted).english(), QStringLiteral("aborted"));
        install();
        QCOMPARE(stageText(Stage::RendezvousHost, QStringLiteral("postSession")).display(),
                 QStringLiteral("Treffpunkt (Gastgeber postSession)"));
        QCOMPARE(stageText(Stage::RendezvousHealth).english(), QStringLiteral("rendezvous (health)"));
    }

    void pingTimeoutReasonCarriesItsKind() {
        const UiText silent = WanTestFailure::pingTimeoutReason(5003, QString());
        QCOMPARE(silent.kind(), UiErrorKind::Timeout);
        QCOMPARE(silent.english(), QStringLiteral("Timed out after 5003 ms (no response)"));
        const UiText detailed = WanTestFailure::pingTimeoutReason(5003, QStringLiteral("SSL handshake failed"));
        QCOMPARE(detailed.kind(), UiErrorKind::Network);
        QCOMPARE(detailed.english(), QString::fromUtf8("Timed out after 5003 ms \xe2\x80\x94 SSL handshake failed"));
        install();
        QCOMPARE(silent.display(), QStringLiteral("Zeitüberschreitung nach 5003 ms (keine Antwort)"));
        QCOMPARE(detailed.display(), QStringLiteral("Zeitüberschreitung nach 5003 ms: SSL handshake failed"));
    }

    // The silent-firewall-block hint used to be found with
    // failureReason.contains("no response"): a translation without those words
    // hid it. Now it is decided on the stage and the kind.
    void hintIsDecidedOnCodes() {
        using WanTestFailure::Hint;
        using WanTestFailure::Stage;
        install();
        // The reason as WanConnectionTest wraps the probe's reason.
        const UiText probe = WanTestFailure::pingTimeoutReason(5003, QString());
        const UiText wrapped = UiText::translate("WanConnectionTest", "Rendezvous /health failed: %1")
                                   .arg(probe)
                                   .withKind(probe.kind(), probe.httpStatus());
        QVERIFY(!wrapped.display().contains(QStringLiteral("no response")));
        QCOMPARE(WanTestFailure::hintFor(Stage::RendezvousHealth, wrapped.kind()), Hint::SilentFirewallBlock);

        QCOMPARE(WanTestFailure::hintFor(Stage::RendezvousHealth, UiErrorKind::Network), Hint::RendezvousUnreachable);
        QCOMPARE(WanTestFailure::hintFor(Stage::RendezvousHealth, UiErrorKind::HttpStatus), Hint::RendezvousUnreachable);
        QCOMPARE(WanTestFailure::hintFor(Stage::RendezvousHost, UiErrorKind::Timeout), Hint::RendezvousUnreachable);
        QCOMPARE(WanTestFailure::hintFor(Stage::RendezvousPeer, UiErrorKind::Other), Hint::RendezvousUnreachable);
        QCOMPARE(WanTestFailure::hintFor(Stage::OverallTimeout, UiErrorKind::Timeout), Hint::OverallTimeout);
        QCOMPARE(WanTestFailure::hintFor(Stage::TransportHost, UiErrorKind::Network), Hint::None);
        QCOMPARE(WanTestFailure::hintFor(Stage::Aborted, UiErrorKind::Cancelled), Hint::None);
        QCOMPARE(WanTestFailure::hintFor(Stage::None, UiErrorKind::None), Hint::None);
    }

    // Same rule as before: amber only for transport stages and the overall
    // timeout after the rendezvous round trip worked.
    void inconclusiveOrFailed() {
        using WanTestFailure::Stage;
        using WanTestFailure::isInconclusive;
        QVERIFY(isInconclusive(Stage::TransportHost, true));
        QVERIFY(isInconclusive(Stage::TransportPeer, true));
        QVERIFY(isInconclusive(Stage::OverallTimeout, true));
        QVERIFY(!isInconclusive(Stage::TransportHost, false));
        QVERIFY(!isInconclusive(Stage::OverallTimeout, false));
        QVERIFY(!isInconclusive(Stage::RendezvousHealth, true));
        QVERIFY(!isInconclusive(Stage::RendezvousHost, true));
        QVERIFY(!isInconclusive(Stage::RendezvousPeer, true));
        QVERIFY(!isInconclusive(Stage::Aborted, true));
        QVERIFY(WanTestFailure::isRendezvous(Stage::RendezvousPeer));
        QVERIFY(!WanTestFailure::isRendezvous(Stage::TransportPeer));
    }

    // ---- b) GM names -----------------------------------------------------------

    void gmNamesEnglishAndDisplay() {
        QCOMPARE(GmNames::instrumentEnglish(0), QStringLiteral("Acoustic Grand Piano"));
        QCOMPARE(GmNames::instrumentEnglish(40), QStringLiteral("Violin"));
        QCOMPARE(GmNames::instrumentEnglish(127), QStringLiteral("Gunshot"));
        QCOMPARE(GmNames::instrumentEnglish(-1), QStringLiteral("out of range"));
        QCOMPARE(GmNames::instrumentEnglish(128), QStringLiteral("out of range"));
        QCOMPARE(GmNames::controlEnglish(7), QStringLiteral("Channel Volume (MSB)"));
        QCOMPARE(GmNames::controlEnglish(64), QStringLiteral("Sustain Pedal"));
        QCOMPARE(GmNames::controlEnglish(3), QStringLiteral("undefined"));
        QCOMPARE(GmNames::controlEnglish(200), QStringLiteral("undefined"));
        QCOMPARE(GmNames::drumEnglish(35), QStringLiteral("Acoustic Bass Drum"));
        QCOMPARE(GmNames::drumEnglish(38), QStringLiteral("Acoustic Snare"));
        QCOMPARE(GmNames::drumEnglish(81), QStringLiteral("Open Triangle"));
        QCOMPARE(GmNames::drumEnglish(34), QString());
        QCOMPARE(GmNames::drumEnglish(82), QString());
        QCOMPARE(QString::fromLatin1(GmNames::context()), QStringLiteral("MidiFile"));

        install();
        QCOMPARE(GmNames::instrumentDisplay(40), QStringLiteral("Violine"));
        QCOMPARE(GmNames::instrumentEnglish(40), QStringLiteral("Violin"));
        QCOMPARE(GmNames::controlDisplay(7), QStringLiteral("Kanallautstärke (MSB)"));
        QCOMPARE(GmNames::controlEnglish(7), QStringLiteral("Channel Volume (MSB)"));
        QCOMPARE(GmNames::controlDisplay(3), QStringLiteral("nicht belegt"));
        QCOMPARE(GmNames::drumDisplay(38), QStringLiteral("Akustische Snare"));
        QCOMPARE(GmNames::drumEnglish(38), QStringLiteral("Acoustic Snare"));
        QCOMPARE(GmNames::drumDisplay(34), QString());
    }

    // Every name is written once: the English accessor and the source text
    // the display accessor translates are the same string.
    void gmNamesHaveOneSource() {
        for (int p = 0; p < 128; ++p) {
            QCOMPARE(GmNames::instrumentEnglish(p), QString::fromUtf8(GmNames::instrumentSource(p)));
            QVERIFY(!GmNames::instrumentEnglish(p).isEmpty());
        }
        int named = 0;
        for (int c = 0; c < 128; ++c) {
            QCOMPARE(GmNames::controlEnglish(c), QString::fromUtf8(GmNames::controlSource(c)));
            if (GmNames::controlEnglish(c) != QStringLiteral("undefined")) ++named;
        }
        QCOMPARE(named, 72);
        for (int n = 35; n <= 81; ++n) {
            QVERIFY(!GmNames::drumEnglish(n).isEmpty());
        }
    }

    // ---- c) lists keep identity in item data -------------------------------------

    void exportFormatSetting() {
        // What this version stores: the id.
        QCOMPARE(ExportFormatSetting::idFromStored(QStringLiteral("wav")), QStringLiteral("wav"));
        QCOMPARE(ExportFormatSetting::idFromStored(QStringLiteral("flac")), QStringLiteral("flac"));
        QCOMPARE(ExportFormatSetting::idFromStored(QStringLiteral("oga")), QStringLiteral("oga"));
        QCOMPARE(ExportFormatSetting::idFromStored(QStringLiteral("mp3")), QStringLiteral("mp3"));
        // What older versions stored: the shown text of the list.
        QCOMPARE(ExportFormatSetting::idFromStored(QString::fromUtf8("WAV \xe2\x80\x94 Uncompressed PCM (.wav)")),
                 QStringLiteral("wav"));
        QCOMPARE(ExportFormatSetting::idFromStored(QString::fromUtf8("FLAC \xe2\x80\x94 Lossless Compressed (.flac)")),
                 QStringLiteral("flac"));
        QCOMPARE(ExportFormatSetting::idFromStored(QString::fromUtf8("OGG Vorbis \xe2\x80\x94 Lossy Compressed (.ogg)")),
                 QStringLiteral("oga"));
        QCOMPARE(ExportFormatSetting::idFromStored(QString::fromUtf8("MP3 \xe2\x80\x94 Lossy Compressed (.mp3)")),
                 QStringLiteral("mp3"));
        // Nothing stored or something unknown: the dialog keeps its default.
        QCOMPARE(ExportFormatSetting::idFromStored(QString()), QString());
        QCOMPARE(ExportFormatSetting::idFromStored(QStringLiteral("aiff")), QString());

        // The dialog's list: shown text in any language, the id in item data.
        QComboBox box;
        box.addItem(QStringLiteral("⟦WÅV⟧"), QStringLiteral("wav"));
        box.addItem(QStringLiteral("⟦FLÅC⟧"), QStringLiteral("flac"));
        box.addItem(QStringLiteral("⟦ÖGG⟧"), QStringLiteral("oga"));
        const int index = box.findData(ExportFormatSetting::idFromStored(
            QString::fromUtf8("OGG Vorbis \xe2\x80\x94 Lossy Compressed (.ogg)")));
        QCOMPARE(index, 2);
        box.setCurrentIndex(index);
        QCOMPARE(box.currentData().toString(), QStringLiteral("oga")); // what is stored back
    }

    void trackChoiceSelectsByNumber() {
        QCOMPARE(TrackChoice::commonTrack({}), -1);
        QCOMPARE(TrackChoice::commonTrack({2, 2, 2}), 2);
        QCOMPARE(TrackChoice::commonTrack({2, 3}), -1);
        QCOMPARE(TrackChoice::commonTrack({-1, -1}), -1);
        QCOMPARE(TrackChoice::commonTrack({0}), 0);

        // The labels are whatever the interface shows - here two tracks with
        // the same shown text; the number decides.
        const QList<QPair<int, QString>> tracks = {
            {0, QStringLiteral("⟦Tràck⟧ 0: Tempo")},
            {1, QStringLiteral("⟦Tràck⟧ 1: Violin")},
            {2, QStringLiteral("⟦Tràck⟧ 2: Violin")},
        };
        QComboBox box;
        QCOMPARE(TrackChoice::fill(&box, tracks, 2), 2);
        QCOMPARE(box.count(), 3);
        QCOMPARE(box.currentIndex(), 2);
        QCOMPARE(box.currentData().toInt(), 2);

        QComboBox mixed;
        QCOMPARE(TrackChoice::fill(&mixed, tracks, -1), 0); // events on several tracks
        QComboBox gone;
        QCOMPARE(TrackChoice::fill(&gone, tracks, 7), 0);   // a number not in the list
        QComboBox empty;
        QCOMPARE(TrackChoice::fill(&empty, {}, 1), -1);
    }
};

int main(int argc, char **argv) {
    // A QComboBox needs a QApplication; it is never shown.
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }
    QApplication app(argc, argv);
    TestDisplayBridge test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_display_bridge.moc"
