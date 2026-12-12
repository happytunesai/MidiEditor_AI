/*
 * MidiEditor AI
 *
 * test_collab_texts - texts that cross the live-session wire (Phase 54, the
 * display bridge).
 *
 * Reject reasons travel as a code plus the English sentence
 * (src/collab/LiveRejection, "reasonCode" in SessionMode.h): the receiver
 * words a known code in its own language and falls back to the received
 * sentence for an older or newer peer. The presenter's tool travels as its
 * identifier plus the English name (src/tool/ToolNames, "activeToolId"): the
 * viewer shows its own name and falls back to the received one. A translator
 * of the test changes the words; the wire must stay English.
 *
 * Undo step names with a number or a field in them (src/protocol/UndoNames.h)
 * are whole texts: the label a live frame carries (LiveSession::actionLabelFor)
 * is their English rendering, with English plural forms, under any translator.
 */

#include "LiveRejection.h"
#include "LiveSyncRules.h"
#include "SessionMode.h"

#include "../src/UiText.h"
#include "../src/protocol/UndoNames.h"
#include "../src/tool/ToolNames.h"

#include <QCoreApplication>
#include <QJsonObject>
#include <QTranslator>
#include <QtTest/QtTest>

namespace {

// German words for the texts these tests look at. In the pseudo-language run
// the pseudo translator answers for every other text.
class CollabTextTranslator : public QTranslator {
public:
    QString translate(const char *context, const char *source, const char *, int n) const override {
        const QByteArray ctx(context ? context : "");
        const QByteArray src(source ? source : "");
        if (ctx == "MainWindow") {
            if (src == "Remove all events from channel %1")
                return QStringLiteral("Alle Ereignisse aus Kanal %1 entfernen");
            if (src == "Move selected events to channel %1")
                return QStringLiteral("Auswahl in Kanal %1 verschieben");
            if (src == "Move selected events to track %1")
                return QStringLiteral("Auswahl in Spur %1 verschieben");
        }
        if (ctx == "EventTool") {
            if (src == "Paste %n event(s)")
                return n == 1 ? QStringLiteral("%n Ereignis einf\u00FCgen")
                              : QStringLiteral("%n Ereignisse einf\u00FCgen");
            if (src == "Paste %n event(s) from shared clipboard")
                return n == 1 ? QStringLiteral("%n Ereignis aus der gemeinsamen Ablage einf\u00FCgen")
                              : QStringLiteral("%n Ereignisse aus der gemeinsamen Ablage einf\u00FCgen");
        }
        if (ctx == "EventWidget" && src == "Edited velocity")
            return QStringLiteral("Anschlag ge\u00E4ndert");
        if (ctx == "LanLiveSession") {
            if (src == "Couldn't build a merge bundle from your history.")
                return QStringLiteral("Aus deinem Verlauf ließ sich kein Paket bauen.");
            if (src == "Host rejected the connection.")
                return QStringLiteral("Der Host hat die Verbindung abgelehnt.");
            if (src == "%1 has disconnected \xE2\x80\x94 the hat stays with you.")
                return QStringLiteral("%1 ist weg — der Hut bleibt bei dir.");
            if (src == "the target peer")
                return QStringLiteral("der Empfänger");
            if (src == "Only the current presenter can transfer the hat.")
                return QStringLiteral("Nur wer den Hut hat, kann ihn weitergeben.");
        }
        if (ctx == "ReturningPeerDialog" && src == "Host dismissed the merge prompt.")
            return QStringLiteral("Der Host hat die Frage geschlossen.");
        if (ctx == "ToolNames" && src == "Select Events (Box)")
            return QStringLiteral("Ereignisse wählen (Rahmen)");
        return QString();
    }
    bool isEmpty() const override { return false; }
};

} // namespace

class TestCollabTexts : public QObject {
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    // Reject reasons
    void joinCodes_roundTrip();
    void joinRejected_knownCodeIsWordedByTheReceiver();
    void joinRejected_olderHostSentenceIsShownAsItCame();
    void joinRejected_unknownCodeFallsBackToTheSentence();
    void joinRejected_nothingReceivedGivesTheDefault();
    void joinRejected_wireCarriesCodeAndEnglish();
    void joinRejected_typedReasonHasNoCode();
    void hatCodes_roundTrip();
    void hatRejected_targetNameIsWordedByTheReceiver();
    void hatRejected_olderHostSentenceIsShownAsItCame();
    void hatRejected_wireCarriesCodeAndEnglish();

    // The presenter's tool
    void tool_viewerShowsItsOwnName();
    void tool_olderPresenterNameIsShownAsItCame();
    void tool_unknownIdFallsBackToTheReceivedName();
    void tool_wireCarriesIdAndEnglishName();
    void tool_everyIdHasAName();

    // Undo step names
    void undoNames_peersGetEnglish();
    void undoNames_shownInTheInterfaceLanguage();
    void undoNames_everyFieldHasAName();

private:
    CollabTextTranslator *_translator = nullptr;
};

void TestCollabTexts::init() {
    _translator = new CollabTextTranslator;
    QVERIFY(QCoreApplication::installTranslator(_translator));
}

void TestCollabTexts::cleanup() {
    delete _translator; // removes itself from the application
    _translator = nullptr;
}

void TestCollabTexts::joinCodes_roundTrip() {
    using LiveRejection::Join;
    for (Join r : {Join::FileTooLarge, Join::FileNotSaved, Join::MergeBundleFailed,
                   Join::MergeDeclined, Join::MergeDismissed}) {
        const QString c = LiveRejection::code(r);
        QVERIFY(!c.isEmpty());
        QVERIFY(LiveRejection::joinFromCode(c) == r);
        QVERIFY(!LiveRejection::text(r).isEmpty());
    }
    QVERIFY(LiveRejection::code(Join::None).isEmpty());
    QVERIFY(LiveRejection::joinFromCode(QString()) == Join::None);
    QVERIFY(LiveRejection::text(Join::None).isEmpty());
}

void TestCollabTexts::joinRejected_knownCodeIsWordedByTheReceiver() {
    // The host's English sentence is ignored when the code is known.
    const UiText shown = LiveRejection::joinRejectedMessage(
        QStringLiteral("merge-bundle-failed"),
        QStringLiteral("Couldn't build a merge bundle from your history."));
    QCOMPARE(shown.display(), QStringLiteral("Aus deinem Verlauf ließ sich kein Paket bauen."));
    QCOMPARE(shown.english(), QStringLiteral("Couldn't build a merge bundle from your history."));

    QCOMPARE(LiveRejection::joinRejectedMessage(QStringLiteral("merge-dismissed"), QString()).display(),
             QStringLiteral("Der Host hat die Frage geschlossen."));
}

void TestCollabTexts::joinRejected_olderHostSentenceIsShownAsItCame() {
    // A 3.0.0 host sends its sentence in its own language and no code.
    const QString sent = QStringLiteral("Host hat die Datei noch nicht gespeichert.");
    const UiText shown = LiveRejection::joinRejectedMessage(QString(), sent);
    QVERIFY(shown.isVerbatim());
    QCOMPARE(shown.display(), sent);
}

void TestCollabTexts::joinRejected_unknownCodeFallsBackToTheSentence() {
    const QString sent = QStringLiteral("A reason of a newer version.");
    QCOMPARE(LiveRejection::joinRejectedMessage(QStringLiteral("some-new-reason"), sent).display(),
             sent);
}

void TestCollabTexts::joinRejected_nothingReceivedGivesTheDefault() {
    const UiText shown = LiveRejection::joinRejectedMessage(QString(), QString());
    QCOMPARE(shown.english(), QStringLiteral("Host rejected the connection."));
    QCOMPARE(shown.display(), QStringLiteral("Der Host hat die Verbindung abgelehnt."));
}

void TestCollabTexts::joinRejected_wireCarriesCodeAndEnglish() {
    // What LanLiveSession::encodeJoinRejected builds for a known reason,
    // while the interface is in another language.
    const LiveRejection::Join why = LiveRejection::Join::MergeBundleFailed;
    const QJsonObject frame = LiveSession::encodeJoinRejectedJson(
        LiveRejection::text(why).english(), LiveRejection::code(why));
    QCOMPARE(frame.value(QStringLiteral("type")).toString(), QStringLiteral("joinrejected"));
    QCOMPARE(frame.value(QStringLiteral("reason")).toString(),
             QStringLiteral("Couldn't build a merge bundle from your history."));
    QCOMPARE(frame.value(QStringLiteral("reasonCode")).toString(),
             QStringLiteral("merge-bundle-failed"));

    QString reason, code;
    LiveSession::decodeJoinRejectedJson(frame, &reason, &code);
    QCOMPARE(LiveRejection::joinRejectedMessage(code, reason).display(),
             QStringLiteral("Aus deinem Verlauf ließ sich kein Paket bauen."));
}

void TestCollabTexts::joinRejected_typedReasonHasNoCode() {
    const QString typed = QStringLiteral("Not today, sorry.");
    const QJsonObject frame = LiveSession::encodeJoinRejectedJson(typed);
    QVERIFY(!frame.contains(QStringLiteral("reasonCode")));
    QString reason, code;
    LiveSession::decodeJoinRejectedJson(frame, &reason, &code);
    QVERIFY(code.isEmpty());
    QCOMPARE(LiveRejection::joinRejectedMessage(code, reason).display(), typed);
}

void TestCollabTexts::hatCodes_roundTrip() {
    using LiveRejection::Hat;
    for (Hat r : {Hat::HostTakeoverDenied, Hat::NotPresenter, Hat::TargetDisconnected}) {
        const QString c = LiveRejection::code(r);
        QVERIFY(!c.isEmpty());
        QVERIFY(LiveRejection::hatFromCode(c) == r);
        QVERIFY(!LiveRejection::text(r).isEmpty());
    }
    QVERIFY(LiveRejection::hatFromCode(QStringLiteral("unknown")) == Hat::None);
}

void TestCollabTexts::hatRejected_targetNameIsWordedByTheReceiver() {
    const UiText named = LiveRejection::hatRejectedMessage(
        QStringLiteral("target-disconnected"), QStringLiteral("Bob has disconnected."),
        QStringLiteral("Bob"));
    QCOMPARE(named.display(), QStringLiteral("Bob ist weg — der Hut bleibt bei dir."));
    QCOMPARE(named.english(), QStringLiteral("Bob has disconnected — the hat stays with you."));

    const UiText unnamed = LiveRejection::hatRejectedMessage(
        QStringLiteral("target-disconnected"), QString(), QString());
    QCOMPARE(unnamed.display(), QStringLiteral("der Empfänger ist weg — der Hut bleibt bei dir."));
    QCOMPARE(unnamed.english(),
             QStringLiteral("the target peer has disconnected — the hat stays with you."));
}

void TestCollabTexts::hatRejected_olderHostSentenceIsShownAsItCame() {
    const QString sent = QStringLiteral("Nur der Präsentierende kann den Hut weitergeben.");
    QCOMPARE(LiveRejection::hatRejectedMessage(QString(), sent, QString()).display(), sent);
    // An older frame decodes with empty code and target name.
    QJsonObject old;
    old.insert(QStringLiteral("type"), QStringLiteral("hatRejected"));
    old.insert(QStringLiteral("reason"), sent);
    QString reason, code, target;
    LiveSession::decodeHatRejectedJson(old, &reason, &code, &target);
    QCOMPARE(reason, sent);
    QVERIFY(code.isEmpty());
    QVERIFY(target.isEmpty());
}

void TestCollabTexts::hatRejected_wireCarriesCodeAndEnglish() {
    // What LanLiveSession::encodeHatRejected builds.
    const LiveRejection::Hat why = LiveRejection::Hat::NotPresenter;
    const QJsonObject frame = LiveSession::encodeHatRejectedJson(
        LiveRejection::text(why).english(), LiveRejection::code(why));
    QCOMPARE(frame.value(QStringLiteral("reason")).toString(),
             QStringLiteral("Only the current presenter can transfer the hat."));
    QCOMPARE(frame.value(QStringLiteral("reasonCode")).toString(), QStringLiteral("not-presenter"));
    QVERIFY(!frame.contains(QStringLiteral("targetName")));

    QString reason, code, target;
    LiveSession::decodeHatRejectedJson(frame, &reason, &code, &target);
    QCOMPARE(LiveRejection::hatRejectedMessage(code, reason, target).display(),
             QStringLiteral("Nur wer den Hut hat, kann ihn weitergeben."));
}

void TestCollabTexts::tool_viewerShowsItsOwnName() {
    QCOMPARE(ToolNames::shown(QStringLiteral("select_box"), QStringLiteral("Select Events (Box)")),
             QStringLiteral("Ereignisse wählen (Rahmen)"));
}

void TestCollabTexts::tool_olderPresenterNameIsShownAsItCame() {
    // A 3.0.0 presenter sends only its tooltip, in its own language.
    const QString sent = QStringLiteral("Ereignisse verschieben (alle Richtungen)");
    QCOMPARE(ToolNames::shown(QString(), sent), sent);
}

void TestCollabTexts::tool_unknownIdFallsBackToTheReceivedName() {
    const QString sent = QStringLiteral("A tool of a newer version");
    QCOMPARE(ToolNames::shown(QStringLiteral("some_new_tool"), sent), sent);
    QVERIFY(ToolNames::name(QStringLiteral("some_new_tool")).isEmpty());
}

void TestCollabTexts::tool_wireCarriesIdAndEnglishName() {
    // What MainWindow::broadcastLocalViewState sends.
    LiveSession::ViewportState vp;
    vp.activeToolId = QStringLiteral("select_box");
    vp.activeToolName = ToolNames::name(vp.activeToolId).english();
    const QJsonObject frame = LiveSession::encodeViewStateJson(
        QStringLiteral("machine"), vp, QVector<bool>(), QVector<bool>());
    const QJsonObject viewport = frame.value(QStringLiteral("viewport")).toObject();
    QCOMPARE(viewport.value(QStringLiteral("activeTool")).toString(),
             QStringLiteral("Select Events (Box)"));
    QCOMPARE(viewport.value(QStringLiteral("activeToolId")).toString(), QStringLiteral("select_box"));

    LiveSession::ViewportState back;
    LiveSession::decodeViewStateJson(frame, nullptr, &back, nullptr, nullptr);
    QCOMPARE(back.activeToolId, QStringLiteral("select_box"));
    QCOMPARE(back.activeToolName, QStringLiteral("Select Events (Box)"));

    // An older frame has no identifier.
    QJsonObject oldViewport = viewport;
    oldViewport.remove(QStringLiteral("activeToolId"));
    QJsonObject oldFrame = frame;
    oldFrame.insert(QStringLiteral("viewport"), oldViewport);
    LiveSession::decodeViewStateJson(oldFrame, nullptr, &back, nullptr, nullptr);
    QVERIFY(back.activeToolId.isEmpty());
    QCOMPARE(back.activeToolName, QStringLiteral("Select Events (Box)"));
}

void TestCollabTexts::tool_everyIdHasAName() {
    const char *ids[] = {"standard", "new_note", "eraser", "select_single", "select_box",
                         "select_left", "select_right", "move_all", "move_up_down",
                         "move_left_right", "change_size", "measure", "time_signature",
                         "tempo", "glue", "scissors", "delete_overlaps", "strummer"};
    for (const char *id : ids) {
        const UiText name = ToolNames::name(QLatin1String(id));
        QVERIFY2(!name.isEmpty(), id);
        QVERIFY2(!name.english().isEmpty(), id);
    }
}

void TestCollabTexts::undoNames_peersGetEnglish() {
    const auto label = [](const UiText &name) {
        return LiveSession::actionLabelFor(ProtocolOrigin::Local, name);
    };
    QCOMPARE(label(UndoNames::removeAllEventsFromChannel(3)),
             QStringLiteral("Remove all events from channel 3"));
    QCOMPARE(label(UndoNames::moveEventsToChannel(9)), QStringLiteral("Move selected events to channel 9"));
    QCOMPARE(label(UndoNames::moveEventsToTrack(2)), QStringLiteral("Move selected events to track 2"));
    QCOMPARE(label(UndoNames::pasteEvents(1)), QStringLiteral("Paste 1 event"));
    QCOMPARE(label(UndoNames::pasteEvents(12)), QStringLiteral("Paste 12 events"));
    QCOMPARE(label(UndoNames::pasteSharedEvents(1)), QStringLiteral("Paste 1 event from shared clipboard"));
    QCOMPARE(label(UndoNames::pasteSharedEvents(4)), QStringLiteral("Paste 4 events from shared clipboard"));
    QCOMPARE(label(UndoNames::editedField(QStringLiteral("Velocity"))), QStringLiteral("Edited velocity"));
    QCOMPARE(label(UndoNames::editedField(QStringLiteral("On Tick"))), QStringLiteral("Edited on tick"));
    QCOMPARE(label(UndoNames::editedField(QStringLiteral("Something else"))), QStringLiteral("Edited event"));

    // A step the collaboration engine recorded gives no label at all.
    QVERIFY(LiveSession::actionLabelFor(ProtocolOrigin::CollabLive, UndoNames::pasteEvents(2)).isEmpty());
}

void TestCollabTexts::undoNames_shownInTheInterfaceLanguage() {
    QCOMPARE(UndoNames::removeAllEventsFromChannel(3).display(),
             QStringLiteral("Alle Ereignisse aus Kanal 3 entfernen"));
    QCOMPARE(UndoNames::moveEventsToTrack(2).display(), QStringLiteral("Auswahl in Spur 2 verschieben"));
    QCOMPARE(UndoNames::pasteEvents(1).display(), QStringLiteral("1 Ereignis einf\u00FCgen"));
    QCOMPARE(UndoNames::pasteEvents(5).display(), QStringLiteral("5 Ereignisse einf\u00FCgen"));
    QCOMPARE(UndoNames::pasteSharedEvents(2).display(),
             QStringLiteral("2 Ereignisse aus der gemeinsamen Ablage einf\u00FCgen"));
    QCOMPARE(UndoNames::editedField(QStringLiteral("Velocity")).display(),
             QStringLiteral("Anschlag ge\u00E4ndert"));
}

void TestCollabTexts::undoNames_everyFieldHasAName() {
    // The English labels of EventWidget::getFields().
    const char *labels[] = {"On Tick", "Off Tick", "Duration", "Value", "Channel", "Control", "Note",
                            "Key", "Velocity", "Program", "Data", "Tempo", "Type", "Text",
                            "Numerator", "Denominator", "Track"};
    for (const char *label : labels) {
        const QString english = UndoNames::editedField(QLatin1String(label)).english();
        QVERIFY2(english != QStringLiteral("Edited event"), label);
        QVERIFY2(english.startsWith(QStringLiteral("Edited ")), label);
    }
}

QTEST_GUILESS_MAIN(TestCollabTexts)
#include "test_collab_texts.moc"
