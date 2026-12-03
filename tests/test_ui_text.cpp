// Tests for src/UiText (Phase 54, the display bridge): the two renderings of a
// message - english() independent of any translator, display() in the
// interface language - values inserted in one pass, nested messages, plural
// forms, verbatim texts, kinds and equality, the metatype in queued signals
// and display() on another thread. A translator class of the test stands in
// for a language file. In the pseudo-language run the pseudo translator is
// suspended here, because these tests install their own translators and check
// the fallback to English; the pseudo translator's own transform is tested at
// the end.

#include <QCoreApplication>
#include <QLocale>
#include <QMetaType>
#include <QSignalSpy>
#include <QTest>
#include <QThread>
#include <QTranslator>

#include "../src/UiText.h"
#include "PseudoLanguage.h"

namespace {

// A small "German" language: answers only for the texts listed here.
class GermanTranslator : public QTranslator {
public:
    QString translate(const char *context, const char *source, const char *disambiguation,
                      int n) const override {
        const QByteArray ctx(context ? context : "");
        const QByteArray src(source ? source : "");
        const QByteArray dis(disambiguation ? disambiguation : "");
        if (ctx == "Probe") {
            if (src == "Could not open %1.") return QStringLiteral("Konnte %1 nicht öffnen.");
            if (src == "%1 and %2") return QStringLiteral("%2 und %1");
            if (src == "Failed: %1") return QStringLiteral("Fehlgeschlagen: %1");
            if (src == "the disk is full") return QStringLiteral("die Platte ist voll");
            if (src == "%n file(s) written.") {
                return n == 1 ? QStringLiteral("%n Datei geschrieben.")
                              : QStringLiteral("%n Dateien geschrieben.");
            }
            if (src == "Open") {
                if (dis == "menu") return QStringLiteral("Öffnen");
                if (dis == "state") return QStringLiteral("Offen");
            }
            if (src == "%L1 notes") return QStringLiteral("%L1 Noten");
        }
        return QString();
    }
    bool isEmpty() const override { return false; }
};

} // namespace

class Emitter : public QObject {
    Q_OBJECT
public:
    void send(const UiText &text) { emit message(text); }
signals:
    void message(const UiText &text);
};

class Receiver : public QObject {
    Q_OBJECT
public:
    UiText last;
    QThread *thread = nullptr;
public slots:
    void take(const UiText &text) {
        last = text;
        thread = QThread::currentThread();
    }
};

class TestUiText : public QObject {
    Q_OBJECT

private:
    GermanTranslator *_german = nullptr;

    void installGerman() {
        QVERIFY(!_german);
        _german = new GermanTranslator;
        QVERIFY(QCoreApplication::installTranslator(_german));
    }
    void removeGerman() {
        if (_german) {
            QCoreApplication::removeTranslator(_german);
            delete _german;
            _german = nullptr;
        }
    }

private slots:
    void initTestCase() {
        TestPseudoLanguage::suspend();
    }
    void cleanup() {
        removeGerman();
        QLocale::setDefault(QLocale::c());
    }
    void cleanupTestCase() {
        TestPseudoLanguage::resume();
    }

    void englishAndDisplay() {
        const UiText t = UiText::translate("Probe", "Could not open %1.").arg(QStringLiteral("a.mid"));
        QCOMPARE(t.english(), QStringLiteral("Could not open a.mid."));
        QCOMPARE(t.display(), QStringLiteral("Could not open a.mid.")); // no translator yet
        installGerman();
        QCOMPARE(t.display(), QStringLiteral("Konnte a.mid nicht öffnen."));
        QCOMPARE(t.english(), QStringLiteral("Could not open a.mid."));
        QCOMPARE(t.context(), QStringLiteral("Probe"));
        QCOMPARE(t.sourceText(), QStringLiteral("Could not open %1."));
        // A text the language does not have stays English in display().
        const UiText other = UiText::translate("Probe", "Not in the language");
        QCOMPARE(other.display(), QStringLiteral("Not in the language"));
    }

    void withoutAnyTranslator() {
        const UiText t = UiText::translate("Probe", "%1 and %2").arg(1).arg(QStringLiteral("two"));
        QCOMPARE(t.display(), t.english());
        QCOMPARE(t.english(), QStringLiteral("1 and two"));
    }

    void placeholdersAreReplacedInOnePass() {
        installGerman();
        // The translation swaps the order: values follow their numbers.
        const UiText t = UiText::translate("Probe", "%1 and %2").arg(QStringLiteral("A")).arg(QStringLiteral("B"));
        QCOMPARE(t.english(), QStringLiteral("A and B"));
        QCOMPARE(t.display(), QStringLiteral("B und A"));
        // A value that contains placeholders is inserted as it is.
        const UiText tricky = UiText::translate("Probe", "%1 and %2")
                                  .arg(QStringLiteral("x%2y"))
                                  .arg(QStringLiteral("%1"));
        QCOMPARE(tricky.english(), QStringLiteral("x%2y and %1"));
        QCOMPARE(tricky.display(), QStringLiteral("%1 und x%2y"));
        // A file name with "%1" in it.
        const UiText file = UiText::translate("Probe", "Could not open %1.").arg(QStringLiteral("take %1 (final).mid"));
        QCOMPARE(file.english(), QStringLiteral("Could not open take %1 (final).mid."));
        QCOMPARE(file.display(), QStringLiteral("Konnte take %1 (final).mid nicht öffnen."));
        // A placeholder without a value stays visible; a lone % stays.
        const UiText missing = UiText::translate("Probe", "%1 and %2").arg(QStringLiteral("A"));
        QCOMPARE(missing.english(), QStringLiteral("A and %2"));
        QCOMPARE(UiText::translate("Probe", "100% sure, %1").arg(5).english(), QStringLiteral("100% sure, 5"));
    }

    void numbers() {
        const UiText t = UiText::translate("Probe", "%1 and %2").arg(-3).arg(2.5);
        QCOMPARE(t.english(), QStringLiteral("-3 and 2.5"));
        QCOMPARE(UiText::translate("Probe", "%1 and %2").arg(qulonglong(18446744073709551615ULL)).arg(0.126, 'f', 2).english(),
                 QStringLiteral("18446744073709551615 and 0.13"));
        // %L1: locale-formatted in display(), C locale in english().
        installGerman();
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Germany));
        const UiText many = UiText::translate("Probe", "%L1 notes").arg(1234567);
        QCOMPARE(many.english(), QStringLiteral("1234567 notes"));
        QCOMPARE(many.display(), QStringLiteral("1.234.567 Noten"));
    }

    void nestedMessages() {
        const UiText inner = UiText::translate("Probe", "the disk is full");
        const UiText outer = UiText::translate("Probe", "Failed: %1").arg(inner);
        QCOMPARE(outer.english(), QStringLiteral("Failed: the disk is full"));
        installGerman();
        QCOMPARE(outer.display(), QStringLiteral("Fehlgeschlagen: die Platte ist voll"));
        QCOMPARE(outer.english(), QStringLiteral("Failed: the disk is full"));
        // Two levels, the inner one with a value of its own.
        const UiText deep = UiText::translate("Probe", "Failed: %1")
                                .arg(UiText::translate("Probe", "Could not open %1.").arg(QStringLiteral("b.mid")));
        QCOMPARE(deep.english(), QStringLiteral("Failed: Could not open b.mid."));
        QCOMPARE(deep.display(), QStringLiteral("Fehlgeschlagen: Konnte b.mid nicht öffnen."));
        // A verbatim text inside a translated one.
        const UiText withProvider = UiText::translate("Probe", "Failed: %1").arg(UiText::verbatim(QStringLiteral("rate limited")));
        QCOMPARE(withProvider.display(), QStringLiteral("Fehlgeschlagen: rate limited"));
    }

    void pluralForms() {
        const UiText one = UiText::translate("Probe", "%n file(s) written.", nullptr, 1);
        const UiText three = UiText::translate("Probe", "%n file(s) written.", nullptr, 3);
        QCOMPARE(one.english(), QStringLiteral("1 file(s) written."));
        QCOMPARE(three.english(), QStringLiteral("3 file(s) written."));
        QCOMPARE(three.count(), 3);
        installGerman();
        QCOMPARE(one.display(), QStringLiteral("1 Datei geschrieben."));
        QCOMPARE(three.display(), QStringLiteral("3 Dateien geschrieben."));
        QCOMPARE(three.english(), QStringLiteral("3 file(s) written."));
        // %Ln in english(): the C locale.
        QCOMPARE(UiText::translate("Probe", "%Ln items", nullptr, 12345).english(), QStringLiteral("12345 items"));
        // Without a count %n stays as written.
        QCOMPARE(UiText::translate("Probe", "%n left").english(), QStringLiteral("%n left"));
    }

    void disambiguation() {
        installGerman();
        QCOMPARE(UiText::translate("Probe", "Open", "menu").display(), QStringLiteral("Öffnen"));
        QCOMPARE(UiText::translate("Probe", "Open", "state").display(), QStringLiteral("Offen"));
        QCOMPARE(UiText::translate("Probe", "Open", "state").english(), QStringLiteral("Open"));
    }

    void verbatimTexts() {
        installGerman();
        const UiText provider = UiText::verbatim(QStringLiteral("Upstream said: %1 is unknown"));
        QVERIFY(provider.isVerbatim());
        QCOMPARE(provider.english(), QStringLiteral("Upstream said: %1 is unknown"));
        QCOMPARE(provider.display(), provider.english());
        // arg() has no effect on a verbatim text.
        QCOMPARE(provider.arg(QStringLiteral("x")).english(), QStringLiteral("Upstream said: %1 is unknown"));
        // A verbatim text that happens to equal a source text is not translated.
        QCOMPARE(UiText::verbatim(QStringLiteral("the disk is full")).display(), QStringLiteral("the disk is full"));
        QCOMPARE(provider.context(), QString());
        QCOMPARE(provider.sourceText(), QStringLiteral("Upstream said: %1 is unknown"));
    }

    void emptyMessages() {
        QVERIFY(UiText().isEmpty());
        QCOMPARE(UiText().english(), QString());
        QCOMPARE(UiText().display(), QString());
        QVERIFY(UiText::verbatim(QString()).isEmpty());
        QVERIFY(UiText::translate("Probe", "").isEmpty());
        QVERIFY(!UiText::translate("Probe", "x").isEmpty());
        QVERIFY(UiText().withKind(UiErrorKind::Timeout).isEmpty());
        QCOMPARE(UiText().withKind(UiErrorKind::Timeout).kind(), UiErrorKind::Timeout);
        QCOMPARE(UiText().arg(QStringLiteral("x")).english(), QString());
        QCOMPARE(UiText().count(), -1);
    }

    void kindsAndEquality() {
        const UiText a = UiText::translate("Probe", "Could not open %1.").arg(QStringLiteral("a.mid"));
        QCOMPARE(a.kind(), UiErrorKind::None);
        const UiText timeout = a.withKind(UiErrorKind::Timeout);
        QCOMPARE(timeout.kind(), UiErrorKind::Timeout);
        QCOMPARE(a.kind(), UiErrorKind::None); // copies are independent
        QCOMPARE(timeout.httpStatus(), 0);
        const UiText http = a.withKind(UiErrorKind::HttpStatus, 503);
        QCOMPARE(http.httpStatus(), 503);
        // The status belongs to HttpStatus only.
        QCOMPARE(a.withKind(UiErrorKind::Quota, 429).httpStatus(), 0);

        // Equal: same English rendering and kind - however it was built.
        QVERIFY(a == UiText::verbatim(QStringLiteral("Could not open a.mid.")));
        QVERIFY(a != timeout);
        QVERIFY(http != a.withKind(UiErrorKind::HttpStatus, 500));
        QVERIFY(a != UiText::translate("Probe", "Could not open %1.").arg(QStringLiteral("b.mid")));
        // The display rendering is not part of equality.
        installGerman();
        QVERIFY(a == UiText::verbatim(QStringLiteral("Could not open a.mid.")));

        QCOMPARE(uiErrorKindName(UiErrorKind::Timeout), QStringLiteral("timeout"));
        QCOMPARE(uiErrorKindName(UiErrorKind::HttpStatus), QStringLiteral("http_status"));
        QCOMPARE(uiErrorKindName(UiErrorKind::ToolCallCutOff), QStringLiteral("tool_call_cut_off"));
        QCOMPARE(uiErrorKindName(UiErrorKind::MalformedToolCall), QStringLiteral("malformed_tool_call"));
        QCOMPARE(uiErrorKindName(UiErrorKind::None), QStringLiteral("none"));
    }

    void metatypeAndQueuedSignal() {
        QVERIFY(QMetaType::fromName("UiText").isValid());
        QCOMPARE(QMetaType::fromName("UiText"), QMetaType::fromType<UiText>());
        const UiText sent = UiText::translate("Probe", "Failed: %1")
                                .arg(UiText::translate("Probe", "the disk is full"))
                                .withKind(UiErrorKind::Other);
        // QVariant round trip.
        const QVariant v = QVariant::fromValue(sent);
        QCOMPARE(v.value<UiText>(), sent);

        // Emitted on a worker thread, received queued on this one.
        QThread worker;
        Emitter emitter;
        emitter.moveToThread(&worker);
        Receiver receiver;
        connect(&emitter, &Emitter::message, &receiver, &Receiver::take, Qt::QueuedConnection);
        worker.start();
        QMetaObject::invokeMethod(&emitter, [&emitter, sent]() { emitter.send(sent); }, Qt::QueuedConnection);
        QTRY_VERIFY(!receiver.last.isEmpty());
        worker.quit();
        QVERIFY(worker.wait(5000));
        QCOMPARE(receiver.thread, QThread::currentThread());
        QCOMPARE(receiver.last, sent);
        QCOMPARE(receiver.last.kind(), UiErrorKind::Other);
        installGerman();
        QCOMPARE(receiver.last.display(), QStringLiteral("Fehlgeschlagen: die Platte ist voll"));
    }

    void displayOnAnotherThread() {
        installGerman();
        const UiText t = UiText::translate("Probe", "Could not open %1.").arg(QStringLiteral("a.mid"));
        QString onWorker;
        QThread *thread = QThread::create([&onWorker, t]() { onWorker = t.display(); });
        thread->start();
        QVERIFY(thread->wait(5000));
        delete thread;
        QCOMPARE(onWorker, QStringLiteral("Konnte a.mid nicht öffnen."));
    }

    // The pseudo translator every test executable can install
    // (tests/support/PseudoLanguage): every text altered, placeholders, tags and
    // entities intact.
    void pseudoLanguageTransform() {
        const QString altered = TestPseudoLanguage::alter(
            QStringLiteral("Open %1 of %n at %L2: <b>bold</b> &amp; done"));
        QCOMPARE(altered, QStringLiteral("⟦Öpén %1 öf %n àt %L2: <b>böld</b> &amp; döné⟧"));
        QVERIFY(TestPseudoLanguage::alter(QStringLiteral("no response")) != QStringLiteral("no response"));
        QVERIFY(!TestPseudoLanguage::alter(QStringLiteral("no response")).contains(QStringLiteral("no response")));
        QCOMPARE(TestPseudoLanguage::alter(QStringLiteral("%10 x")), QStringLiteral("⟦%10 x⟧"));
        QVERIFY(!TestPseudoLanguage::active()); // suspended for this test executable
    }
};

QTEST_GUILESS_MAIN(TestUiText)

#include "test_ui_text.moc"
