/*
 * MidiEditor
 * Copyright (C) 2010  Markus Schwenk
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "MidiSettingsWidget.h"
#include "../AppPaths.h"
#include "Appearance.h"
#include "C64Mode.h"
#include "../ai/FfxivVoiceAnalyzer.h"

#include "../Terminal.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiInput.h"
#include "../midi/MidiOutput.h"
#include "../midi/Metronome.h"
#include "../tool/EventTool.h"
#include <QCheckBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidgetItem>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QTextEdit>

#ifdef FLUIDSYNTH_SUPPORT
#include <QComboBox>
#include <QFileDialog>
#include <QButtonGroup>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QRadioButton>
#include <QSlider>
#include <QVBoxLayout>
#include "../midi/FluidSynthEngine.h"
#include "../midi/MidiOutput.h"
#include "../midi/SidAudioPlayer.h"
#include "C64SoundFontHelper.h"
#include "DownloadSoundFontDialog.h"
#include "FfxivSoundFontHelper.h"
#include "FfxivEqualizerDialog.h"
#include "MainWindow.h"
#endif

AdditionalMidiSettingsWidget::AdditionalMidiSettingsWidget(QSettings *settings, QWidget *parent)
    : SettingsWidget(tr("Additional Midi Settings"), parent) {
    _settings = settings;

    QGridLayout *layout = new QGridLayout(this);
    setLayout(layout);

    layout->addWidget(new QLabel(tr("Default ticks per quarter note:"), this), 0, 0, 1, 2);
    _tpqBox = new QSpinBox(this);
    _tpqBox->setMinimum(1);
    _tpqBox->setMaximum(1024);
    _tpqBox->setValue(MidiFile::defaultTimePerQuarter);
    connect(_tpqBox, SIGNAL(valueChanged(int)), this, SLOT(setDefaultTimePerQuarter(int)));
    layout->addWidget(_tpqBox, 0, 2, 1, 4);

    _tpqInfoBox = createInfoBox(tr("Note: There aren't many reasons to change this. MIDI files have a resolution for how many ticks can fit in a quarter note. Higher values = more detail. Lower values may be required for compatibility. Only affects new files."));
    layout->addWidget(_tpqInfoBox, 1, 0, 1, 6);

    layout->addWidget(separator(), 2, 0, 1, 6);

    _alternativePlayerModeBox = new QCheckBox(tr("Manually stop notes"), this);
    _alternativePlayerModeBox->setChecked(MidiOutput::isAlternativePlayer);

    connect(_alternativePlayerModeBox, SIGNAL(toggled(bool)), this, SLOT(manualModeToggled(bool)));
    layout->addWidget(_alternativePlayerModeBox, 3, 0, 1, 6);

    _playerModeInfoBox = createInfoBox(tr("Note: the above option should not be enabled in general. It is only required if the stop button does not stop playback as expected (e.g. when some notes are not stopped correctly)."));
    layout->addWidget(_playerModeInfoBox, 4, 0, 1, 6);

    layout->addWidget(separator(), 5, 0, 1, 6);

    _smoothScrollBox = new QCheckBox(tr("Smooth playback scrolling"), this);
    _smoothScrollBox->setChecked(Appearance::smoothPlaybackScrolling());
    connect(_smoothScrollBox, &QCheckBox::toggled, this, [](bool checked) {
        Appearance::setSmoothPlaybackScrolling(checked);
    });
    layout->addWidget(_smoothScrollBox, 6, 0, 1, 6);

    layout->addWidget(separator(), 7, 0, 1, 6);

    // Snap behaviour for the Magnet tool (applies to drawing, moving and
    // resizing notes — all go through EventTool::rasteredX).
    QCheckBox *modernSnapBox = new QCheckBox(tr("Modern grid snap (snap to the nearest grid line)"), this);
    modernSnapBox->setChecked(EventTool::modernSnap());
    connect(modernSnapBox, &QCheckBox::toggled, this, [this](bool checked) {
        EventTool::setModernSnap(checked);
        _settings->setValue("snap_modern", checked);
    });
    layout->addWidget(modernSnapBox, 8, 0, 1, 6);

    QWidget *snapInfoBox = createInfoBox(tr("With Magnet on: Modern snaps notes hard to the nearest grid line (like a DAW) — including when drawing new notes. Turn off for Legacy behaviour (magnetic pull only near a grid line)."));
    layout->addWidget(snapInfoBox, 9, 0, 1, 6);

    layout->addWidget(separator(), 10, 0, 1, 6);

    layout->addWidget(new QLabel(tr("Metronome loudness:"), this), 11, 0, 1, 2);
    _metronomeLoudnessBox = new QSpinBox(this);
    _metronomeLoudnessBox->setMinimum(10);
    _metronomeLoudnessBox->setMaximum(100);
    _metronomeLoudnessBox->setValue(Metronome::loudness());
    connect(_metronomeLoudnessBox, SIGNAL(valueChanged(int)), this, SLOT(setMetronomeLoudness(int)));
    layout->addWidget(_metronomeLoudnessBox, 11, 2, 1, 4);

    layout->addWidget(separator(), 12, 0, 1, 6);

    layout->addWidget(new QLabel(tr("Start command:"), this), 13, 0, 1, 2);
    startCmd = new QLineEdit(this);
    layout->addWidget(startCmd, 13, 2, 1, 4);

    _startCmdInfoBox = createInfoBox(tr("The start command can be used to start additional software components (e.g. Midi synthesizers) each time, MidiEditor is started. You can see the output of the started software / script in the field below."));
    layout->addWidget(_startCmdInfoBox, 14, 0, 1, 6);

    layout->addWidget(Terminal::terminal()->console(), 15, 0, 1, 6);

    startCmd->setText(_settings->value("start_cmd", "").toString());
    layout->setRowStretch(3, 1);
}

AdditionalMidiSettingsWidget::~AdditionalMidiSettingsWidget() {
    // The console is the Terminal singleton's widget and only borrowed by this
    // page (layout->addWidget() re-parented it to us). The Settings dialog is
    // deleted on close since v2.4.0, which took the console down with it and
    // left Terminal::console() - and therefore the NEXT Settings dialog -
    // holding a freed widget: access violation in QWidget::setParent on the
    // second "Settings" click. Detach it before our children are destroyed so
    // it survives, log text included.
    Terminal *terminal = Terminal::terminal();
    if (!terminal) return;
    QTextEdit *console = terminal->console();
    if (console && console->parentWidget() == this) {
        // No explicit hide() here: Qt keeps an explicitly hidden state across
        // re-parenting, so the console would never show again in the next
        // dialog (review R231-05). setParent(nullptr) alone makes it an
        // implicitly hidden top-level that the next page's layout shows.
        console->setParent(nullptr);
    }
}

void AdditionalMidiSettingsWidget::manualModeToggled(bool enable) {
    MidiOutput::isAlternativePlayer = enable;
}

void AdditionalMidiSettingsWidget::setDefaultTimePerQuarter(int value) {
    MidiFile::defaultTimePerQuarter = value;
}

void AdditionalMidiSettingsWidget::setMetronomeLoudness(int value) {
    Metronome::setLoudness(value);
}

void AdditionalMidiSettingsWidget::refreshColors() {
    // Update info box colors to match current theme
    if (_tpqInfoBox) {
        QLabel *label = qobject_cast<QLabel *>(_tpqInfoBox);
        if (label) {
            QColor bgColor = Appearance::infoBoxBackgroundColor();
            QColor textColor = Appearance::infoBoxTextColor();
            QString styleSheet = QString("color: rgb(%1, %2, %3); background-color: rgb(%4, %5, %6); padding: 5px")
                    .arg(textColor.red()).arg(textColor.green()).arg(textColor.blue())
                    .arg(bgColor.red()).arg(bgColor.green()).arg(bgColor.blue());
            label->setStyleSheet(styleSheet);
        }
    }

    if (_startCmdInfoBox) {
        QLabel *label = qobject_cast<QLabel *>(_startCmdInfoBox);
        if (label) {
            QColor bgColor = Appearance::infoBoxBackgroundColor();
            QColor textColor = Appearance::infoBoxTextColor();
            QString styleSheet = QString("color: rgb(%1, %2, %3); background-color: rgb(%4, %5, %6); padding: 5px")
                    .arg(textColor.red()).arg(textColor.green()).arg(textColor.blue())
                    .arg(bgColor.red()).arg(bgColor.green()).arg(bgColor.blue());
            label->setStyleSheet(styleSheet);
        }
    }

    if (_playerModeInfoBox) {
        QLabel *label = qobject_cast<QLabel *>(_playerModeInfoBox);
        if (label) {
            QColor bgColor = Appearance::infoBoxBackgroundColor();
            QColor textColor = Appearance::infoBoxTextColor();
            QString styleSheet = QString("color: rgb(%1, %2, %3); background-color: rgb(%4, %5, %6); padding: 5px")
                    .arg(textColor.red()).arg(textColor.green()).arg(textColor.blue())
                    .arg(bgColor.red()).arg(bgColor.green()).arg(bgColor.blue());
            label->setStyleSheet(styleSheet);
        }
    }

    update();
}

bool AdditionalMidiSettingsWidget::accept() {
    // Write unconditionally: skipping the empty string left a configured start
    // command stored forever, so clearing the field could never disable it.
    _settings->setValue("start_cmd", startCmd->text());
    return true;
}

MidiSettingsWidget::MidiSettingsWidget(QWidget *parent)
    : SettingsWidget(tr("Midi I/O"), parent) {
    QGridLayout *layout = new QGridLayout(this);
    setLayout(layout);

    _playerModeInfoBox = createInfoBox(tr("Choose the Midi ports on your machine to which MidiEditor connects in order to play and record Midi data."));
    layout->addWidget(_playerModeInfoBox, 0, 0, 1, 6);

    // output
    layout->addWidget(new QLabel(tr("Midi output: "), this), 1, 0, 1, 2);
    _outList = new QListWidget(this);
    connect(_outList, SIGNAL(itemChanged(QListWidgetItem*)), this,
            SLOT(outputChanged(QListWidgetItem*)));

    layout->addWidget(_outList, 2, 0, 1, 3);
    QPushButton *reloadOutputList = new QPushButton();
    reloadOutputList->setToolTip(tr("Refresh port list"));
    reloadOutputList->setFlat(true);
    reloadOutputList->setIcon(QIcon(":/run_environment/graphics/tool/refresh.png"));
    reloadOutputList->setFixedSize(30, 30);
    layout->addWidget(reloadOutputList, 1, 2, 1, 1);
    connect(reloadOutputList, SIGNAL(clicked()), this,
            SLOT(reloadOutputPorts()));
    reloadOutputPorts();

    // input
    layout->addWidget(new QLabel(tr("Midi input: "), this), 1, 3, 1, 2);
    _inList = new QListWidget(this);
    connect(_inList, SIGNAL(itemChanged(QListWidgetItem*)), this,
            SLOT(inputChanged(QListWidgetItem*)));

    layout->addWidget(_inList, 2, 3, 1, 3);
    QPushButton *reloadInputList = new QPushButton();
    reloadInputList->setFlat(true);
    layout->addWidget(reloadInputList, 1, 5, 1, 1);
    reloadInputList->setToolTip(tr("Refresh port list"));
    reloadInputList->setIcon(QIcon(":/run_environment/graphics/tool/refresh.png"));
    reloadInputList->setFixedSize(30, 30);
    connect(reloadInputList, SIGNAL(clicked()), this,
            SLOT(reloadInputPorts()));
    reloadInputPorts();

#ifdef FLUIDSYNTH_SUPPORT
    // === FluidSynth Settings Section ===
    _fluidSynthSettingsGroup = new QGroupBox(tr("FluidSynth Settings"), this);
    QVBoxLayout *fsLayout = new QVBoxLayout(_fluidSynthSettingsGroup);

    // SoundFont list with management buttons
    QLabel *sfLabel = new QLabel(tr("SoundFonts (top = highest priority):"), _fluidSynthSettingsGroup);
    fsLayout->addWidget(sfLabel);

    QHBoxLayout *sfRow = new QHBoxLayout();
    _soundFontList = new QListWidget(_fluidSynthSettingsGroup);
    _soundFontList->setMinimumHeight(100);
    sfRow->addWidget(_soundFontList, 1);

    QVBoxLayout *sfBtnCol = new QVBoxLayout();
    _addSoundFontBtn = new QPushButton(tr("Add..."), _fluidSynthSettingsGroup);
    _removeSoundFontBtn = new QPushButton(tr("Remove"), _fluidSynthSettingsGroup);
    _moveSoundFontUpBtn = new QPushButton(tr("Up"), _fluidSynthSettingsGroup);
    _moveSoundFontDownBtn = new QPushButton(tr("Down"), _fluidSynthSettingsGroup);
    _downloadDefaultSoundFontBtn = new QPushButton(tr("Download Default..."), _fluidSynthSettingsGroup);
    sfBtnCol->addWidget(_addSoundFontBtn);
    sfBtnCol->addWidget(_removeSoundFontBtn);
    sfBtnCol->addWidget(_moveSoundFontUpBtn);
    sfBtnCol->addWidget(_moveSoundFontDownBtn);
    sfBtnCol->addWidget(_downloadDefaultSoundFontBtn);
    _exportAudioBtn = new QPushButton(tr("Export Audio..."), _fluidSynthSettingsGroup);
    sfBtnCol->addWidget(_exportAudioBtn);
    sfBtnCol->addStretch();
    sfRow->addLayout(sfBtnCol);
    fsLayout->addLayout(sfRow);

    connect(_addSoundFontBtn, SIGNAL(clicked()), this, SLOT(addSoundFont()));
    connect(_removeSoundFontBtn, SIGNAL(clicked()), this, SLOT(removeSoundFont()));
    connect(_moveSoundFontUpBtn, SIGNAL(clicked()), this, SLOT(moveSoundFontUp()));
    connect(_moveSoundFontDownBtn, SIGNAL(clicked()), this, SLOT(moveSoundFontDown()));
    connect(_downloadDefaultSoundFontBtn, SIGNAL(clicked()), this, SLOT(showDownloadSoundFontDialog()));
    connect(_exportAudioBtn, SIGNAL(clicked()), this, SLOT(onExportAudioClicked()));
    connect(_soundFontList, SIGNAL(itemChanged(QListWidgetItem*)), this, SLOT(onSoundFontItemChanged(QListWidgetItem*)));

    // Audio Driver, Sample Rate, and Reverb Engine on one row
    QHBoxLayout *topSettingsRow = new QHBoxLayout();
    topSettingsRow->addWidget(new QLabel(tr("Driver:"), _fluidSynthSettingsGroup));
    _audioDriverCombo = new QComboBox(_fluidSynthSettingsGroup);
    FluidSynthEngine *engine = FluidSynthEngine::instance();
    for (const QString &driver : engine->availableAudioDrivers()) {
        _audioDriverCombo->addItem(FluidSynthEngine::audioDriverDisplayName(driver), driver);
    }
    if (!engine->audioDriver().isEmpty()) {
        int driverIdx = _audioDriverCombo->findData(engine->audioDriver());
        if (driverIdx != -1) {
            _audioDriverCombo->setCurrentIndex(driverIdx);
        }
    }
    topSettingsRow->addWidget(_audioDriverCombo);
    connect(_audioDriverCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(onAudioDriverChanged(int)));

    topSettingsRow->addWidget(new QLabel(tr("Rate:"), _fluidSynthSettingsGroup));
    _sampleRateCombo = new QComboBox(_fluidSynthSettingsGroup);
    // The rate is the item data; the text is only its label (never parsed back).
    for (int rate : {22050, 44100, 48000, 96000}) {
        _sampleRateCombo->addItem(QString::number(rate) + " Hz", rate);
    }
    const int engineRateIndex = _sampleRateCombo->findData(static_cast<int>(engine->sampleRate()));
    _sampleRateCombo->setCurrentIndex(engineRateIndex != -1 ? engineRateIndex
                                                            : _sampleRateCombo->findData(44100));
    topSettingsRow->addWidget(_sampleRateCombo);
    connect(_sampleRateCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(onSampleRateChanged(int)));

    topSettingsRow->addWidget(new QLabel(tr("Reverb Engine:"), _fluidSynthSettingsGroup));
    _reverbEngineCombo = new QComboBox(_fluidSynthSettingsGroup);
    _reverbEngineCombo->addItem(tr("FDN Reverb (Default)"), "fdn");
    _reverbEngineCombo->addItem(tr("Freeverb (Pre-2.1.0)"), "free");
    _reverbEngineCombo->addItem(tr("LEXverb"), "lex");
    _reverbEngineCombo->addItem(tr("Dattorro Reverb"), "dat");
    int engineIdx = _reverbEngineCombo->findData(engine->reverbEngine());
    if (engineIdx != -1) {
        _reverbEngineCombo->setCurrentIndex(engineIdx);
    }
    topSettingsRow->addWidget(_reverbEngineCombo);
    connect(_reverbEngineCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(onReverbEngineChanged(int)));

    fsLayout->addLayout(topSettingsRow);

    // Gain slider with Reverb & Chorus toggles on the same row
    QHBoxLayout *gainRow = new QHBoxLayout();
    gainRow->addWidget(new QLabel(tr("Gain:"), _fluidSynthSettingsGroup));
    _gainSlider = new QSlider(Qt::Horizontal, _fluidSynthSettingsGroup);
    _gainSlider->setMinimum(0);
    _gainSlider->setMaximum(300); // 0.0 - 3.0 in steps of 0.01
    _gainSlider->setValue(static_cast<int>(engine->gain() * 100.0));
    gainRow->addWidget(_gainSlider, 1);
    _gainValueLabel = new QLabel(QString::number(engine->gain(), 'f', 2), _fluidSynthSettingsGroup);
    _gainValueLabel->setFixedWidth(40);
    gainRow->addWidget(_gainValueLabel);
    _gainResetBtn = new QPushButton(tr("Reset"), _fluidSynthSettingsGroup);
    // Size to the label (a fixed 50 px clipped "Reset" to an unreadable "…ese");
    // keep a sensible minimum so it doesn't collapse.
    _gainResetBtn->setMinimumWidth(_gainResetBtn->sizeHint().width());
    _gainResetBtn->setToolTip(tr("Reset gain to default (0.50)"));
    gainRow->addWidget(_gainResetBtn);
    connect(_gainSlider, SIGNAL(valueChanged(int)), this, SLOT(onGainChanged(int)));
    connect(_gainResetBtn, SIGNAL(clicked()), this, SLOT(onGainReset()));

    _reverbCheckBox = new QCheckBox(tr("Reverb"), _fluidSynthSettingsGroup);
    _reverbCheckBox->setChecked(engine->reverbEnabled());
    gainRow->addWidget(_reverbCheckBox);
    _chorusCheckBox = new QCheckBox(tr("Chorus"), _fluidSynthSettingsGroup);
    _chorusCheckBox->setChecked(engine->chorusEnabled());
    gainRow->addWidget(_chorusCheckBox);
    connect(_reverbCheckBox, SIGNAL(toggled(bool)), this, SLOT(onReverbToggled(bool)));
    connect(_chorusCheckBox, SIGNAL(toggled(bool)), this, SLOT(onChorusToggled(bool)));

    // FFXIV SoundFont Mode checkbox
    _ffxivModeCheckBox = new QCheckBox(tr("FFXIV SoundFont Mode"), _fluidSynthSettingsGroup);
    _ffxivModeCheckBox->setChecked(engine->ffxivSoundFontMode());
    _ffxivModeCheckBox->setToolTip(tr("Treats all 16 channels as melodic (bank 0) and injects\nper-note program changes for percussion based on track names.\nEnable when using FFXIV SoundFonts."));
    fsLayout->addWidget(_ffxivModeCheckBox);
    connect(_ffxivModeCheckBox, SIGNAL(toggled(bool)), this, SLOT(onFfxivModeToggled(bool)));

    // Phase 39 (FFXIV-EQ-001): one-click access to the equalizer dialog
    // straight from the FluidSynth settings panel. Enabled state mirrors
    // the FFXIV mode checkbox — there's nothing to equalize otherwise.
    _ffxivEqualizerBtn = new QPushButton(tr("Open FFXIV SoundFont Equalizer..."), _fluidSynthSettingsGroup);
    _ffxivEqualizerBtn->setToolTip(tr("Per-instrument volume mixer for the FFXIV SoundFont.\nLet you trim each instrument's loudness and save presets."));
    _ffxivEqualizerBtn->setEnabled(_ffxivModeCheckBox->isChecked());
    fsLayout->addWidget(_ffxivEqualizerBtn);
    connect(_ffxivEqualizerBtn, &QPushButton::clicked, this, &MidiSettingsWidget::onOpenFfxivEqualizer);
    connect(_ffxivModeCheckBox, &QCheckBox::toggled, _ffxivEqualizerBtn, &QPushButton::setEnabled);

    // FFXIV Voice Limiter mode (Phase 32.5)
    QHBoxLayout *voiceLimRow = new QHBoxLayout();
    voiceLimRow->addWidget(new QLabel(tr("FFXIV Voice Limiter:"), _fluidSynthSettingsGroup));
    _ffxivVoiceLimiterCombo = new QComboBox(_fluidSynthSettingsGroup);
    _ffxivVoiceLimiterCombo->addItem(tr("Auto (follow FFXIV Mode)"), QStringLiteral("auto"));
    _ffxivVoiceLimiterCombo->addItem(tr("Always On"),               QStringLiteral("on"));
    _ffxivVoiceLimiterCombo->addItem(tr("Always Off"),              QStringLiteral("off"));
    _ffxivVoiceLimiterCombo->setToolTip(tr(
        "Controls the FFXIV voice-load gauge in the toolbar.\n"
        "Auto: enabled while FFXIV SoundFont Mode is on.\n"
        "Always On: always analyse, even with normal SoundFonts.\n"
        "Always Off: hide the gauge entirely."));
    {
        auto sPtr = AppPaths::settings();
        QSettings &s = *sPtr;
        QString cur = s.value("FFXIV/voiceLimiter/userOverride").toString();
        int idx = 0;
        if (cur == "on")  idx = 1;
        else if (cur == "off") idx = 2;
        _ffxivVoiceLimiterCombo->setCurrentIndex(idx);
    }
    voiceLimRow->addWidget(_ffxivVoiceLimiterCombo);
    voiceLimRow->addStretch();
    fsLayout->addLayout(voiceLimRow);
    connect(_ffxivVoiceLimiterCombo, SIGNAL(currentIndexChanged(int)),
            this, SLOT(onFfxivVoiceLimiterModeChanged(int)));

    fsLayout->addLayout(gainRow);

    layout->addWidget(_fluidSynthSettingsGroup, 3, 0, 1, 6);

    // --- Commodore 64 / SID block (Phase 42, 1.8.0) ------------------------
    // One place for the C64/SID options: which engine the C64 toolbar button
    // activates, and the fallback import length when loop detection fails.
    QGroupBox *c64Group = new QGroupBox(tr("Commodore 64 / SID"), this);
    QVBoxLayout *c64Layout = new QVBoxLayout(c64Group);

    c64Layout->addWidget(new QLabel(
        tr("C64 sound (what the C64 toolbar button activates):"), c64Group));
    _c64SoundFontRadio = new QRadioButton(
        tr("SoundFont — play the converted MIDI with C64 timbres"), c64Group);
    _c64EmulationRadio = new QRadioButton(
        tr("Emulation — play the original SID via libsidplayfp (authentic)"), c64Group);
    QButtonGroup *c64ModeGroup = new QButtonGroup(c64Group);
    c64ModeGroup->addButton(_c64SoundFontRadio);
    c64ModeGroup->addButton(_c64EmulationRadio);
    _c64EmulationRadio->setToolTip(
        tr("Authentic playback: the C64 toolbar button plays the original .sid\n"
           "through the libsidplayfp engine (instead of the converted MIDI)."));
    // Emulation only works with an open .sid (it plays the original tune). With
    // a plain MIDI it's pointless, so disable it; the check below then leaves
    // SoundFont selected even if "emulation" is the persisted preference.
    if (!C64Mode::emulationAvailable()) {
        _c64EmulationRadio->setEnabled(false);
        _c64EmulationRadio->setToolTip(
            tr("Emulation needs an imported .sid file. Open a .sid first to play\n"
               "the original tune; a plain MIDI can only use the SoundFont."));
    }
    {
        auto sPtr = AppPaths::settings();
        QSettings &s = *sPtr;
        const QString mode = s.value("C64/playbackMode", "soundfont").toString();
        if (mode == "emulation" && _c64EmulationRadio->isEnabled())
            _c64EmulationRadio->setChecked(true);
        else
            _c64SoundFontRadio->setChecked(true);
    }
    c64Layout->addWidget(_c64SoundFontRadio);
    c64Layout->addWidget(_c64EmulationRadio);
    // Switching the engine must take effect immediately: if C64 was already
    // active, hand the active state over to the newly-chosen engine (otherwise
    // it only kicked in after toggling the toolbar button off/on). When C64 is
    // inactive the switch is a pure preference change with no side effects.
    // Route both radios through C64Mode::setMode so the engine handover lives in
    // exactly one place (shared with the toolbar switch + first-use picker).
    connect(_c64SoundFontRadio, &QRadioButton::toggled, this, [this](bool on) {
        if (on) C64Mode::setMode("soundfont", window());
    });
    connect(_c64EmulationRadio, &QRadioButton::toggled, this, [this](bool on) {
        if (on) C64Mode::setMode("emulation", window());
    });

    QHBoxLayout *c64ImportRow = new QHBoxLayout();
    c64ImportRow->addWidget(new QLabel(
        tr("Default SID import length when no loop is detected:"), c64Group));
    _c64ImportSecondsBox = new QSpinBox(c64Group);
    _c64ImportSecondsBox->setRange(5, 600);
    _c64ImportSecondsBox->setSingleStep(5);
    _c64ImportSecondsBox->setSuffix(tr(" s"));
    _c64ImportSecondsBox->setToolTip(
        tr("SID tunes loop forever; when automatic loop detection fails the\n"
           "importer captures this many seconds (still overridable per import)."));
    {
        auto sPtr = AppPaths::settings();
        QSettings &s = *sPtr;
        _c64ImportSecondsBox->setValue(s.value("C64/defaultImportSeconds", 240).toInt());
    }
    c64ImportRow->addWidget(_c64ImportSecondsBox);
    c64ImportRow->addStretch();
    c64Layout->addLayout(c64ImportRow);
    connect(_c64ImportSecondsBox, &QSpinBox::valueChanged, this, [](int v) {
        auto sPtr = AppPaths::settings();
        QSettings &s = *sPtr;
        s.setValue("C64/defaultImportSeconds", v);
    });

    layout->addWidget(c64Group, 4, 0, 1, 6);

    // Populate SoundFont list from engine
    refreshSoundFontList();

    // Set initial enabled state
    updateFluidSynthSettingsEnabled();
#endif
}

void MidiSettingsWidget::reloadInputPorts() {
    disconnect(_inList, SIGNAL(itemChanged(QListWidgetItem*)), this,
               SLOT(inputChanged(QListWidgetItem*)));

    // clear the list
    _inList->clear();

    foreach(QString name, MidiInput::inputPorts()) {
        QListWidgetItem *item = new QListWidgetItem(name, _inList,
                                                    QListWidgetItem::UserType);
        item->setData(Qt::UserRole, name); // the port's name is its identity
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);

        if (name == MidiInput::inputPort()) {
            item->setCheckState(Qt::Checked);
        } else {
            item->setCheckState(Qt::Unchecked);
        }
        _inList->addItem(item);
    }
    connect(_inList, SIGNAL(itemChanged(QListWidgetItem*)), this,
            SLOT(inputChanged(QListWidgetItem*)));
}

void MidiSettingsWidget::reloadOutputPorts() {
    disconnect(_outList, SIGNAL(itemChanged(QListWidgetItem*)), this,
               SLOT(outputChanged(QListWidgetItem*)));

    // clear the list
    _outList->clear();

    foreach(QString name, MidiOutput::outputPorts()) {
        // The port's name is its identity (MidiOutput and the stored out_port
        // setting); the built-in synthesizer shows a translated label.
        QString label = name;
#ifdef FLUIDSYNTH_SUPPORT
        if (name == MidiOutput::FLUIDSYNTH_PORT_NAME) {
            label = tr("FluidSynth (Built-in Synthesizer)");
        }
#endif
        QListWidgetItem *item = new QListWidgetItem(label, _outList,
                                                    QListWidgetItem::UserType);
        item->setData(Qt::UserRole, name);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);

        if (name == MidiOutput::outputPort()) {
            item->setCheckState(Qt::Checked);
        } else {
            item->setCheckState(Qt::Unchecked);
        }
        _outList->addItem(item);
    }
    connect(_outList, SIGNAL(itemChanged(QListWidgetItem*)), this,
            SLOT(outputChanged(QListWidgetItem*)));
}

void MidiSettingsWidget::inputChanged(QListWidgetItem *item) {
    if (item->checkState() == Qt::Checked) {
        MidiInput::setInputPort(item->data(Qt::UserRole).toString());

        reloadInputPorts();
    }
}

void MidiSettingsWidget::outputChanged(QListWidgetItem *item) {
    if (item->checkState() == Qt::Checked) {
        // Stop the transport before handing the backend over: setOutputPort()
        // runs FluidSynthEngine::shutdown() (delete_fluid_synth) / RtMidi
        // closePort while the player thread is still calling sendCommand() -
        // a use-after-free on the freed synth (0xc0000005). The settings dialog
        // is modeless, so this list is reachable mid-playback. Same guard the
        // C64/FFXIV SoundFont helpers take before their setOutputPort() calls.
        C64Mode::stopPlaybackForEngineChange();

        const QString port = item->data(Qt::UserRole).toString();
        bool success = MidiOutput::setOutputPort(port);

        if (!success) {
#ifdef FLUIDSYNTH_SUPPORT
            if (port == MidiOutput::FLUIDSYNTH_PORT_NAME) {
                QMessageBox::warning(this, tr("FluidSynth Error"),
                    tr("Failed to initialize FluidSynth.\n\n"
                       "None of the available audio drivers could be loaded.\n"
                       "Please check your audio setup."));
            }
#endif
        }

        reloadOutputPorts();

#ifdef FLUIDSYNTH_SUPPORT
        updateFluidSynthSettingsEnabled();
        // Update driver combo to reflect actual driver (may have changed via fallback)
        if (success) {
            int idx = _audioDriverCombo->findData(FluidSynthEngine::instance()->audioDriver());
            if (idx != -1) {
                _audioDriverCombo->blockSignals(true);
                _audioDriverCombo->setCurrentIndex(idx);
                _audioDriverCombo->blockSignals(false);
            }
        }
#endif
    }
}

void MidiSettingsWidget::refreshColors() {
    // Update info box colors to match current theme
    if (_playerModeInfoBox) {
        QLabel *label = qobject_cast<QLabel *>(_playerModeInfoBox);
        if (label) {
            QColor bgColor = Appearance::infoBoxBackgroundColor();
            QColor textColor = Appearance::infoBoxTextColor();
            QString styleSheet = QString("color: rgb(%1, %2, %3); background-color: rgb(%4, %5, %6); padding: 5px")
                    .arg(textColor.red()).arg(textColor.green()).arg(textColor.blue())
                    .arg(bgColor.red()).arg(bgColor.green()).arg(bgColor.blue());
            label->setStyleSheet(styleSheet);
        }
    }

    update();
}

#ifdef FLUIDSYNTH_SUPPORT
void MidiSettingsWidget::updateFluidSynthSettingsEnabled() {
    // Always keep the settings group enabled so users can manage SoundFonts
    // and change the audio driver even when a different MIDI output is selected
    _fluidSynthSettingsGroup->setEnabled(true);
    refreshSoundFontList();
}

void MidiSettingsWidget::addSoundFont() {
    QStringList files = QFileDialog::getOpenFileNames(
        this,
        tr("Select SoundFont Files"),
        QString(),
        tr("SoundFont Files (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;All Files (*)")
    );

    if (files.isEmpty()) return;

    FluidSynthEngine *engine = FluidSynthEngine::instance();
    if (engine->isInitialized()) {
        // loadSoundFont() returns -1 for an unreadable/undecodable file and the
        // path never reaches the list - without this the dialog just closed and
        // nothing happened, leaving the user with no idea why.
        QStringList failed;
        for (const QString &file : files) {
            if (engine->loadSoundFont(file) < 0) {
                failed << QFileInfo(file).fileName();
            }
        }
        if (!failed.isEmpty()) {
            QMessageBox::warning(this, tr("SoundFont Error"),
                tr("The following SoundFonts could not be loaded:\n\n%1")
                    .arg(failed.join("\n")));
        }
    } else {
        // Engine not yet initialized — add to pending paths so they load
        // when FluidSynth is selected as the output
        engine->addPendingSoundFontPaths(files);
    }
    refreshSoundFontList();
}

void MidiSettingsWidget::removeSoundFont() {
    int row = _soundFontList->currentRow();
    if (row < 0) {
        return;
    }

    FluidSynthEngine *engine = FluidSynthEngine::instance();
    QListWidgetItem *item = _soundFontList->item(row);
    if (item) {
        QString path = item->toolTip();
        engine->removeSoundFontByPath(path);
    }
    refreshSoundFontList();
}

void MidiSettingsWidget::moveSoundFontUp() {
    int row = _soundFontList->currentRow();
    if (row <= 0) {
        return;
    }

    FluidSynthEngine *engine = FluidSynthEngine::instance();
    QStringList paths = engine->allSoundFontPaths(); // highest priority first

    paths.swapItemsAt(row, row - 1);

    engine->setSoundFontStack(paths);
    refreshSoundFontList();
    _soundFontList->setCurrentRow(row - 1);
}

void MidiSettingsWidget::moveSoundFontDown() {
    int row = _soundFontList->currentRow();
    if (row < 0 || row >= _soundFontList->count() - 1) {
        return;
    }

    FluidSynthEngine *engine = FluidSynthEngine::instance();
    QStringList paths = engine->allSoundFontPaths(); // highest priority first

    paths.swapItemsAt(row, row + 1);

    engine->setSoundFontStack(paths);
    refreshSoundFontList();
    _soundFontList->setCurrentRow(row + 1);
}

void MidiSettingsWidget::onAudioDriverChanged(int index) {
    QString driver = _audioDriverCombo->itemData(index).toString();
    FluidSynthEngine::instance()->setAudioDriver(driver);
}

void MidiSettingsWidget::onGainChanged(int value) {
    double gain = value / 100.0;
    _gainValueLabel->setText(QString::number(gain, 'f', 2));
    FluidSynthEngine::instance()->setGain(gain);
}

void MidiSettingsWidget::onGainReset() {
    _gainSlider->setValue(50); // 0.50 default
}

void MidiSettingsWidget::onSampleRateChanged(int index) {
    const int rate = _sampleRateCombo->itemData(index).toInt();
    if (rate > 0) {
        FluidSynthEngine::instance()->setSampleRate(rate);
    }
}

void MidiSettingsWidget::onReverbEngineChanged(int index) {
    QString engine = _reverbEngineCombo->itemData(index).toString();
    FluidSynthEngine::instance()->setReverbEngine(engine);
}

void MidiSettingsWidget::onReverbToggled(bool enabled) {
    FluidSynthEngine::instance()->setReverbEnabled(enabled);
}

void MidiSettingsWidget::onChorusToggled(bool enabled) {
    FluidSynthEngine::instance()->setChorusEnabled(enabled);
}

void MidiSettingsWidget::onFfxivModeToggled(bool enabled) {
    if (enabled) {
        if (!FfxivSoundFontHelper::requestEnable(window())) {
            // User cancelled (e.g. declined the download). Revert UI.
            _ffxivModeCheckBox->blockSignals(true);
            _ffxivModeCheckBox->setChecked(false);
            _ffxivModeCheckBox->blockSignals(false);
            // blockSignals suppressed the toggled(false) that would normally
            // disable the equalizer button, so disable it explicitly here
            // (BUG-CORE-010 — it otherwise stayed enabled for an inactive mode).
            _ffxivEqualizerBtn->setEnabled(false);
        }
    } else {
        FfxivSoundFontHelper::requestDisable(window());
    }
    refreshSoundFontList();
}

// Phase 39 (FFXIV-EQ-001): open the equalizer modally from the
// FluidSynth settings panel. Mirrors MainWindow::openFfxivEqualizer()
// so the dialog is reachable from both the Tools menu and the
// settings dialog as the user requested.
void MidiSettingsWidget::onOpenFfxivEqualizer() {
    FfxivEqualizerDialog dlg(window());
    dlg.exec();
}

void MidiSettingsWidget::onFfxivVoiceLimiterModeChanged(int /*index*/) {
    if (!_ffxivVoiceLimiterCombo)
        return;
    QString mode = _ffxivVoiceLimiterCombo->currentData().toString();
    auto sPtr = AppPaths::settings();
    QSettings &s = *sPtr;
    if (mode == "auto")
        s.remove("FFXIV/voiceLimiter/userOverride");
    else
        s.setValue("FFXIV/voiceLimiter/userOverride", mode);

    bool enabled;
    if (mode == "on")       enabled = true;
    else if (mode == "off") enabled = false;
    else                    enabled = FluidSynthEngine::instance()
                                       && FluidSynthEngine::instance()->ffxivSoundFontMode();
    FfxivVoiceAnalyzer::instance()->setEnabled(enabled);
}

void MidiSettingsWidget::refreshSoundFontList() {
    _soundFontList->blockSignals(true);
    _soundFontList->clear();
    FluidSynthEngine *engine = FluidSynthEngine::instance();
    QStringList allPaths = engine->allSoundFontPaths(); // highest priority first

    for (const QString &path : allPaths) {
        QFileInfo fi(path);
        QListWidgetItem *item = new QListWidgetItem(fi.fileName(), _soundFontList);
        item->setToolTip(path);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(engine->isSoundFontEnabled(path) ? Qt::Checked : Qt::Unchecked);
    }
    _soundFontList->blockSignals(false);
}

void MidiSettingsWidget::showDownloadSoundFontDialog() {
    DownloadSoundFontDialog *dialog = new DownloadSoundFontDialog(this);
    connect(dialog, &DownloadSoundFontDialog::soundFontDownloaded, this, [this](const QString &path) {
        FluidSynthEngine *engine = FluidSynthEngine::instance();
        // Belt-and-suspenders: if the engine hasn't been initialized yet
        // (no playback in this session), loadSoundFont() returns -1 and the
        // path is silently dropped. addPendingSoundFontPaths() makes sure
        // the SF survives until the engine is initialized AND saveSettings()
        // can persist it. See bug B-FIELD-002 (1.6.1).
        engine->addPendingSoundFontPaths(QStringList{path});
        engine->loadSoundFont(path);
        // Persist immediately so the new SoundFont survives a crash before
        // normal app shutdown. Through AppPaths::settings(), because that is
        // where MainWindow READS this state from (a default-constructed
        // QSettings has no organization name and its writes are dropped with
        // an AccessError on Windows - the persist never happened).
        auto settings = AppPaths::settings();
        engine->saveSettings(settings.get());
        refreshSoundFontList();
    });
    dialog->exec();
    dialog->deleteLater();
}

void MidiSettingsWidget::onSoundFontItemChanged(QListWidgetItem *item) {
    if (!item) return;
    QString path = item->toolTip();
    bool enabled = (item->checkState() == Qt::Checked);

    // Update FFXIV mode BEFORE rebuilding the SoundFont stack, so that
    // applyChannelMode() inside setSoundFontEnabled uses the correct flag
    updateFfxivModeFromSoundFonts();

    FluidSynthEngine::instance()->setSoundFontEnabled(path, enabled);
}

void MidiSettingsWidget::onExportAudioClicked() {
    // Find the MainWindow and trigger its export action
    QWidget *w = this;
    while (w && !qobject_cast<MainWindow *>(w)) {
        w = w->parentWidget();
    }
    if (MainWindow *mainWin = qobject_cast<MainWindow *>(w)) {
        mainWin->exportAudio();
    }
}

void MidiSettingsWidget::updateFfxivModeFromSoundFonts() {
    FluidSynthEngine *engine = FluidSynthEngine::instance();

    // Check the UI list widget directly (reflects pending changes not yet
    // committed to the engine)
    bool anyFfxivEnabled = false;
    for (int i = 0; i < _soundFontList->count(); ++i) {
        QListWidgetItem *item = _soundFontList->item(i);
        if (item->checkState() == Qt::Checked) {
            QString name = QFileInfo(item->toolTip()).fileName().toLower();
            if (name.contains("ff14") || name.contains("ffxiv")) {
                anyFfxivEnabled = true;
                break;
            }
        }
    }

    // Update engine and checkbox
    engine->setFfxivSoundFontMode(anyFfxivEnabled);
    _ffxivModeCheckBox->blockSignals(true);
    _ffxivModeCheckBox->setChecked(anyFfxivEnabled);
    _ffxivModeCheckBox->blockSignals(false);
    // blockSignals also suppressed the toggled() -> setEnabled connection that
    // drives the equalizer button, so mirror the state explicitly here
    // (BUG-CORE-010 - it otherwise stayed stale in both directions).
    if (_ffxivEqualizerBtn) {
        _ffxivEqualizerBtn->setEnabled(anyFfxivEnabled);
    }
}

#endif
