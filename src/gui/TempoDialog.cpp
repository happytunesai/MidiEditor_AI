#include "TempoDialog.h"
#include "Appearance.h"
#include "TempoCurve.h"

#include <QGridLayout>
#include <QLabel>
#include <QIcon>
#include <QPushButton>
#include <QMap>

#include <cmath>

#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../protocol/Protocol.h"
#include "../midi/MidiChannel.h"

TempoDialog::TempoDialog(MidiFile *file, int startTick, int endTick, QWidget *parent) : QDialog(parent) {
    _startTick = startTick;
    _endTick = endTick;
    _file = file;

    setMinimumWidth(550);
    setMaximumHeight(450);
    setWindowTitle(tr("Edit Tempo"));
    // Note: setWindowIcon doesn't use QAction, so we keep the direct approach
    setWindowIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/icon.png"));
    QGridLayout *layout = new QGridLayout(this);

    QLabel *icon = new QLabel();
    QPixmap iconPixmap = Appearance::adjustIconForDarkMode(QPixmap(":/run_environment/graphics/midieditor.png"), "midieditor");
    icon->setPixmap(iconPixmap.scaledToWidth(80, Qt::SmoothTransformation));
    icon->setFixedSize(80, 80);
    layout->addWidget(icon, 0, 0, 3, 1);

    QLabel *title = new QLabel(tr("<h3>Edit Tempo</h3>"), this);
    layout->addWidget(title, 0, 1, 1, 2);
    if (Appearance::shouldUseDarkMode()) {
        title->setStyleSheet("color: white");
    } else {
        title->setStyleSheet("color: black");
    }

    // Use smooth transition
    _smoothTransition = new QCheckBox(tr("Smooth Transition"));
    layout->addWidget(_smoothTransition, 1, 1, 1, 2);

    QLabel *tip = new QLabel("<html>"
        "<body>"
        "<p>"
        "<b>Tip</b>: Select time range to enter smooth transitions"
        "</p>"
        "</body>"
        "</html>");
    layout->addWidget(tip, 2, 1, 1, 2);
    if (Appearance::shouldUseDarkMode()) {
        tip->setStyleSheet("color: white; background-color: #404040; padding: 5px");
    } else {
        tip->setStyleSheet("color: black; background-color: white; padding: 5px");
    }

    // identify tempo at start tick
    QMultiMap<int, MidiEvent *> *events = file->tempoEvents();
    QMultiMap<int, MidiEvent *>::iterator it = events->begin();
    int tick = -1;
    MidiEvent *ev = 0;
    while (it != events->end()) {
        if (it.key() <= _startTick && (tick < 0 || tick < it.key())) {
            tick = it.key();
            ev = it.value();
        }
        it++;
    }

    int beats = 120;
    if (ev != 0 && dynamic_cast<TempoChangeEvent *>(ev) != 0) {
        beats = dynamic_cast<TempoChangeEvent *>(ev)->beatsPerQuarter();
    }
    // Beats
    QLabel *beatsLabel = new QLabel(tr("Beats (Quarters) per Minute:"));
    layout->addWidget(beatsLabel, 3, 1, 1, 2);
    QLabel *beginLabel = new QLabel(tr("Starting From:"));
    layout->addWidget(beginLabel, 4, 1, 1, 1);
    _startBeats = new QSpinBox();
    _startBeats->setMinimum(1);
    _startBeats->setMaximum(500);
    _startBeats->setValue(beats);
    layout->addWidget(_startBeats, 4, 2, 1, 1);

    QLabel *endLabel = new QLabel(tr("New Tempo:"));
    layout->addWidget(endLabel, 5, 1, 1, 1);
    _endBeats = new QSpinBox();
    _endBeats->setMinimum(1);
    _endBeats->setMaximum(500);
    _endBeats->setValue(beats);
    layout->addWidget(_endBeats, 5, 2, 1, 1);

    // Curve shape for the smooth transition. The curve only shifts WHERE the
    // per-BPM steps land in time - the number of tempo events stays the same.
    QLabel *curveLabel = new QLabel(tr("Curve:"));
    layout->addWidget(curveLabel, 6, 1, 1, 1);
    _curveCombo = new QComboBox();
    _curveCombo->addItem(tr("Linear"));
    _curveCombo->addItem(tr("Ease-in (gentle start)"));
    _curveCombo->addItem(tr("Ease-out (gentle end)"));
    _curveCombo->addItem(tr("S-curve (gentle start and end)"));
    _curveCombo->setCurrentIndex(0);
    _curveCombo->setToolTip(
        "How the tempo moves from the starting value to the new one:\n"
        "Linear - even change across the whole range.\n"
        "Ease-in - barely changes at first, then speeds up (natural accelerando).\n"
        "Ease-out - changes quickly at first, then settles into the target.\n"
        "S-curve - gentle at both ends.");
    layout->addWidget(_curveCombo, 6, 2, 1, 1);

    if (_endTick > -1) {
        _smoothTransition->setCheckable(true);
        _smoothTransition->setChecked(true);
        connect(_smoothTransition, SIGNAL(toggled(bool)),
                _startBeats, SLOT(setEnabled(bool)));
        connect(_smoothTransition, SIGNAL(toggled(bool)),
                beginLabel, SLOT(setEnabled(bool)));
        connect(_smoothTransition, SIGNAL(toggled(bool)),
                _curveCombo, SLOT(setEnabled(bool)));
        connect(_smoothTransition, SIGNAL(toggled(bool)),
                curveLabel, SLOT(setEnabled(bool)));
    } else {
        _smoothTransition->setChecked(false);
        _smoothTransition->setCheckable(false);
        _smoothTransition->setEnabled(false);
        _startBeats->setEnabled(false);
        beginLabel->setEnabled(false);
        _curveCombo->setEnabled(false);
        curveLabel->setEnabled(false);
    }

    QFrame *f = new QFrame(this);
    f->setFrameStyle(QFrame::HLine | QFrame::Sunken);
    layout->addWidget(f, 9, 0, 1, 3);

    // Accept / Break button
    QPushButton *breakButton = new QPushButton(tr("Cancel"));
    connect(breakButton, SIGNAL(clicked()), this, SLOT(hide()));
    QPushButton *acceptButton = new QPushButton(tr("Accept"));
    connect(acceptButton, SIGNAL(clicked()), this, SLOT(accept()));

    layout->addWidget(acceptButton, 10, 1, 1, 1);
    layout->addWidget(breakButton, 10, 2, 1, 1);
}

void TempoDialog::accept() {
    MidiTrack *generalTrack = _file->track(0);
    _file->protocol()->startNewAction(UiText::translate("TempoDialog", "Edit Tempo"));

    MidiChannel *tempoChannel = _file->channel(17);
    // Bulk pattern: one channel snapshot, unprotocolled mutations, one commit.
    // The old per-event protocolling cloned the whole tempo map per call.
    ProtocolEntry *snap = tempoChannel->copy();

    // Delete all events in range
    QList<MidiEvent *> toRemove;
    QMultiMap<int, MidiEvent *> *events = _file->tempoEvents();
    QMultiMap<int, MidiEvent *>::iterator it = events->begin();
    int fromTick = _startTick;
    int toTick = _startTick;
    if (_endTick > -1) {
        toTick = _endTick;
    }
    while (it != events->end()) {
        if (it.key() >= fromTick && it.key() <= toTick) {
            toRemove.append(it.value());
        }
        it++;
    }
    foreach(MidiEvent *ev, toRemove) {
        tempoChannel->removeEvent(ev, false);
    }

    if (_smoothTransition->isChecked()) {
        // One event per integer-BPM step, not one every 5 ticks: BPM is
        // integral, so denser spacing only produces thousands of duplicate
        // events (a 25-BPM ramp over 8 measures used to emit ~3000 events,
        // making every later tick<->ms conversion crawl). The step/tick math
        // (including the curve shapes) lives in TempoCurve so it can be
        // unit-tested without a widget - see test_tempo_curve.
        const TempoCurveShape shape = static_cast<TempoCurveShape>(
            _curveCombo ? _curveCombo->currentIndex() : 0);
        const QList<TempoCurveStep> steps = TempoCurve::build(
            _startBeats->value(), _endBeats->value(), _startTick, _endTick,
            shape);
        for (const TempoCurveStep &s : steps) {
            tempoChannel->insertEvent(
                new TempoChangeEvent(17, 60000000 / s.bpm, generalTrack),
                s.tick, false);
        }
    } else {
        int beats = _endBeats->value();
        tempoChannel->insertEvent(
            new TempoChangeEvent(17, 60000000 / beats, generalTrack),
            _startTick, false);
    }
    tempoChannel->protocol(snap, tempoChannel);
    // Tempo changes alter the file's total length in ms - recompute so the
    // timeline extends/shrinks immediately (also emits recalcWidgetSize).
    _file->calcMaxTime();
    hide();

    _file->protocol()->endAction();
}
