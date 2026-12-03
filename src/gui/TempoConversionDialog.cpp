/*
 * MidiEditor AI
 *
 * TempoConversionDialog — Phase 33 implementation.
 */

#include "TempoConversionDialog.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QStandardItemModel>
#include <QTimer>
#include <QVBoxLayout>

#include "../MidiEvent/TempoChangeEvent.h"
#include "../midi/MidiFile.h"

namespace {

double detectSourceBpm(MidiFile *file) {
    if (!file) {
        return 120.0;
    }
    QMultiMap<int, MidiEvent *> *events = file->tempoEvents();
    if (!events || events->isEmpty()) {
        return 120.0;
    }
    int bestTick = -1;
    double bpm = 120.0;
    for (auto it = events->begin(); it != events->end(); ++it) {
        if (it.key() < 0) {
            continue;
        }
        if (bestTick < 0 || it.key() < bestTick) {
            if (auto *tc = dynamic_cast<TempoChangeEvent *>(it.value())) {
                bestTick = it.key();
                // the exact stored tempo, not the truncated whole-number BPM
                // (666667 us is 89.99996 and shows as 90.00, not 89)
                const int us = tc->microsPerQuarter();
                bpm = us > 0 ? 60000000.0 / us : double(tc->beatsPerQuarter());
            }
        }
    }
    return bpm;
}

} // namespace

TempoConversionDialog::TempoConversionDialog(MidiFile *file,
                                             const TempoConversionScopeHint &hint,
                                             QWidget *parent)
    : QDialog(parent), _file(file), _hint(hint) {
    setWindowTitle(tr("Convert Tempo (Preserve Duration)"));
    setMinimumWidth(520);
    buildUi();

    const double detected = detectSourceBpm(file);
    _sourceBpm->setValue(detected);
    _targetBpm->setValue(detected);

    // Pre-set scope from hint.
    int idx = 0;
    switch (_hint.scope) {
    case TempoConversionScope::WholeProject:    idx = 0; break;
    case TempoConversionScope::SelectedTracks:  idx = 1; break;
    case TempoConversionScope::SelectedChannels: idx = 2; break;
    case TempoConversionScope::SelectedEvents:  idx = 3; break;
    }
    _scopeCombo->setCurrentIndex(idx);

    _previewTimer = new QTimer(this);
    _previewTimer->setSingleShot(true);
    _previewTimer->setInterval(100);
    connect(_previewTimer, &QTimer::timeout, this, &TempoConversionDialog::runPreviewNow);

    connect(_sourceBpm, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, &TempoConversionDialog::schedulePreview);
    connect(_targetBpm, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, &TempoConversionDialog::schedulePreview);
    connect(_scopeCombo, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TempoConversionDialog::updateModeAvailability);
    connect(_scopeCombo, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TempoConversionDialog::schedulePreview);
    connect(_modeReplaceFixed, &QRadioButton::toggled,
            this, &TempoConversionDialog::schedulePreview);
    connect(_modeScaleMap, &QRadioButton::toggled,
            this, &TempoConversionDialog::schedulePreview);
    connect(_modeEventsOnly, &QRadioButton::toggled,
            this, &TempoConversionDialog::schedulePreview);

    updateModeAvailability();
    runPreviewNow();
}

void TempoConversionDialog::updateModeAvailability() {
    // The tempo map is shared by the whole file: replacing it or rescaling it
    // from a partial scope would retime every event outside the scope too, so
    // a partial scope only offers "Scale events only".
    const bool partialScope = _scopeCombo->currentIndex() != 0;

    if (partialScope) {
        if (!_modeEventsOnly->isChecked()) {
            _parkedWholeProjectMode = _modeScaleMap->isChecked() ? 1 : 0;
            _modeEventsOnly->setChecked(true);
        }
        _modeReplaceFixed->setEnabled(false);
        _modeScaleMap->setEnabled(false);
        _modeScopeHint->show();
    } else {
        _modeReplaceFixed->setEnabled(true);
        _modeScaleMap->setEnabled(true);
        if (_parkedWholeProjectMode >= 0) {
            if (_parkedWholeProjectMode == 1) {
                _modeScaleMap->setChecked(true);
            } else {
                _modeReplaceFixed->setChecked(true);
            }
            _parkedWholeProjectMode = -1;
        }
        _modeScopeHint->hide();
    }

    const QString reason = partialScope ? _modeScopeHint->text() : QString();
    _modeReplaceFixed->setToolTip(reason);
    _modeScaleMap->setToolTip(reason);
}

void TempoConversionDialog::buildUi() {
    auto *root = new QVBoxLayout(this);

    // BPM row
    auto *form = new QFormLayout();
    _sourceBpm = new QDoubleSpinBox(this);
    _sourceBpm->setRange(1.0, 999.0);
    _sourceBpm->setDecimals(2);
    _sourceBpm->setSingleStep(1.0);
    form->addRow(tr("Source BPM (detected):"), _sourceBpm);

    _targetBpm = new QDoubleSpinBox(this);
    _targetBpm->setRange(1.0, 999.0);
    _targetBpm->setDecimals(2);
    _targetBpm->setSingleStep(1.0);
    form->addRow(tr("Target BPM:"), _targetBpm);

    _scopeCombo = new QComboBox(this);
    _scopeCombo->addItem(tr("Whole project"));
    _scopeCombo->addItem(tr("Selected tracks"));
    _scopeCombo->addItem(tr("Selected channels"));
    _scopeCombo->addItem(tr("Selected events"));

    // The scope ids come from the launching context menu only. Offering a scope
    // whose id set is empty let the user run a conversion that matched nothing
    // and still closed as success, so those entries are greyed out instead.
    if (auto *scopeModel = qobject_cast<QStandardItemModel *>(_scopeCombo->model())) {
        const bool available[4] = { true,
                                    !_hint.trackIds.isEmpty(),
                                    !_hint.channelIds.isEmpty(),
                                    !_hint.selectedEventPtrs.isEmpty() };
        for (int i = 1; i < 4; ++i) {
            if (available[i]) continue;
            if (QStandardItem *item = scopeModel->item(i)) {
                item->setFlags(item->flags() & ~(Qt::ItemIsEnabled | Qt::ItemIsSelectable));
                item->setToolTip(tr("Open this dialog from a track, channel or "
                                    "selection context menu to use this scope."));
            }
        }
    }
    form->addRow(tr("Apply to:"), _scopeCombo);
    root->addLayout(form);

    // Hint summary (shows what was pre-filled from the launching context menu).
    QString hintText;
    if (!_hint.trackIds.isEmpty()) {
        QStringList ids;
        for (int t : _hint.trackIds) ids << QString::number(t);
        hintText = tr("Pre-filled tracks: %1").arg(ids.join(QStringLiteral(", ")));
    } else if (!_hint.channelIds.isEmpty()) {
        QStringList ids;
        for (int c : _hint.channelIds) ids << QString::number(c);
        hintText = tr("Pre-filled channels: %1").arg(ids.join(QStringLiteral(", ")));
    } else if (!_hint.selectedEventPtrs.isEmpty()) {
        hintText = tr("Pre-filled with %1 selected event(s).").arg(_hint.selectedEventPtrs.size());
    }
    if (!hintText.isEmpty()) {
        auto *hintLabel = new QLabel(hintText, this);
        hintLabel->setStyleSheet(QStringLiteral("QLabel { color: #4a90e2; font-style: italic; }"));
        root->addWidget(hintLabel);
    }

    // Tempo-map mode group
    auto *modeBox = new QGroupBox(tr("Tempo map handling"), this);
    auto *modeLayout = new QVBoxLayout(modeBox);
    _modeReplaceFixed = new QRadioButton(tr("Replace with single fixed tempo at tick 0"), modeBox);
    _modeReplaceFixed->setChecked(true);
    _modeScaleMap = new QRadioButton(tr("Scale existing tempo map (preserve curves)"), modeBox);
    _modeEventsOnly = new QRadioButton(tr("Scale events only (leave tempo map untouched)"), modeBox);
    auto *modeGroup = new QButtonGroup(this);
    modeGroup->addButton(_modeReplaceFixed);
    modeGroup->addButton(_modeScaleMap);
    modeGroup->addButton(_modeEventsOnly);
    modeLayout->addWidget(_modeReplaceFixed);
    modeLayout->addWidget(_modeScaleMap);
    modeLayout->addWidget(_modeEventsOnly);

    // Shown while a partial scope is selected, when the first two modes are
    // greyed out. Same sentence the AI tool answers with.
    _modeScopeHint = new QLabel(
        tr("The tempo map is shared, so changing it from a partial scope would retime "
           "everything outside the scope."),
        modeBox);
    _modeScopeHint->setWordWrap(true);
    _modeScopeHint->setStyleSheet(QStringLiteral("QLabel { color: gray; font-size: 10px; }"));
    _modeScopeHint->hide();
    modeLayout->addWidget(_modeScopeHint);
    root->addWidget(modeBox);

    // Preview
    _previewLabel = new QLabel(tr("(preview)"), this);
    _previewLabel->setWordWrap(true);
    _previewLabel->setStyleSheet(QStringLiteral(
        "QLabel { padding: 6px; background-color: rgba(0,0,0,40); border-radius: 4px; }"));
    root->addWidget(_previewLabel);

    _warningLabel = new QLabel(QString(), this);
    _warningLabel->setWordWrap(true);
    _warningLabel->setStyleSheet(QStringLiteral("QLabel { color: #c97a00; }"));
    _warningLabel->hide();
    root->addWidget(_warningLabel);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Convert"));
    connect(buttons, &QDialogButtonBox::accepted, this, &TempoConversionDialog::onAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    root->addWidget(buttons);
}

TempoConversionOptions TempoConversionDialog::currentOptions() const {
    TempoConversionOptions opts;
    opts.sourceBpm = _sourceBpm->value();
    opts.targetBpm = _targetBpm->value();
    switch (_scopeCombo->currentIndex()) {
    case 0: opts.scope = TempoConversionScope::WholeProject; break;
    case 1: opts.scope = TempoConversionScope::SelectedTracks; break;
    case 2: opts.scope = TempoConversionScope::SelectedChannels; break;
    case 3: opts.scope = TempoConversionScope::SelectedEvents; break;
    default: opts.scope = TempoConversionScope::WholeProject; break;
    }
    if (_modeReplaceFixed->isChecked()) {
        opts.tempoMode = TempoConversionTempoMode::ReplaceFixed;
    } else if (_modeScaleMap->isChecked()) {
        opts.tempoMode = TempoConversionTempoMode::ScaleTempoMap;
    } else {
        opts.tempoMode = TempoConversionTempoMode::EventsOnly;
    }
    opts.trackIds = _hint.trackIds;
    opts.channelIds = _hint.channelIds;
    opts.selectedEventPtrs = _hint.selectedEventPtrs;
    opts.includeTempo = true;
    opts.includeTimeSig = true;
    opts.includeMeta = true;
    return opts;
}

QString TempoConversionDialog::formatDuration(qint64 ms) {
    if (ms < 0) ms = 0;
    const qint64 totalSec = ms / 1000;
    const qint64 minutes = totalSec / 60;
    const qint64 seconds = totalSec % 60;
    return QStringLiteral("%1:%2").arg(minutes).arg(seconds, 2, 10, QLatin1Char('0'));
}

void TempoConversionDialog::schedulePreview() {
    if (_previewTimer) {
        _previewTimer->start();
    }
}

void TempoConversionDialog::runPreviewNow() {
    const TempoConversionOptions opts = currentOptions();
    const TempoConversionResult r = TempoConversionService::preview(_file, opts);
    if (!r.ok) {
        _previewLabel->setText(tr("Error: %1").arg(r.error.display()));
        _warningLabel->hide();
        return;
    }
    QString text = tr("Scale: %1\xC3\x97 \xE2\x80\x94 %2 events affected"
                      "\nDuration: %3 \xE2\x86\x92 %4")
                       .arg(r.scaleFactor, 0, 'f', 4)
                       .arg(r.affectedEvents)
                       .arg(formatDuration(r.oldDurationMs))
                       .arg(formatDuration(r.newDurationMs));
    if (r.tempoEventsRemoved > 0 || r.tempoEventsInserted > 0) {
        text += tr("\nTempo events: \xE2\x88\x92%1 / +%2")
                    .arg(r.tempoEventsRemoved)
                    .arg(r.tempoEventsInserted);
    }
    _previewLabel->setText(text);
    if (!r.warning.isEmpty()) {
        _warningLabel->setText(r.warning.display());
        _warningLabel->show();
    } else {
        _warningLabel->hide();
    }
}

void TempoConversionDialog::onAccept() {
    const TempoConversionOptions opts = currentOptions();
    const TempoConversionResult r = TempoConversionService::convert(_file, opts);
    if (!r.ok) {
        _previewLabel->setText(tr("Error: %1").arg(r.error.display()));
        return;
    }
    accept();
}
