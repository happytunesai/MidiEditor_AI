/*
 * test_knob_widget
 *
 * The rotary knob (src/gui/KnobWidget): its value grid, how a drag, the wheel,
 * the keys, a double-click and typing change the value, and what it shows.
 *
 * KNOB_PREVIEW_DIR set: a panel of knobs in a dark and a light palette is
 * rendered there as knobs_dark.png / knobs_light.png (for looking at).
 */

#include <QtTest/QtTest>
#include <QApplication>
#include <QDir>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QObject>
#include <QSignalSpy>
#include <QStyleFactory>

#include "../src/gui/KnobWidget.h"

class TestKnobWidget : public QObject {
    Q_OBJECT

private slots:
    void valueGrid() {
        QCOMPARE(KnobWidget::snapped(0.33, 0.0, 1.0, 0.05), 0.35);
        QCOMPARE(KnobWidget::snapped(7.4, 1.0, 128.0, 1.0), 7.0);
        QCOMPARE(KnobWidget::snapped(500.0, 20.0, 400.0, 0.5), 400.0);
        QCOMPARE(KnobWidget::snapped(-3.0, 20.0, 400.0, 0.5), 20.0);
        QCOMPARE(KnobWidget::snapped(19.0, 16.0, 1024.0, 16.0), 16.0);   // the grid starts at the minimum
        QCOMPARE(KnobWidget::snapped(25.0, 16.0, 1024.0, 16.0), 32.0);
        // 200 pixels are the whole range; fine is a tenth of that; the ends hold
        QCOMPARE(KnobWidget::dragged(0.0, 100, false, 0.0, 10.0), 5.0);
        QCOMPARE(KnobWidget::dragged(5.0, -50, false, 0.0, 10.0), 2.5);
        QCOMPARE(KnobWidget::dragged(5.0, 100, true, 0.0, 10.0), 5.5);
        QCOMPARE(KnobWidget::dragged(9.0, 400, false, 0.0, 10.0), 10.0);
        // the pointer: down left at the minimum, straight up in the middle, down right at the maximum
        QCOMPARE(KnobWidget::angleFor(0.0), 225.0);
        QCOMPARE(KnobWidget::angleFor(0.5), 90.0);
        QCOMPARE(KnobWidget::angleFor(1.0), -45.0);
        QCOMPARE(KnobWidget::angleFor(7.0), -45.0);
    }

    void valueAndText() {
        KnobWidget knob(QStringLiteral("Temperature"), nullptr);
        knob.setRange(0.1, 1.2);
        knob.setSingleStep(0.05);
        knob.setDecimals(2);
        QSignalSpy changed(&knob, &KnobWidget::valueChanged);
        knob.setValue(1.0);
        QCOMPARE(int(changed.size()), 1);
        QVERIFY(qAbs(knob.value() - 1.0) < 1e-9);
        QCOMPARE(knob.valueText(), QLocale().toString(1.0, 'f', 2));
        knob.setValue(1.0);   // no change, no signal
        QCOMPARE(int(changed.size()), 1);
        knob.setValue(9.0);
        QVERIFY(qAbs(knob.value() - 1.2) < 1e-9);
        QCOMPARE(knob.accessibleName(), QStringLiteral("Temperature"));
        QCOMPARE(knob.accessibleDescription(), knob.valueText());

        KnobWidget tempo(QStringLiteral("Tempo"), nullptr);
        tempo.setRange(0, 300);
        tempo.setSuffix(QStringLiteral(" BPM"));
        tempo.setSpecialValueText(QStringLiteral("auto"));
        QCOMPARE(tempo.valueText(), QStringLiteral("auto"));
        tempo.setValue(96);
        QCOMPARE(tempo.valueText(), QStringLiteral("96 BPM"));
        QCOMPARE(tempo.intValue(), 96);
        // narrowing the range brings the value along
        tempo.setRange(100, 200);
        QCOMPARE(tempo.intValue(), 100);
        QVERIFY(tempo.sizeHint().width() >= 56 && tempo.sizeHint().height() > tempo.sizeHint().width());
    }

    void turning() {
        KnobWidget knob(QStringLiteral("Top-k"), nullptr);
        knob.setRange(1, 128);
        knob.setDefaultValue(20);
        knob.setValue(20);
        knob.resize(knob.sizeHint());
        knob.show();
        QVERIFY(QTest::qWaitForWindowExposed(&knob));
        const QPoint centre = knob.rect().center();

        // a drag up by 100 pixels: half the range more; Shift on the way back: a tenth
        QTest::mousePress(&knob, Qt::LeftButton, Qt::NoModifier, centre);
        QTest::mouseMove(&knob, centre - QPoint(0, 100));
        QCOMPARE(knob.intValue(), 20 + 64);   // 127 / 200 * 100 = 63.5 -> on the grid
        QTest::mouseRelease(&knob, Qt::LeftButton, Qt::NoModifier, centre - QPoint(0, 100));

        // keys: arrows one step, Page ten, Home / End the ends, Delete the default
        knob.setFocus();
        QTest::keyClick(&knob, Qt::Key_Up);
        QCOMPARE(knob.intValue(), 85);
        QTest::keyClick(&knob, Qt::Key_PageDown);
        QCOMPARE(knob.intValue(), 75);
        QTest::keyClick(&knob, Qt::Key_End);
        QCOMPARE(knob.intValue(), 128);
        QTest::keyClick(&knob, Qt::Key_Home);
        QCOMPARE(knob.intValue(), 1);
        QTest::keyClick(&knob, Qt::Key_Delete);
        QCOMPARE(knob.intValue(), 20);

        // a double-click: the default
        knob.setValue(99);
        QTest::mouseDClick(&knob, Qt::LeftButton, Qt::NoModifier, centre);
        QCOMPARE(knob.intValue(), 20);

        // typing: Enter opens a field, Enter takes the number, Escape drops it
        QTest::keyClick(&knob, Qt::Key_Return);
        auto *edit = knob.findChild<QLineEdit *>();
        QVERIFY(edit);
        edit->setText(QStringLiteral("57"));
        QTest::keyClick(edit, Qt::Key_Return);
        QCOMPARE(knob.intValue(), 57);
        QTest::keyClick(&knob, Qt::Key_F2);
        edit = knob.findChild<QLineEdit *>();
        QVERIFY(edit);
        edit->setText(QStringLiteral("3"));
        QTest::keyClick(edit, Qt::Key_Escape);
        QCOMPARE(knob.intValue(), 57);

        // a disabled knob stays where it is
        knob.setEnabled(false);
        QTest::mousePress(&knob, Qt::LeftButton, Qt::NoModifier, centre);
        QTest::mouseMove(&knob, centre - QPoint(0, 60));
        QTest::mouseRelease(&knob, Qt::LeftButton, Qt::NoModifier, centre - QPoint(0, 60));
        QCOMPARE(knob.intValue(), 57);
    }

    void wheelNeedsTheFocus() {
        // in a scrolling panel the wheel must pass the knobs by: only the one that has
        // the focus turns
        QWidget panel;
        auto *layout = new QHBoxLayout(&panel);
        auto *a = new KnobWidget(QStringLiteral("A"), &panel);
        auto *b = new KnobWidget(QStringLiteral("B"), &panel);
        layout->addWidget(a);
        layout->addWidget(b);
        a->setValue(10);
        b->setValue(10);
        panel.show();
        QVERIFY(QTest::qWaitForWindowExposed(&panel));
        a->setFocus();
        QTRY_VERIFY(a->hasFocus());
        const auto wheel = [](KnobWidget *k, int delta) {
            QWheelEvent e(QPointF(k->rect().center()), k->mapToGlobal(QPointF(k->rect().center())), QPoint(), QPoint(0, delta),
                          Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
            QApplication::sendEvent(k, &e);
            return e.isAccepted();
        };
        QVERIFY(wheel(a, 120));
        QCOMPARE(a->intValue(), 11);
        QVERIFY(!wheel(b, 120));
        QCOMPARE(b->intValue(), 10);
        QVERIFY(wheel(a, -240));
        QCOMPARE(a->intValue(), 9);
    }

    void preview() {
        const QString dir = qEnvironmentVariable("KNOB_PREVIEW_DIR");
        if (dir.isEmpty()) QSKIP("set KNOB_PREVIEW_DIR to render a preview");
        QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
        for (const bool dark : {true, false}) {
            QPalette pal;
            if (dark) {
                pal.setColor(QPalette::Window, QColor(13, 20, 34));
                pal.setColor(QPalette::WindowText, QColor(226, 232, 240));
                pal.setColor(QPalette::Button, QColor(38, 50, 72));
                pal.setColor(QPalette::ButtonText, QColor(226, 232, 240));
                pal.setColor(QPalette::Highlight, QColor(0, 174, 239));
                pal.setColor(QPalette::Mid, QColor(70, 82, 104));
                pal.setColor(QPalette::Disabled, QPalette::WindowText, QColor(110, 120, 140));
            }
            QWidget panel;
            panel.setPalette(pal);
            panel.setAutoFillBackground(true);
            auto *layout = new QHBoxLayout(&panel);
            layout->setSpacing(10);
            struct Spec { const char *label; double lo, hi, step, value, def; int decimals; const char *suffix; const char *special; bool enabled; };
            const Spec specs[] = {{"Length", 16, 1024, 16, 256, 256, 0, "", "", true},   {"Temperature", 0.1, 1.2, 0.05, 1.0, 1.0, 2, "", "", true},
                                  {"Top-p", 0.1, 1.0, 0.01, 0.93, 0.95, 2, "", "", true}, {"Top-k", 1, 128, 1, 21, 20, 0, "", "", true},
                                  {"Tempo", 20, 400, 0.5, 128.5, 120, 1, " BPM", "", true}, {"Snap", 0, 100, 5, 0, 0, 0, " %", "off", true},
                                  {"Disabled", 0, 100, 1, 60, 50, 0, " %", "", false}};
            for (const Spec &s : specs) {
                auto *k = new KnobWidget(QString::fromLatin1(s.label), &panel);
                k->setRange(s.lo, s.hi);
                k->setSingleStep(s.step);
                k->setDecimals(s.decimals);
                k->setSuffix(QString::fromLatin1(s.suffix));
                k->setSpecialValueText(QString::fromLatin1(s.special));
                k->setDefaultValue(s.def);
                k->setValue(s.value);
                k->setEnabled(s.enabled);
                layout->addWidget(k);
            }
            panel.adjustSize();
            const QPixmap shot = panel.grab();
            QVERIFY(shot.scaled(shot.size() * 2, Qt::KeepAspectRatio, Qt::SmoothTransformation)
                        .save(QDir(dir).filePath(dark ? QStringLiteral("knobs_dark.png") : QStringLiteral("knobs_light.png"))));
        }
    }
};

QTEST_MAIN(TestKnobWidget)
#include "test_knob_widget.moc"
