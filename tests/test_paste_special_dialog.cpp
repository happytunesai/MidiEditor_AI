/*
 * MidiEditor AI - Phase 34 Paste Special dialog tests.
 *
 * Covers the GUI-only surface of `PasteSpecialDialog`:
 *   - default radio button matches the constructor's defaultAssignment
 *   - chosenAssignment() reflects the user's selection
 *   - "Make this the new default" stays disabled until "Don't ask again"
 *     is checked, and auto-clears when the user unchecks "Don't ask again"
 *   - summary text reaches the screen (smoke-checks formatting helper)
 *
 * The deeper SharedClipboard wire-format round-trip (v1 reject, v2
 * track-name-table prelude, PasteSourceInfo population) is intentionally
 * NOT covered here because exercising deserializeEvents() in isolation
 * would require the same heavy MidiFile / MidiTrack / MidiEvent ODR
 * shims that `test_tempo_conversion_service.cpp` carries. If that
 * coverage becomes important we can lift those shims into a shared
 * header and depend on them from a second TU.
 */

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QLabel>
#include <QList>
#include <QPair>
#include <QRadioButton>
#include <QString>
#include <QtTest/QtTest>

#include "../src/gui/PasteSpecialDialog.h"

namespace {

PasteClipboardSummary makeSummary() {
    PasteClipboardSummary s;
    s.totalEvents = 247;
    s.sourceTrackCount = 3;
    s.sourceTracks = {
        qMakePair(1, QStringLiteral("Lead")),
        qMakePair(2, QStringLiteral("Bass")),
        qMakePair(3, QStringLiteral("Drums")),
    };
    s.distinctChannels = {0, 1, 9};
    s.approxDurationMs = 4200; // 4.2 s
    return s;
}

// Found by identity (the button group's id) or by the dialog's own
// translated text - never by English words inside a shown text, which fails
// as soon as a language is installed (Phase 54, the pseudo-language run).
QRadioButton *findRadio(PasteSpecialDialog *dlg, PasteAssignment assignment) {
    auto *group = dlg->findChild<QButtonGroup *>();
    return group ? qobject_cast<QRadioButton *>(group->button(static_cast<int>(assignment)))
                 : nullptr;
}

QCheckBox *findCheck(PasteSpecialDialog *dlg, const char *sourceText) {
    const QString shown = PasteSpecialDialog::tr(sourceText);
    const auto boxes = dlg->findChildren<QCheckBox *>();
    for (QCheckBox *c : boxes) {
        if (c->text() == shown) return c;
    }
    return nullptr;
}

const char *const kDontAskAgain = "Don't ask again \u2014 use this for the rest of the session";
const char *const kMakeDefault = "Make this the new default (persists across launches)";

} // namespace

class TestPasteSpecialDialog : public QObject {
    Q_OBJECT

private slots:

    // -----------------------------------------------------------------
    void defaultAssignment_NewTracks_setsFirstRadio() {
        PasteSpecialDialog dlg(makeSummary(),
                               PasteAssignment::NewTracksPerSource);
        QCOMPARE(dlg.chosenAssignment(), PasteAssignment::NewTracksPerSource);

        QRadioButton *r = findRadio(&dlg, PasteAssignment::NewTracksPerSource);
        QVERIFY(r);
        QVERIFY(r->isChecked());
    }

    // -----------------------------------------------------------------
    void defaultAssignment_PreserveMapping_setsSecondRadio() {
        PasteSpecialDialog dlg(makeSummary(),
                               PasteAssignment::PreserveSourceMapping);
        QCOMPARE(dlg.chosenAssignment(), PasteAssignment::PreserveSourceMapping);

        QRadioButton *r = findRadio(&dlg, PasteAssignment::PreserveSourceMapping);
        QVERIFY(r);
        QVERIFY(r->isChecked());
    }

    // -----------------------------------------------------------------
    void defaultAssignment_CurrentTarget_setsLegacyRadio() {
        PasteSpecialDialog dlg(makeSummary(),
                               PasteAssignment::CurrentEditTarget);
        QCOMPARE(dlg.chosenAssignment(), PasteAssignment::CurrentEditTarget);

        QRadioButton *r = findRadio(&dlg, PasteAssignment::CurrentEditTarget);
        QVERIFY(r);
        QVERIFY(r->isChecked());
    }

    // -----------------------------------------------------------------
    void chosenAssignment_followsRadioToggle() {
        PasteSpecialDialog dlg(makeSummary(),
                               PasteAssignment::NewTracksPerSource);

        QRadioButton *preserve = findRadio(&dlg, PasteAssignment::PreserveSourceMapping);
        QVERIFY(preserve);
        preserve->setChecked(true);
        QCOMPARE(dlg.chosenAssignment(), PasteAssignment::PreserveSourceMapping);

        QRadioButton *legacy = findRadio(&dlg, PasteAssignment::CurrentEditTarget);
        QVERIFY(legacy);
        legacy->setChecked(true);
        QCOMPARE(dlg.chosenAssignment(), PasteAssignment::CurrentEditTarget);

        QRadioButton *neu = findRadio(&dlg, PasteAssignment::NewTracksPerSource);
        QVERIFY(neu);
        neu->setChecked(true);
        QCOMPARE(dlg.chosenAssignment(), PasteAssignment::NewTracksPerSource);
    }

    // -----------------------------------------------------------------
    void makeDefault_disabledUntilDontAskChecked() {
        PasteSpecialDialog dlg(makeSummary(),
                               PasteAssignment::NewTracksPerSource);

        QCheckBox *dontAsk = findCheck(&dlg, kDontAskAgain);
        QCheckBox *makeDef = findCheck(&dlg, kMakeDefault);
        QVERIFY(dontAsk);
        QVERIFY(makeDef);

        // Pristine: makeDefault disabled, both report false.
        QVERIFY(!makeDef->isEnabled());
        QVERIFY(!dlg.dontAskAgainThisSession());
        QVERIFY(!dlg.makeThisTheNewDefault());

        // Check "Don't ask again" -> makeDefault becomes interactive.
        dontAsk->setChecked(true);
        QVERIFY(makeDef->isEnabled());
        QVERIFY(dlg.dontAskAgainThisSession());
        // Still unchecked until the user opts in.
        QVERIFY(!dlg.makeThisTheNewDefault());

        makeDef->setChecked(true);
        QVERIFY(dlg.makeThisTheNewDefault());
    }

    // -----------------------------------------------------------------
    void makeDefault_clearsWhenDontAskUnchecked() {
        PasteSpecialDialog dlg(makeSummary(),
                               PasteAssignment::NewTracksPerSource);

        QCheckBox *dontAsk = findCheck(&dlg, kDontAskAgain);
        QCheckBox *makeDef = findCheck(&dlg, kMakeDefault);
        QVERIFY(dontAsk && makeDef);

        dontAsk->setChecked(true);
        makeDef->setChecked(true);
        QVERIFY(dlg.makeThisTheNewDefault());

        // Unchecking "Don't ask again" must auto-clear "Make default" so
        // we never persist a value the user didn't intend to lock in.
        dontAsk->setChecked(false);
        QVERIFY(!makeDef->isEnabled());
        QVERIFY(!makeDef->isChecked());
        QVERIFY(!dlg.makeThisTheNewDefault());
        QVERIFY(!dlg.dontAskAgainThisSession());
    }

    // -----------------------------------------------------------------
    void summaryLabel_containsCounts() {
        PasteSpecialDialog dlg(makeSummary(),
                               PasteAssignment::NewTracksPerSource);

        // The italic summary label is the only QLabel placed at the top
        // of the layout. Find it and confirm the formatter pulled the
        // numbers + names through.
        const auto labels = dlg.findChildren<QLabel *>();
        bool foundSummary = false;
        for (QLabel *l : labels) {
            const QString t = l->text();
            if (t.contains(QStringLiteral("247")) &&
                t.contains(QStringLiteral("Lead")) &&
                t.contains(QStringLiteral("Bass")) &&
                t.contains(QStringLiteral("Drums"))) {
                foundSummary = true;
                break;
            }
        }
        QVERIFY2(foundSummary,
                 "PasteSpecialDialog summary label did not surface event "
                 "count + source track names");
    }

    // -----------------------------------------------------------------
    void emptySummary_doesNotCrash() {
        PasteClipboardSummary empty;
        PasteSpecialDialog dlg(empty, PasteAssignment::NewTracksPerSource);
        QCOMPARE(dlg.chosenAssignment(), PasteAssignment::NewTracksPerSource);
        QVERIFY(!dlg.dontAskAgainThisSession());
        QVERIFY(!dlg.makeThisTheNewDefault());
    }
};

QTEST_MAIN(TestPasteSpecialDialog)
#include "test_paste_special_dialog.moc"
