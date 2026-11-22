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

#include "PerformanceSettingsWidget.h"
#include "Appearance.h"

#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QGroupBox>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QApplication>

PerformanceSettingsWidget::PerformanceSettingsWidget(QSettings *settings, QWidget *parent)
    : SettingsWidget(tr("System & Performance"), parent)
      , _settings(settings)
      , _isLoading(false)
      , _infoBox(nullptr) {
    setupUI();
    loadSettings();
}

void PerformanceSettingsWidget::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);

    // Updates Group (1.6.1 / upstream 366a92f - lets the user disable the
    // silent startup update check, which also disables the GitHub API call
    // on launch for offline / privacy-sensitive setups).
    _updaterGroup = new QGroupBox(tr("Updates"), this);
    QGridLayout *updaterLayout = new QGridLayout(_updaterGroup);

    _checkUpdatesOnStartup = new QCheckBox(tr("Check for updates at startup"), this);
    _checkUpdatesOnStartup->setToolTip(tr("Automatically check for new versions when the application starts."));
    // Save immediately like every other toggle on this page: accept() only runs
    // from the Close button (or a page switch), so a change followed by Esc or
    // the window X used to be discarded.
    connect(_checkUpdatesOnStartup, &QCheckBox::toggled, this, [this](bool enabled) {
        if (_isLoading) return;
        _settings->setValue("updater/check_on_startup", enabled);
    });
    updaterLayout->addWidget(_checkUpdatesOnStartup, 0, 0, 1, 2);

    QLabel *updaterDesc = new QLabel(tr("If unchecked, MidiEditor AI will not contact the GitHub release API on startup."), this);
    updaterDesc->setWordWrap(true);
    updaterDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    updaterLayout->addWidget(updaterDesc, 1, 0, 1, 2);

    mainLayout->addWidget(_updaterGroup);

    // High DPI Scaling Group
    QGroupBox *scalingGroup = new QGroupBox(tr("High DPI Scaling"), this);
    QGridLayout *scalingLayout = new QGridLayout(scalingGroup);

    _ignoreSystemUIScaling = new QCheckBox(tr("Ignore system UI scaling"), this);
    _ignoreSystemUIScaling->setChecked(Appearance::ignoreSystemScaling());
    _ignoreSystemUIScaling->setToolTip(tr("Disable high DPI scaling for UI elements"));
    connect(_ignoreSystemUIScaling, &QCheckBox::toggled, this, &PerformanceSettingsWidget::ignoreScalingChanged);
    scalingLayout->addWidget(_ignoreSystemUIScaling, 0, 0, 1, 2);

    QLabel *ignoreDesc = new QLabel(tr("Provides smallest UI but may be hard to read on high DPI displays.\nChanges apply on restart."), this);
    ignoreDesc->setWordWrap(true);
    ignoreDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    scalingLayout->addWidget(ignoreDesc, 1, 0, 1, 2);

    _ignoreSystemFontScaling = new QCheckBox(tr("Ignore system font scaling"), this);
    _ignoreSystemFontScaling->setChecked(Appearance::ignoreFontScaling());
    _ignoreSystemFontScaling->setToolTip(tr("Keep fonts at their original sizes regardless of system DPI."));
    connect(_ignoreSystemFontScaling, &QCheckBox::toggled, this, &PerformanceSettingsWidget::ignoreFontScalingChanged);
    scalingLayout->addWidget(_ignoreSystemFontScaling, 2, 0, 1, 2);

    QLabel *fontDesc = new QLabel(tr("Prevents fonts from scaling with system DPI.\nChanges apply on restart."), this);
    fontDesc->setWordWrap(true);
    fontDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    scalingLayout->addWidget(fontDesc, 3, 0, 1, 2);

    _useRoundedScaling = new QCheckBox(tr("Use rounded scaling behavior"), this);
    _useRoundedScaling->setChecked(Appearance::useRoundedScaling());
    _useRoundedScaling->setToolTip(tr("Use integer scaling instead of fractional."));
    connect(_useRoundedScaling, &QCheckBox::toggled, this, &PerformanceSettingsWidget::roundedScalingChanged);
    scalingLayout->addWidget(_useRoundedScaling, 4, 0, 1, 2);

    QLabel *roundedDesc = new QLabel(tr("Integer scaling (100%, 200%) may provide sharper text than fractional scaling (125%, 150%) but result in a larger ui.\nChanges apply on restart."), this);
    roundedDesc->setWordWrap(true);
    roundedDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    scalingLayout->addWidget(roundedDesc, 5, 0, 1, 2);

    _unlockWidgetSizes = new QCheckBox(tr("Unlock widget minimum sizes"), this);
    _unlockWidgetSizes->setChecked(_settings->value("unlock_widget_sizes", false).toBool());
    _unlockWidgetSizes->setToolTip(tr("When enabled, allows widget tabs to be resized to very small sizes without snapping closed. Useful for compact layouts."));
    connect(_unlockWidgetSizes, &QCheckBox::toggled, this, &PerformanceSettingsWidget::widgetSizeUnlockChanged);
    scalingLayout->addWidget(_unlockWidgetSizes, 6, 0, 1, 2);

    QLabel *widgetSizeDesc = new QLabel(tr("Allows resizing widgets smaller than their normal minimum size.\nChanges apply on restart."), this);
    widgetSizeDesc->setWordWrap(true);
    widgetSizeDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    scalingLayout->addWidget(widgetSizeDesc, 7, 0, 1, 2);

    mainLayout->addWidget(scalingGroup);

    // Rendering Quality Group
    _renderingQualityGroup = new QGroupBox(tr("Rendering Quality"), this);
    QGridLayout *qualityLayout = new QGridLayout(_renderingQualityGroup);

    _enableAntialiasing = new QCheckBox(tr("Enable software anti-aliasing"), this);
    _enableAntialiasing->setToolTip(tr("CPU-based anti-aliasing. Smoother edges but reduces performance."));
    connect(_enableAntialiasing, &QCheckBox::toggled, this, &PerformanceSettingsWidget::enableAntialiasingChanged);
    qualityLayout->addWidget(_enableAntialiasing, 0, 0, 1, 2);

    _enableSmoothPixmapTransform = new QCheckBox(tr("Enable software smooth pixmap transforms"), this);
    _enableSmoothPixmapTransform->setToolTip(tr("CPU-based smooth pixmap transforms. Smoother scaling but reduces performance."));
    connect(_enableSmoothPixmapTransform, &QCheckBox::toggled, this, &PerformanceSettingsWidget::enableSmoothPixmapTransformChanged);
    qualityLayout->addWidget(_enableSmoothPixmapTransform, 1, 0, 1, 2);

    // Add note about software rendering tearing
    QLabel *tearingNote = new QLabel(tr("Note: Software rendering tearing is controlled by graphics drivers / compositor settings, not by this application."), this);
    tearingNote->setWordWrap(true);
    tearingNote->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    qualityLayout->addWidget(tearingNote, 2, 0, 1, 2);

    mainLayout->addWidget(_renderingQualityGroup);

    // Hardware Acceleration Group
    _hardwareAccelerationGroup = new QGroupBox(tr("Hardware Acceleration"), this);
    QGridLayout *accelLayout = new QGridLayout(_hardwareAccelerationGroup);

    _enableHardwareAcceleration = new QCheckBox(tr("Enable GPU acceleration for MIDI events"), this);
    _enableHardwareAcceleration->setToolTip(tr("Use OpenGL for GPU-accelerated MIDI rendering."));
    connect(_enableHardwareAcceleration, &QCheckBox::toggled, this, &PerformanceSettingsWidget::enableHardwareAccelerationChanged);
    accelLayout->addWidget(_enableHardwareAcceleration, 0, 0, 1, 2);

    // Description right below the hardware acceleration checkbox
    QLabel *accelDesc = new QLabel(tr("GPU acceleration uses direct OpenGL widgets for maximum performance.\nChanges apply on restart."), this);
    accelDesc->setWordWrap(true);
    accelDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    accelLayout->addWidget(accelDesc, 1, 0, 1, 2);

    // Multisampling option
    QLabel *multisamplingLabel = new QLabel(tr("Hardware anti-aliasing (MSAA):"), this);
    accelLayout->addWidget(multisamplingLabel, 2, 0);

    _multisamplingCombo = new QComboBox(this);
    _multisamplingCombo->addItem(tr("Disabled"), 0);
    _multisamplingCombo->addItem(tr("2x MSAA"), 2);
    _multisamplingCombo->addItem(tr("4x MSAA"), 4);
    _multisamplingCombo->addItem(tr("8x MSAA"), 8);
    _multisamplingCombo->setToolTip(tr("GPU-based anti-aliasing. Higher values provide smoother edges but reduces performance.\nChanges apply on restart."));
    connect(_multisamplingCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PerformanceSettingsWidget::multisamplingChanged);
    accelLayout->addWidget(_multisamplingCombo, 2, 1);

    // MSAA is part of the surface format the OpenGL widgets are created with,
    // so unlike the other options on this page it cannot change while they
    // live - say so, like the GPU and VSync switches do.
    QLabel *msaaDesc = new QLabel(tr("Changes apply on restart."), this);
    msaaDesc->setWordWrap(true);
    msaaDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    accelLayout->addWidget(msaaDesc, 3, 0, 1, 2);

    // Hardware smooth transforms option
    _enableHardwareSmoothTransforms = new QCheckBox(tr("Enable hardware smooth transforms"), this);
    _enableHardwareSmoothTransforms->setToolTip(tr("GPU-based texture filtering for smoother scaling but reduces performance."));
    connect(_enableHardwareSmoothTransforms, &QCheckBox::toggled, this, &PerformanceSettingsWidget::enableHardwareSmoothTransformsChanged);
    accelLayout->addWidget(_enableHardwareSmoothTransforms, 4, 0, 1, 2);

    // VSync option (only affects OpenGL hardware acceleration)
    _enableVSync = new QCheckBox(tr("Enable VSync"), this);
    connect(_enableVSync, &QCheckBox::toggled, this, &PerformanceSettingsWidget::enableVSyncChanged);
    accelLayout->addWidget(_enableVSync, 5, 0, 1, 2);

    // VSync description
    QLabel *vsyncDescription = new QLabel(tr("Synchronizes OpenGL rendering with display refresh rate. Prevents tearing but may reduce responsiveness.\nChanges apply on restart."), this);
    vsyncDescription->setWordWrap(true);
    vsyncDescription->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    accelLayout->addWidget(vsyncDescription, 6, 0, 1, 2);

    // States which renderer is actually live (filled by updateBackendInfoLabel()).
    _backendInfoLabel = new QLabel(this);
    _backendInfoLabel->setWordWrap(true);
    _backendInfoLabel->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    accelLayout->addWidget(_backendInfoLabel, 7, 0, 1, 2);

    mainLayout->addWidget(_hardwareAccelerationGroup);

    // Auto-Save Group
    QGroupBox *autoSaveGroup = new QGroupBox(tr("Auto-Save"), this);
    QGridLayout *autoSaveLayout = new QGridLayout(autoSaveGroup);

    _enableAutoSave = new QCheckBox(tr("Enable auto-save"), this);
    _enableAutoSave->setToolTip(tr("Automatically save a backup copy after a period of inactivity."));
    connect(_enableAutoSave, &QCheckBox::toggled, this, [this](bool enabled) {
        if (!_isLoading) {
            _settings->setValue("autosave_enabled", enabled);
            _autoSaveIntervalSpin->setEnabled(enabled);
        }
    });
    autoSaveLayout->addWidget(_enableAutoSave, 0, 0, 1, 2);

    QLabel *autoSaveDesc = new QLabel(tr("Saves a backup copy (.autosave) alongside your file; documents without a "
        "file name are backed up in the editor's data folder.\n"
        "Your original file is never overwritten. The backup is deleted on normal save/exit."), this);
    autoSaveDesc->setWordWrap(true);
    autoSaveDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    autoSaveLayout->addWidget(autoSaveDesc, 1, 0, 1, 2);

    QLabel *intervalLabel = new QLabel(tr("Save after idle (seconds):"), this);
    autoSaveLayout->addWidget(intervalLabel, 2, 0);

    _autoSaveIntervalSpin = new QSpinBox(this);
    _autoSaveIntervalSpin->setRange(30, 600);
    _autoSaveIntervalSpin->setSuffix(tr(" sec"));
    _autoSaveIntervalSpin->setToolTip(tr("Auto-save triggers after this many seconds of no editing activity - and after twice that "
                                         "time at the latest while the editing never pauses."));
    connect(_autoSaveIntervalSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int val) {
        if (!_isLoading) {
            _settings->setValue("autosave_interval", val);
        }
    });
    autoSaveLayout->addWidget(_autoSaveIntervalSpin, 2, 1);

    mainLayout->addWidget(autoSaveGroup);

    // Playback Behavior Group (UX-PLAY-001)
    QGroupBox *playbackGroup = new QGroupBox(tr("Playback"), this);
    QGridLayout *playbackLayout = new QGridLayout(playbackGroup);

    _lockPanelsDuringPlayback = new QCheckBox(tr("Lock side panels during playback"), this);
    _lockPanelsDuringPlayback->setChecked(_settings->value("playback/lock_panels", false).toBool());
    _lockPanelsDuringPlayback->setToolTip(tr("When enabled, the Tracks, Channels, Event and Protocol panels are disabled while a MIDI file is playing (legacy behaviour). Disable to keep them interactive so you can toggle track/channel visibility live."));
    connect(_lockPanelsDuringPlayback, &QCheckBox::toggled, this, [this](bool enabled) {
        if (_isLoading) return;
        _settings->setValue("playback/lock_panels", enabled);
    });
    playbackLayout->addWidget(_lockPanelsDuringPlayback, 0, 0, 1, 2);

    QLabel *playbackDesc = new QLabel(tr("Off (default): you can show/hide tracks and channels while the song is playing.\nOn: panels are read-only during playback (matches MidiEditor 1.4.1 and earlier)."), this);
    playbackDesc->setWordWrap(true);
    playbackDesc->setStyleSheet("color: gray; font-size: 11px; margin-left: 10px;");
    playbackLayout->addWidget(playbackDesc, 1, 0, 1, 2);

    mainLayout->addWidget(playbackGroup);

    // Reset button
    QPushButton *resetButton = new QPushButton(tr("Reset to Default"), this);
    connect(resetButton, &QPushButton::clicked, this, &PerformanceSettingsWidget::resetToDefaults);
    mainLayout->addWidget(resetButton);

    mainLayout->addStretch();
}

void PerformanceSettingsWidget::loadSettings() {
    // Set loading flag to prevent change events during initialization
    _isLoading = true;

    // Load updater settings (1.6.1 / upstream 366a92f)
    _checkUpdatesOnStartup->setChecked(_settings->value("updater/check_on_startup", true).toBool());

    // Load rendering quality settings (default to high quality)
    _enableAntialiasing->setChecked(_settings->value("rendering/antialiasing", true).toBool());
    _enableSmoothPixmapTransform->setChecked(_settings->value("rendering/smooth_pixmap_transform", true).toBool());

    // Load hardware acceleration settings (default to disabled to avoid shutdown crashes)
    _enableHardwareAcceleration->setChecked(_settings->value("rendering/hardware_acceleration", false).toBool());

    // Load hardware smooth transforms setting
    _enableHardwareSmoothTransforms->setChecked(_settings->value("rendering/hardware_smooth_transforms", true).toBool());

    // Load VSync setting (default to false for responsiveness)
    _enableVSync->setChecked(_settings->value("rendering/enable_vsync", false).toBool());

    // Load multisampling setting
    int msaaSamples = _settings->value("rendering/msaa_samples", 2).toInt();
    int comboIndex = 0;
    switch (msaaSamples) {
        case 0: comboIndex = 0; break;
        case 2: comboIndex = 1; break;
        case 4: comboIndex = 2; break;
        case 8: comboIndex = 3; break;
        default: comboIndex = 1; break; // Default to 2x MSAA
    }
    _multisamplingCombo->setCurrentIndex(comboIndex);

    // Apply the enable/disable logic for all options
    enableHardwareAccelerationChanged(_enableHardwareAcceleration->isChecked());

    // Load auto-save settings
    _enableAutoSave->setChecked(_settings->value("autosave_enabled", true).toBool());
    _autoSaveIntervalSpin->setValue(_settings->value("autosave_interval", 120).toInt());
    _autoSaveIntervalSpin->setEnabled(_enableAutoSave->isChecked());

    // Load playback behavior setting (UX-PLAY-001)
    _lockPanelsDuringPlayback->setChecked(_settings->value("playback/lock_panels", false).toBool());

    // Clear loading flag - change events can now be processed normally
    _isLoading = false;
}

bool PerformanceSettingsWidget::accept() {
    // Save updater settings (1.6.1 / upstream 366a92f)
    _settings->setValue("updater/check_on_startup", _checkUpdatesOnStartup->isChecked());

    // Save rendering quality settings
    _settings->setValue("rendering/antialiasing", _enableAntialiasing->isChecked());
    _settings->setValue("rendering/smooth_pixmap_transform", _enableSmoothPixmapTransform->isChecked());

    // Save hardware acceleration settings
    _settings->setValue("rendering/hardware_acceleration", _enableHardwareAcceleration->isChecked());

    // Save hardware smooth transforms setting
    _settings->setValue("rendering/hardware_smooth_transforms", _enableHardwareSmoothTransforms->isChecked());

    // Save VSync setting
    _settings->setValue("rendering/enable_vsync", _enableVSync->isChecked());

    // Save multisampling setting
    int msaaSamples = _multisamplingCombo->currentData().toInt();
    _settings->setValue("rendering/msaa_samples", msaaSamples);

    // Save auto-save settings
    _settings->setValue("autosave_enabled", _enableAutoSave->isChecked());
    _settings->setValue("autosave_interval", _autoSaveIntervalSpin->value());

    return true;
}

QIcon PerformanceSettingsWidget::icon() {
    return QIcon(); // No icon for performance tab
}

void PerformanceSettingsWidget::refreshColors() {
    // Update info box colors to match current theme
    if (_infoBox) {
        QLabel *label = qobject_cast<QLabel *>(_infoBox);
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

void PerformanceSettingsWidget::enableHardwareAccelerationChanged(bool enabled) {
    // Always update UI state, but skip save/signal during loading
    if (!_isLoading) {
        qDebug() << "PerformanceSettingsWidget: Hardware acceleration changed to" << enabled;
        // Save immediately, like every sibling toggle in this group. accept() only
        // runs from the Close button (or when the user switches settings pages), so
        // ticking the box and then pressing Esc / the window X used to throw the
        // change away without any hint.
        _settings->setValue("rendering/hardware_acceleration", enabled);
    }

    // Enable/disable OpenGL-specific options based on hardware acceleration setting
    _multisamplingCombo->setEnabled(enabled);
    // Note: _enableHardwareSmoothTransforms should always be enabled when hardware acceleration is on
    // so users can choose whether they want smooth transforms or pixelated rendering
    _enableHardwareSmoothTransforms->setEnabled(enabled);
    _enableVSync->setEnabled(enabled);

    // The two software rendering hints stay usable in BOTH modes: the piano roll
    // and the velocity lane are always rasterized by a QPainter into a cached
    // pixmap, and the GPU path only blits that pixmap - so these hints still
    // govern what is drawn, and MSAA (which only smooths primitives drawn into
    // the multisampled buffer) cannot stand in for them.
    _enableAntialiasing->setEnabled(true);
    _enableSmoothPixmapTransform->setEnabled(true);
    _enableAntialiasing->setToolTip(tr("CPU-based anti-aliasing for the note grid. Smoother edges but reduces performance. Applies with and without GPU acceleration."));
    _enableSmoothPixmapTransform->setToolTip(tr("CPU-based smooth pixmap transforms for the note grid. Smoother scaling but reduces performance. Applies with and without GPU acceleration."));

    updateBackendInfoLabel();
}

void PerformanceSettingsWidget::updateBackendInfoLabel() {
    if (!_backendInfoLabel) {
        return;
    }

    const bool requested = _enableHardwareAcceleration->isChecked();
    const bool active = Appearance::hardwareAccelerationActive();
    const qreal overrideScale = Appearance::hardwareAccelerationOverrideScale();

    QString text;
    if (active) {
        text = tr("Active now: OpenGL (GPU acceleration).");
        if (!requested) {
            text += QLatin1Char(' ');
            text += tr("Software rendering takes effect after a restart.");
        }
    } else if (overrideScale > 0.0) {
        text = tr("Active now: software rendering - GPU acceleration is ignored at %1% display scaling. "
                  "Enable 'Ignore system UI scaling' above to use it (restart required).")
                   .arg(qRound(overrideScale * 100.0));
    } else if (requested) {
        text = tr("Active now: software rendering - GPU acceleration takes effect after a restart.");
    } else {
        text = tr("Active now: software rendering.");
    }

    _backendInfoLabel->setText(text);
}

void PerformanceSettingsWidget::multisamplingChanged(int index) {
    Q_UNUSED(index)

    // Skip processing during loading to avoid unnecessary events
    if (_isLoading) return;

    // MSAA is part of the QSurfaceFormat the OpenGL widgets are created with,
    // so it cannot change while they live: the value is saved at once and
    // takes effect on the next start (the page says so under the combo). No
    // renderingModeChanged() here - there is nothing the main window could
    // apply live (SP-03, external review 2026-09-06).
    int msaaSamples = _multisamplingCombo->currentData().toInt();
    qDebug() << "PerformanceSettingsWidget: MSAA set to" << msaaSamples << "samples - takes effect on restart";
    _settings->setValue("rendering/msaa_samples", msaaSamples);
}

void PerformanceSettingsWidget::enableHardwareSmoothTransformsChanged(bool enabled) {
    // Skip processing during loading to avoid unnecessary events
    if (_isLoading) return;

    qDebug() << "PerformanceSettingsWidget: Hardware smooth transforms changed to" << enabled;

    // Save the setting immediately
    _settings->setValue("rendering/hardware_smooth_transforms", enabled);

    // Notify the main window to update OpenGL widgets
    emit renderingModeChanged();
}

void PerformanceSettingsWidget::enableAntialiasingChanged(bool enabled) {
    // Skip processing during loading to avoid unnecessary events
    if (_isLoading) return;

    qDebug() << "PerformanceSettingsWidget: Antialiasing changed to" << enabled;

    // Save the setting immediately
    _settings->setValue("rendering/antialiasing", enabled);

    // Notify the main window to update rendering
    emit renderingModeChanged();
}

void PerformanceSettingsWidget::enableSmoothPixmapTransformChanged(bool enabled) {
    // Skip processing during loading to avoid unnecessary events
    if (_isLoading) return;

    qDebug() << "PerformanceSettingsWidget: Smooth pixmap transform changed to" << enabled;

    // Save the setting immediately
    _settings->setValue("rendering/smooth_pixmap_transform", enabled);

    // Notify the main window to update rendering
    emit renderingModeChanged();
}

void PerformanceSettingsWidget::enableVSyncChanged(bool enabled) {
    // Skip processing during loading to avoid unnecessary events
    if (_isLoading) return;

    qDebug() << "PerformanceSettingsWidget: VSync changed to" << enabled;

    // Save the setting immediately
    _settings->setValue("rendering/enable_vsync", enabled);

    // Note: VSync changes require application restart to take effect
    // since it's configured at OpenGL context creation time
}

void PerformanceSettingsWidget::ignoreScalingChanged(bool enabled) {
    qDebug() << "PerformanceSettingsWidget: Ignore system scaling changed to" << enabled;
    Appearance::setIgnoreSystemScaling(enabled);
}

void PerformanceSettingsWidget::ignoreFontScalingChanged(bool enabled) {
    qDebug() << "PerformanceSettingsWidget: Ignore font scaling changed to" << enabled;
    Appearance::setIgnoreFontScaling(enabled);
}

void PerformanceSettingsWidget::roundedScalingChanged(bool enabled) {
    qDebug() << "PerformanceSettingsWidget: Rounded scaling changed to" << enabled;
    Appearance::setUseRoundedScaling(enabled);
}

void PerformanceSettingsWidget::widgetSizeUnlockChanged(bool enabled) {
    qDebug() << "PerformanceSettingsWidget: Widget size unlock changed to" << enabled;
    _settings->setValue("unlock_widget_sizes", enabled);
}

void PerformanceSettingsWidget::resetToDefaults() {
    // Updater defaults (1.6.1 / upstream 366a92f)
    _checkUpdatesOnStartup->setChecked(true);

    // Rendering quality defaults
    _enableAntialiasing->setChecked(true);
    _enableSmoothPixmapTransform->setChecked(true);

    // Hardware acceleration defaults
    _enableHardwareAcceleration->setChecked(false); // Default to software to avoid crashes
    _enableHardwareSmoothTransforms->setChecked(true); // Default to enabled for better visual quality
    _multisamplingCombo->setCurrentIndex(1); // 2x MSAA
    _enableVSync->setChecked(false); // Default to OFF for maximum responsiveness

    // DPI scaling defaults (all off)
    _ignoreSystemUIScaling->setChecked(false);
    _ignoreSystemFontScaling->setChecked(false);
    _useRoundedScaling->setChecked(false);
    _unlockWidgetSizes->setChecked(false);

    // Auto-save defaults
    _enableAutoSave->setChecked(true);
    _autoSaveIntervalSpin->setValue(120);
    _autoSaveIntervalSpin->setEnabled(true);

    // Playback behavior defaults (UX-PLAY-001): unlocked
    _lockPanelsDuringPlayback->setChecked(false);
}
