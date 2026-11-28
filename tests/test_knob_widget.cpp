/*
 * test_knob_widget
 *
 * The rotary knob (src/gui/KnobWidget): its value grid, how a drag, the wheel
 * (parts of a notch add up), the keys, a double-click and typing change the
 * value (the value field closes when it is left, without taking the focus
 * back), what it shows and tells assistive technology; and that its keys stay
 * its own in a window that has shortcuts on them.
 *
 * KNOB_PREVIEW_DIR set: a panel of knobs in a dark and a light palette is
 * rendered there as knobs_dark.png / knobs_light.png (for looking at).
 */

#include <QtTest/QtTest>
#include <QAccessible>
#include <QAction>
#include <QApplication>
#include <QDir>
#include <QHBoxLayout>
#include <QHash>
#include <QKeyEvent>
#include <QKeySequence>
#include <QLineEdit>
#include <QList>
#include <QMainWindow>
#include <QObject>
#include <QSignalSpy>
#include <QStyleFactory>
#include <QWheelEvent>

#include <cmath>
#include <limits>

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
        // assistive technology sees a slider: caption, value, range and step, and it can set it
        QAccessibleInterface *access = QAccessible::queryAccessibleInterface(&knob);
        QVERIFY(access);
        QCOMPARE(access->role(), QAccessible::Slider);
        QCOMPARE(access->text(QAccessible::Name), QStringLiteral("Temperature"));
        QCOMPARE(access->text(QAccessible::Value), knob.valueText());
        QAccessibleValueInterface *range = access->valueInterface();
        QVERIFY(range);
        QVERIFY(qAbs(range->currentValue().toDouble() - 1.2) < 1e-9);
        QVERIFY(qAbs(range->minimumValue().toDouble() - 0.1) < 1e-9);
        QVERIFY(qAbs(range->maximumValue().toDouble() - 1.2) < 1e-9);
        QVERIFY(qAbs(range->minimumStepSize().toDouble() - 0.05) < 1e-9);
        range->setCurrentValue(0.5);
        QVERIFY(qAbs(knob.value() - 0.5) < 1e-9);
        QCOMPARE(access->text(QAccessible::Value), knob.valueText());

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
        // the Enter that takes the number closes the field: it does not travel on to
        // the knob and open a new one
        QTRY_VERIFY(!knob.findChild<QLineEdit *>());
        QTest::keyClick(&knob, Qt::Key_F2);
        edit = knob.findChild<QLineEdit *>();
        QVERIFY(edit);
        // a key the field leaves over (an arrow, a Page key) does not turn the knob
        // behind it
        QTest::keyClick(edit, Qt::Key_PageUp);
        QTest::keyClick(edit, Qt::Key_Up);
        QCOMPARE(knob.intValue(), 57);
        QVERIFY(knob.findChild<QLineEdit *>() == edit);
        edit->setText(QStringLiteral("3"));
        QTest::keyClick(edit, Qt::Key_Escape);
        QCOMPARE(knob.intValue(), 57);
        QTRY_VERIFY(!knob.findChild<QLineEdit *>());
        // the keypad's Enter takes a number as well
        QTest::keyClick(&knob, Qt::Key_Enter);
        edit = knob.findChild<QLineEdit *>();
        QVERIFY(edit);
        edit->setText(QStringLiteral("61"));
        QTest::keyClick(edit, Qt::Key_Enter, Qt::KeypadModifier);
        QCOMPARE(knob.intValue(), 61);
        QTRY_VERIFY(!knob.findChild<QLineEdit *>());
        knob.setValue(57);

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

        // a touchpad or a smooth wheel sends parts of a notch: they add up to one step,
        // not one step each
        for (int i = 0; i < 7; ++i) {
            QVERIFY(wheel(a, 15));
        }
        QCOMPARE(a->intValue(), 9);
        QVERIFY(wheel(a, 15));   // the eighth: 120 together
        QCOMPARE(a->intValue(), 10);
        // a turn the other way starts counting anew
        QVERIFY(wheel(a, 60));
        QVERIFY(wheel(a, -30));
        QCOMPARE(a->intValue(), 10);
        QVERIFY(wheel(a, -90));
        QCOMPARE(a->intValue(), 9);
    }

    void valueFieldClosesWhenLeft() {
        // the value field is left by a click or Tab elsewhere: an untouched field closes
        // without writing anything, a typed number counts - and the focus stays where
        // the user put it (the next keys must not turn the knob)
        QWidget panel;
        auto *layout = new QHBoxLayout(&panel);
        auto *knob = new KnobWidget(QStringLiteral("Length"), &panel);
        knob->setRange(0, 100);
        knob->setValue(20);
        auto *other = new QLineEdit(&panel);
        layout->addWidget(knob);
        layout->addWidget(other);
        panel.show();
        panel.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&panel));
        knob->setFocus();
        QTRY_VERIFY(knob->hasFocus());

        QTest::keyClick(knob, Qt::Key_F2);
        auto *edit = knob->findChild<QLineEdit *>();
        QVERIFY(edit);
        QTRY_VERIFY(edit->hasFocus());
        other->setFocus(Qt::MouseFocusReason);
        QTRY_VERIFY(!knob->findChild<QLineEdit *>());   // closed, not stuck on the knob
        QVERIFY(other->hasFocus());
        QCOMPARE(knob->intValue(), 20);

        // it opens again, typed into and left with Tab: the number counts
        knob->setFocus();
        QTRY_VERIFY(knob->hasFocus());
        QTest::keyClick(knob, Qt::Key_F2);
        edit = knob->findChild<QLineEdit *>();
        QVERIFY(edit);
        QTRY_VERIFY(edit->hasFocus());
        QTest::keyClicks(edit, QStringLiteral("42"));
        other->setFocus(Qt::TabFocusReason);
        QTRY_VERIFY(!knob->findChild<QLineEdit *>());
        QCOMPARE(knob->intValue(), 42);
        QVERIFY(other->hasFocus());
        QTest::qWait(20);
        QVERIFY(other->hasFocus());   // not pulled back to the knob afterwards

        // an open, untouched field follows a value set meanwhile: Enter there keeps it
        knob->setFocus();
        QTRY_VERIFY(knob->hasFocus());
        QTest::keyClick(knob, Qt::Key_F2);
        edit = knob->findChild<QLineEdit *>();
        QVERIFY(edit);
        knob->setValue(64);
        QTest::keyClick(edit, Qt::Key_Return);
        QCOMPARE(knob->intValue(), 64);
        QTRY_VERIFY(knob->hasFocus());
    }

    void claimedKeys() {
        // what the knob answers when it is asked whether a key is its own, before a
        // shortcut on that key may run: its keys, no chord of the window, and Escape
        // only while a value is being typed
        KnobWidget knob(QStringLiteral("Length"), nullptr);
        knob.setRange(0, 100);
        knob.resize(knob.sizeHint());
        knob.show();
        QVERIFY(QTest::qWaitForWindowExposed(&knob));
        const auto claims = [](QWidget *target, int key, Qt::KeyboardModifiers modifiers = Qt::NoModifier) {
            QKeyEvent ask(QEvent::ShortcutOverride, key, modifiers);
            ask.ignore();
            QApplication::sendEvent(target, &ask);
            return ask.isAccepted();
        };
        for (const Qt::Key key : {Qt::Key_Up, Qt::Key_Down, Qt::Key_Left, Qt::Key_Right, Qt::Key_Plus, Qt::Key_Minus,
                                  Qt::Key_PageUp, Qt::Key_PageDown, Qt::Key_Home, Qt::Key_End, Qt::Key_Delete,
                                  Qt::Key_Backspace, Qt::Key_Return, Qt::Key_Enter, Qt::Key_F2}) {
            QVERIFY2(claims(&knob, key), qPrintable(QKeySequence(key).toString()));
        }
        QVERIFY(claims(&knob, Qt::Key_Up, Qt::ShiftModifier));
        QVERIFY(claims(&knob, Qt::Key_Plus, Qt::KeypadModifier));
        for (const Qt::Key key : {Qt::Key_Escape, Qt::Key_Space, Qt::Key_Tab, Qt::Key_A, Qt::Key_F3}) {
            QVERIFY2(!claims(&knob, key), qPrintable(QKeySequence(key).toString()));
        }
        QVERIFY(!claims(&knob, Qt::Key_Up, Qt::ControlModifier));
        QVERIFY(!claims(&knob, Qt::Key_Left, Qt::AltModifier));
        QVERIFY(!claims(&knob, Qt::Key_Backspace, Qt::ControlModifier | Qt::ShiftModifier));

        // while a value is typed: Escape drops it, and the field hands on what it does
        // not take itself
        QTest::keyClick(&knob, Qt::Key_F2);
        auto *edit = knob.findChild<QLineEdit *>();
        QVERIFY(edit);
        QVERIFY(claims(&knob, Qt::Key_Escape));
        QVERIFY(claims(edit, Qt::Key_Escape));
        QVERIFY(claims(edit, Qt::Key_Return));
        QVERIFY(claims(edit, Qt::Key_Up));
        QVERIFY(claims(edit, Qt::Key_F2));
        QTest::keyClick(edit, Qt::Key_Escape);
        QVERIFY(!claims(&knob, Qt::Key_Escape));
    }

    void windowShortcutsLeaveTheKnobItsKeys() {
        // an editor window has shortcuts on the very keys a knob is turned with
        // (arrows, Delete, F2, Escape). They run while something else has the focus
        // and stay silent while the knob or its value field has it.
        QMainWindow window;
        auto *centre = new QWidget(&window);
        auto *layout = new QHBoxLayout(centre);
        auto *knob = new KnobWidget(QStringLiteral("Length"), centre);
        knob->setRange(0, 100);
        knob->setDefaultValue(50);
        knob->setValue(50);
        auto *other = new QWidget(centre);
        other->setFocusPolicy(Qt::StrongFocus);
        other->setMinimumSize(40, 40);
        layout->addWidget(knob);
        layout->addWidget(other);
        window.setCentralWidget(centre);

        const QList<Qt::Key> keys = {Qt::Key_Up, Qt::Key_Down, Qt::Key_Left, Qt::Key_Right, Qt::Key_Plus, Qt::Key_Minus,
                                     Qt::Key_PageUp, Qt::Key_PageDown, Qt::Key_Home, Qt::Key_End, Qt::Key_Delete,
                                     Qt::Key_Backspace, Qt::Key_Return, Qt::Key_Enter, Qt::Key_F2, Qt::Key_Escape};
        QHash<int, int> fired;
        for (const Qt::Key key : keys) {
            auto *action = new QAction(&window);
            action->setShortcut(QKeySequence(key));
            connect(action, &QAction::triggered, &window, [&fired, key]() { ++fired[int(key)]; });
            window.addAction(action);
        }
        window.show();
        window.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&window));

        // a key goes to whatever has the focus, as a pressed key does; true when the
        // window's action on it did not run
        const auto silent = [&fired](Qt::Key key) {
            QWidget *focus = QApplication::focusWidget();
            if (!focus) return false;
            const int before = fired.value(int(key));
            QTest::keyClick(focus, key);
            return fired.value(int(key)) == before;
        };

        // the focus elsewhere: every one of them runs
        other->setFocus();
        QTRY_VERIFY(other->hasFocus());
        for (const Qt::Key key : keys) {
            QVERIFY2(!silent(key), qPrintable(QKeySequence(key).toString()));
            QVERIFY2(fired.value(int(key)) == 1, qPrintable(QKeySequence(key).toString()));
        }

        // the focus on the knob: the keys turn it, no action runs
        knob->setFocus();
        QTRY_VERIFY(knob->hasFocus());
        QVERIFY(silent(Qt::Key_Up));
        QCOMPARE(knob->intValue(), 51);
        QVERIFY(silent(Qt::Key_Down));
        QCOMPARE(knob->intValue(), 50);
        QVERIFY(silent(Qt::Key_Right));
        QCOMPARE(knob->intValue(), 51);
        QVERIFY(silent(Qt::Key_Left));
        QCOMPARE(knob->intValue(), 50);
        QVERIFY(silent(Qt::Key_Plus));
        QCOMPARE(knob->intValue(), 51);
        QVERIFY(silent(Qt::Key_Minus));
        QCOMPARE(knob->intValue(), 50);
        QVERIFY(silent(Qt::Key_PageUp));
        QCOMPARE(knob->intValue(), 60);
        QVERIFY(silent(Qt::Key_PageDown));
        QCOMPARE(knob->intValue(), 50);
        QVERIFY(silent(Qt::Key_End));
        QCOMPARE(knob->intValue(), 100);
        QVERIFY(silent(Qt::Key_Home));
        QCOMPARE(knob->intValue(), 0);
        QVERIFY(silent(Qt::Key_Delete));
        QCOMPARE(knob->intValue(), 50);
        knob->setValue(7);
        QVERIFY(silent(Qt::Key_Backspace));
        QCOMPARE(knob->intValue(), 50);

        // Escape is the knob's only while a value is typed: here it is the window's
        QVERIFY(!silent(Qt::Key_Escape));
        QTRY_VERIFY(knob->hasFocus());

        // F2 and Enter open the value field; Escape there drops the typed value
        for (const Qt::Key open : {Qt::Key_F2, Qt::Key_Enter}) {
            QVERIFY(silent(open));
            auto *edit = knob->findChild<QLineEdit *>();
            QVERIFY(edit);
            QTRY_VERIFY(edit->hasFocus());
            edit->setText(QStringLiteral("3"));
            QVERIFY(silent(Qt::Key_Escape));
            QCOMPARE(knob->intValue(), 50);
            QTRY_VERIFY(knob->hasFocus());
            QTRY_VERIFY(!knob->findChild<QLineEdit *>());   // the closed field is gone
        }

        // Return opens it as well; in the field an arrow and F2 are still not the
        // window's, and Return takes the number
        QVERIFY(silent(Qt::Key_Return));
        auto *edit = knob->findChild<QLineEdit *>();
        QVERIFY(edit);
        QTRY_VERIFY(edit->hasFocus());
        QVERIFY(silent(Qt::Key_Up));
        QVERIFY(silent(Qt::Key_PageDown));
        QCOMPARE(knob->intValue(), 50);   // and they do not turn the knob behind the field
        QVERIFY(silent(Qt::Key_F2));
        QTRY_VERIFY(edit->hasFocus());
        edit->setText(QStringLiteral("64"));
        QVERIFY(silent(Qt::Key_Return));
        QCOMPARE(knob->intValue(), 64);
        // the field is closed by that Return and the knob has the focus again
        QTRY_VERIFY(knob->hasFocus());
        QTRY_VERIFY(!knob->findChild<QLineEdit *>());
    }

    void notANumberIsNoValue() {
        // "nan" passes the number parsers: it must not become the value (it would
        // stay through every later step and reach every listener)
        QVERIFY(KnobWidget::snapped(std::nan(""), 1.0, 128.0, 1.0) == 1.0);
        KnobWidget knob(QStringLiteral("Top-k"), nullptr);
        knob.setRange(1, 128);
        knob.setValue(20);
        QSignalSpy changed(&knob, &KnobWidget::valueChanged);
        knob.setValue(std::nan(""));
        QCOMPARE(int(changed.size()), 0);
        QCOMPARE(knob.value(), 20.0);
        knob.setDefaultValue(std::nan(""));
        QCOMPARE(knob.defaultValue(), 1.0);
        // infinities are clamped to the ends of the range
        knob.setValue(std::numeric_limits<double>::infinity());
        QCOMPARE(knob.value(), 128.0);
        knob.setValue(-std::numeric_limits<double>::infinity());
        QCOMPARE(knob.value(), 1.0);

        // typed into the value field
        knob.setValue(20);
        knob.resize(knob.sizeHint());
        knob.show();
        QVERIFY(QTest::qWaitForWindowExposed(&knob));
        knob.setFocus();
        QTest::keyClick(&knob, Qt::Key_F2);
        auto *edit = knob.findChild<QLineEdit *>();
        QVERIFY(edit);
        edit->setText(QStringLiteral("nan"));
        QTest::keyClick(edit, Qt::Key_Return);
        QCOMPARE(knob.value(), 20.0);
        QTRY_VERIFY(!knob.findChild<QLineEdit *>());
        knob.setValue(knob.value() + 1.0);   // steps still work
        QCOMPARE(knob.intValue(), 21);
    }

    void sidewaysWheel() {
        // a wheel turned with Shift arrives sideways on macOS: it still turns the knob
        KnobWidget knob(QStringLiteral("A"), nullptr);
        knob.setValue(10);
        knob.resize(knob.sizeHint());
        knob.show();
        QVERIFY(QTest::qWaitForWindowExposed(&knob));
        knob.setFocus();
        QTRY_VERIFY(knob.hasFocus());
        QWheelEvent e(QPointF(knob.rect().center()), knob.mapToGlobal(QPointF(knob.rect().center())), QPoint(),
                      QPoint(120, 0), Qt::NoButton, Qt::ShiftModifier, Qt::NoScrollPhase, false);
        QApplication::sendEvent(&knob, &e);
        QVERIFY(e.isAccepted());
        QCOMPARE(knob.intValue(), 11);
    }

    void disablingClosesTheValueField() {
        // a knob disabled while a value is typed (a run starts) closes the field
        // and takes nothing; a drag in progress ends
        QWidget panel;
        auto *layout = new QHBoxLayout(&panel);
        auto *knob = new KnobWidget(QStringLiteral("Length"), &panel);
        knob->setRange(0, 100);
        knob->setValue(20);
        auto *other = new QLineEdit(&panel);
        layout->addWidget(knob);
        layout->addWidget(other);
        panel.show();
        panel.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&panel));
        knob->setFocus();
        QTRY_VERIFY(knob->hasFocus());
        QTest::keyClick(knob, Qt::Key_F2);
        auto *edit = knob->findChild<QLineEdit *>();
        QVERIFY(edit);
        QTRY_VERIFY(edit->hasFocus());
        QTest::keyClicks(edit, QStringLiteral("42"));
        knob->setEnabled(false);
        QTRY_VERIFY(!knob->findChild<QLineEdit *>());
        QCOMPARE(knob->intValue(), 20);
        knob->setEnabled(true);
        QCOMPARE(knob->intValue(), 20);
    }

    void captionFollowsAPixelFont() {
        // a font given in pixels has no point size: the caption is scaled in pixels
        // instead of dropping to the smallest size
        KnobWidget knob(QStringLiteral("Temperature"), nullptr);
        QFont font = knob.font();
        font.setPixelSize(30);
        knob.setFont(font);
        const QFontMetrics fm(font);
        QFont caption = font;
        caption.setPixelSize(26);
        const int expected = 40 + 4 + fm.height() + QFontMetrics(caption).height();
        QVERIFY2(knob.sizeHint().height() >= expected,
                 qPrintable(QStringLiteral("%1 < %2").arg(knob.sizeHint().height()).arg(expected)));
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
