/*
 * MidiEditor
 * Copyright (C) 2010  Markus Schwenk
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.+
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include "MainWindow.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QClipboard>
#include <QFileDialog>
#include <QFileInfo>
#include <QIcon>
#include <QPainter>
#include <QPainterPath>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QMap>
#include <QMenuBar>
#include <QMessageBox>
#include <QMimeData>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDragLeaveEvent>
#include <QDropEvent>
#include <QProgressDialog>
#include <QScopedPointer>
#include <QScopedValueRollback>
#include <QGraphicsOpacityEffect>
#include <QSet>
#include <QSettings>
#include <QSplitter>
#include <QTabBar>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDesktopServices>
#include <QKeyEvent>
#include <QTimer>
#include <QStandardPaths>
#include <QDir>
#include <QDateTime>
#include <QStatusBar>
#include <QLabel>
#include <QLocale>
#include <QProcess>

#ifdef Q_OS_WIN
#include <windows.h>
// PSAPI_VERSION 2 maps GetProcessMemoryInfo to K32GetProcessMemoryInfo in
// kernel32 - no extra link dependency (same approach as test_event_perf).
#ifndef PSAPI_VERSION
#define PSAPI_VERSION 2
#endif
#include <psapi.h>
#else
#include <unistd.h>
#endif

#include <QLoggingCategory>

// v2.2 #3: measurement-session channel. Silent at the default logging level
// (Warnings) - enable via Settings key Logging/perCategory =
// "midieditor.memory=true" to get the 1 Hz fixed-field samples.
Q_LOGGING_CATEGORY(memLog, "midieditor.memory")

#include <cmath>
#include <algorithm>
#include <memory>
#include <optional>
#include <QComboBox>

#include "Appearance.h"
#include "KnobWidget.h"
#include "AboutDialog.h"
#include "AutoSaveScheduler.h"
#ifdef MIDIEDITOR_COLLAB_ENABLED
#include "../collab/CollabIdentity.h"
#include "../collab/CollabService.h"
#include "../collab/LanLiveSession.h"
#include "../collab/PrBundle.h"
#include "collab/CollabChatWidget.h"
#include "collab/CollabHistoryWidget.h"
#include "collab/LanLiveJoinDialog.h"
#include "collab/LanLiveStartDialog.h"
#include "collab/PrCreateDialog.h"
#include "collab/PrReviewDialog.h"
#include "collab/ReturningPeerDialog.h"
#include "collab/WelcomeBackDialog.h"
#endif
#ifdef MIDIEDITOR_WEBRTC_ENABLED
#include "../collab/WebRtcSmokeTest.h"
#include "collab/WebRtcStartDialog.h"
#include "collab/WebRtcJoinDialog.h"
#include "../collab/RtcRendezvousClient.h"
#endif
#include "ChannelVisibilityManager.h"
#include "ChannelListWidget.h"
#include "CompleteMidiSetupDialog.h"
#include "DeleteOverlapsDialog.h"
#include "ExplodeChordsDialog.h"
#include "EventWidget.h"
#include "FileLengthDialog.h"
#include "InstrumentChooser.h"
#include "LayoutSettingsWidget.h"
#include "SplitChannelsDialog.h"
#include "FFXIVDrumSplitDialog.h"
#include "AutoFitVoiceLoadDialog.h"
#include "FfxivPlayabilityDialog.h"
#include "../ai/FfxivPlayabilityValidator.h"
#include "../converter/AutoFitVoiceLoadService.h"
#include "../AppPaths.h"
#include "DrumKitPreset.h"
#include "MatrixWidget.h"
#include "OpenGLMatrixWidget.h"
#include "OpenGLMiscWidget.h"
#include "MiscWidget.h"
#include "LyricImportDialog.h"
#include "LyricSyncDialog.h"
#include "LyricTimelineWidget.h"
#include "FfxivVoiceLaneWidget.h"
#include "../midi/LyricManager.h"
#include "../converter/LrcExporter.h"
#include "PerformanceSettingsWidget.h"
#include "NToleQuantizationDialog.h"
#include "TempoConversionDialog.h"
#include "ProtocolWidget.h"
#include "RecordDialog.h"
#include "SelectionNavigator.h"
#include "SettingsDialog.h"
#include "StrummerDialog.h"
#include "TrackListWidget.h"
#include "TrackPositionFollow.h"
#include "TransposeDialog.h"
#include "TweakTarget.h"
#include "UpdateChecker.h"
#include "UpdateDialogs.h"
#include "AutoUpdater.h"
#include "MidiPilotWidget.h"
#ifdef MIDIEDITOR_GENERATOR_ENABLED
#include "../generator/CreatorSession.h"
#include "../generator/GeneratorService.h"
#include "../generator/MidiCreatorWidget.h"
#include "../generator/MidiModelsSettingsWidget.h"
#include "../generator/NativeRuntime.h"
#include "../generator/ResourceMonitorWidget.h"
#include "../generator/SongBuilder.h"
#include "../generator/SongPlanWidget.h"
#include "../generator/TranscribeCheck.h"
#include "../generator/TranscribeCheckDialog.h"
#include "../generator/TranscribeService.h"
#include "../generator/TranscribeWidget.h"
#include "../generator/VariantPreview.h"
#endif
#include "DocumentManager.h"
#include "DocumentTabBar.h"
#include "MidiVisualizerWidget.h"
#include "TimeDisplayWidget.h"
#include "LyricVisualizerWidget.h"
#include "McpToggleWidget.h"
#include "FfxivToggleWidget.h"
#include "C64ToggleWidget.h"
#include "C64ModeSwitchWidget.h"
#include "C64Mode.h"
#include "C64SoundFontHelper.h"
#include "DropOverlay.h"
#include "ImportOnlyFormats.h"
#include "FfxivVoiceGaugeWidget.h"
#include "AiSettingsWidget.h"
#include "AppearanceSettingsWidget.h"

#include "../ai/McpServer.h"
#include "../ai/ChatGptAuth.h"
#include "../ai/ChatGptCredentials.h"
#include "../ai/AiFileNaming.h"
#include "../ai/FfxivVoiceAnalyzer.h"
#include "../ai/MidiEventSerializer.h"

#include <QDockWidget>

#include "../tool/DeleteOverlapsTool.h"
#include "../tool/EraserTool.h"
#include "../tool/EventMoveTool.h"
#include "../tool/EventTool.h"
#include "../tool/GlueTool.h"
#include "../tool/MeasureTool.h"
#include "../tool/NewNoteTool.h"
#include "../tool/ScissorsTool.h"
#include "../tool/SelectTool.h"
#include "../tool/Selection.h"
#include "../tool/SharedClipboard.h"
#include "../tool/SizeChangeTool.h"
#include "../tool/StandardTool.h"
#include "../tool/StrummerTool.h"
#include "../tool/TempoTool.h"
#include "PasteSpecialDialog.h"
#include "../tool/TimeSignatureTool.h"
#include "../tool/EditorTool.h"
#include "../tool/Tool.h"
#include "../tool/ToolNames.h"
#include "../tool/ToolButton.h"

#include "../Terminal.h"
#include "../protocol/Protocol.h"
#include "../protocol/UndoNames.h"
#include "../ai/FFXIVChannelFixer.h"
#include "FFXIVFixerDialog.h"
#include "FfxivEqualizerDialog.h"
#include "../converter/GuitarPro/GpImporter.h"
#include "../converter/MML/MmlImporter.h"
#include "../converter/MusicXml/MusicXmlImporter.h"
#include "../converter/MusicXml/MusicXmlWriter.h"
#include "../converter/Score/MidiToScore.h"
#include "../converter/Sid/SidImporter.h"
#include "../midi/SidAudioPlayer.h"
#include "../converter/MusicXml/MsczImporter.h"

#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/OnEvent.h"
#include "../MidiEvent/TextEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../midi/ChordDetector.h"
#include "../MidiEvent/PitchBendEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../midi/Metronome.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiInput.h"
#include "../midi/MidiOutput.h"
#include "../midi/MidiPlayer.h"
#include "../midi/MidiTrack.h"
#include "../midi/TrackNames.h"
#include "../midi/PlayerThread.h"
#include "../midi/InstrumentDefinitions.h"
#include "../midi/TempoMapThinner.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QPushButton>

#ifdef FLUIDSYNTH_SUPPORT
#include "../midi/FluidSynthEngine.h"
#include "../midi/FfxivEqualizerService.h"
#ifdef LAME_SUPPORT
#include "../midi/LameEncoder.h"
#endif
#include "ExportDialog.h"
#include <QFile>
#include <QProgressDialog>
#include <QThreadPool>
#endif

// Mirror the editor's channel/track mute state onto the 3 authentic-SID voices
// (defined below, used from the constructor + setFile + play()).
static void syncSidVoiceMutes(MidiFile *file);

MainWindow::MainWindow(QString initFile)
    : QMainWindow()
      , _initFile(initFile) {
    file = 0;
    // custom-painted knobs take the theme's accent (it is in the style sheet, not in the palette)
    KnobWidget::setAccentSource(&Appearance::accentColor);
    // Phase 45 step 4: AppPaths decides where settings live (native scope
    // normally, INI next to the exe in portable mode).
    _settings = AppPaths::settings().release();

    _moveSelectedEventsToChannelMenu = 0;
    _moveSelectedEventsToTrackMenu = 0;
    _copySelectedEventsToChannelMenu = 0;
    _copySelectedEventsToTrackMenu = 0;
    _toolbarWidget = nullptr;
    _updateChecker = nullptr;
    _silentUpdateCheck = false;

    Appearance::init(_settings);

    bool alternativeStop = _settings->value("alt_stop", false).toBool();
    MidiOutput::isAlternativePlayer = alternativeStop;
    bool ticksOK;
    int ticksPerQuarter = _settings->value("ticks_per_quarter", 192).toInt(&ticksOK);
    // A missing/non-numeric settings entry converts to 0, which would make every
    // new file's timePerQuarter 0 - the divisor of every tick<->ms conversion. Use
    // the conversion flag that is already collected instead of ignoring it.
    if (!ticksOK || ticksPerQuarter <= 0) {
        ticksPerQuarter = 192;
    }
    MidiFile::defaultTimePerQuarter = ticksPerQuarter;
    bool magnet = _settings->value("magnet", false).toBool();
    EventTool::enableMagnet(magnet);
    // Snap behaviour when magnet is on: Modern (hard-snap to nearest grid,
    // like a DAW; default) vs Legacy (magnetic pull within a few pixels).
    EventTool::setModernSnap(_settings->value("snap_modern", true).toBool());

    MidiInput::setThruEnabled(_settings->value("thru", false).toBool());

    // Initialize shared clipboard for inter-process copy/paste
    SharedClipboard::instance()->initialize();
    Metronome::setEnabled(_settings->value("metronome", false).toBool());
    bool loudnessOk;
    int metronomeLoudness = _settings->value("metronome_loudness", 100).toInt(&loudnessOk);
    // Same dead-flag pattern: a corrupt entry must not silently mute the
    // metronome (toInt() returns 0) - fall back to the default instead.
    if (!loudnessOk || metronomeLoudness < 0 || metronomeLoudness > 100) {
        metronomeLoudness = 100;
    }
    Metronome::setLoudness(metronomeLoudness);

#ifdef FLUIDSYNTH_SUPPORT
    FluidSynthEngine::instance()->loadSettings(_settings);
    // Phase 39 (FFXIV-EQ-001): seed the equalizer service from QSettings
    // so the active preset is restored before any playback starts.
    FfxivEqualizerService::instance()->loadFromSettings(_settings);
    connect(FluidSynthEngine::instance(), &FluidSynthEngine::engineRestarted, this, [this]() {
        if (this->file && MidiOutput::isConnected()) {
            MidiOutput::resetChannelPrograms();
            for (int ch = 0; ch < 16; ch++) {
                int prog = this->file->channel(ch)->progAtTick(0);
                if (prog >= 0) {
                    MidiOutput::sendProgram(ch, prog);
                }
            }
        }
    });

    // Phase 32.5 - Auto-bind FFXIV Voice Limiter analyser to FFXIV SoundFont Mode.
    // The analyser is a no-op when disabled (zero perf cost for non-FFXIV users).
    // The user can override with FFXIV/voiceLimiter/userOverride = "off" or "on".
    {
        FluidSynthEngine *engine = FluidSynthEngine::instance();
        QString override = _settings->value("FFXIV/voiceLimiter/userOverride").toString();
        bool initial;
        if (override == "off")      initial = false;
        else if (override == "on")  initial = true;
        else                        initial = engine && engine->ffxivSoundFontMode();
        FfxivVoiceAnalyzer::instance()->setEnabled(initial);

        if (engine) {
            connect(engine, &FluidSynthEngine::ffxivSoundFontModeChanged,
                    this, [this](bool ffxivOn) {
                QString ov = _settings->value("FFXIV/voiceLimiter/userOverride").toString();
                if (ov == "off" || ov == "on")
                    return; // user chose explicitly; don't auto-toggle
                FfxivVoiceAnalyzer::instance()->setEnabled(ffxivOn);
            });
        }
    }
#endif

    _quantizationGrid = _settings->value("quantization", 3).toInt();

    // Load instrument definitions
    QString insFile = _settings->value("InstrumentDefinitions/file").toString();
    if (!insFile.isEmpty()) {
        InstrumentDefinitions::instance()->load(insFile);
        QString insName = _settings->value("InstrumentDefinitions/instrument").toString();
        if (!insName.isEmpty()) {
            InstrumentDefinitions::instance()->selectInstrument(insName);
        }
    }
    // Always load overrides
    InstrumentDefinitions::instance()->loadOverrides(_settings);

    // metronome
    connect(MidiPlayer::playerThread(), SIGNAL(measureChanged(int, int)), Metronome::instance(), SLOT(measureUpdate(int, int)));
    connect(MidiPlayer::playerThread(), SIGNAL(measureUpdate(int, int)), Metronome::instance(), SLOT(measureUpdate(int, int)));
    connect(MidiPlayer::playerThread(), SIGNAL(meterChanged(int, int)), Metronome::instance(), SLOT(meterChanged(int, int)));
    connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), Metronome::instance(), SLOT(playbackStopped()));
    connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), Metronome::instance(), SLOT(playbackStarted()));

    // C64 engine handover safety: before switching the SF2<->EMU engine the
    // helper must stop the transport (it tears down the FluidSynth synth / MIDI
    // port, which use-after-frees if the player thread is still running). Route
    // that through the real Stop path so the player thread is joined and the UI
    // (cursor, panel locks, panic) resets exactly like the Stop button.
    C64Mode::setStopPlaybackHook([this] {
        if (MidiPlayer::isPlaying() || SidAudioPlayer::instance()->isPlaying())
            stop();
    });

    // MIDI visualizer - register a plain QAction for the toolbar customize list.
    // The actual widget is created fresh in each toolbar build (see createCustomToolbar/
    // updateToolbarContents) because QWidgetAction::setDefaultWidget() reparents the
    // widget to the toolbar, causing it to be destroyed on toolbar rebuild.
    _visualizer = nullptr;  // Created on-demand in toolbar build
    QAction *visualizerAction = new QAction(this);
    visualizerAction->setText(tr("MIDI Visualizer"));
    visualizerAction->setToolTip(tr("MIDI activity visualizer - shows per-channel velocity during playback"));
    _actionMap["midi_visualizer"] = visualizerAction;

    // Phase 41: retro cursor-time display. Registers a plain QAction for the
    // toolbar customize list; the widget itself is built on demand in each
    // toolbar build (same lifecycle reason as the visualizer above).
    _timeDisplay = nullptr;  // Created on-demand in toolbar build
    QAction *timeDisplayAction = new QAction(this);
    timeDisplayAction->setText(tr("Cursor Time"));
    timeDisplayAction->setToolTip(tr("Retro time display — cursor / playback time, "
                                     "length, remaining, BPM, bar; click to cycle"));
    _actionMap["time_display"] = timeDisplayAction;

    _lyricVisualizer = nullptr;  // Created on-demand in toolbar build
    QAction *lyricVisAction = new QAction(this);
    lyricVisAction->setText(tr("Lyric Visualizer"));
    lyricVisAction->setToolTip(tr("Live lyric display \u2014 shows current lyrics during playback (karaoke-style)"));
    _actionMap["lyric_visualizer"] = lyricVisAction;

    _mcpToggleWidget = nullptr;  // Created on-demand in toolbar build
    QAction *mcpToggleAction = new QAction(this);
    mcpToggleAction->setText(tr("MCP Server"));
    mcpToggleAction->setToolTip(tr("Toggle MCP Server on/off"));
    _actionMap["mcp_toggle"] = mcpToggleAction;

    _ffxivToggleWidget = nullptr;  // Created on-demand in toolbar build
    QAction *ffxivToggleAction = new QAction(this);
    ffxivToggleAction->setText(tr("FFXIV SoundFont Mode"));
    ffxivToggleAction->setToolTip(tr("Toggle FFXIV SoundFont Mode on/off"));
    _actionMap["ffxiv_toggle"] = ffxivToggleAction;

    // Phase 42.2: C64 SoundFont Mode toggle (created on-demand in toolbar build).
    _c64ToggleWidget = nullptr;
    QAction *c64ToggleAction = new QAction(this);
    c64ToggleAction->setText(tr("C64 SoundFont Mode"));
    c64ToggleAction->setToolTip(tr("Toggle C64 SoundFont Mode (SID waveform presets) on/off"));
    _actionMap["c64_toggle"] = c64ToggleAction;

    // Phase 42.3: retro SF2<>EMU engine switch (created on-demand in toolbar build).
    _c64ModeSwitch = nullptr;
    QAction *c64ModeSwitchAction = new QAction(this);
    c64ModeSwitchAction->setText(tr("C64 Engine Switch (SF2/EMU)"));
    c64ModeSwitchAction->setToolTip(tr("Retro toolbar switch to pick the C64 engine: SoundFont or Emulation"));
    _actionMap["c64_mode_switch"] = c64ModeSwitchAction;

    _ffxivVoiceGauge = nullptr;  // Created on-demand in toolbar build (Phase 32.1)
    QAction *ffxivVoiceGaugeAction = new QAction(this);
    ffxivVoiceGaugeAction->setText(tr("FFXIV Voice Gauge"));
    ffxivVoiceGaugeAction->setToolTip(tr("FFXIV voice-load gauge \u2014 shows how many of the 16 simultaneous voices are in use"));
    _actionMap["ffxiv_voice_gauge"] = ffxivVoiceGaugeAction;

    startDirectory = QDir::homePath();

    if (_settings->value("open_path").toString() != "") {
        startDirectory = _settings->value("open_path").toString();
    } else {
        _settings->setValue("open_path", startDirectory);
    }

    // read recent paths
    _recentFilePaths = _settings->value("recent_file_list").toStringList();

    EditorTool::setMainWindow(this);

    setWindowTitle(QApplication::applicationName() + " v" + QApplication::applicationVersion());
    // Note: setWindowIcon doesn't use QAction, so we keep the direct approach
    setWindowIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/icon.png"));

    QWidget *central = new QWidget(this);
    QGridLayout *centralLayout = new QGridLayout(central);
    centralLayout->setContentsMargins(3, 3, 3, 5);

    // there is a vertical split
    mainSplitter = new QSplitter(Qt::Horizontal, central);
    //mainSplitter->setHandleWidth(0);

    // The left side
    QSplitter *leftSplitter = new QSplitter(Qt::Vertical, mainSplitter);
    leftSplitter->setHandleWidth(2); // Enable handle width for misc widget collapse/expand
    mainSplitter->addWidget(leftSplitter);
    leftSplitter->setContentsMargins(0, 0, 0, 0);

    // The right side
    rightSplitter = new QSplitter(Qt::Vertical, mainSplitter);
    //rightSplitter->setHandleWidth(0);
    mainSplitter->addWidget(rightSplitter);

    // Set the sizes of mainSplitter
    mainSplitter->setStretchFactor(0, 1);
    mainSplitter->setStretchFactor(1, 0);
    mainSplitter->setContentsMargins(0, 0, 0, 0);

    // the channelWidget and the trackWidget are tabbed
    upperTabWidget = new QTabWidget(rightSplitter);
    rightSplitter->addWidget(upperTabWidget);
    rightSplitter->setContentsMargins(0, 0, 0, 0);

    // protocolList and EventWidget are tabbed
    lowerTabWidget = new QTabWidget(rightSplitter);
    rightSplitter->addWidget(lowerTabWidget);

    // MatrixArea
    QWidget *matrixArea = new QWidget(leftSplitter);
    leftSplitter->addWidget(matrixArea);
    matrixArea->setContentsMargins(0, 0, 0, 0);

    // Create MatrixWidget - use direct OpenGL acceleration approach
    bool useHardwareAcceleration = _settings->value("rendering/hardware_acceleration", false).toBool();

    // Check for high DPI scaling issues with OpenGL
    qreal dpr = devicePixelRatio();
    bool hasHighDpiScaling = (dpr != 1.0 && !Appearance::ignoreSystemScaling());

    if (useHardwareAcceleration && hasHighDpiScaling) {
        qWarning() << "MainWindow: High DPI scaling detected (DPR:" << dpr << ") with hardware acceleration enabled.";
        qWarning() << "MainWindow: Automatically disabling hardware acceleration due to Qt6 high DPI compatibility issues.";
        qWarning() << "MainWindow: To use hardware acceleration, enable 'Ignore system UI scaling' in Performance settings.";
        useHardwareAcceleration = false; // Automatically disable to prevent rendering issues
        // Remember WHY, so the Performance settings page can say so instead of
        // showing a ticked checkbox for a renderer that never came up.
        Appearance::setHardwareAccelerationOverrideScale(dpr);
    } else {
        Appearance::setHardwareAccelerationOverrideScale(0.0);
    }

    // Publish the EFFECTIVE renderer (runtime only, never persisted): the stored
    // setting is the request, this is what actually got built.
    Appearance::setHardwareAccelerationActive(useHardwareAcceleration);

    QWidget *matrixContainer;

    if (useHardwareAcceleration) {
        // Use direct OpenGL acceleration
        OpenGLMatrixWidget *openglMatrix = new OpenGLMatrixWidget(_settings, matrixArea);
        mw_matrixWidget = openglMatrix->getMatrixWidget(); // Get the internal MatrixWidget for data access
        _matrixWidgetContainer = openglMatrix; // Store the displayed widget for UI operations
        matrixContainer = openglMatrix;
        // Set up OpenGL container for cursor operations
        EditorTool::setOpenGLContainer(openglMatrix);
        // Direct OpenGL acceleration - no separate accelerator needed
        qDebug() << "Created MatrixWidget with direct OpenGL acceleration";
    } else {
        // Use software rendering
        mw_matrixWidget = new MatrixWidget(_settings, matrixArea);
        _matrixWidgetContainer = mw_matrixWidget; // Same widget for both data and UI
        matrixContainer = mw_matrixWidget;
        // No OpenGL container needed for software rendering
        EditorTool::setOpenGLContainer(nullptr);
        // Software rendering - no accelerator needed
        qDebug() << "Created MatrixWidget with software rendering";
    }

    // Phase 28 (B): clicking/focusing the primary view makes its document the
    // active one again (mirrors the compare pane's wiring). No-op in single
    // view since the primary already shows the active document.
    connect(mw_matrixWidget, &MatrixWidget::focusReceived, this, &MainWindow::onViewFocused);
    _activeView = mw_matrixWidget; // the primary view is focused by default

    vert = new QScrollBar(Qt::Vertical, matrixArea);

    // Phase 28 (editor groups): the editor area is a horizontal splitter of
    // editor GROUPS. Each group is a vertical [ tab strip | body ] stack with
    // its OWN tab bar, so a second group sits beside the first with its tab
    // strip at the same height (VS Code-style). Group 0 (the primary) is built
    // here; group 1 is created on demand in toggleCompareView().
    _documentManager = new DocumentManager();
    DocumentTabBar *group0Bar = new DocumentTabBar(matrixArea);
    _documentTabBar = group0Bar;
    configureDocumentTabBar(_documentTabBar);
    connect(_documentTabBar, &QTabBar::currentChanged, this, &MainWindow::onDocumentTabChanged);
    connect(_documentTabBar, &QTabBar::tabBarClicked, this, &MainWindow::onDocumentTabBarClicked);
    connect(_documentTabBar, &QTabBar::tabCloseRequested, this, &MainWindow::onDocumentTabCloseRequested);
    connect(group0Bar, &DocumentTabBar::tabMoveRequested, this, &MainWindow::onTabMoveRequested);

    // Phase 28: a "+" New-Tab button so a new document can be opened in a tab
    // from any toolbar layout (the freed toolbar space only exists in two-row
    // mode). It triggers the same path as File > New, which now opens a new
    // tab. Placed to the LEFT of the tabs so it always hugs the first tab - a
    // QTabBar reserves extra width with few tabs, so a trailing "+" would float
    // away from a single tab until more tabs fill that reserved space.
    QToolButton *newTabButton = new QToolButton(matrixArea);
    newTabButton->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/add.png"));
    newTabButton->setToolTip(tr("New tab (new empty document)"));
    newTabButton->setAutoRaise(true);
    // This "+" belongs to the primary group (group 0): focus it first so the new
    // tab opens here even if the secondary group currently has focus.
    connect(newTabButton, &QToolButton::clicked, this, [this] {
        _activeView = mw_matrixWidget;
        newFile();
    });

    // Group 0's tab strip ( [ + | tabs ] ), built the same way as group 1's so
    // the two strips have matching heights.
    QWidget *tabStripRow = buildGroupTabStrip(newTabButton, _documentTabBar);
    _group0Strip = tabStripRow; // kept so collab can lock it

    // A colour-highlighted "restore" chip at the FAR RIGHT of the primary strip,
    // shown only while the secondary group is collapsed - it signals that a
    // hidden second editor group exists and restores it on click.
    _group1RestoreButton = new QToolButton();
    _group1RestoreButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    _group1RestoreButton->setToolTip(tr("A second editor group is collapsed here - click to restore it"));
    // Theme-aware chip: the highlight/foreground/border colours all change with
    // the active theme (the chip is rebuilt on the restart that a theme change
    // triggers), so it no longer clashes (e.g. a blue chip on the pink theme).
    {
        const QColor chipBg = Appearance::stripHighlightColor();
        const QColor chipFg = Appearance::foregroundColor();
        const QColor chipBorder = Appearance::borderColor();
        _group1RestoreButton->setStyleSheet(QStringLiteral(
            "QToolButton { background:%1; color:%2; border:1px solid %3;"
            " border-radius:3px; padding:1px 6px; }"
            "QToolButton:hover { background:%4; }")
            .arg(chipBg.name(), chipFg.name(), chipBorder.name(),
                 chipBg.lighter(115).name()));
    }
    _group1RestoreButton->setVisible(false);
    connect(_group1RestoreButton, &QToolButton::clicked, this, &MainWindow::restoreGroup1);

    // ...and an X right next to it to close the collapsed group outright.
    _group1RestoreCloseButton = new QToolButton();
    _group1RestoreCloseButton->setText(QChar(0x2715)); // multiplication X = "close"
    _group1RestoreCloseButton->setAutoRaise(true);
    _group1RestoreCloseButton->setToolTip(tr("Close the collapsed second editor group and its tabs"));
    _group1RestoreCloseButton->setVisible(false);
    connect(_group1RestoreCloseButton, &QToolButton::clicked, this, &MainWindow::closeGroup1);

    if (QHBoxLayout *stripLayout = qobject_cast<QHBoxLayout *>(tabStripRow->layout())) {
        stripLayout->addWidget(_group1RestoreButton, 0);
        stripLayout->addWidget(_group1RestoreCloseButton, 0);
    }

    // Group 0's body keeps the original editor grid: the matrix view in column 0
    // and the vertical scrollbar in column 1, offset 50px down by a spacer so it
    // aligns just below the timeline ruler drawn at the top of the matrix view.
    QWidget *group0Body = new QWidget();
    QGridLayout *group0BodyLayout = new QGridLayout(group0Body);
    group0BodyLayout->setContentsMargins(0, 0, 0, 0);
    group0BodyLayout->setHorizontalSpacing(6);
    QWidget *placeholder0 = new QWidget(group0Body);
    placeholder0->setFixedHeight(50);
    group0BodyLayout->addWidget(matrixContainer, 0, 0, 2, 1);
    group0BodyLayout->addWidget(placeholder0, 0, 1, 1, 1);
    group0BodyLayout->addWidget(vert, 1, 1, 1, 1);
    group0BodyLayout->setColumnStretch(0, 1);

    // Group 0 container = [ tab strip | body ]. A 2px transparent border is
    // reserved so the drop-target highlight (a coloured border) can appear
    // without shifting the layout; the #objectName selector keeps the border
    // off the child widgets.
    QWidget *group0Container = new QWidget();
    _group0Container = group0Container;
    group0Container->setObjectName("editorGroup0");
    group0Container->setStyleSheet("#editorGroup0 { border: 2px solid transparent; }");
    QVBoxLayout *group0Layout = new QVBoxLayout(group0Container);
    group0Layout->setContentsMargins(0, 0, 0, 0);
    group0Layout->setSpacing(0);
    group0Layout->addWidget(tabStripRow, 0);
    group0Layout->addWidget(group0Body, 1);

    // The editor groups live inside a horizontal splitter. With a single group
    // it holds only group 0's container and looks identical to before.
    _viewSplitter = new QSplitter(Qt::Horizontal, matrixArea);
    _viewSplitter->setChildrenCollapsible(false);
    _viewSplitter->setHandleWidth(2);
    _viewSplitter->addWidget(group0Container);

    QGridLayout *matrixAreaLayout = new QGridLayout(matrixArea);
    matrixAreaLayout->setContentsMargins(0, 0, 0, 0);
    matrixAreaLayout->addWidget(_viewSplitter, 0, 0, 1, 1);
    matrixAreaLayout->setColumnStretch(0, 1);
    matrixArea->setLayout(matrixAreaLayout);

    bool screenLocked = _settings->value("screen_locked", false).toBool();
    mw_matrixWidget->setScreenLocked(screenLocked);
    int div = _settings->value("div", 2).toInt();
    mw_matrixWidget->setDiv(div);

    // VelocityArea. Holds a horizontal _velocitySplitter that mirrors _viewSplitter,
    // so each editor group gets its own velocity / controller lane aligned under it.
    // With a single group the splitter holds only the left panel and looks identical
    // to before the split feature.
    QWidget *velocityArea = new QWidget(leftSplitter);
    velocityArea->setContentsMargins(0, 0, 0, 0);
    leftSplitter->addWidget(velocityArea);

    QHBoxLayout *velocityAreaLayout = new QHBoxLayout(velocityArea);
    velocityAreaLayout->setContentsMargins(0, 0, 0, 0);
    velocityAreaLayout->setSpacing(0);
    _velocitySplitter = new QSplitter(Qt::Horizontal, velocityArea);
    _velocitySplitter->setChildrenCollapsible(false);
    _velocitySplitter->setHandleWidth(2);
    velocityAreaLayout->addWidget(_velocitySplitter);
    velocityArea->setLayout(velocityAreaLayout);

    // Keep the velocity lanes aligned with the editor panes: dragging either
    // splitter handle moves the other. setSizes() does not emit splitterMoved, so
    // there is no feedback loop.
    connect(_viewSplitter, &QSplitter::splitterMoved, this,
            [this](int, int) { syncVelocitySplitterFromView(); });
    connect(_velocitySplitter, &QSplitter::splitterMoved, this,
            [this](int, int) {
                if (_viewSplitter && _velocitySplitter &&
                    _velocitySplitter->count() == _viewSplitter->count()) {
                    _viewSplitter->setSizes(_velocitySplitter->sizes());
                }
            });

    // Left velocity panel = [ control | primary MiscWidget | dummy scrollbar ], the
    // classic layout. The dummy vertical scrollbar keeps the lane exactly as wide as
    // the matrix view (whose own vertical scrollbar occupies that strip).
    QWidget *leftMiscPanel = new QWidget();
    QGridLayout *leftMiscLayout = new QGridLayout(leftMiscPanel);
    leftMiscLayout->setContentsMargins(0, 0, 0, 0);
    leftMiscLayout->setHorizontalSpacing(6);
    _miscWidgetControl = new QWidget(leftMiscPanel);
    _miscWidgetControl->setFixedWidth(110 - leftMiscLayout->horizontalSpacing());
    leftMiscLayout->addWidget(_miscWidgetControl, 0, 0, 1, 1);
    // there is a Scrollbar on the right side of the velocityWidget doing
    // nothing but making the VelocityWidget as big as the matrixWidget
    QScrollBar *scrollNothing = new QScrollBar(Qt::Vertical, leftMiscPanel);
    scrollNothing->setMinimum(0);
    scrollNothing->setMaximum(0);
    leftMiscLayout->addWidget(scrollNothing, 0, 2, 1, 1);
    leftMiscLayout->setColumnStretch(1, 1);
    leftMiscLayout->setRowStretch(0, 1);
    leftMiscPanel->setLayout(leftMiscLayout);
    _velocitySplitter->addWidget(leftMiscPanel);

    // Lyric Timeline area (between velocity and scrollbar)
    _lyricArea = new QWidget(leftSplitter);
    _lyricArea->setContentsMargins(0, 0, 0, 0);
    QGridLayout *lyricAreaLayout = new QGridLayout(_lyricArea);
    lyricAreaLayout->setContentsMargins(0, 0, 0, 0);
    lyricAreaLayout->setHorizontalSpacing(6);

    QLabel *lyricLabel = new QLabel(tr("Lyrics"), _lyricArea);
    lyricLabel->setFixedWidth(110 - lyricAreaLayout->horizontalSpacing());
    lyricLabel->setAlignment(Qt::AlignCenter);
    QFont lyricLabelFont = lyricLabel->font();
    lyricLabelFont.setBold(true);
    lyricLabel->setFont(lyricLabelFont);
    lyricAreaLayout->addWidget(lyricLabel, 0, 0, 1, 1);

    _lyricTimeline = new LyricTimelineWidget(mw_matrixWidget, _lyricArea);
    lyricAreaLayout->addWidget(_lyricTimeline, 0, 1, 1, 1);

    QScrollBar *lyricScrollNothing = new QScrollBar(Qt::Vertical, _lyricArea);
    lyricScrollNothing->setMinimum(0);
    lyricScrollNothing->setMaximum(0);
    lyricAreaLayout->addWidget(lyricScrollNothing, 0, 2, 1, 1);

    lyricAreaLayout->setRowStretch(0, 1);
    _lyricArea->setLayout(lyricAreaLayout);
    _lyricArea->setMinimumHeight(0);
    _lyricArea->setMaximumHeight(200);
    _lyricArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    leftSplitter->addWidget(_lyricArea);

    // Phase 32.3: FFXIV Voice Load Lane (read-only graph beneath the lyric timeline)
    _voiceLaneArea = new QWidget(leftSplitter);
    _voiceLaneArea->setContentsMargins(0, 0, 0, 0);
    QGridLayout *voiceLaneAreaLayout = new QGridLayout(_voiceLaneArea);
    voiceLaneAreaLayout->setContentsMargins(0, 0, 0, 0);
    voiceLaneAreaLayout->setHorizontalSpacing(6);

    QLabel *voiceLaneLabel = new QLabel(tr("FFXIV\nVoices"), _voiceLaneArea);
    voiceLaneLabel->setFixedWidth(110 - voiceLaneAreaLayout->horizontalSpacing());
    voiceLaneLabel->setAlignment(Qt::AlignCenter);
    QFont voiceLaneFont = voiceLaneLabel->font();
    voiceLaneFont.setBold(true);
    voiceLaneLabel->setFont(voiceLaneFont);
    voiceLaneAreaLayout->addWidget(voiceLaneLabel, 0, 0, 1, 1);

    _voiceLaneWidget = new FfxivVoiceLaneWidget(mw_matrixWidget, _voiceLaneArea);
    voiceLaneAreaLayout->addWidget(_voiceLaneWidget, 0, 1, 1, 1);
    // v2.1.0 #1: right-click on an overflow range opens the Auto-Fit dialog
    // pre-filled with that range.
    connect(_voiceLaneWidget, &FfxivVoiceLaneWidget::autoFitRangeRequested,
            this, &MainWindow::autoFitVoiceLoadRange);

    QScrollBar *voiceLaneScrollNothing = new QScrollBar(Qt::Vertical, _voiceLaneArea);
    voiceLaneScrollNothing->setMinimum(0);
    voiceLaneScrollNothing->setMaximum(0);
    voiceLaneAreaLayout->addWidget(voiceLaneScrollNothing, 0, 2, 1, 1);

    voiceLaneAreaLayout->setRowStretch(0, 1);
    _voiceLaneArea->setLayout(voiceLaneAreaLayout);
    _voiceLaneArea->setMinimumHeight(0);
    _voiceLaneArea->setMaximumHeight(120);
    _voiceLaneArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    // 1.6.1 (UX-VOICE-LANE-002): initial visibility is decided by the
    // shared (always-show OR auto+ffxiv-on) rule, applied centrally in
    // updateVoiceLaneVisibility(). The View menu actions are wired up
    // later in createMenubar(); they will reapply the same rule on toggle.
    updateVoiceLaneVisibility();
    leftSplitter->addWidget(_voiceLaneArea);

    // Create horizontal scrollbar container as separate splitter widget - but make it non-resizable
    QWidget *scrollBarArea = new QWidget(leftSplitter);
    scrollBarArea->setContentsMargins(0, 0, 0, 0);
    scrollBarArea->setFixedHeight(20);
    scrollBarArea->setMinimumHeight(20);
    scrollBarArea->setMaximumHeight(20);
    scrollBarArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    leftSplitter->addWidget(scrollBarArea);
    
    // Make scrollbar area completely non-collapsible and non-resizable
    leftSplitter->setCollapsible(leftSplitter->count() - 1, false);
    leftSplitter->handle(leftSplitter->count() - 1)->setDisabled(true);
    leftSplitter->handle(leftSplitter->count() - 1)->hide();
    
    // Ensure the handle between matrixArea and velocityArea remains functional
    // and has higher priority than the scrollbar area
    if (leftSplitter->count() >= 2) {
        leftSplitter->handle(0)->setEnabled(true);
        leftSplitter->handle(0)->show();
        leftSplitter->handle(0)->raise(); // Bring to front for priority over scrollbar
    }
    
    hori = new QScrollBar(Qt::Horizontal, scrollBarArea);
    hori->setMinimum(0);
    hori->setValue(0);
    hori->setSingleStep(500);
    hori->setPageStep(5000);
    
    QHBoxLayout *scrollBarLayout = new QHBoxLayout(scrollBarArea);
    scrollBarLayout->setContentsMargins(110, 0, 0, 0); // Align with matrix widget
    scrollBarLayout->addWidget(hori);
    scrollBarArea->setLayout(scrollBarLayout);

    // Create MiscWidget
    QWidget *miscContainer;

    if (useHardwareAcceleration) {
        // Use direct OpenGL acceleration
        // Connect MiscWidget to the internal MatrixWidget for data access
        OpenGLMiscWidget *openglMisc = new OpenGLMiscWidget(mw_matrixWidget, _settings, leftMiscPanel);
        _miscWidget = openglMisc->getMiscWidget(); // Get the internal MiscWidget for data access
        _miscWidgetContainer = openglMisc; // Store the displayed widget for UI operations
        miscContainer = openglMisc;
        // Direct OpenGL acceleration - no separate accelerator needed
        qDebug() << "Created MiscWidget with direct OpenGL acceleration";
    } else {
        // Use software rendering
        _miscWidget = new MiscWidget(mw_matrixWidget, leftMiscPanel);
        _miscWidgetContainer = _miscWidget; // Same widget for both data and UI
        miscContainer = _miscWidget;
        // Software rendering - no accelerator needed
        qDebug() << "Created MiscWidget with software rendering";
    }

    _miscWidget->setContentsMargins(0, 0, 0, 0);
    leftMiscLayout->addWidget(miscContainer, 0, 1, 1, 1);

    // controls for velocity widget
    _miscControlLayout = new QGridLayout(_miscWidgetControl);
    _miscControlLayout->setHorizontalSpacing(0);
    {
        // The column is as narrow as the piano keys: the lists get all of it,
        // and a tooltip has the text that does not fit.
        QMargins margins = _miscControlLayout->contentsMargins();
        margins.setLeft(qMin(margins.left(), 4));
        margins.setRight(qMin(margins.right(), 4));
        _miscControlLayout->setContentsMargins(margins);
    }
    //_miscWidgetControl->setContentsMargins(0,0,0,0);
    //_miscControlLayout->setContentsMargins(0,0,0,0);
    _miscWidgetControl->setLayout(_miscControlLayout);
    _miscMode = new QComboBox(_miscWidgetControl);
    for (int i = 0; i < MiscModeEnd; i++) {
        _miscMode->addItem(MiscWidget::modeToString(i));
    }
    _miscMode->view()->setMinimumWidth(_miscMode->minimumSizeHint().width());
    //_miscControlLayout->addWidget(new QLabel("Mode:", _miscWidgetControl), 0, 0, 1, 3);
    _miscControlLayout->addWidget(_miscMode, 1, 0, 1, 3);
    connect(_miscMode, SIGNAL(currentIndexChanged(int)), this, SLOT(changeMiscMode(int)));

    //_miscControlLayout->addWidget(new QLabel("Control:", _miscWidgetControl), 2, 0, 1, 3);
    _miscController = new QComboBox(_miscWidgetControl);
    for (int i = 0; i < 128; i++) {
        QString name = MidiFile::controlChangeName(i);
        // decided on the English name, shown in the interface language
        if (MidiFile::controlChangeNameEnglish(i) == QLatin1String("undefined")) {
            _miscController->addItem(QString::number(i) + ": ");
        } else {
            _miscController->addItem(QString::number(i) + ": " + name);
        }
    }
    _miscController->view()->setMinimumWidth(_miscController->minimumSizeHint().width());
    _miscControlLayout->addWidget(_miscController, 3, 0, 1, 3);
    connect(_miscController, SIGNAL(currentIndexChanged(int)), _miscWidgetContainer, SLOT(setControl(int)));

    //_miscControlLayout->addWidget(new QLabel("Channel:", _miscWidgetControl), 4, 0, 1, 3);
    _miscChannel = new QComboBox(_miscWidgetControl);
    // 16 MIDI channels (0-15) - the old bound of 15 made channel 15's velocities
    // and controllers unreachable in the lower lane.
    for (int i = 0; i < 16; i++) {
        _miscChannel->addItem(tr("Channel %1").arg(i));
    }
    _miscChannel->view()->setMinimumWidth(_miscChannel->minimumSizeHint().width());
    _miscControlLayout->addWidget(_miscChannel, 5, 0, 1, 3);
    connect(_miscChannel, SIGNAL(currentIndexChanged(int)), _miscWidgetContainer, SLOT(setChannel(int)));
    _miscControlLayout->setRowStretch(6, 1);
    for (QComboBox *combo : {_miscMode, _miscController, _miscChannel}) {
        combo->setToolTip(combo->currentText());
        connect(combo, &QComboBox::currentTextChanged, combo, &QWidget::setToolTip);
    }
    _miscMode->setCurrentIndex(0);
    _miscChannel->setEnabled(false);
    _miscController->setEnabled(false);

    setSingleMode = new QAction(tr("Single mode"), this);
    Appearance::setActionIcon(setSingleMode, ":/run_environment/graphics/tool/misc_single.png");
    setSingleMode->setCheckable(true);
    setFreehandMode = new QAction(tr("Free-hand mode"), this);
    Appearance::setActionIcon(setFreehandMode, ":/run_environment/graphics/tool/misc_freehand.png");
    setFreehandMode->setCheckable(true);
    setLineMode = new QAction(tr("Line mode"), this);
    Appearance::setActionIcon(setLineMode, ":/run_environment/graphics/tool/misc_line.png");
    setLineMode->setCheckable(true);

    QActionGroup *group = new QActionGroup(this);
    group->setExclusive(true);
    group->addAction(setSingleMode);
    group->addAction(setFreehandMode);
    group->addAction(setLineMode);
    setSingleMode->setChecked(true);
    connect(group, SIGNAL(triggered(QAction*)), this, SLOT(selectModeChanged(QAction*)));

    QToolButton *btnSingle = new QToolButton(_miscWidgetControl);
    btnSingle->setDefaultAction(setSingleMode);
    QToolButton *btnHand = new QToolButton(_miscWidgetControl);
    btnHand->setDefaultAction(setFreehandMode);
    QToolButton *btnLine = new QToolButton(_miscWidgetControl);
    btnLine->setDefaultAction(setLineMode);

    _miscControlLayout->addWidget(btnSingle, 9, 0, 1, 1);
    _miscControlLayout->addWidget(btnHand, 9, 1, 1, 1);
    _miscControlLayout->addWidget(btnLine, 9, 2, 1, 1);

    // Set the sizes of leftSplitter
    leftSplitter->setStretchFactor(0, 8);  // matrixArea
    leftSplitter->setStretchFactor(1, 1);  // velocityArea
    leftSplitter->setStretchFactor(2, 0);  // lyricArea (collapsible)
    leftSplitter->setStretchFactor(3, 0);  // scrollBarArea (fixed height, non-resizable)

    // Start with lyric timeline at a reasonable default height (60px)
    QList<int> leftSizes;
    leftSizes << 600 << 120 << 60 << 20;
    leftSplitter->setSizes(leftSizes);

    // Track
    tracksWidget = new QWidget(upperTabWidget);
    QGridLayout *tracksLayout = new QGridLayout(tracksWidget);
    tracksWidget->setLayout(tracksLayout);
    QToolBar *tracksTB = new QToolBar(tracksWidget);
    tracksTB->setIconSize(QSize(20, 20));
    tracksLayout->addWidget(tracksTB, 0, 0, 1, 1);

    QAction *newTrack = new QAction(tr("Add track"), this);
    Appearance::setActionIcon(newTrack, ":/run_environment/graphics/tool/add.png");
    connect(newTrack, SIGNAL(triggered()), this,
            SLOT(addTrack()));
    tracksTB->addAction(newTrack);

    tracksTB->addSeparator();

    _allTracksAudible = new QAction(tr("All tracks audible"), this);
    Appearance::setActionIcon(_allTracksAudible, ":/run_environment/graphics/tool/all_audible.png");
    connect(_allTracksAudible, SIGNAL(triggered()), this,
            SLOT(unmuteAllTracks()));
    tracksTB->addAction(_allTracksAudible);

    _allTracksMute = new QAction(tr("Mute all tracks"), this);
    Appearance::setActionIcon(_allTracksMute, ":/run_environment/graphics/tool/all_mute.png");
    connect(_allTracksMute, SIGNAL(triggered()), this,
            SLOT(muteAllTracks()));
    tracksTB->addAction(_allTracksMute);

    tracksTB->addSeparator();

    _allTracksVisible = new QAction(tr("Show all tracks"), this);
    Appearance::setActionIcon(_allTracksVisible, ":/run_environment/graphics/tool/all_visible.png");
    connect(_allTracksVisible, SIGNAL(triggered()), this,
            SLOT(allTracksVisible()));
    tracksTB->addAction(_allTracksVisible);

    _allTracksInvisible = new QAction(tr("Hide all tracks"), this);
    Appearance::setActionIcon(_allTracksInvisible, ":/run_environment/graphics/tool/all_invisible.png");
    connect(_allTracksInvisible, SIGNAL(triggered()), this,
            SLOT(allTracksInvisible()));
    tracksTB->addAction(_allTracksInvisible);

    _trackWidget = new TrackListWidget(tracksWidget);
    connect(_trackWidget, SIGNAL(trackRenameClicked(int)), this, SLOT(renameTrack(int)), Qt::QueuedConnection);
    connect(_trackWidget, SIGNAL(trackRemoveClicked(int)), this, SLOT(removeTrack(int)), Qt::QueuedConnection);
    connect(_trackWidget, SIGNAL(trackClicked(MidiTrack*)), this, SLOT(editTrackAndChannel(MidiTrack*)), Qt::QueuedConnection);

    tracksLayout->addWidget(_trackWidget, 1, 0, 1, 1);
    upperTabWidget->addTab(tracksWidget, tr("Tracks"));

    // Channels
    channelsWidget = new QWidget(upperTabWidget);
    QGridLayout *channelsLayout = new QGridLayout(channelsWidget);
    channelsWidget->setLayout(channelsLayout);
    QToolBar *channelsTB = new QToolBar(channelsWidget);
    channelsTB->setIconSize(QSize(20, 20));
    channelsLayout->addWidget(channelsTB, 0, 0, 1, 1);

    _allChannelsAudible = new QAction(tr("All channels audible"), this);
    Appearance::setActionIcon(_allChannelsAudible, ":/run_environment/graphics/tool/all_audible.png");
    connect(_allChannelsAudible, SIGNAL(triggered()), this, SLOT(unmuteAllChannels()));
    channelsTB->addAction(_allChannelsAudible);

    _allChannelsMute = new QAction(tr("Mute all channels"), this);
    Appearance::setActionIcon(_allChannelsMute, ":/run_environment/graphics/tool/all_mute.png");
    connect(_allChannelsMute, SIGNAL(triggered()), this, SLOT(muteAllChannels()));
    channelsTB->addAction(_allChannelsMute);

    channelsTB->addSeparator();

    _allChannelsVisible = new QAction(tr("Show all channels"), this);
    Appearance::setActionIcon(_allChannelsVisible, ":/run_environment/graphics/tool/all_visible.png");
    connect(_allChannelsVisible, SIGNAL(triggered()), this, SLOT(allChannelsVisible()));
    channelsTB->addAction(_allChannelsVisible);

    _allChannelsInvisible = new QAction(tr("Hide all channels"), this);
    Appearance::setActionIcon(_allChannelsInvisible, ":/run_environment/graphics/tool/all_invisible.png");
    connect(_allChannelsInvisible, SIGNAL(triggered()), this, SLOT(allChannelsInvisible()));
    channelsTB->addAction(_allChannelsInvisible);

    channelWidget = new ChannelListWidget(channelsWidget);
    connect(channelWidget, SIGNAL(channelStateChanged()), this, SLOT(updateChannelMenu()), Qt::QueuedConnection);
    // Mirror channel + track mutes onto the 3 authentic-SID voices, live during
    // emulation playback (channels 0-2 = SID voices 0-2).
    connect(channelWidget, &ChannelListWidget::channelStateChanged, this,
            [this] { syncSidVoiceMutes(file); });
    connect(channelWidget, SIGNAL(selectInstrumentClicked(int)), this, SLOT(setInstrumentForChannel(int)), Qt::QueuedConnection);
    channelsLayout->addWidget(channelWidget, 1, 0, 1, 1);
    upperTabWidget->addTab(channelsWidget, tr("Channels"));

    // terminal
    Terminal::initTerminal(_settings->value("start_cmd", "").toString(),
                           _settings->value("in_port", "").toString(),
                           _settings->value("out_port", "").toString());
    //upperTabWidget->addTab(Terminal::terminal()->console(), "Terminal");

    // Protocollist
    protocolWidget = new ProtocolWidget(lowerTabWidget);
    lowerTabWidget->addTab(protocolWidget, tr("Protocol"));

    // EventWidget
    _eventWidget = new EventWidget(lowerTabWidget);
    Selection::_eventWidget = _eventWidget;
    lowerTabWidget->addTab(_eventWidget, tr("Event"));
    MidiEvent::setEventWidget(_eventWidget);

#ifdef MIDIEDITOR_COLLAB_ENABLED
    {
        CollabHistoryWidget *collabHistory = new CollabHistoryWidget(lowerTabWidget);
        int collabTabIndex = lowerTabWidget->addTab(collabHistory, tr("Collaboration"));
        QTabWidget *tabBar = lowerTabWidget;
        auto refreshCollabTab = [tabBar, collabTabIndex]() {
            CollabService *svc = CollabService::instance();
            bool show = svc->isEnabled() && svc->hasCurrentFile();
            tabBar->setTabVisible(collabTabIndex, show);
        };
        refreshCollabTab();
        connect(CollabService::instance(), &CollabService::enabledChanged, this,
                [refreshCollabTab](bool) { refreshCollabTab(); });
        connect(CollabService::instance(), &CollabService::currentFileStateChanged, this,
                refreshCollabTab);
        // When the user clicks a hunk and the widget updates the global
        // Selection, repaint the piano roll so the highlight shows.
        connect(collabHistory, &CollabHistoryWidget::selectionApplied, this, [this]() {
            refreshMatrixView();
            if (eventWidget()) eventWidget()->reload();
        });

        // Phase 9.11 §15.3: in-session chat sidebar tab. Visible only
        // while a live session is active — outside a session there's
        // no transport to chat over. Unread-badge logic flips the tab
        // title to "Chat (N)" when messages arrive on another tab.
        _collabChatWidget = new CollabChatWidget(lowerTabWidget);
        int chatTabIndex = lowerTabWidget->addTab(_collabChatWidget, tr("Chat"));
        QTabWidget *tabBarCapture = lowerTabWidget;
        CollabChatWidget *chatCapture = _collabChatWidget;

        // Polish 2026-05-21 / theme-fix 2026-05-24: blink the Chat tab
        // while unread messages are pending and the user is on another
        // tab. Two parallel signals so it works in every theme:
        //   1. setTabTextColor() to accent orange — picked up by the
        //      Classic theme + any other Fusion-style build.
        //   2. A leading "● " marker prefixed to the tab text — picked
        //      up by ALL themes including the QSS-styled Sakura /
        //      MidiEditor AI themes, which override tabTextColor and
        //      previously left the blink invisible (reported 2026-05-24).
        // Both reset on tab activation or session end.
        _chatBlinkTimer = new QTimer(this);
        _chatBlinkTimer->setInterval(600);
        const QColor kBlinkAccent(QStringLiteral("#ff9933"));
        QTabBar *chatTabBar = lowerTabWidget->tabBar();
        // Remember the default color so we can restore it cleanly even
        // if a theme switch happens mid-session.
        QColor defaultColor = chatTabBar->tabTextColor(chatTabIndex);

        // Computes the current tab text given blink phase + unread count.
        // Captured by reference into the lambdas below so a changing
        // _chatUnreadCount always reflects in the next refresh.
        //
        // Bugfix 2026-05-24: toggle between a FILLED ● and a
        // HOLLOW ○ instead of inserting / removing the prefix every
        // tick. Both glyphs occupy the same width in every font Qt
        // ships with, so the tab no longer breathes wider/narrower on
        // every pulse — the visual change is just the glyph swap. The
        // no-unread state still has no prefix; the one-time width
        // jump on first-unread (Chat → ● Chat (1)) is unavoidable but
        // it's a single transition, not a continuous flicker.
        auto buildChatTabText = [this](bool blinkOn) {
            QString base = (_chatUnreadCount > 0)
                ? tr("Chat (%1)").arg(_chatUnreadCount)
                : tr("Chat");
            if (_chatUnreadCount == 0) return base;
            return (blinkOn ? QStringLiteral("● ") : QStringLiteral("○ ")) + base;
        };

        connect(_chatBlinkTimer, &QTimer::timeout, this,
                [this, tabBarCapture, chatTabBar, chatTabIndex,
                 kBlinkAccent, defaultColor, buildChatTabText]() {
                    _chatBlinkOn = !_chatBlinkOn;
                    chatTabBar->setTabTextColor(chatTabIndex,
                        _chatBlinkOn ? kBlinkAccent : defaultColor);
                    tabBarCapture->setTabText(chatTabIndex,
                        buildChatTabText(_chatBlinkOn));
                });
        auto stopChatBlink = [this, tabBarCapture, chatTabBar, chatTabIndex,
                              defaultColor, buildChatTabText]() {
            if (_chatBlinkTimer && _chatBlinkTimer->isActive())
                _chatBlinkTimer->stop();
            _chatBlinkOn = false;
            chatTabBar->setTabTextColor(chatTabIndex, defaultColor);
            // Restore the un-prefixed text in whichever form is current
            // (with or without unread count — caller may have just
            // cleared the count themselves).
            tabBarCapture->setTabText(chatTabIndex, buildChatTabText(false));
        };

        // Tab visibility + input-enable state both follow the live
        // session role: hidden + disabled while idle, visible + enabled
        // otherwise. Pre-existing scrollback is wiped on every entry
        // into / exit from a session (no persistence per §15.3).
        auto refreshChatTab = [this, tabBarCapture, chatTabIndex, chatCapture,
                               stopChatBlink]() {
            bool active = (LanLiveSession::instance()->role()
                           != LanLiveSession::Role::Idle);
            tabBarCapture->setTabVisible(chatTabIndex, active);
            chatCapture->setInputEnabled(active);
            if (!active) {
                chatCapture->clearChat();
                // Reset any unread-count suffix + stop blinking.
                _chatUnreadCount = 0;
                tabBarCapture->setTabText(chatTabIndex, tr("Chat"));
                stopChatBlink();
            }
        };
        refreshChatTab();
        connect(LanLiveSession::instance(), &LanLiveSession::roleChanged,
                this, [refreshChatTab](LanLiveSession::Role) { refreshChatTab(); });

        // Incoming chat → append to the widget.
        connect(LanLiveSession::instance(), &LanLiveSession::chatMessageReceived,
                this, [chatCapture](const QString &mid, const QString &name,
                                    const QString &text, qint64 ts) {
                    chatCapture->appendMessage(mid, name, text, ts);
                });

        // Dropped-message toast for the host's own messages: the host
        // optimistically appended to the local chat widget before the
        // wire send, but handleIncomingChat then dropped it on the
        // 4 KB cap or the 200 ms-per-sender rate limit. Tell the user
        // so they know their message didn't make it out — peers see
        // nothing. (bughunter MEDIUM finding 2026-05-24)
        connect(LanLiveSession::instance(), &LanLiveSession::chatMessageDropped,
                this, [this](const QString &senderMid, const QString &reason) {
                    if (senderMid != CollabIdentity::machineId()) return;
                    statusBar()->showMessage(
                        tr("Your last chat message wasn't delivered (%1). "
                           "Other peers didn't see it.").arg(reason),
                        8000);
                });

        // Unread-badge: track when messages land while the chat tab
        // isn't the current one, and reset on tab activation. New
        // messages also kick off the blink-timer so the change is
        // visually obvious even if the user is focused elsewhere.
        // Tab text goes through buildChatTabText so the blink prefix
        // stays in sync regardless of which timer phase fires next.
        connect(chatCapture, &CollabChatWidget::newMessageArrived,
                this, [this, tabBarCapture, chatTabIndex, buildChatTabText]() {
                    if (tabBarCapture->currentIndex() == chatTabIndex) return;
                    _chatUnreadCount++;
                    // Start in the "attention" phase (filled circle) so
                    // the very first frame after a message arrives
                    // doesn't show the calm hollow form. The timer
                    // toggles from there.
                    _chatBlinkOn = true;
                    tabBarCapture->setTabText(chatTabIndex,
                        buildChatTabText(_chatBlinkOn));
                    if (_chatBlinkTimer && !_chatBlinkTimer->isActive())
                        _chatBlinkTimer->start();
                });
        connect(lowerTabWidget, &QTabWidget::currentChanged, this,
                [this, tabBarCapture, chatTabIndex, stopChatBlink](int idx) {
                    if (idx != chatTabIndex) return;
                    _chatUnreadCount = 0;
                    tabBarCapture->setTabText(chatTabIndex, tr("Chat"));
                    stopChatBlink();
                });
    }
#endif

    // below add two rows for choosing track/channel new events shall be assigned to
    chooserWidget = new QWidget(rightSplitter);
    chooserWidget->setMinimumWidth(350);
    rightSplitter->addWidget(chooserWidget);
    QGridLayout *chooserLayout = new QGridLayout(chooserWidget);
    QLabel *trackchannelLabel = new QLabel(tr("Add new events to ..."));
    chooserLayout->addWidget(trackchannelLabel, 0, 0, 1, 2);
    QLabel *channelLabel = new QLabel(tr("Channel: "), chooserWidget);
    chooserLayout->addWidget(channelLabel, 2, 0, 1, 1);
    _chooseEditChannel = new QComboBox(chooserWidget);
    for (int i = 0; i < 16; i++) {
        if (i == 9) _chooseEditChannel->addItem(tr("Percussion channel"));
        else _chooseEditChannel->addItem(tr("Channel %1").arg(i)); // TODO: Display channel instrument | UDP: But **file** is *nullptr*
    }
    connect(_chooseEditChannel, SIGNAL(activated(int)), this, SLOT(editChannel(int)));

    chooserLayout->addWidget(_chooseEditChannel, 2, 1, 1, 1);
    QLabel *trackLabel = new QLabel(tr("Track: "), chooserWidget);
    chooserLayout->addWidget(trackLabel, 1, 0, 1, 1);
    _chooseEditTrack = new QComboBox(chooserWidget);
    chooserLayout->addWidget(_chooseEditTrack, 1, 1, 1, 1);
    connect(_chooseEditTrack, SIGNAL(activated(int)), this, SLOT(editTrack(int)));
    chooserLayout->setColumnStretch(1, 1);
    // connect Scrollbars and Widgets
    // Connect to the actual displayed widget (OpenGL or software)
    // Phase 28 (editor groups): the shared scrollbars drive the FOCUSED pane, so
    // each side can be scrolled independently with the same bar. While a sync-lock
    // is on they always drive the LEFT (master) and mirror onto the secondary.
    // With no split, activeViewContainer() is the primary, so single-view scrolling
    // is unchanged.
    connect(hori, &QScrollBar::valueChanged, this, [this](int v) {
        if (_syncInProgress) return;
        if (_syncViews && _compareMatrixWidget) {
            _syncInProgress = true;
            QMetaObject::invokeMethod(_matrixWidgetContainer, "scrollXChanged", Q_ARG(int, v));
            if (!MidiPlayer::isPlaying()) _compareMatrixWidget->scrollXChanged(v);
            _syncInProgress = false;
        } else {
            QMetaObject::invokeMethod(activeViewContainer(), "scrollXChanged", Q_ARG(int, v));
        }
    });
    connect(vert, &QScrollBar::valueChanged, this, [this](int v) {
        if (_syncInProgress) return;
        if (_syncViews && _compareMatrixWidget) {
            _syncInProgress = true;
            QMetaObject::invokeMethod(_matrixWidgetContainer, "scrollYChanged", Q_ARG(int, v));
            if (!MidiPlayer::isPlaying()) _compareMatrixWidget->scrollYChanged(v);
            _syncInProgress = false;
        } else {
            QMetaObject::invokeMethod(activeViewContainer(), "scrollYChanged", Q_ARG(int, v));
        }
    });

    connect(channelWidget, SIGNAL(channelStateChanged()), matrixContainer, SLOT(update()));
    connect(mw_matrixWidget, SIGNAL(sizeChanged(int, int, int, int)), this, SLOT(matrixSizeChanged(int, int, int, int)));
    connect(mw_matrixWidget, SIGNAL(scrollChanged(int, int, int, int)), this, SLOT(scrollPositionsChanged(int, int, int, int)));

    setCentralWidget(central);

    // ChatGPT plan: the sign-in is one process-wide object (every AI client -
    // MidiPilot, Song Builder, the settings probe - shares its serialized token
    // refresh). Created here, on the GUI thread and after QApplication, and
    // registered as the credential provider BEFORE the MidiPilot panel exists:
    // the panel connects to it and its client reads the slot on every request.
    ChatGpt::setCredentials(ChatGptAuth::instance());

    // === MidiPilot Dock Widget (must be created before setupActions because View menu references it) ===
    _midiPilotWidget = new MidiPilotWidget(this);
    _midiPilotDock = new QDockWidget(tr("MidiPilot"), this);
    _midiPilotDock->setObjectName("midiPilotDock"); // Phase 37.2: targeted by brand QSS
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // MidiCreator (issue #16): MIDI-generation models
    // as surfaces of their own - tabs INSIDE the MidiPilot dock, so the
    // MidiPilot toggle opens and closes them all and the tab bar on top
    // switches between them: the chat, the Suno-style Song Plan (a song from a
    // description: the language model plans, the MIDI model composes) and the
    // MidiCreator with every knob of the generator.
    _midiCreatorWidget = new MidiCreatorWidget(this);
    _songPlanWidget = new SongPlanWidget(this);
    _midiPilotTabs = new QTabWidget(_midiPilotDock);
    _midiPilotTabs->setObjectName("midiPilotTabs");
    _midiPilotTabs->addTab(_midiPilotWidget, tr("MidiPilot"));
    _midiPilotTabs->addTab(_songPlanWidget, tr("Song Plan"));
    _midiPilotTabs->addTab(_midiCreatorWidget, tr("MidiCreator"));
    _midiPilotTabs->setTabToolTip(1, tr("A whole song from a description - the "
                                        "language model plans, the MIDI model composes"));
    _midiPilotTabs->setTabToolTip(2, tr("MIDI generation with music-generation models: continue, "
                                        "compose, re-pitch - several variants per run"));
    // Audio transcription: a recording in, a MIDI tab out.
    _transcribeWidget = new TranscribeWidget(this);
    _midiPilotTabs->addTab(_transcribeWidget, tr("Transcribe"));
    _midiPilotTabs->setTabToolTip(3, tr("Turns a recording into MIDI with a model that "
                                        "runs on this PC"));
    // A task manager for local models: samples only while the dock is open.
    _resourceMonitor = new ResourceMonitorWidget(this);
    _midiPilotTabs->addTab(_resourceMonitor, tr("Monitor", "tab name: the resource monitor"));
    _midiPilotTabs->setTabToolTip(4, tr("CPU, memory, GPU and video memory, and "
                                        "what the local model servers use"));
    connect(_midiPilotDock, &QDockWidget::visibilityChanged, _resourceMonitor,
            [this](bool visible) { _resourceMonitor->setActive(visible); });
    _midiPilotDock->setWidget(_midiPilotTabs);
#else
    _midiPilotDock->setWidget(_midiPilotWidget);
#endif
    _midiPilotDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    _midiPilotDock->setMinimumWidth(280);
    addDockWidget(Qt::RightDockWidgetArea, _midiPilotDock);
    _midiPilotDock->setVisible(false);

    connect(_midiPilotWidget, &MidiPilotWidget::requestRepaint, this, [this]() {
        // Invalidate the cached pixmap so the matrix redraws from current MidiFile data.
        // Without this, update() just repaints the stale cache (normally invalidated
        // only by Protocol::actionFinished which doesn't fire mid-agent-run).
        // The pointers are null after performEarlyCleanup(), which pumps the event
        // loop and can still dispatch a queued agent callback.
        if (mw_matrixWidget) mw_matrixWidget->registerRelayout();
        refreshMatrixView();
        refreshMiscView();
        _trackWidget->update();
    });

    // Create MCP Server early so the toolbar toggle widget can reference it
    _mcpServer = new McpServer(this);
    _mcpServer->setWidget(_midiPilotWidget);
    if (file) _mcpServer->setFile(file);
    // Phase 46: the FFXIV tool bundle appears/disappears with the mode, so
    // connected MCP clients must be told to refresh their tool list. This is
    // the notification the manual promised since the MCP server shipped -
    // broadcastToolsChanged() existed but nothing ever called it.
    connect(_midiPilotWidget, &MidiPilotWidget::ffxivModeChanged,
            _mcpServer, [this]() { _mcpServer->broadcastToolsChanged(); });
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // the generator tools come and go with their opt-in the same way
    connect(GeneratorService::instance(), &GeneratorService::aiToolsChanged,
            _mcpServer, [this]() { _mcpServer->broadcastToolsChanged(); });
#endif
    // v2.5.0: one status-bar line per MCP tool call. Until now an MCP client
    // was visible only through its Protocol entries - reads and file
    // operations (not undo steps) left no trace at all. Strings concatenated,
    // never .arg()-substituted (client names and paths are external input).
    connect(_mcpServer, &McpServer::toolCalled, this,
            [this](const QString &, const QString &client, const QString &toolName,
                   bool success, const QString &detail) {
        if (_shuttingDown) {
            return;
        }
        QString line = (client.isEmpty() ? QStringLiteral("MCP")
                                         : QStringLiteral("MCP (") + client + QLatin1Char(')'))
                       + QStringLiteral(": ") + toolName;
        if (!success) {
            line += QStringLiteral(" failed");
            if (!detail.isEmpty()) {
                line += QStringLiteral(" — ") + detail.left(160);
            }
        } else if (!detail.isEmpty()) {
            line += QStringLiteral(" — ") + detail;
        }
        statusBar()->showMessage(line, success ? 5000 : 10000);
    });

    QWidget *buttons = setupActions(central);

    rightSplitter->setStretchFactor(0, 5);
    rightSplitter->setStretchFactor(1, 5);

    // Add the Widgets to the central Layout
    centralLayout->setSpacing(0);
    centralLayout->addWidget(buttons, 0, 0);
    centralLayout->addWidget(mainSplitter, 1, 0);
    centralLayout->setRowStretch(1, 1);
    central->setLayout(centralLayout);

    if (_settings->value("colors_from_channel", false).toBool()) {
        colorsByChannel();
    } else {
        colorsByTrack();
    }
    copiedEventsChanged();

    setAcceptDrops(true);

    currentTweakTarget = new TimeTweakTarget(this);
    selectionNavigator = new SelectionNavigator(this);

    // Initialize shared clipboard immediately
    initializeSharedClipboard();

    // Auto-save debounce: re-armed by every edit, fires only while the setting
    // is still on (AutoSaveScheduler re-reads it at fire time - the Performance
    // page writes the toggle without telling this window).
    _autoSave = new AutoSaveScheduler(_settings, this);
    connect(_autoSave, &AutoSaveScheduler::due, this, &MainWindow::performAutoSave);
    // Where documents without a file of their own are backed up - one backup
    // file each (startup recovery in loadInitFile() reads it).
    _untitledBackups = new UntitledBackupStore(
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/autosave");
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // A generation or a transcription is about to start: every document with
    // unsaved changes gets its backup now. Models that run inside the editor
    // take the whole process with them when they fail, and a song that is
    // built section by section starts one job per section - each start is a
    // checkpoint, and none of them waits for the edits to pause.
    auto checkpointEveryDocument = [this]() {
        if (_shuttingDown || !AutoSaveScheduler::enabledIn(_settings)) return;
        for (DocumentManager *m : {_documentManager, _group1Docs}) {
            for (int i = 0; m && i < m->count(); ++i) {
                Document *doc = m->at(i);
                if (doc) checkpointAutoSave(doc->file());
            }
        }
    };
    connect(GeneratorService::instance(), &GeneratorService::jobStarted, this,
            [checkpointEveryDocument](int) { checkpointEveryDocument(); });
    connect(TranscribeService::instance(), &TranscribeService::started, this, checkpointEveryDocument);
    // A variant was placed into a document for listening, or taken back out.
    connect(GeneratorService::instance(), &GeneratorService::tentativePreviewChanged, this,
            [this](MidiFile *f) {
        if (!f || _shuttingDown || !isDocumentOpen(f)) return;
        // The take-back restores the saved state of a document that only the
        // variant had changed, but it is an undo step like any other and has
        // just set the window's modified marker: show the document's state.
        if (f == file) {
            setWindowModified(!f->saved());
        }
        // The backup that was put off while the variant was in the document.
        if (_backupOwed.contains(f) && !hasListeningVariant(f)) {
            _backupOwed.remove(f);
            if (AutoSaveScheduler::enabledIn(_settings) && writeAutoSaveBackup(f)) {
                statusBar()->showMessage(tr("Auto-saved"), 3000);
            }
        }
    });
#endif

    // Apply widget size constraints based on settings
    applyWidgetSizeConstraints();

    // Status bar: persistent cursor/selection/chord labels
    _statusCursorLabel = new QLabel(this);
    _statusSelectionLabel = new QLabel(this);
    _statusChordLabel = new QLabel(this);
    _statusCursorLabel->setMinimumWidth(140);
    _statusSelectionLabel->setMinimumWidth(100);
    _statusChordLabel->setMinimumWidth(100);
    statusBar()->addPermanentWidget(_statusCursorLabel);
    statusBar()->addPermanentWidget(_statusSelectionLabel);
    statusBar()->addPermanentWidget(_statusChordLabel);

    // v2.2 #3: undo-memory readout, fed by a 1 Hz sampler (NOT by
    // actionFinished, which fires per protocol item - one erase-drag would
    // repaint it hundreds of times). Plain text, no colour thresholds: the
    // measurement phase decides bands, not a guess.
    _statusUndoLabel = new QLabel(this);
    // COUNTER-UNDOCHURN-001 + TABCLOSE-COUNTER-001 (documented, not fixed):
    // pressing Undo does NOT shrink the MB figure (undone snapshots stay
    // retained for Redo), and a closed tab's history stays allocated for the
    // session but leaves the figure (only open tabs are summed) - the label
    // under-reports after closes. Reclaim semantics belong to the future
    // history-cap work; see the roadmap's cap-policy section.
    _statusUndoLabel->setToolTip(tr("Undo history of the active document and the "
                                    "undo-snapshot memory of all open tabs "
                                    "(structural estimate; Task Manager shows more).\n"
                                    "It is a running total: it does not drop on Undo "
                                    "(undone steps stay in memory so Redo can restore "
                                    "them) and it does not drop when redo steps are "
                                    "discarded by a new edit - read it as an upper bound. "
                                    "Closed tabs leave the figure, but their history "
                                    "stays in memory until the app closes."));
    statusBar()->addPermanentWidget(_statusUndoLabel);
    _memorySampler = new QTimer(this);
    _memorySampler->setInterval(1000);
    connect(_memorySampler, &QTimer::timeout, this, &MainWindow::sampleUndoMemory);
    _memorySampler->start();

#ifdef MIDIEDITOR_COLLAB_ENABLED
    _statusLiveSessionLabel = new QLabel(this);
    _statusLiveSessionLabel->setStyleSheet(
        "QLabel { padding: 2px 8px; border-radius: 3px; "
        "background: #c33; color: white; font-weight: bold; }");
    _statusLiveSessionLabel->hide();
    statusBar()->addPermanentWidget(_statusLiveSessionLabel);

    auto refreshLiveLabel = [this]() {
        LanLiveSession *svc = LanLiveSession::instance();
        // Suffix for pending-review queue (Phase 9.5h, §11.10c).
        int pending = svc->pendingReviewHunkCount();
        const QString reviewPart = pending > 0
            ? tr("%n pending review", "live session status: hunks waiting for review", pending)
            : QString();
        // Phase 9.9e §15.2: Show-mode indicator suffix. 🎩 = presenter,
        // 👀 = viewer (with the presenter's display name when known).
        // Empty in Edit mode. Placed before reviewSuffix so the visual
        // hierarchy reads "session → role → review state".
        QString showPart;
        if (svc->mode() == LanLiveSession::SessionMode::Show) {
            if (svc->isPresenter()) {
                showPart = tr("🎩 PRESENTING");
            } else {
                // Resolve the presenter's display name from the peer
                // list (host-side) or fall back to the host name (joiner
                // side when the presenter is the host) or the raw
                // machineId prefix.
                QString presenterName;
                if (svc->role() == LanLiveSession::Role::Hosting) {
                    for (const auto &p : svc->connectedPeerInfo()) {
                        if (p.first == svc->presenterMachineId()) {
                            presenterName = LanLiveSession::peerNameForScreen(p.second);
                            break;
                        }
                    }
                } else if (svc->role() == LanLiveSession::Role::Joined) {
                    // On a joiner: if the presenter is the host, use the
                    // host's display name. Otherwise we don't have a
                    // peer-list (the joiner only sees the host), so fall
                    // back to a short machineId.
                    presenterName = svc->hostDisplayName();
                }
                if (presenterName.isEmpty()) {
                    presenterName = svc->presenterMachineId().left(8);
                }
                showPart = tr("👀 Watching %1").arg(presenterName);
            }
        }
        // The parts of the label in a row: "session  •  role  •  review".
        const auto withParts = [showPart, reviewPart](const QString &core) {
            QString label = core;
            for (const QString &part : {showPart, reviewPart}) {
                if (!part.isEmpty()) {
                    label = tr("%1  •  %2", "live session status: two parts of the label").arg(label, part);
                }
            }
            return label;
        };
        // Transport tag: musicians don't think in LAN/WAN, so surface it
        // as Local/Online (Plan §11.10k).
        QString transportTag;
        switch (svc->transport()) {
            case LanLiveSession::Transport::Lan:  transportTag = tr("Local");  break;
            case LanLiveSession::Transport::Wan:  transportTag = tr("Online"); break;
            case LanLiveSession::Transport::None: transportTag = QString();    break;
        }
        QString prefix = transportTag.isEmpty()
            ? tr("● LIVE", "live session status")
            : tr("● LIVE [%1]", "live session status; %1 = Local or Online").arg(transportTag);
        switch (svc->role()) {
            case LanLiveSession::Role::Hosting: {
                int n = svc->peerCount();
                QString core = (n == 0)
                    ? tr("%1: hosting (%2) — waiting for peers").arg(prefix, svc->pairingCode())
                    : tr("%1: hosting (%2) — %n peer(s)", nullptr, n).arg(prefix, svc->pairingCode());
                _statusLiveSessionLabel->setText(withParts(core));
                _statusLiveSessionLabel->show();
                break;
            }
            case LanLiveSession::Role::Joined:
                _statusLiveSessionLabel->setText(
                    withParts(tr("%1: joined %2").arg(prefix, svc->hostDisplayName())));
                _statusLiveSessionLabel->show();
                break;
            case LanLiveSession::Role::Idle:
                _statusLiveSessionLabel->hide();
                break;
        }
    };
    connect(LanLiveSession::instance(), &LanLiveSession::roleChanged,
            this, [refreshLiveLabel](LanLiveSession::Role) { refreshLiveLabel(); });
    connect(LanLiveSession::instance(), &LanLiveSession::peerCountChanged,
            this, [refreshLiveLabel](int) { refreshLiveLabel(); });
    connect(LanLiveSession::instance(), &LanLiveSession::peerLabelsChanged,
            this, refreshLiveLabel);
    connect(LanLiveSession::instance(), &LanLiveSession::pendingReviewChanged,
            this, [refreshLiveLabel](int) { refreshLiveLabel(); });

    // Phase 9.9c §15.2: Show Mode viewer lock. Single applier — refreshes
    // the matrix editing lock + (later) tool-button enable state from
    // the live session's current mode + presenter pointer. Re-invoked on
    // every signal that could move the lock state: role changes
    // (joining/leaving), hat transfers, and the host's own takeover.
    auto applyShowModeLock = [this]() {
        LanLiveSession *svc = LanLiveSession::instance();
        bool shouldLock =
            (svc->role() != LanLiveSession::Role::Idle)
            && (svc->mode() == LanLiveSession::SessionMode::Show)
            && !svc->isPresenter();
        if (mw_matrixWidget) mw_matrixWidget->setEditingLocked(shouldLock);
        // WHY: the secondary editor group was never covered by this lock, so a
        // Show-mode viewer kept a fully editable pane there. Keep the comparison
        // sync-lock's read-only state when the viewer lock lifts.
        _showModeViewerLocked = shouldLock;
        if (_compareMatrixWidget) _compareMatrixWidget->setEditingLocked(shouldLock || _syncViews);
        if (_midiPilotWidget) _midiPilotWidget->setShowModeLocked(shouldLock);
        // Phase 9.9c §15.2 (Show-mode polish 2026-05-21): disable the
        // top-level edit / tools / midi menus while we're a viewer.
        // Mouse interaction in the matrix is already blocked by
        // setEditingLocked, but menu-driven actions (Tempo Conversion,
        // Channel Fixer, Quantize, etc.) wrote directly via Protocol
        // — they'd produce local edits that diverge from the rest of
        // the session. Greyed-out menus also surface visually that
        // the editor is in view-only mode.
        const bool menusEnabled = !shouldLock;
        if (_editMenuForShowLock)
            _editMenuForShowLock->menuAction()->setEnabled(menusEnabled);
        if (_toolsMenuForShowLock)
            _toolsMenuForShowLock->menuAction()->setEnabled(menusEnabled);
        if (_midiMenuForShowLock)
            _midiMenuForShowLock->menuAction()->setEnabled(menusEnabled);
        // Polish 2026-05-21: also disable the toolbar widget. Menu-
        // disable only greys out the menu-action — the same QActions
        // are also bound to toolbar buttons (Channel Fixer, Explode
        // Chords, Split Channels, etc.) AND to global keyboard
        // shortcuts. The QActions stay individually enabled (we'd have
        // to enumerate them all to flip each one), so disabling the
        // toolbar widget container is the simplest catch-all. Playback
        // controls live in the toolbar too, but the matching menu
        // actions in `Playback` stay enabled, so the Space-bar
        // play/pause shortcut still works for local audio preview.
        if (_toolbarWidget) _toolbarWidget->setEnabled(menusEnabled);
    };
    connect(LanLiveSession::instance(), &LanLiveSession::roleChanged,
            this, [applyShowModeLock](LanLiveSession::Role) { applyShowModeLock(); });
    // Phase 28: lock the tab UI to a single document while a live session runs
    // (collab is single-doc), and unlock it when the session ends.
    connect(LanLiveSession::instance(), &LanLiveSession::roleChanged, this,
            [this](LanLiveSession::Role r) { setCollabTabLock(r != LanLiveSession::Role::Idle); });
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // The generator features are refused for as long as a live session runs:
    // what they place - a variant that is only in the document for listening
    // too - would reach every peer as an edit, and their results open tabs in
    // an editor that is locked to one document. The service asks this before
    // every start (it outlives the window, so the check holds no pointer to
    // it), and what was under way when a session begins is ended first.
    GeneratorService::instance()->setLiveSessionCheck([]() {
        return LanLiveSession::instance()->role() != LanLiveSession::Role::Idle;
    });
    connect(LanLiveSession::instance(), &LanLiveSession::roleChanged, this,
            [this](LanLiveSession::Role r) {
                if (r != LanLiveSession::Role::Idle) settleGeneratorForLiveSession();
            });
#endif
    connect(LanLiveSession::instance(), &LanLiveSession::hatTransferred,
            this, [applyShowModeLock, refreshLiveLabel](const QString &, const QString &, const QString &) {
                applyShowModeLock();
                refreshLiveLabel();
            });
    connect(LanLiveSession::instance(), &LanLiveSession::joined,
            this, [applyShowModeLock](const QString &) { applyShowModeLock(); });
    // bugfix 2026-05-21: sessionModeChanged is the authoritative trigger
    // — it fires AFTER sessionWelcome has been processed on the joiner
    // (joined fires too early, when _mode is still the Edit default).
    // Drive both the lock and the status-bar indicator off of it.
    connect(LanLiveSession::instance(), &LanLiveSession::sessionModeChanged,
            this, [applyShowModeLock, refreshLiveLabel]() {
                applyShowModeLock();
                refreshLiveLabel();
            });
    applyShowModeLock();

    // Phase 9.9f §15.2: presenter-side viewState broadcast on scroll.
    // The connect is unconditional — broadcastLocalViewState bails out
    // silently when not in Show mode / not the presenter. The throttle
    // in LanLiveSession coalesces a rapid drag-scroll burst into one
    // wire frame per 250 ms.
    connect(mw_matrixWidget, &MatrixWidget::scrollChanged, this,
            [this](int, int, int, int) { broadcastLocalViewState(); });
    // Viewer-side: apply the presenter's viewState when it lands.
    connect(LanLiveSession::instance(), &LanLiveSession::viewStateReceived,
            this, [this](const LiveSession::ViewportState &vp,
                         const QVector<bool> &tracks,
                         const QVector<bool> &channels) {
                applyRemoteViewState(vp, tracks, channels);
            });
    // Show-mode playback trigger from the presenter: seek to the
    // presenter's cursor tick then start / stop the local player.
    // _applyingRemotePlayback flag prevents the local play() / stop()
    // from re-broadcasting back to the presenter.
    connect(LanLiveSession::instance(), &LanLiveSession::playbackTriggerReceived,
            this, [this](const QString &action, int tickPosition) {
                if (!file) return;
                // QScopedValueRollback so re-entry (e.g. the modal
                // CompleteMidiSetupDialog play() opens spinning a
                // nested event loop that processes another inbound
                // trigger) restores the flag to the OUTER scope's
                // value, not unconditionally false. Without this an
                // inner cleanup would clear the flag while the outer
                // call is still running, and a concurrent local
                // user click would wrongly broadcast. (bughunter
                // MEDIUM finding 2026-05-24)
                QScopedValueRollback<bool> guard(_applyingRemotePlayback, true);
                if (action == QLatin1String("start")) {
                    if (tickPosition >= 0) file->setCursorTick(tickPosition);
                    play();
                } else if (action == QLatin1String("stop")) {
                    stop();
                }
            });
    // Also: when the presenter newly takes the hat (mode changes, hat
    // transfers), send an initial viewState so any current viewer
    // adopts the now-active view immediately. The throttle absorbs
    // the duplicate if the presenter scrolls right after.
    connect(LanLiveSession::instance(), &LanLiveSession::sessionModeChanged,
            this, [this]() { broadcastLocalViewState(); });
    // Phase 9.9f §15.2 (extension 2026-05-21): tool-change observer.
    // Wire a static callback (Tool.h doesn't depend on QObject) that
    // pushes a broadcast whenever the local user picks a new tool.
    // The function-pointer pattern keeps the tool module decoupled
    // from MainWindow / collab; the lambda → static-bridge pattern
    // captures `this` implicitly via the static MainWindow pointer
    // — instead we read s_mainWindowForTool below and avoid any
    // captures. Live for the rest of the process; never unregistered
    // because there's only ever one MainWindow.
    static MainWindow *s_mainWindowForTool = this;
    Tool::setToolChangedCallback(+[](EditorTool *) {
        if (s_mainWindowForTool) s_mainWindowForTool->broadcastLocalViewState();
    });

    refreshLiveLabel();
#endif

    // Load initial file immediately - no need for artificial delay
    loadInitFile();

    // Phase 28: the initial document's tab is added to the bar during the
    // constructor, before the nested splitter/tab-strip is first laid out, so
    // the QTabBar can cache a zero geometry and not paint that first tab until a
    // later relayout. Re-sync the active group's bar from its manager once the
    // event loop is running so the startup tab is reliably visible.
    QTimer::singleShot(0, this, [this] {
        if (_documentTabBar && _documentManager && _documentManager->count() > 0) {
            rebuildTabBar(_documentTabBar, _documentManager);
        }
        // Same fix for the secondary group when a session was restored into it:
        // its tab bar was also populated before the first layout, so re-sync it
        // too (otherwise the restored group-1 tabs stay unpainted until a later
        // relayout - the "tabs missing after a theme-change restart" symptom).
        if (_group1TabBar && _group1Docs && _group1Docs->count() > 0) {
            rebuildTabBar(_group1TabBar, _group1Docs);
        }
        // A restored split starts focused on the primary group - set the dim state.
        updateActiveGroupHighlight();
    });

    // Start MCP Server if enabled in settings (server object created earlier, before setupActions)
    if (_settings->value("MCP/enabled", false).toBool()) {
        quint16 mcpPort = _settings->value("MCP/port", 9420).toInt();
        QString mcpToken = _settings->value("MCP/auth_token").toString();
        if (!mcpToken.isEmpty())
            _mcpServer->setAuthToken(mcpToken);
        _mcpServer->start(mcpPort);
    }

    // Check for updates silently on startup (1.6.1 / upstream 366a92f:
    // can be disabled via Performance Settings -> Updates).
    if (_settings->value("updater/check_on_startup", true).toBool()) {
        QTimer::singleShot(2000, this, [this](){ checkForUpdates(true); });
    }
}

MainWindow::~MainWindow() {
    // Ensure proper cleanup order to prevent QRhi resource leaks and QPixmap errors
    qDebug() << "MainWindow: Starting destructor cleanup sequence";

    // Drop the engine-switch stop hook so a late handover can't call stop() on
    // a half-destroyed window (the hook captured `this`).
    C64Mode::setStopPlaybackHook(nullptr);

    // Perform early cleanup if it hasn't been done already
    performEarlyCleanup();

    // Gives the untitled backup folder's lock back. The backups themselves
    // stay unless closeEvent() removed them (every document was asked about).
    delete _untitledBackups;
    _untitledBackups = nullptr;

    // ChatGPT plan: no client may reach the sign-in any more (the slot is read per
    // request), then it goes while QApplication still lives - it aborts its own
    // network replies and zeroes the tokens it holds in memory. The requests
    // themselves were stopped in beginShutdown().
    ChatGpt::setCredentials(nullptr);
    ChatGptAuth::destroyInstance();

    // Clean up shared clipboard resources
    SharedClipboard::instance()->cleanup();

    // Clean up static appearance resources to prevent QPixmap/QColor issues after QApplication shutdown
    Appearance::cleanup();
    InstrumentDefinitions::cleanup();

    qDebug() << "MainWindow: Destructor cleanup sequence completed";
}

void MainWindow::beginShutdown() {
    // Idempotent: closeEvent() calls this as soon as the close is committed,
    // the destructor path reaches it again through performEarlyCleanup().
    if (_shuttingDown) {
        return;
    }
    _shuttingDown = true;

    // From here on nothing may activate a document. performEarlyCleanup()
    // destroys the editor views, nulls their pointers and then pumps the event
    // loop; a tab click, an MCP switch_document or an agent step dispatched by
    // that pump used to run onDocumentTabChanged() -> activateDocument() ->
    // bindPrimaryView() into the null primary view (SP-01, external review
    // 2026-09-06). The tab slots and activateDocumentByListIndex() consult the
    // flag, so a call that is already queued sees it when it finally runs.
    //
    // And stop the sources. McpServer::stop() closes the listener and drops
    // every client socket; it waits on nothing - the server lives on this
    // thread, so a stop() from here can never block against a tool call that
    // sits in a BlockingQueuedConnection towards the GUI thread. The MidiPilot
    // abort only cancels the reply in flight (no-op when nothing is running).
    if (_mcpServer) {
        _mcpServer->stop();
    }
    if (_midiPilotWidget) {
        _midiPilotWidget->abortActiveRequest();
    }
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // The generator outlives the window (app-level singletons): a reply in
    // the pump below would place notes while the views are gone. Stop first -
    // it ends the builder's language-model pick too.
    SongBuilder::instance()->stop();
    // a plan request is not part of a build: its reply would fill the Song Plan
    // tab during teardown (aborted without waiting for the network)
    SongBuilder::instance()->cancelPlan();
    GeneratorService::instance()->cancel();
    TranscribeService::instance()->cancel();  // its result would open a tab
#endif
}

void MainWindow::performEarlyCleanup() {
    static bool cleanupPerformed = false;
    if (cleanupPerformed) {
        return; // Prevent multiple cleanup calls
    }
    cleanupPerformed = true;

    qDebug() << "MainWindow: Performing early OpenGL cleanup";

    // Destructor path (closeEvent already did this): refuse document activation
    // and stop the MCP server / MidiPilot request before the loop is pumped.
    beginShutdown();

    // Set shutdown flag immediately to prevent any QPixmap creation during cleanup
    Appearance::setShuttingDown(true);

    // Drop the engine-switch stop hook here too (the destructor clears it as
    // well, but closeEvent runs this function long before the destructor): it
    // captured `this` and calls stop(), which the processEvents() below could
    // otherwise dispatch into the half-torn-down window.
    C64Mode::setStopPlaybackHook(nullptr);

    // Sever the transport wiring BEFORE stopping playback. MidiPlayer::stop()
    // below makes the player thread emit playerStopped() from its OWN thread, so
    // every main-thread receiver gets a QUEUED metacall that MidiPlayer's
    // QThread::wait() cannot drain. The processEvents() at the end of this
    // function would then dispatch MainWindow::stop() (connected in play() and in
    // the record path) AFTER the container pointers below have been nulled -
    // which used to crash on `_matrixWidgetContainer->update()`. Cutting the
    // connections here means the metacall is never posted at all. The player
    // thread also drives the lyric timeline / voice lane / visualizers, whose
    // queued repaints would otherwise land on freed state for the same reason.
    if (PlayerThread *player = MidiPlayer::playerThread()) {
        disconnect(player, nullptr, this, nullptr);
        if (_lyricTimeline) disconnect(player, nullptr, _lyricTimeline, nullptr);
        if (_voiceLaneWidget) disconnect(player, nullptr, _voiceLaneWidget, nullptr);
        if (_lyricVisualizer) disconnect(player, nullptr, _lyricVisualizer, nullptr);
        if (_visualizer) disconnect(player, nullptr, _visualizer, nullptr);
        if (_timeDisplay) disconnect(player, nullptr, _timeDisplay, nullptr);
    }

    // Stop any ongoing MIDI operations first
    if (MidiPlayer::isPlaying()) {
        MidiPlayer::stop();
    }

    // End any ongoing MIDI input recording
    if (MidiInput::recording()) {
        MidiInput::endInput(nullptr); // Pass nullptr since we're just stopping, not saving
    }

    // Detach everything that caches the primary MatrixWidget before it is
    // destroyed with its OpenGL wrapper. The tool statics are read by
    // EventMoveTool/SizeChangeTool/StandardTool (setCursor, activeEvents), and
    // the lyric/voice lanes dereference their cached pointer from paintEvent -
    // all of which the processEvents() below can still reach.
    const bool destroyingPrimaryView =
        qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer) != nullptr;
    if (destroyingPrimaryView) {
        EditorTool::setOpenGLContainer(nullptr);
        // Only drop the tool target if it IS the pane about to die - the second
        // editor group is a plain widget that outlives this function.
        if (EditorTool::currentMatrixWidget() == mw_matrixWidget) {
            EditorTool::setMatrixWidget(nullptr);
        }
        if (_lyricTimeline) _lyricTimeline->detachMatrixWidget();
        if (_voiceLaneWidget) _voiceLaneWidget->detachMatrixWidget();
    }

    // Clean up OpenGL widgets explicitly while OpenGL context is still valid.
    // The misc lane goes FIRST: its internal MiscWidget holds the matrix widget
    // that the block below destroys. Deleted IN PLACE: the setParent(nullptr)
    // that used to precede the delete moved the widget to its own top-level
    // window, which makes Qt destroy and recreate its OpenGL context - so the
    // "still valid" context was already gone when the destructor ran (SP-02).
    // The widget releases its GPU resources on its own context (see
    // OpenGLPaintWidget::releaseGlResources).
    if (_miscWidgetContainer && _miscWidgetContainer != _miscWidget) {
        qDebug() << "MainWindow: Early cleanup of OpenGL misc widget";
        delete _miscWidgetContainer;
        _miscWidgetContainer = nullptr;
        _miscWidget = nullptr;
    }

    if (OpenGLMatrixWidget *openglMatrix = qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer)) {
        qDebug() << "MainWindow: Early cleanup of OpenGL matrix widget";
        delete openglMatrix;
        _matrixWidgetContainer = nullptr;
        mw_matrixWidget = nullptr;
        // matrixWidget() returns `_activeView ? _activeView : mw_matrixWidget`, so a
        // stale _activeView pointing at the just-deleted inner widget would dangle
        // (processEvents() below can still dispatch a queued MidiPilot callback). Drop
        // it so the nullptr fallback is restored.
        _activeView = nullptr;
    }

    // Force immediate processing of any pending events
    QApplication::processEvents(QEventLoop::AllEvents);

    qDebug() << "MainWindow: Early OpenGL cleanup completed";
}

void MainWindow::refreshMatrixView() {
    // Never call mw_matrixWidget->update() for this: under hardware acceleration
    // that is the hidden inner widget of the OpenGL wrapper and Qt drops the
    // request, leaving the GPU surface on the previous frame. The container is
    // the visible widget in both modes (it IS mw_matrixWidget in software mode).
    if (_matrixWidgetContainer) {
        _matrixWidgetContainer->update();
    } else if (mw_matrixWidget) {
        mw_matrixWidget->update();
    }
}

void MainWindow::refreshMiscView() {
    if (_miscWidgetContainer) {
        _miscWidgetContainer->update();
    } else if (_miscWidget) {
        _miscWidget->update();
    }
}

void MainWindow::initializeSharedClipboard() {
    // Initialize shared clipboard
    SharedClipboard::instance()->initialize();

    // Update paste action state to check shared clipboard
    copiedEventsChanged();
}

void MainWindow::updatePasteActionState() {
    // Simple check - enable paste if shared clipboard is available
    if (_pasteAction && EventTool::copiedEvents->size() == 0) {
        SharedClipboard *clipboard = SharedClipboard::instance();
        bool sharedClipboardAvailable = clipboard->initialize();
        _pasteAction->setEnabled(sharedClipboardAvailable);
    }
}

void MainWindow::loadInitFile() {
    // The per-tab view states of a restart the editor made itself belong to
    // this start only, whichever way it opens (a file, a recovered backup or
    // the session): left in the settings they would reach a later start.
    const QVariantList views = _settings->value("session/views").toList();
    _settings->remove("session/views");

    // Launched with a specific file (double-click / --open): just open it.
    // Otherwise reopen the previous session (tabs + split) if there is one.
    bool opened = true;
    if (_initFile != "") {
        loadFile(_initFile);
    } else {
        opened = restoreSession(views);
    }

    // Backups of documents without a file that a crash left behind come back
    // as tabs of their own IN ADDITION to the file or the session - recovering
    // one used to skip both, and the next quit then stored a session without
    // the tabs that were never reopened. Only the blank document is left out
    // when something was recovered (it would be a spurious extra tab).
    const bool recovered = checkAutoSaveRecovery();
    if (!opened && !recovered) {
        newFile();
    }

    // The velocity / controller lane mirrors the matrix via a separate splitter and
    // the matrix's pixel mapping. At startup the matrix/splitter geometry isn't final
    // until the window is shown and laid out, and a programmatic split/scroll restore
    // does NOT emit splitterMoved - so the lane can start out horizontally misaligned
    // with the notes until the user nudges a splitter. Re-sync the velocity splitter
    // and recompute the matrices once the layout settles, then repaint the lanes.
    QTimer::singleShot(0, this, [this]() {
        syncVelocitySplitterFromView();
        if (mw_matrixWidget) mw_matrixWidget->calcSizes();
        if (_compareMatrixWidget) _compareMatrixWidget->calcSizes();
        refreshMatrixView();
        refreshMiscView();
        if (_compareMisc) _compareMisc->update();
    });
}

void MainWindow::dropEvent(QDropEvent *ev) {
    highlightDropGroup(nullptr); // clear any drag-over highlight
    hideFileDropOverlay();

    // Phase 28 (editor groups): a tab dragged out of a DocumentTabBar and
    // dropped on a pane's EDITOR AREA (i.e. not precisely on a tab bar, which
    // handles its own positional drop) moves into the group under the cursor,
    // appended. This makes the whole pane a drop target, so moving a tab to the
    // other group is forgiving (no need to hit the thin tab strip exactly).
    if (ev->mimeData()->hasFormat(DocumentTabBar::tabMimeType())) {
        DocumentTabBar *src = qobject_cast<DocumentTabBar *>(ev->source());
        if (src) {
            const int srcIndex =
                ev->mimeData()->data(DocumentTabBar::tabMimeType()).toInt();
            MatrixWidget *targetView = viewAtWindowPos(ev->position().toPoint());
            DocumentTabBar *targetBar =
                (targetView == _compareMatrixWidget)
                    ? qobject_cast<DocumentTabBar *>(_group1TabBar)
                    : qobject_cast<DocumentTabBar *>(_documentTabBar);
            // A pane drop appends to THAT group. Ignore a drop on the source's
            // own pane - it would otherwise yank the tab to the end for no reason
            // (the user was aiming at the other group and missed).
            if (targetBar && targetBar != src) {
                ev->acceptProposedAction();
                onTabMoveRequested(src, srcIndex, targetBar, targetBar->count());
            }
        }
        return;
    }

    // A dropped file opens a tab (a recording: the Transcribe tab, which ends
    // in one): not while a live collaboration session keeps the editor on one
    // document - nor may the drop move the focus to the other pane.
    if (_collabTabsLocked) {
        statusBar()->showMessage(tr("Tabs are locked for the live collaboration session"), 4000);
        return;
    }

    // Otherwise: a file/URL drop -> open in the group under the cursor (when
    // split, not just whichever group happens to be focused). That group's view
    // is focused just before loadFile -> openInNewTab opens into it - and only
    // for a document: a recording opens no tab, and the view must not move away
    // from the active document (zoom, the scroll bars and the toolbar would act
    // on different panes).
    MatrixWidget *target = viewAtWindowPos(ev->position().toPoint());

    QList<QUrl> urls = ev->mimeData()->urls();
    foreach(QUrl url, urls) {
        QString newFile = url.toLocalFile();
        if (!newFile.isEmpty()) {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
            // a recording is not a document: it goes to the Transcribe tab
            if (TranscribeService::isAudioFile(newFile)) {
                showTranscribe(newFile);
                break;
            }
#endif
            // a file of no type the editor opens (a PDF, a video): said, not read as MIDI
            if (!opensAsDocument(newFile)) {
                statusBar()->showMessage(tr("%1 cannot be opened. %2")
                                             .arg(QFileInfo(newFile).fileName(), openableFilesText()),
                                         8000);
                break;
            }
            MatrixWidget *previousView = _activeView;
            MidiFile *previousFile = file;
            if (target) {
                _activeView = target;
            }
            loadFile(newFile);
            // nothing was opened (an unreadable file, a cancelled prompt): the focus
            // stays with the pane of the document that is still active
            if (file == previousFile && _activeView == target && previousView) {
                _activeView = previousView;
            }
            break;
        }
    }
}

void MainWindow::dragEnterEvent(QDragEnterEvent *ev) {
    ev->accept();
    updateFileDropOverlay(ev->mimeData(), ev->position().toPoint());
}

QWidget *MainWindow::fileDropArea(const QPoint &windowPos) const {
    // split: the group the file opens in; otherwise the whole editor area
    if (MatrixWidget *target = viewAtWindowPos(windowPos)) {
        return target == _compareMatrixWidget ? _group1Container : _group0Container;
    }
    return _group0Container ? _group0Container : centralWidget();
}

void MainWindow::updateFileDropOverlay(const QMimeData *mime, const QPoint &windowPos) {
    // a tab moved between the groups has its own highlight; only files get the card
    if (!mime || mime->hasFormat(DocumentTabBar::tabMimeType()) || !mime->hasUrls()) {
        hideFileDropOverlay();
        return;
    }
    QString path;
    int files = 0;
    for (const QUrl &url : mime->urls()) {
        if (!url.isLocalFile()) continue;
        ++files;
        if (path.isEmpty()) path = url.toLocalFile();
    }
    if (path.isEmpty()) {
        hideFileDropOverlay();
        return;
    }
    QWidget *area = fileDropArea(windowPos);
    if (!area) return;
    if (_fileDropOverlay && _fileDropOverlay->isVisible() && area == _fileDropArea) return;  // unchanged

    const QString name = QFileInfo(path).fileName();
    const QString more = files > 1 ? QStringLiteral("\n") + tr("Only the first of the %n files opens.", nullptr, files)
                                   : QString();
    QString title, detail;
    bool ok = true;
    if (_collabTabsLocked) {
        title = tr("Tabs are locked");
        detail = tr("The live collaboration session keeps the editor on one document.");
        ok = false;
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    } else if (TranscribeService::isAudioFile(path)) {
        const QString reason = TranscribeService::unreadableReason(path).display();
        if (reason.isEmpty()) {
            title = tr("Drop to transcribe");
            detail = name + QStringLiteral("\n\n") + tr("The recording goes to the Transcribe tab.");
        } else {
            title = tr("This recording cannot be read");
            detail = name + QStringLiteral("\n\n") + reason;
            ok = false;
        }
#endif
    } else {
        const bool split = viewAtWindowPos(windowPos) != nullptr;
        if (opensAsDocument(path)) {
            title = tr("Drop to open");
            detail = name + QStringLiteral("\n\n")
                     + (split ? tr("Opens in a new tab in this group.") : tr("Opens in a new tab."));
        } else {
            title = tr("This file type cannot be opened");
            detail = name + QStringLiteral("\n\n") + openableFilesText();
            ok = false;
        }
    }
    if (!_fileDropOverlay) _fileDropOverlay = new DropOverlay(this);
    // the area as it looks, before the card covers it
    _fileDropOverlay->hide();
    const QPixmap snapshot = area->grab();
    _fileDropArea = area;
    const QRect geometry(area->mapTo(this, QPoint(0, 0)), area->size());
    _fileDropOverlay->present(geometry, snapshot, title, detail + more, ok);
}

bool MainWindow::opensAsDocument(const QString &path) {
    const QFileInfo info(path);
    if (info.isDir()) return false;
    const QString suffix = info.suffix().toLower();
    if (suffix == QLatin1String("mid") || suffix == QLatin1String("midi") || suffix == QLatin1String("kar")
        || suffix == QLatin1String("smf") || ImportFormats::isImportOnly(path)) {
        return true;
    }
    // Any other name - none, "Prelude No.1", "song.mid.bak", a .autosave copy: a
    // Standard MIDI File says so in its first bytes (the loader reads no RIFF/RMID).
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;
    const QByteArray head = f.read(4);
    return head == QByteArrayLiteral("MThd");
}

QString MainWindow::openableFilesText() {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    return tr("The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and "
              "SID files, and recordings for Transcribe.");
#else
    return tr("The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and "
              "SID files.");
#endif
}

void MainWindow::hideFileDropOverlay() {
    if (_fileDropOverlay) _fileDropOverlay->hide();
    _fileDropArea = nullptr;
}

void MainWindow::dragMoveEvent(QDragMoveEvent *ev) {
    // split: the card follows the group the file would open in
    if (_fileDropOverlay && _fileDropOverlay->isVisible()) {
        updateFileDropOverlay(ev->mimeData(), ev->position().toPoint());
    }
    // Highlight the editor group the drop would go into (only meaningful when
    // split). Falls back to no highlight when there is a single group.
    if (_group1Container) {
        MatrixWidget *target = viewAtWindowPos(ev->position().toPoint());
        highlightDropGroup(target == _compareMatrixWidget ? _group1Container
                           : target == mw_matrixWidget    ? _group0Container
                                                          : nullptr);

        // For a TAB drag, also show the insertion caret at the append position
        // of the target group's bar - so the landing spot is visible while the
        // cursor is still over the editor area, not only once it reaches the bar.
        // (Over the bar itself, the bar's own dragMove shows the precise caret.)
        if (ev->mimeData()->hasFormat(DocumentTabBar::tabMimeType())) {
            DocumentTabBar *g0 = qobject_cast<DocumentTabBar *>(_documentTabBar);
            DocumentTabBar *g1 = qobject_cast<DocumentTabBar *>(_group1TabBar);
            DocumentTabBar *targetBar = (target == _compareMatrixWidget) ? g1 : g0;
            if (g0) {
                (g0 == targetBar) ? g0->showAppendDropIndicator() : g0->clearDropIndicator();
            }
            if (g1) {
                (g1 == targetBar) ? g1->showAppendDropIndicator() : g1->clearDropIndicator();
            }
        }
    }
    ev->accept();
}

void MainWindow::dragLeaveEvent(QDragLeaveEvent *ev) {
    highlightDropGroup(nullptr);
    hideFileDropOverlay();
    if (DocumentTabBar *g0 = qobject_cast<DocumentTabBar *>(_documentTabBar)) {
        g0->clearDropIndicator();
    }
    if (DocumentTabBar *g1 = qobject_cast<DocumentTabBar *>(_group1TabBar)) {
        g1->clearDropIndicator();
    }
    ev->accept();
}

MatrixWidget *MainWindow::viewAtWindowPos(const QPoint &windowPos) const {
    if (!_group1Container || !_compareMatrixWidget || _group1Collapsed ||
        !_group1Container->isVisible()) {
        return nullptr; // not split (or collapsed) -> single (primary) group
    }
    const QPoint inG1 = _group1Container->mapFrom(const_cast<MainWindow *>(this), windowPos);
    if (_group1Container->rect().contains(inG1)) {
        return _compareMatrixWidget;
    }
    return mw_matrixWidget;
}

void MainWindow::highlightDropGroup(QWidget *target) {
    if (target == _dropHighlightTarget) {
        return; // unchanged - dragMoveEvent fires continuously
    }
    _dropHighlightTarget = target;
    const QString accent = QStringLiteral("#3daee9");
    if (_group0Container) {
        _group0Container->setStyleSheet(
            QStringLiteral("#editorGroup0 { border: 2px solid %1; }")
                .arg(target == _group0Container ? accent : QStringLiteral("transparent")));
    }
    if (_group1Container) {
        _group1Container->setStyleSheet(
            QStringLiteral("#editorGroup1 { border: 2px solid %1; }")
                .arg(target == _group1Container ? accent : QStringLiteral("transparent")));
    }
}

void MainWindow::scrollPositionsChanged(int startMs, int maxMs, int startLine,
                                        int maxLine) {
    // Phase 28 (editor groups): both panes' inner views are connected here, but
    // only the pane the shared scrollbars represent (the focused one, or the left
    // master in sync) may write to them - otherwise the unfocused pane's scroll
    // would fight the bars. With no split this is always the primary.
    if (QObject::sender() == nullptr || QObject::sender() == scrollbarSourceInner()) {
        hori->setMinimum(0);
        hori->setMaximum(maxMs);
        // Force startMs to 0 if it's very close to 0 to eliminate dead space
        int clampedStartMs = (startMs < 10) ? 0 : startMs;
        hori->setValue(clampedStartMs);
        vert->setMaximum(maxLine);
        vert->setValue(startLine);
    }
    // Phase 28: the comparison sync-lock mirrors scroll onto the secondary via
    // the hori/vert valueChanged handlers (setValue above triggers them), which
    // also covers dragging the bottom scrollbar.
#ifdef MIDIEDITOR_COLLAB_ENABLED
    // Phase 9.9f §15.2: shadow the current viewport so the
    // presenter-side viewState broadcast can read it later. We don't
    // broadcast directly here — the actionFinished signal already does
    // (visibility changes), and a dedicated lambda connected to
    // mw_matrixWidget->scrollChanged handles the scroll case.
    // Phase 28: only the PRIMARY (shared collab document) feeds this shadow -
    // a secondary compare pane must never overwrite the broadcast viewport.
    if (QObject::sender() == nullptr || QObject::sender() == mw_matrixWidget) {
        _viewStartMs   = startMs;
        _viewMaxMs     = maxMs;
        _viewStartLine = startLine;
        _viewMaxLine   = maxLine;
    }
#endif
}

#ifdef MIDIEDITOR_COLLAB_ENABLED
void MainWindow::broadcastLocalViewState() {
    if (!file) return;
    // Skip while we're applying a remote view-state — otherwise the
    // remote scroll would trigger our scrollChanged → broadcast →
    // host re-broadcast → us, looping forever.
    if (_applyingRemoteViewState) return;

    LiveSession::ViewportState vp;
    vp.startMs   = _viewStartMs;
    vp.maxMs     = _viewMaxMs;
    vp.startLine = _viewStartLine;
    vp.maxLine   = _viewMaxLine;
    // bugfix 2026-05-21 (user report): ship the zoom factors too,
    // so the viewer can run applyZoom() BEFORE scrollYChanged. Without
    // this, the viewer's wider visible-line count made scrollYChanged
    // clamp startLineY to 0 ("top of piano roll"), regardless of
    // where the presenter actually was.
    if (mw_matrixWidget) {
        vp.scaleX = mw_matrixWidget->currentScaleX();
        vp.scaleY = mw_matrixWidget->currentScaleY();
        // Fit-to-focus extents (2026-05-21 follow-up): ship the host's
        // visible-region end coordinates. Viewer uses these to fit
        // its own viewport to the SAME content area, independent of
        // window size. Without this the 1:1 scroll mirror snapped to
        // "top" whenever the viewer's window was wider than the host.
        vp.focusEndMs   = mw_matrixWidget->visibleEndMs();
        vp.focusEndLine = mw_matrixWidget->visibleEndLine();
    }
    // Phase 9.9f extension 2026-05-21: include the presenter's edit
    // cursor + active tool name so viewers see where the host is
    // working and which tool they're using.
    vp.cursorTick = file->cursorTick();
    EditorTool *t = Tool::currentTool();
    // The tool travels as its identifier; the English name stays for
    // viewers on older versions (Phase 54) - never this interface's words.
    if (t) {
        vp.activeToolName = t->toolName().english();
        vp.activeToolId = t->toolId();
    }
    // Selection mirror (user follow-up, 2026-05-21): ship the
    // presenter's selected events as identity tuples so the viewer
    // can highlight the same notes. Empty when nothing's selected.
    QList<MidiEvent *> sel = Selection::instance()->selectedEvents();
    vp.selectedEvents.reserve(sel.size());
    for (MidiEvent *ev : sel) {
        if (!ev) continue;
        LiveSession::ViewportState::SelectedEventId id;
        id.tick    = ev->midiTime();
        id.channel = ev->channel();
        id.line    = ev->line();
        id.type    = ev->typeString();
        vp.selectedEvents.append(id);
    }

    QVector<bool> tracks, channels;
    tracks.reserve(file->numTracks());
    for (int i = 0; i < file->numTracks(); i++) {
        MidiTrack *t = file->track(i);
        // hiddenByUser(): broadcast the DOCUMENT's visibility, so a local
        // view-only overlay (playability focus mode) is not pushed onto every
        // viewer - and the viewer's setHiddenSilent writes the same flag back
        // (FOCUS-DEADEYE-001).
        tracks.append(t ? !t->hiddenByUser() : true);
    }
    channels.reserve(16);
    for (int i = 0; i < 16; i++) {
        MidiChannel *c = file->channel(i);
        channels.append(c ? c->visible() : true);
    }
    LanLiveSession::instance()->broadcastViewState(vp, tracks, channels);
}

void MainWindow::applyRemoteViewState(
        const LiveSession::ViewportState &viewport,
        const QVector<bool> &trackVisibility,
        const QVector<bool> &channelVisibility) {
    if (!file) return;
    // QScopedValueRollback so a nested re-entry (e.g. updateAll() or a
    // setCursorTick callback chain that spins a transient event loop)
    // restores the flag to the OUTER scope's value rather than
    // unconditionally clearing it on the inner return. See the parallel
    // fix in the playbackTriggerReceived lambda above. (bughunter
    // MEDIUM finding 2026-05-24)
    QScopedValueRollback<bool> guard(_applyingRemoteViewState, true);
    // Visibility first — fires no signals (silent setters), so we
    // batch them then issue a single repaint at the end.
    for (int i = 0; i < trackVisibility.size() && i < file->numTracks(); i++) {
        MidiTrack *t = file->track(i);
        if (t) t->setHiddenSilent(!trackVisibility[i]);
    }
    for (int i = 0; i < channelVisibility.size() && i < 16; i++) {
        MidiChannel *c = file->channel(i);
        if (c) c->setVisibleSilent(channelVisibility[i]);
    }
    if (mw_matrixWidget) {
        // Fit-to-focus mode (preferred design choice,
        // 2026-05-21): when the wire frame carries focus extents,
        // resize the local viewport to fit the presenter's visible
        // region. Computes the right scale locally based on the
        // VIEWER's pixel geometry, so window/zoom mismatches no
        // longer push startLineY to 0.
        const bool haveFocusExtents = (viewport.focusEndMs   >= 0
                                       && viewport.focusEndLine >= 0
                                       && viewport.focusEndMs   > viewport.startMs
                                       && viewport.focusEndLine > viewport.startLine);
        if (haveFocusExtents) {
            mw_matrixWidget->fitToFocus(viewport.startMs,
                                         viewport.focusEndMs,
                                         viewport.startLine,
                                         viewport.focusEndLine);
        } else {
            // Legacy fallback (initial-v1.7.2 builds without focus
            // extents): mirror scale + scroll 1:1. Imperfect when
            // window sizes differ but better than nothing.
            mw_matrixWidget->applyZoom(viewport.scaleX, viewport.scaleY);
            mw_matrixWidget->scrollXChanged(viewport.startMs);
            mw_matrixWidget->scrollYChanged(viewport.startLine);
        }
    }
    // Edit-cursor (Phase 9.9f extension 2026-05-21): mirror the
    // presenter's cursorTick so the viewer's playhead / edit-marker
    // sits on the same beat as the host's. -1 = "unknown" sentinel —
    // skip then so a legacy frame doesn't snap our cursor to position
    // -1 (which would error).
    if (viewport.cursorTick >= 0) {
        file->setCursorTick(viewport.cursorTick);
    }
    // Active tool indicator (Phase 9.9f extension 2026-05-21): a
    // transient status-bar message telling the viewer which tool the
    // presenter is using. Re-fires on every viewState update — the
    // status bar's auto-clear timeout means it stays visible while
    // the presenter is active, then fades when the throttle stops.
    // Our own name for the presenter's tool; the received name when the
    // presenter sent no identifier (older version) or one we don't know.
    const QString shownTool = ToolNames::shown(viewport.activeToolId, viewport.activeToolName);
    if (!shownTool.isEmpty()) {
        statusBar()->showMessage(
            tr("Presenter is using: %1").arg(shownTool), 3000);
    }

    // Selection mirror (2026-05-21): rebuild the local selection from
    // the presenter's tuples so the same notes appear highlighted.
    // Empty tuple list clears the selection. We scan each channel
    // once and check each event against the tuple set — O(N_events *
    // N_selected). For typical FFXIV sessions both are small; if it
    // ever becomes hot we can build a (tick, channel, line)→event
    // index once per frame.
    {
        QList<MidiEvent *> mirrored;
        if (!viewport.selectedEvents.isEmpty()) {
            // Build a fast lookup keyed on the tuple so the per-event
            // check is O(1) instead of O(N_selected).
            QSet<QString> wanted;
            wanted.reserve(viewport.selectedEvents.size());
            for (const auto &id : viewport.selectedEvents) {
                wanted.insert(QStringLiteral("%1|%2|%3|%4")
                                  .arg(id.tick).arg(id.channel)
                                  .arg(id.line).arg(id.type));
            }
            for (int ch = 0; ch < 19; ch++) {
                MidiChannel *c = file->channel(ch);
                if (!c) continue;
                for (MidiEvent *ev : c->eventMap()->values()) {
                    if (!ev) continue;
                    QString key = QStringLiteral("%1|%2|%3|%4")
                        .arg(ev->midiTime()).arg(ev->channel())
                        .arg(ev->line()).arg(ev->typeString());
                    if (wanted.contains(key)) mirrored.append(ev);
                }
            }
        }
        Selection::instance()->setSelectionSilent(mirrored);
    }

    // Force redraw + sidebar refresh so the visibility flips are seen.
    updateAll();
    // _applyingRemoteViewState restored automatically by guard at scope exit.
}
#endif

void MainWindow::setFile(MidiFile *newFile) {
    // Single-document "replace" path: swap the one open document for newFile
    // and destroy the old one. (Phase 28: opening files in tabs goes through
    // activateDocument + closeDocumentFile instead, so the active document is
    // not destroyed on switch.) Behaviour here is unchanged from before the
    // split: every caller passes a freshly-constructed MidiFile, so it is
    // activated exactly once and then the previous file is closed.
    MidiFile *oldFile = this->file;

    // Clear the outgoing selection. (Channel visibility is per-document since
    // 28.1c: a fresh document defaults to all-visible via setActiveFile, so no
    // global reset is needed here - and a reset would wrongly target whichever
    // document is currently active.)
    EventTool::clearSelection();

    activateDocument(newFile);

    // Keep the DocumentManager + tab strip in sync. setFile is the "replace
    // the active document" path: update the active document's file (and its
    // tab label), or create the very first document/tab if none exist yet
    // (startup). Other open tabs are untouched.
    if (_documentManager) {
        Document *active = _documentManager->active();
        if (active) {
            active->setFile(newFile);
            if (_documentTabBar && _documentManager->activeIndex() >= 0) {
                _suppressTabSignals = true;
                _documentTabBar->setTabText(_documentManager->activeIndex(), documentTitleDisplay(documentTabTitle(newFile)));
                _suppressTabSignals = false;
            }
        } else {
            Document *d = _documentManager->openAndActivate(newFile, documentTabTitle(newFile));
            if (_documentTabBar) {
                _suppressTabSignals = true;
                int idx = _documentTabBar->addTab(documentTitleDisplay(d->title()));
                _documentTabBar->setCurrentIndex(idx);
                _suppressTabSignals = false;
            }
        }
    }

    if (oldFile && oldFile != newFile) {
        closeDocumentFile(oldFile);
    }
}

void MainWindow::setActiveDocument(MidiFile *newFile) {
    // Phase 28 (B): rebind sidebars / globals / selection / tools / transport /
    // MidiPilot / MCP to the active (focused) document - WITHOUT touching any
    // editor view's file binding (the views are bound separately so two panes
    // can show different documents). activateDocument() adds the primary-view
    // rebind on top of this for the single-view / tab-switch path.
    //
    // The one-time, per-file signal wiring must run exactly once per MidiFile.
    // In the single-document replace path each file is activated once, so this
    // matches the historical behaviour; for tab switching it prevents the
    // connections from stacking up every time the user returns to a tab.
    const bool firstActivation = newFile && !_connectedFiles.contains(newFile);

    // The modeless Auto-Fit dialog is bound to one document - close it BEFORE
    // Selection::setFile rebinds the active selection, so its finished
    // handler cleans up the OLD document's preview selection instead of
    // wiping the new document's restored one.
    if (_autoFitDialog) {
        _autoFitDialog->close();
    }
    // Same rule for the playability workbench (Phase 46): its report holds
    // note pointers of ONE document.
    if (_playabilityDialog) {
        _playabilityDialog->close();
    }

    Selection::setFile(newFile);
    // Phase 28.1c: channel visibility is per-document; make this document's
    // state active before the panels (channelWidget etc.) read it below. A new
    // document defaults to all-visible; returning to one restores its state.
    ChannelVisibilityManager::instance().setActiveFile(newFile);

    Metronome::instance()->setFile(newFile);
    protocolWidget->setFile(newFile);
    channelWidget->setFile(newFile);
    _trackWidget->setFile(newFile);
    eventWidget()->setFile(newFile);

    Tool::setFile(newFile);
    _midiPilotWidget->onFileChanged(newFile);
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    if (_midiCreatorWidget) _midiCreatorWidget->onFileChanged(newFile);
#endif
    if (_mcpServer) _mcpServer->setFile(newFile);

    // The authentic-SID player is a singleton - rebind its source to the
    // active document (a .sid document keeps the original .sid as its path).
    // Without this it plays whatever .sid was opened LAST in every tab, even
    // after that tab is closed. Same-path guard: re-activating the same
    // document must not stop a running playback.
    {
        SidAudioPlayer *sid = SidAudioPlayer::instance();
        const QString sidPath =
            (newFile && newFile->path().toLower().endsWith(QStringLiteral(".sid")))
                ? newFile->path() : QString();
        if (sid->sourcePath() != sidPath)
            sid->setSource(sidPath);
    }

#ifdef MIDIEDITOR_COLLAB_ENABLED
    CollabService::instance()->onFileLoaded(newFile, newFile ? newFile->path() : QString());
#endif

    this->file = newFile;
    // v2.2 #3 (found during the undo-memory investigation): updateStatusBar()
    // exists only as a connect target of the per-file actionFinished, so after
    // a tab switch the cursor/selection/chord labels kept showing the PREVIOUS
    // document's numbers until the next edit. Refresh explicitly - AFTER the
    // member rebind above, which is what updateStatusBar() reads
    // (STATUSBAR-ORDER-001: it used to run before and fixed nothing).
    updateStatusBar();
    if (newFile) {
        setWindowTitle(QApplication::applicationName() + " v" + QApplication::applicationVersion() + " - " + newFile->path() + "[*]");
        // Phase 28 (editor groups): the "[*]" modified marker is window-global, so
        // on a tab switch it must be re-pointed at the newly-active document's
        // saved state - otherwise it keeps showing the PREVIOUS tab's dirty flag.
        setWindowModified(!newFile->saved());
    }

    // ----- one-time per-file signal wiring -------------------------------
    if (firstActivation) {
        _connectedFiles.insert(newFile);

        // Live track-mute -> authentic-SID voice mute (channels already covered
        // by channelWidget::channelStateChanged). MidiFile re-emits every track's
        // trackChanged() as its own - including tracks added AFTER this first
        // activation - so one file-level connection covers them all. A per-track
        // loop here would silently miss later-added tracks. Falls away when the
        // file is destroyed.
        connect(newFile, &MidiFile::trackChanged, this,
                [this] { syncSidVoiceMutes(file); });

        connect(newFile, SIGNAL(trackChanged()), this, SLOT(updateTrackMenu()));
        connect(newFile, SIGNAL(cursorPositionChanged()), channelWidget, SLOT(update()));
        // Phase 28: comparison sync-lock - mirror the active document's cursor
        // onto the secondary (read-only) view.
        connect(newFile, &MidiFile::cursorPositionChanged, this, &MainWindow::syncSecondaryCursor);
        // A length change must relayout the pane that actually SHOWS this file:
        // hard-wiring the primary container recalculated the wrong pane (and left
        // the right one's scroll range stale) for a document in editor group 1.
        connect(newFile, &MidiFile::recalcWidgetSize, this, [this, newFile]() {
            if (_compareMatrixWidget && _compareFile == newFile) {
                _compareMatrixWidget->calcSizes();
            }
            if (_matrixWidgetContainer && mw_matrixWidget && mw_matrixWidget->midiFile() == newFile) {
                QMetaObject::invokeMethod(_matrixWidgetContainer, "calcSizes");
            }
        });
        // WHY: the window's "[*]" marker belongs to the ACTIVE document only; an
        // agent/MCP edit on a background tab must re-arm auto-save but must not
        // dirty the title of a clean active document (markEditedFor checks).
        connect(newFile->protocol(), &Protocol::actionFinished, this,
                [this, newFile]() { markEditedFor(newFile); });
        // The track menus, the "Add new events to" track box and the edit track
        // follow any change of the track order - Clone, the split tools and the
        // MidiPilot/MCP track tools rearrange the list without a trackChanged()
        // (track-order review TR-01). One pointer-list compare per action.
        connect(newFile->protocol(), &Protocol::actionFinished, this, [this, newFile]() {
            if (file == newFile && _trackMenuOrder != *newFile->tracks()) {
                updateTrackMenu();
            }
        });
        connect(newFile->protocol(), SIGNAL(actionFinished()), eventWidget(), SLOT(reload()));
        connect(newFile->protocol(), SIGNAL(actionFinished()), this, SLOT(checkEnableActionsForSelection()));
        connect(newFile->protocol(), SIGNAL(actionFinished()), this, SLOT(updateStatusBar()));
#ifdef MIDIEDITOR_COLLAB_ENABLED
        // Phase 9.9f §15.2: piggyback on actionFinished to broadcast the
        // presenter's view-state (track/channel visibility primarily —
        // those changes go through Protocol via setHidden/setVisible).
        // broadcastViewState is internally guarded on role+mode+isPresenter,
        // so this connect is safe even outside Show mode (silent no-op).
        // The throttle in LanLiveSession coalesces rapid sequences.
        connect(newFile->protocol(), &Protocol::actionFinished, this,
                [this]() { broadcastLocalViewState(); });
        // Same for cursor moves — file emits cursorPositionChanged whenever
        // setCursorTick lands. Lets viewers see where the host is editing.
        connect(newFile, &MidiFile::cursorPositionChanged, this,
                [this]() { broadcastLocalViewState(); });
#endif
        // Refresh LyricManager from MIDI events after undo/redo so blocks stay in sync
        connect(newFile->protocol(), &Protocol::undoRedoPerformed, newFile->lyricManager(), &LyricManager::importFromTextEvents);
        // Update lyric timeline after undo/redo
        connect(newFile->protocol(), &Protocol::undoRedoPerformed, _lyricTimeline, QOverload<>::of(&QWidget::update));
        connect(newFile, SIGNAL(cursorPositionChanged()), this, SLOT(updateStatusBar()));
    }

    // ----- sidebar / aux-panel rebinds (every activation) ----------------
    // NB: the primary editor view is rebound in activateDocument(), not here -
    // setActiveDocument() must not touch any view so a side-by-side pane keeps
    // showing its own document when another pane is focused.

    // Update lyric timeline
    _lyricTimeline->setFile(newFile);

    // Phase 32.3: voice load lane
    if (_voiceLaneWidget) {
        _voiceLaneWidget->setFile(newFile);
    }

    // Update lyric visualizer
    if (_lyricVisualizer) {
        _lyricVisualizer->setFile(newFile);
    }

    // Phase 41: rebind the cursor-time display to the new file (re-wires
    // its cursorPositionChanged + protocol-actionFinished connections).
    if (_timeDisplay) {
        _timeDisplay->setFile(newFile);
    }

    // Update FFXIV voice gauge (Phase 32.1)
    if (_ffxivVoiceGauge) {
        _ffxivVoiceGauge->setFile(newFile);
    }
    // Always tell the analyser about the new file so cached results stay
    // valid across file switches even if the gauge widget isn't currently
    // in the toolbar.
    if (newFile) {
        FfxivVoiceAnalyzer::instance()->watchFile(newFile);
    }

    // Auto-show/hide lyric timeline based on lyrics presence
    if (Appearance::autoShowLyricTimeline()) {
        bool hasLyrics = newFile && newFile->lyricManager() && newFile->lyricManager()->hasLyrics();
        _lyricArea->setVisible(hasLyrics);
        if (_toggleLyricTimeline) {
            _toggleLyricTimeline->setChecked(hasLyrics);
        }
    }
    updateChannelMenu();
    updateTrackMenu();
    refreshMatrixView();
    refreshMiscView();

    // Update paste action state when file changes
    copiedEventsChanged();
    checkEnableActionsForSelection();

#ifdef FLUIDSYNTH_SUPPORT
    if (_exportAudioAction) {
        _exportAudioAction->setEnabled(newFile != nullptr);
    }
    // _exportMusicXmlAction is only declared/created under FLUIDSYNTH_SUPPORT
    // (see createMenuBar), so its use must stay inside the same guard - otherwise
    // a no-FluidSynth build fails with C2065 on the undeclared member.
    if (_exportMusicXmlAction) {
        _exportMusicXmlAction->setEnabled(newFile != nullptr);
    }
#endif

    // Reset MIDI output channel programs and apply initial program changes
    resendChannelPrograms();
}

void MainWindow::resendChannelPrograms() {
    if (file && MidiOutput::isConnected()) {
        MidiOutput::resetChannelPrograms();
        // Send program change events from the beginning of the file
        for (int ch = 0; ch < 16; ch++) {
            int prog = file->channel(ch)->progAtTick(0);
            if (prog >= 0) {
                MidiOutput::sendProgram(ch, prog);
            }
        }
    }
}

void MainWindow::bindPrimaryView(MidiFile *f) {
    // Rebind ONLY the primary editor view to f (OpenGL wrapper or the software
    // MatrixWidget, depending on the rendering mode) - no sidebar/active changes.
    if (OpenGLMatrixWidget *openglMatrix = qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer)) {
        openglMatrix->setFile(f);
    } else if (mw_matrixWidget) {
        mw_matrixWidget->setFile(f);
    }
    // Both null once performEarlyCleanup() has run: nothing left to bind.
}

void MainWindow::activateDocument(MidiFile *newFile) {
    // Single-view / tab-switch path: make newFile the active document AND show
    // it in the primary editor view. (Side-by-side panes bind their views
    // separately and only call setActiveDocument() on focus.)
    setActiveDocument(newFile);
    bindPrimaryView(newFile);
}

void MainWindow::closeDocumentFile(MidiFile *oldFile) {
    if (!oldFile) {
        return;
    }
    // Phase 28 (editor groups): if a MidiPilot agent run is editing the document
    // being closed, abort it first - otherwise the run would try to apply its
    // result to a freed file. cancel() stops the loop, so no further tool call
    // runs against oldFile after this.
    if (_midiPilotWidget && _midiPilotWidget->isAgentRunningOn(oldFile)) {
        _midiPilotWidget->abortActiveRequest();
    }
    // A run that merely PASSED through this document keeps running; make sure
    // its document list no longer points at the file we are about to delete.
    if (_midiPilotWidget) {
        _midiPilotWidget->forgetDocument(oldFile);
    }
    // Phase 28: drop the closing document's per-file state so nothing leaks or
    // dangles past the delete. Deleting the MidiFile (a QObject) automatically
    // disconnects every signal connection made to it in activateDocument.
    // Phase 28 (editor groups): defensive - documents are partitioned between
    // the groups, so a file closed through a group-0 path is never the one shown
    // in the secondary group. If that invariant is ever broken, drop the
    // secondary group entirely so its view does not dangle on the deleted file.
    if (_compareFile == oldFile && _group1Docs) {
        _compareFile = nullptr;
        tearDownGroup1();
    }

    FfxivVoiceAnalyzer::instance()->forgetFile(oldFile);
    Selection::forgetFile(oldFile);
    TempoMapThinner::forgetFile(oldFile);
    ChannelVisibilityManager::instance().forgetFile(oldFile);
    #ifdef MIDIEDITOR_COLLAB_ENABLED
    // Per-document collab state (review F106): the live session is bound to a
    // document, so tell CollabService the file is going away while it is still
    // valid - the session ends here, not on the next tab activation.
    CollabService::instance()->forgetFile(oldFile);
    #endif
    if (_mcpServer) _mcpServer->forgetFile(oldFile);
    _connectedFiles.remove(oldFile);
    // A closed document was saved or discarded on purpose (every close path
    // asks first): its backup must not be offered for recovery later.
    discardAutoSaveBackup(oldFile);
    delete oldFile;
}

void MainWindow::configureDocumentTabBar(QTabBar *bar) {
    if (!bar) {
        return;
    }
    // The built-in mover stays OFF - DocumentTabBar implements its own drag for
    // both in-bar reordering and moving tabs between editor groups.
    bar->setMovable(false);
    bar->setTabsClosable(true);
    bar->setExpanding(false);
    bar->setDrawBase(false);
    bar->setElideMode(Qt::ElideRight);
    bar->setUsesScrollButtons(true);
}

QWidget *MainWindow::buildGroupTabStrip(QToolButton *plusButton, QTabBar *bar) {
    QWidget *strip = new QWidget();
    // Only as tall as the tab bar itself - without a fixed vertical policy the
    // wrapper expands and the strip floats in the middle of the editor area.
    strip->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    QHBoxLayout *layout = new QHBoxLayout(strip);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);
    // "+" to the LEFT of the tabs so it hugs the first tab (a QTabBar reserves
    // extra width with few tabs, so a trailing "+" would float away from them).
    layout->addWidget(plusButton, 0);
    layout->addWidget(bar, 0);
    layout->addStretch(1);
    return strip;
}

void MainWindow::ensureGroup1() {
    if (_group1Docs) {
        return; // already built
    }
    _group1Collapsed = false;

    // ----- build an EMPTY secondary group (group 1) ----------------------
    _group1Docs = new DocumentManager();

    DocumentTabBar *group1Bar = new DocumentTabBar();
    _group1TabBar = group1Bar;
    configureDocumentTabBar(_group1TabBar);
    connect(_group1TabBar, &QTabBar::currentChanged, this, &MainWindow::onGroup1TabChanged);
    connect(_group1TabBar, &QTabBar::tabBarClicked, this, &MainWindow::onGroup1TabBarClicked);
    connect(_group1TabBar, &QTabBar::tabCloseRequested, this, &MainWindow::onGroup1TabCloseRequested);
    connect(group1Bar, &DocumentTabBar::tabMoveRequested, this, &MainWindow::onTabMoveRequested);

    // A "+" that opens a new tab IN this (secondary) group.
    QToolButton *group1NewTab = new QToolButton();
    group1NewTab->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/add.png"));
    group1NewTab->setToolTip(tr("New tab in this editor group"));
    group1NewTab->setAutoRaise(true);
    connect(group1NewTab, &QToolButton::clicked, this, [this] {
        _activeView = _compareMatrixWidget;
        newFile();
    });

    // A lightweight software MatrixWidget (no second GL context). It is a FULLY
    // EDITABLE pane (defaults: claimsToolTarget=true, editingLocked=false);
    // clicking it makes its document active (focusReceived -> onViewFocused).
    _compareMatrixWidget = new MatrixWidget(_settings);
    // WHY: a new pane starts on MatrixWidget's default quarter-note grid; it must
    // inherit the raster the user selected (View > Raster) for drawing + snapping.
    if (mw_matrixWidget) _compareMatrixWidget->setDiv(mw_matrixWidget->div());
    // WHY: the Show-mode viewer lock and the collab tab lock only touch the pane
    // that exists when they are applied - a pane built afterwards must start in
    // the current lock state instead of the editable defaults.
    _compareMatrixWidget->setEditingLocked(_showModeViewerLocked);
    if (_collabTabsLocked) _compareMatrixWidget->setClaimsToolTarget(false);
    connect(_compareMatrixWidget, &MatrixWidget::focusReceived,
            this, &MainWindow::onViewFocused);
    // The secondary view has no external scrollbars, so its scroll requests (from
    // playback-follow + smooth-scrolling, which the primary routes through the
    // shared scrollbars) must drive its OWN scroll slots - otherwise smooth
    // playback scrolling and edge-follow don't work in the secondary group.
    connect(_compareMatrixWidget, &MatrixWidget::scrollChanged, this,
            [this](int startMs, int, int startLine, int) {
                if (_compareMatrixWidget) {
                    _compareMatrixWidget->scrollXChanged(startMs);
                    _compareMatrixWidget->scrollYChanged(startLine);
                }
            });
    // Let the shared scrollbars reflect the secondary view's range/position when
    // IT is the focused pane. matrixSizeChanged()/scrollPositionsChanged() guard on
    // the sender, so these are ignored while the secondary is not the scrollbar
    // source (e.g. when the left is focused or driving a sync-lock).
    connect(_compareMatrixWidget, SIGNAL(sizeChanged(int, int, int, int)),
            this, SLOT(matrixSizeChanged(int, int, int, int)));
    connect(_compareMatrixWidget, SIGNAL(scrollChanged(int, int, int, int)),
            this, SLOT(scrollPositionsChanged(int, int, int, int)));

    // Container = vertical [ tab strip | view ], built exactly like group 0 so
    // the two strips align in height. This group carries its own tabs (VS Code-
    // style editor group) and travels as one unit in the splitter.
    QWidget *g1Strip = buildGroupTabStrip(group1NewTab, _group1TabBar);
    _group1Strip = g1Strip; // kept so collab can lock it
    if (_collabTabsLocked) g1Strip->setEnabled(false); // built during a locked session
    // Far-right controls for the secondary group: collapse (hide, keep tabs) and
    // close (close the group + its tabs, with save prompts). buildGroupTabStrip
    // ends the strip with a stretch, so these land at the right edge.
    if (QHBoxLayout *sl = qobject_cast<QHBoxLayout *>(g1Strip->layout())) {
        // Comparison sync-lock toggle: makes this group follow the left one
        // (scroll/cursor/playback) as a read-only reference.
        QToolButton *syncBtn = new QToolButton();
        syncBtn->setText(tr("Sync", "toggle: this view follows the left one"));
        syncBtn->setCheckable(true);
        syncBtn->setChecked(_syncViews);
        syncBtn->setAutoRaise(true);
        syncBtn->setToolTip(tr("Sync this view to the left for comparison: scroll, cursor and playback follow the left view, and this side becomes read-only"));
        connect(syncBtn, &QToolButton::toggled, this, &MainWindow::setSyncViews);
        sl->addWidget(syncBtn, 0);
        _syncViewsButton = syncBtn;

        QToolButton *collapseBtn = new QToolButton();
        collapseBtn->setText(QChar(0x2013)); // en dash = "minimize / retract"
        collapseBtn->setAutoRaise(true);
        collapseBtn->setToolTip(tr("Collapse this group (keep its tabs; Split restores it)"));
        connect(collapseBtn, &QToolButton::clicked, this, &MainWindow::collapseGroup1);
        sl->addWidget(collapseBtn, 0);

        QToolButton *closeBtn = new QToolButton();
        closeBtn->setText(QChar(0x2715)); // multiplication X = "close"
        closeBtn->setAutoRaise(true);
        closeBtn->setToolTip(tr("Close this group and all its tabs"));
        connect(closeBtn, &QToolButton::clicked, this, &MainWindow::closeGroup1);
        sl->addWidget(closeBtn, 0);
    }
    _group1Container = new QWidget();
    _group1Container->setObjectName("editorGroup1");
    _group1Container->setStyleSheet("#editorGroup1 { border: 2px solid transparent; }");
    QVBoxLayout *g1Layout = new QVBoxLayout(_group1Container);
    g1Layout->setContentsMargins(0, 0, 0, 0);
    g1Layout->setSpacing(0);
    g1Layout->addWidget(g1Strip, 0);
    g1Layout->addWidget(_compareMatrixWidget, 1);

    // Add to the splitter first so the view has a real width before setFile()
    // runs calcSizes(); mirror the primary's rendering settings.
    _viewSplitter->addWidget(_group1Container);
    _compareMatrixWidget->updateRenderingSettings();
    // Inherit the primary view's current colour mode so a freshly split group
    // matches (even if the mode was changed at runtime and not yet persisted).
    if (mw_matrixWidget && mw_matrixWidget->colorsByChannel()) {
        _compareMatrixWidget->setColorsByChannel();
    } else {
        _compareMatrixWidget->setColorsByTracks();
    }

    // Split the editor area evenly so the new group opens at a usable width.
    const int splitW = _viewSplitter->width();
    if (splitW > 0) {
        _viewSplitter->setSizes(QList<int>() << splitW / 2 << splitW / 2);
    }

    // The MatrixWidget ctor stole the static tool target; hand it back to the
    // primary view until the user clicks a pane (onViewFocused then routes it).
    if (mw_matrixWidget) EditorTool::setMatrixWidget(mw_matrixWidget);
    _activeView = mw_matrixWidget;

    // Phase 28: give the new (right) pane its own velocity / controller lane,
    // aligned under it in the velocity area.
    buildCompareVelocityLane();

    // The caller fills the group's tab bar right after this returns - before
    // the freshly added strip has been laid out once. As in the startup case
    // (the constructor's singleShot), the QTabBar can then cache a zero
    // geometry for that first tab and never paint it: the pane showed the
    // split file with no tab card above it (owner report 2026-09-12, not
    // reproducible at will). Re-sync the bar from its manager once the event
    // loop has laid the strip out.
    QTimer::singleShot(0, this, [this] {
        if (_group1TabBar && _group1Docs && _group1Docs->count() > 0) {
            rebuildTabBar(_group1TabBar, _group1Docs);
        }
    });
}

void MainWindow::toggleCompareView() {
    if (!_viewSplitter || !_documentManager) {
        return;
    }

    // Already split? -> the Split button now toggles the secondary group's
    // visibility: collapse it (keeping its tabs) when shown, restore it when
    // collapsed. Fully closing the group (with save prompts) is the group's own
    // close button.
    if (_group1Docs) {
        if (_group1Collapsed) {
            restoreGroup1();
        } else {
            collapseGroup1();
        }
        return;
    }

    // Need a second document to move into the new group. (Splitting the same
    // file into two groups can come later; for now keep group 0 non-empty.)
    MidiFile *moveFile = nullptr;
    QString moveTitle;
    int moveIdx = -1;
    const int activeIdx = _documentManager->activeIndex();
    for (int i = 0; i < _documentManager->count(); ++i) {
        if (i != activeIdx) {
            Document *d = _documentManager->at(i);
            moveFile = d->file();
            moveTitle = d->title();
            moveIdx = i;
            break;
        }
    }
    if (!moveFile) {
        QMessageBox::information(this, tr("Editor Groups"),
            tr("Open a second file in another tab, then split to move it into a second editor group."));
        return;
    }

    ensureGroup1();

    // ----- move the chosen document from group 0 into group 1 ------------
    _documentManager->removeAt(moveIdx);   // detaches (does NOT delete the file)
    _suppressTabSignals = true;
    _documentTabBar->removeTab(moveIdx);
    _documentTabBar->setCurrentIndex(_documentManager->activeIndex());
    _suppressTabSignals = false;

    Document *gd = _group1Docs->openAndActivate(moveFile, moveTitle);
    _suppressGroup1TabSignals = true;
    int gi = _group1TabBar->addTab(documentTitleDisplay(gd->title()));
    _group1TabBar->setCurrentIndex(gi);
    _suppressGroup1TabSignals = false;
    _compareMatrixWidget->setFile(moveFile);
    _compareFile = moveFile;

    statusBar()->showMessage(tr("Moved %1 into a second editor group (click a pane to focus it)").arg(documentTitleDisplay(moveTitle)), 4000);
    // Focus stays on the primary group after the split - dim the new group's tabs.
    updateActiveGroupHighlight();
}

void MainWindow::saveSession(bool withViewState) {
    // Persist each group's open documents (by path) + active tab, so the session
    // can be reopened after a restart. Untitled docs (no path) are skipped - on a
    // proper close/restart they were already save-prompted (saved -> get a path,
    // or discarded), so only reopenable files remain.
    // The active tab is persisted as a PATH as well: the index alone points into
    // the saved subset, so a file that vanishes before the next launch shifts it
    // onto the wrong document.
    auto collect = [](DocumentManager *m, QStringList &paths, int &active, QString &activePath) {
        paths.clear();
        active = 0;
        activePath.clear();
        if (!m) return;
        int saved = 0;
        for (int i = 0; i < m->count(); ++i) {
            MidiFile *f = m->at(i)->file();
            if (f && !f->path().isEmpty()) {
                paths << f->path();
                if (i == m->activeIndex()) {
                    active = saved;
                    activePath = f->path();
                }
                saved++;
            }
        }
    };
    QStringList g0, g1;
    int a0 = 0, a1 = 0;
    QString a0path, a1path;
    collect(_documentManager, g0, a0, a0path);
    collect(_group1Docs, g1, a1, a1path);

    // Per tab, in tab order: its zoom and scroll position (what the views keep
    // on the document) and its cursor and pause position, with its group and
    // path - so two tabs of one file each keep their own.
    QVariantList views;
    if (withViewState) {
        for (MatrixWidget *view : {mw_matrixWidget, _compareMatrixWidget}) {
            if (view) view->rememberViewState(); // the shown tabs' live view
        }
        int group = 0;
        for (DocumentManager *m : {_documentManager, _group1Docs}) {
            for (int i = 0; m && i < m->count(); ++i) {
                MidiFile *f = m->at(i)->file();
                if (!f || f->path().isEmpty()) continue;
                QVariantMap state = MatrixWidget::storedViewState(f);
                state.insert(QStringLiteral("group"), group);
                state.insert(QStringLiteral("path"), f->path());
                state.insert(QStringLiteral("cursorTick"), f->cursorTick());
                state.insert(QStringLiteral("pauseTick"), f->pauseTick());
                views.append(state);
            }
            ++group;
        }
    }

    _settings->beginGroup("session");
    _settings->setValue("g0paths", g0);
    _settings->setValue("g0active", a0);
    _settings->setValue("g0activePath", a0path);
    _settings->setValue("g1paths", g1);
    _settings->setValue("g1active", a1);
    _settings->setValue("g1activePath", a1path);
    _settings->setValue("g1collapsed", _group1Collapsed);
    _settings->setValue("focusGroup", (_activeView == _compareMatrixWidget) ? 1 : 0);
    // The window's monitor, position and maximized state (restoreWindowPlacement).
    _settings->setValue("windowGeometry", saveGeometry());
    if (views.isEmpty()) {
        _settings->remove("views");
    } else {
        _settings->setValue("views", views);
    }
    _settings->endGroup();
}

bool MainWindow::restoreWindowPlacement() {
    // Qt moves a window whose monitor has gone onto one that exists.
    const QByteArray geometry = _settings->value("session/windowGeometry").toByteArray();
    return !geometry.isEmpty() && restoreGeometry(geometry);
}

bool MainWindow::restoreSession(const QVariantList &views) {
    _settings->beginGroup("session");
    const QStringList g0 = _settings->value("g0paths").toStringList();
    const QStringList g1 = _settings->value("g1paths").toStringList();
    const int a0 = _settings->value("g0active", 0).toInt();
    const int a1 = _settings->value("g1active", 0).toInt();
    const QString a0path = _settings->value("g0activePath").toString();
    const QString a1path = _settings->value("g1activePath").toString();
    const bool g1collapsed = _settings->value("g1collapsed", false).toBool();
    const int focusGroup = _settings->value("focusGroup", 0).toInt();
    _settings->endGroup();

    if (g0.isEmpty() && g1.isEmpty()) {
        return false; // no saved session
    }

    // ----- primary group ------------------------------------------------
    _activeView = mw_matrixWidget;
    for (const QString &p : g0) {
        if (QFile::exists(p)) {
            loadFile(p); // -> openInNewTab into group 0
        }
    }
    // Which of group 1's files are still on disk has to be known BEFORE deciding
    // that there is nothing to restore: group 0 can legitimately come back empty
    // (its documents were untitled, or have been deleted) while group 1 still has
    // tabs - bailing out here silently discarded the whole secondary group.
    QStringList g1existing;
    for (const QString &p : g1) {
        if (QFile::exists(p)) g1existing << p;
    }
    if (_documentManager->count() == 0) {
        if (g1existing.isEmpty()) {
            return false; // nothing left to restore -> caller opens a new doc
        }
        newFile(); // group 0 must always keep at least one tab
    }
    // The saved index refers to the persisted subset; prefer the active document's
    // path so a since-deleted file does not shift the restored active tab.
    auto indexForPath = [](DocumentManager *m, const QString &path, int fallback) {
        if (m && !path.isEmpty()) {
            for (int i = 0; i < m->count(); ++i) {
                Document *d = m->at(i);
                if (d && d->file() && d->file()->path() == path) {
                    return i;
                }
            }
        }
        return fallback;
    };
    const int i0 = indexForPath(_documentManager, a0path, a0);
    if (i0 >= 0 && i0 < _documentManager->count()) {
        _documentTabBar->setCurrentIndex(i0); // drives onDocumentTabChanged -> activate
    }

    // ----- secondary group ----------------------------------------------
    if (!g1existing.isEmpty()) {
        ensureGroup1();
        _activeView = _compareMatrixWidget; // route the loads into group 1
        for (const QString &p : g1existing) {
            loadFile(p);
        }
        const int i1 = indexForPath(_group1Docs, a1path, a1);
        if (_group1Docs && i1 >= 0 && i1 < _group1Docs->count()) {
            _group1TabBar->setCurrentIndex(i1);
        }
        if (g1collapsed) {
            collapseGroup1();
        }
    }

    // ----- final focus --------------------------------------------------
    if (focusGroup == 1 && _group1Docs && !_group1Collapsed && _compareMatrixWidget) {
        _activeView = _compareMatrixWidget;
        if (Document *a = _group1Docs->active()) setActiveDocument(a->file());
    } else {
        _activeView = mw_matrixWidget;
        if (Document *a = _documentManager->active()) activateDocument(a->file());
    }

    // ----- every tab where it was left (after an update or theme restart) --
    // Each saved tab state goes to the next tab of its group with its path,
    // in tab order - two tabs of one file get their own; a vanished file's
    // state is simply left over.
    if (!views.isEmpty()) {
        QList<bool> used(views.size(), false);
        int group = 0;
        for (DocumentManager *m : {_documentManager, _group1Docs}) {
            for (int i = 0; m && i < m->count(); ++i) {
                MidiFile *f = m->at(i)->file();
                if (!f || f->path().isEmpty()) continue;
                for (int k = 0; k < views.size(); ++k) {
                    const QVariantMap state = views.at(k).toMap();
                    if (used.at(k) || state.value(QStringLiteral("group")).toInt() != group
                        || state.value(QStringLiteral("path")).toString() != f->path()) {
                        continue;
                    }
                    used[k] = true;
                    MatrixWidget::setStoredViewState(f, state);
                    f->setCursorTick(state.value(QStringLiteral("cursorTick")).toInt());
                    f->setPauseTick(state.value(QStringLiteral("pauseTick"), -1).toInt());
                    break;
                }
            }
            ++group;
        }
        // The other tabs pick their state up when they are opened; the shown
        // ones once the window has its real size (it is not shown yet here).
        QTimer::singleShot(0, this, [this]() {
            for (MatrixWidget *view : {mw_matrixWidget, _compareMatrixWidget}) {
                if (view) view->applyStoredViewState();
            }
        });
    }
    return true;
}

void MainWindow::tearDownGroup1() {
    if (!_group1Docs) {
        return; // not split
    }

    // Remove the secondary velocity lane first, while its compare matrix is still
    // alive (the lane is bound to it), so its destructor disconnects cleanly.
    destroyCompareVelocityLane();

    // _group1Docs owns only the Document handles (not the MidiFiles); deleting
    // it leaves the files intact (the caller deletes/keeps them as needed).
    delete _group1Docs;
    _group1Docs = nullptr;
    // Deleting the container deletes its children (the tab bar + the view). This
    // can run from inside the tab bar's own tabCloseRequested slot (collapse on
    // last-tab-close), so detach it from the splitter now and deleteLater() the
    // widget tree - deleting a signal sender mid-emission would crash.
    if (_group1Container) {
        _group1Container->setParent(nullptr); // removes it from the splitter + hides it
        _group1Container->deleteLater();
    }
    _group1Container = nullptr;
    _group1TabBar = nullptr;
    _group1Strip = nullptr;
    _compareMatrixWidget = nullptr;
    _compareFile = nullptr;
    _group1Collapsed = false;
    _syncViews = false;          // the secondary group is gone; sync is moot
    _syncViewsButton = nullptr;  // lived in the (now deleted) group-1 strip
    _viewSplitterSizes.clear();
    if (_group1RestoreButton) {
        _group1RestoreButton->setVisible(false); // the group is gone, not just hidden
    }
    if (_group1RestoreCloseButton) {
        _group1RestoreCloseButton->setVisible(false);
    }

    _activeView = mw_matrixWidget;
    if (mw_matrixWidget) EditorTool::setMatrixWidget(mw_matrixWidget);

    // The primary view is the only one left; make its active document current.
    Document *a = _documentManager ? _documentManager->active() : nullptr;
    if (a) {
        _suppressTabSignals = true;
        _documentTabBar->setCurrentIndex(_documentManager->activeIndex());
        _suppressTabSignals = false;
        activateDocument(a->file());
    }
    // No split anymore - clear any leftover dim on the primary group's tabs.
    updateActiveGroupHighlight();
}

void MainWindow::buildCompareVelocityLane() {
    if (!_velocitySplitter || !_compareMatrixWidget || _compareMiscPanel) {
        return;
    }
    // Right velocity panel mirrors the right editor pane: a piano-width spacer (so
    // the lane starts under the pane's content, after its piano keys) + a software
    // MiscWidget bound to the compare view. Software (not OpenGL) avoids a second GL
    // context, matching the compare matrix.
    QWidget *panel = new QWidget();
    _compareMiscPanel = panel;
    QGridLayout *rl = new QGridLayout(panel);
    rl->setContentsMargins(0, 0, 0, 0);
    rl->setHorizontalSpacing(6);
    QWidget *spacer = new QWidget(panel);
    spacer->setFixedWidth(110 - rl->horizontalSpacing());
    rl->addWidget(spacer, 0, 0, 1, 1);
    _compareMisc = new MiscWidget(_compareMatrixWidget, panel);
    _compareMisc->setContentsMargins(0, 0, 0, 0);
    rl->addWidget(_compareMisc, 0, 1, 1, 1);
    rl->setColumnStretch(1, 1);
    rl->setRowStretch(0, 1);
    panel->setLayout(rl);
    _velocitySplitter->addWidget(panel);

    // Mirror the primary lane's current mode/channel/controller, and keep them in
    // sync as the shared controls change. _compareMisc is deleted on teardown, so
    // these connections auto-disconnect.
    if (_miscMode) {
        _compareMisc->setMode(_miscMode->currentIndex());
    }
    if (_miscChannel) {
        _compareMisc->setChannel(_miscChannel->currentIndex());
        connect(_miscChannel, SIGNAL(currentIndexChanged(int)),
                _compareMisc, SLOT(setChannel(int)));
    }
    if (_miscController) {
        _compareMisc->setControl(_miscController->currentIndex());
        connect(_miscController, SIGNAL(currentIndexChanged(int)),
                _compareMisc, SLOT(setControl(int)));
    }
    // Seed the velocity edit mode from the checked toolbar action - the
    // MiscWidget constructor defaults to single mode, and selectModeChanged
    // only reaches lanes that exist at the time of the click.
    if (setLineMode && setLineMode->isChecked()) {
        _compareMisc->setEditMode(LINE_MODE);
    } else if (setFreehandMode && setFreehandMode->isChecked()) {
        _compareMisc->setEditMode(MOUSE_MODE);
    }
    syncVelocitySplitterFromView();
}

void MainWindow::destroyCompareVelocityLane() {
    _compareMisc = nullptr; // child of _compareMiscPanel - deleted with it
    if (_compareMiscPanel) {
        _compareMiscPanel->setParent(nullptr);
        _compareMiscPanel->deleteLater();
        _compareMiscPanel = nullptr;
    }
}

void MainWindow::syncVelocitySplitterFromView() {
    if (!_velocitySplitter || !_viewSplitter) {
        return;
    }
    if (_velocitySplitter->count() < 2 ||
        _velocitySplitter->count() != _viewSplitter->count()) {
        return; // not split (or out of sync mid-build)
    }
    // setSizes() does not emit splitterMoved, so this never loops back.
    _velocitySplitter->setSizes(_viewSplitter->sizes());
}

void MainWindow::collapseGroup1() {
    if (!_group1Container || _group1Collapsed) {
        return;
    }
    // Remember the split so restore returns to the same widths, then hide the
    // pane. The documents/tabs stay alive in _group1Docs.
    _viewSplitterSizes = _viewSplitter->sizes();
    _group1Container->hide();
    if (_compareMiscPanel) {
        _compareMiscPanel->hide(); // the left lane reclaims the full width
    }
    _group1Collapsed = true;

    // Surface the restore chip (with the group's tab count + the editor-group
    // glyph) so the hidden group is discoverable.
    if (_group1RestoreButton) {
        const int n = _group1Docs ? _group1Docs->count() : 0;
        _group1RestoreButton->setIcon(makeSplitViewIcon(14));
        _group1RestoreButton->setText(tr("Group 2 (%1)").arg(n));
        _group1RestoreButton->setVisible(true);
    }
    if (_group1RestoreCloseButton) {
        _group1RestoreCloseButton->setVisible(true);
    }

    // Focus returns to the (now only visible) primary group.
    _activeView = mw_matrixWidget;
    if (mw_matrixWidget) EditorTool::setMatrixWidget(mw_matrixWidget);
    if (Document *a = _documentManager->active()) {
        activateDocument(a->file());
    }
    statusBar()->showMessage(
        tr("Second editor group collapsed - its tabs are kept (Split restores it)"), 4000);
    // Only the primary group is visible now - restore its tabs to full opacity.
    updateActiveGroupHighlight();
}

void MainWindow::restoreGroup1() {
    if (!_group1Container || !_group1Collapsed) {
        return;
    }
    _group1Container->show();
    if (_compareMiscPanel) {
        _compareMiscPanel->show();
    }
    _group1Collapsed = false;
    if (_group1RestoreButton) {
        _group1RestoreButton->setVisible(false);
    }
    if (_group1RestoreCloseButton) {
        _group1RestoreCloseButton->setVisible(false);
    }
    if (_viewSplitterSizes.size() == _viewSplitter->count()) {
        _viewSplitter->setSizes(_viewSplitterSizes);
    } else {
        const int w = _viewSplitter->width();
        if (w > 0) {
            _viewSplitter->setSizes(QList<int>() << w / 2 << w / 2);
        }
    }
    syncVelocitySplitterFromView(); // realign the velocity lanes with the panes
    statusBar()->showMessage(tr("Second editor group restored"), 3000);
    // Both groups visible again; focus is on the primary - dim the secondary's tabs.
    updateActiveGroupHighlight();
}

void MainWindow::closeGroup1() {
    if (!_group1Docs) {
        return;
    }
    // Every document of this group is deleted below and PlayerThread reads the
    // playing MidiFile on its own thread - stop the transport before anything can
    // be freed under it.
    stop();
    bool anyDirty = false;
    for (Document *d : _group1Docs->documents()) {
        // A variant that is only placed for listening goes out before the
        // saved state is read: it must neither be saved nor cause a prompt.
        if (d->file()) takeBackListeningVariants(d->file());
        if (d->file() && !d->file()->saved()) {
            anyDirty = true;
        }
    }
    // Only un-collapse if we actually have to show a save prompt (so the user
    // sees what they are saving). With nothing dirty, close silently - no flash.
    if (_group1Collapsed && anyDirty) {
        restoreGroup1();
    }
    // Prompt to save each dirty document (saveBeforeClose acts on the active
    // file, so make each one active in the secondary group first). Abort the
    // whole close if the user cancels any prompt.
    //
    // WHY the group is looked at anew for every prompt instead of from one
    // list taken up front: each prompt runs the event loop, and meanwhile an
    // MCP client or MidiPilot can save and close a tab of this group (its
    // Document handle is deleted) or a finished job can open a new, unsaved
    // one here - a fixed list read freed handles, deleted a closed file a
    // second time and dropped the new tab without asking.
    QSet<MidiFile *> discarded;
    for (;;) {
        if (!_group1Docs || !_compareMatrixWidget) {
            return; // the group went away while a prompt was open
        }
        int idx = -1;
        MidiFile *f = nullptr;
        for (int i = 0; i < _group1Docs->count(); ++i) {
            Document *d = _group1Docs->at(i);
            MidiFile *candidate = d ? d->file() : nullptr;
            if (candidate && !candidate->saved() && !discarded.contains(candidate)) {
                idx = i;
                f = candidate;
                break;
            }
        }
        if (!f) {
            break;
        }
        _activeView = _compareMatrixWidget;
        if (_compareFile != f) {
            _compareMatrixWidget->setFile(f);
            _compareFile = f;
        }
        _group1Docs->setActiveIndex(idx);
        if (_group1TabBar) {
            _suppressGroup1TabSignals = true;
            _group1TabBar->setCurrentIndex(idx);
            _suppressGroup1TabSignals = false;
        }
        setActiveDocument(f);
        if (!saveBeforeClose()) {
            return; // user cancelled -> keep the group open
        }
        // Still unsaved after a "go on": closed without saving, not asked again.
        if (isDocumentOpen(f) && !f->saved()) {
            discarded.insert(f);
        }
    }

    // The files the group holds now - every one of them was asked about.
    QList<MidiFile *> files;
    for (Document *d : _group1Docs->documents()) {
        if (d->file()) files.append(d->file());
    }

    // Tear the group's view/bar/manager down, then delete its files.
    // (tearDownGroup1 deletes the Document handles, not the MidiFiles.)
    _compareFile = nullptr;
    tearDownGroup1();
    for (MidiFile *f : files) {
        closeDocumentFile(f);
    }
    statusBar()->showMessage(tr("Second editor group closed"), 3000);
}

void MainWindow::onViewFocused(MatrixWidget *view) {
    if (!view) {
        return;
    }
    // While a live collab session is running the tabs are locked to the session
    // document, so a pane click must not switch the active document (that would
    // end the session). The session pane stays focused.
    if (collabLiveActive()) {
        return;
    }
    // Remember which pane is focused: a "+"/tab/open loads its document here.
    _activeView = view;
    MidiFile *f = view->midiFile();
    if (!f) {
        return;
    }
    // Make the focused pane's document active. setActiveDocument rebinds the
    // sidebars/selection/tools/transport WITHOUT touching either view's file,
    // so each pane keeps showing its own document.
    if (f != this->file) {
        setActiveDocument(f);
    }
    // Keep the focused group's tab highlight in sync, without re-triggering a
    // tab switch (which would rebind a view).
    if (view == _compareMatrixWidget && _group1Docs && _group1TabBar) {
        const int gi = _group1Docs->indexOfFile(f);
        if (gi >= 0) {
            _group1Docs->setActiveIndex(gi);
            _suppressGroup1TabSignals = true;
            _group1TabBar->setCurrentIndex(gi);
            _suppressGroup1TabSignals = false;
        }
    } else if (_documentManager && _documentTabBar) {
        const int idx = _documentManager->indexOfFile(f);
        if (idx >= 0) {
            _documentManager->setActiveIndex(idx);
            _suppressTabSignals = true;
            _documentTabBar->setCurrentIndex(idx);
            _suppressTabSignals = false;
        }
    }
    // The shared scrollbars now represent the newly-focused pane - pull its
    // current scroll range/position into them.
    refreshScrollbarsForFocus();
    // Grey out the other group's tabs so the focused group stands out.
    updateActiveGroupHighlight();
    // Give the pane REAL keyboard focus + tool target (see focusEditorView).
    focusEditorView(view);
}

void MainWindow::focusEditorView(MatrixWidget *view) {
    if (!view) {
        return;
    }
    EditorTool::setMatrixWidget(view);
    // Under hardware acceleration the primary view is the HIDDEN inner widget of
    // the OpenGL wrapper, and Qt refuses focus to a hidden widget - so the editor
    // area could never take keyboard focus and piano emulation stayed dead once
    // focus had landed in a text field. Focus the visible wrapper instead. In
    // software rendering _matrixWidgetContainer IS the view, so this is a no-op
    // change; the compare pane is always a plain visible widget.
    QWidget *focusTarget = view;
    if (view == mw_matrixWidget && _matrixWidgetContainer) {
        focusTarget = _matrixWidgetContainer;
    }
    // setFocus() triggers focusInEvent -> claimAsActiveView, which is a no-op when
    // the view already holds focus; the hasFocus() guard avoids needless churn and
    // re-entrancy through onViewFocused.
    if (!focusTarget->hasFocus()) {
        focusTarget->setFocus(Qt::MouseFocusReason);
    }
}

namespace {
// The English title of a document without a file and the mark of a cloned
// tab (see documentTitleDisplay()).
QString untitledDocumentTitle() { return QStringLiteral("Untitled"); }
QString copyMark() { return QStringLiteral(" (copy)"); }
} // namespace

QString MainWindow::documentTabTitle(MidiFile *f) const {
    if (!f) {
        return untitledDocumentTitle();
    }
    const QString p = f->path();
    if (p.isEmpty()) {
        return untitledDocumentTitle();
    }
    return QFileInfo(p).fileName();
}

QString MainWindow::documentTitleDisplay(const QString &title) {
    if (title.isEmpty() || title == untitledDocumentTitle()) {
        return tr("Untitled");
    }
    if (title.endsWith(copyMark()) && title.size() > copyMark().size()) {
        return tr("%1 (copy)").arg(documentTitleDisplay(title.chopped(copyMark().size())));
    }
    return title;
}

QString MainWindow::documentShownTitle(MidiFile *f) const {
    for (DocumentManager *m : {_documentManager, _group1Docs}) {
        const int i = m ? m->indexOfFile(f) : -1;
        if (i >= 0 && m->at(i) && !m->at(i)->title().isEmpty()) return m->at(i)->title();
    }
    return documentTabTitle(f);
}

void MainWindow::refreshDocumentTabTitle(MidiFile *f) {
    if (!f) {
        return;
    }
    const QString title = documentTabTitle(f);
    // The file belongs to exactly one editor group; update that group's Document
    // title + tab label so renaming via Save As (which changes the path) renames
    // the tab too, not just the window title.
    if (_documentManager) {
        const int idx = _documentManager->indexOfFile(f);
        if (idx >= 0) {
            if (Document *d = _documentManager->at(idx)) {
                d->setTitle(title);
            }
            if (_documentTabBar && idx < _documentTabBar->count()) {
                _suppressTabSignals = true;
                _documentTabBar->setTabText(idx, documentTitleDisplay(title));
                _suppressTabSignals = false;
            }
            return;
        }
    }
    if (_group1Docs) {
        const int idx = _group1Docs->indexOfFile(f);
        if (idx >= 0) {
            if (Document *d = _group1Docs->at(idx)) {
                d->setTitle(title);
            }
            if (_group1TabBar && idx < _group1TabBar->count()) {
                _suppressGroup1TabSignals = true;
                _group1TabBar->setTabText(idx, documentTitleDisplay(title));
                _suppressGroup1TabSignals = false;
            }
        }
    }
}

void MainWindow::openInNewTab(MidiFile *f, const QString &title) {
    if (!f) {
        return;
    }
    // Safety net: if the manager/tab bar somehow are not constructed yet, fall
    // back to the single-document replace path.
    if (!_documentManager || !_documentTabBar) {
        setFile(f);
        return;
    }
    const QString tabTitle = title.isEmpty() ? documentTabTitle(f) : title;

    // A freshly opened document starts with all channels visible: that is the
    // per-document default created lazily by ChannelVisibilityManager when the
    // new file becomes active in activateDocument()/setActiveDocument() below
    // (28.1c). No global reset here - it would clobber another tab's visibility.

    // Phase 28 (editor groups): open into the FOCUSED group. If the secondary
    // group has focus, the new document/tab is created there; otherwise it goes
    // into the primary group (group 0).
    if (_group1Docs && _group1TabBar && _compareMatrixWidget &&
        !_group1Collapsed && _activeView == _compareMatrixWidget) {
        Document *d = _group1Docs->openAndActivate(f, tabTitle);
        _suppressGroup1TabSignals = true;
        const int idx = _group1TabBar->addTab(documentTitleDisplay(d->title()));
        _group1TabBar->setCurrentIndex(idx);
        _suppressGroup1TabSignals = false;
        _compareMatrixWidget->setFile(f);
        _compareFile = f;
        setActiveDocument(f);
        return;
    }

    Document *d = _documentManager->openAndActivate(f, tabTitle);
    _suppressTabSignals = true;
    const int idx = _documentTabBar->addTab(documentTitleDisplay(d->title()));
    _documentTabBar->setCurrentIndex(idx);
    _suppressTabSignals = false;

    _activeView = mw_matrixWidget;
    activateDocument(f);
}

void MainWindow::onDocumentTabChanged(int index) {
    // _shuttingDown: the editor views are (about to be) gone while the event
    // loop is still pumped - a tab click or an MCP switch_document dispatched
    // now must not bind the primary view (SP-01, see beginShutdown()).
    if (_suppressTabSignals || !_documentManager || _shuttingDown) {
        return;
    }
    Document *d = _documentManager->at(index);
    if (!d) {
        return;
    }
    MidiFile *f = d->file();
    // Single playback stream: stop when leaving a tab. Selection/visibility are
    // per-document (Selection is already keyed per file), so we do NOT clear
    // the selection on switch.
    stop();
    _documentManager->setActiveIndex(index);

    // Phase 28 (editor groups): group 0's tab bar always drives the primary
    // view (group 0 is the focused group now). The secondary group has its own
    // tab bar (onGroup1TabChanged) and never reacts to this one.
    _activeView = mw_matrixWidget;
    activateDocument(f);
    refreshScrollbarsForFocus();
    updateActiveGroupHighlight();
    focusEditorView(mw_matrixWidget);
}

void MainWindow::onGroup1TabChanged(int index) {
    // _shuttingDown: same rule as onDocumentTabChanged().
    if (_suppressGroup1TabSignals || !_group1Docs || !_compareMatrixWidget
        || _shuttingDown) {
        return;
    }
    Document *d = _group1Docs->at(index);
    if (!d) {
        return;
    }
    MidiFile *f = d->file();
    stop();
    _group1Docs->setActiveIndex(index);

    // The secondary group is now the focused one; load its tab into the
    // secondary view and make that document active (sidebars/tools follow).
    _activeView = _compareMatrixWidget;
    if (_compareFile != f) {
        _compareMatrixWidget->setFile(f);
        _compareFile = f;
    }
    setActiveDocument(f);
    // Sync: the right pane follows the left also after a tab switch - not the
    // view the newly shown document had when it was last on screen.
    if (_syncViews) {
        snapSecondaryToPrimary();
    }
    refreshScrollbarsForFocus();
    updateActiveGroupHighlight();
    focusEditorView(_compareMatrixWidget);
}

void MainWindow::onDocumentTabBarClicked(int index) {
    // tabBarClicked fires on EVERY click (before the index updates), unlike
    // currentChanged which only fires when the index actually changes. Clicking a
    // tab that switches the index is handled by onDocumentTabChanged; here we cover
    // the missing case - clicking the tab that is ALREADY current must still focus
    // group 0 (same effect as clicking its pane), so the focus is reliable either
    // way.
    if (index < 0 || !_documentTabBar) {
        return;
    }
    if (_documentTabBar->currentIndex() == index) {
        onViewFocused(mw_matrixWidget);
    }
}

void MainWindow::onGroup1TabBarClicked(int index) {
    // See onDocumentTabBarClicked: clicking the already-current secondary tab must
    // focus group 1 even though currentChanged won't fire.
    if (index < 0 || !_group1TabBar || !_compareMatrixWidget) {
        return;
    }
    if (_group1TabBar->currentIndex() == index) {
        onViewFocused(_compareMatrixWidget);
    }
}

void MainWindow::onGroup1TabCloseRequested(int index) {
    if (!_group1Docs || !_group1TabBar) {
        return;
    }
    Document *d = _group1Docs->at(index);
    if (!d) {
        return;
    }
    MidiFile *f = d->file();

    // Closing a tab in the UNFOCUSED group must not steal the active document
    // from the focused one (the primary handler has the same corrective guard).
    const bool g1WasFocused = (_activeView == _compareMatrixWidget);
    auto restoreFocusedGroup = [this, g1WasFocused]() {
        if (g1WasFocused || !_documentManager) {
            return;
        }
        _activeView = mw_matrixWidget;
        Document *a = _documentManager->active();
        // Only rebind when the active document really was taken over - a
        // needless re-activation would close the modeless per-document dialogs.
        if (a && a->file() && a->file() != this->file) {
            setActiveDocument(a->file());
        }
    };

    // A running recording is bound to the CURRENTLY active document; end it
    // before the prompt below re-targets the active document to the closing
    // tab, or the record dialog would land the take in the wrong file.
    if (MidiInput::recording()) {
        stop();
    }

    // A variant that is only placed for listening goes out before the saved
    // state is read: it must neither be saved nor cause the prompt.
    if (f) takeBackListeningVariants(f);

    // Prompt to save if the closing tab has unsaved changes. saveBeforeClose
    // acts on the active file, so make the closing tab active (in the secondary
    // group) first.
    if (f && !f->saved()) {
        _activeView = _compareMatrixWidget;
        if (_compareFile != f) {
            _compareMatrixWidget->setFile(f);
            _compareFile = f;
        }
        _group1Docs->setActiveIndex(index);
        _suppressGroup1TabSignals = true;
        _group1TabBar->setCurrentIndex(index);
        _suppressGroup1TabSignals = false;
        setActiveDocument(f);
        // The event loop runs under the modal prompt: tabs can be saved,
        // closed or opened meanwhile (MCP, MidiPilot, a finished job), so the
        // index and the group are looked up again afterwards.
        const QPointer<MidiFile> closing(f);
        if (!saveBeforeClose()) {
            restoreFocusedGroup(); // undo the focus switch made for the prompt
            return;                // user cancelled
        }
        if (!closing || !_group1Docs || !_group1TabBar || !_compareMatrixWidget) {
            restoreFocusedGroup(); // closed meanwhile, or the group went away
            return;
        }
        index = _group1Docs->indexOfFile(f);
        if (index < 0) {
            restoreFocusedGroup(); // moved to the other group meanwhile
            return;
        }
    }

    const bool closingActive = (index == _group1Docs->activeIndex());

    // The closing document is deleted on every path below (including the
    // last-tab collapse, which returns early) and PlayerThread keeps reading the
    // playing MidiFile on its own thread - stop the transport before it goes.
    // Only now that the close is committed, so a cancelled save prompt does not
    // interrupt playback (review R231-15). Unconditional on purpose: a playing
    // document can be a background tab (clone opens tabs without stopping) and
    // the player exposes no "which file" accessor to narrow this down.
    stop();

    _group1Docs->removeAt(index);   // detaches (does NOT delete the file)
    _suppressGroup1TabSignals = true;
    _group1TabBar->removeTab(index);
    _suppressGroup1TabSignals = false;

    // Last tab in the secondary group closed -> collapse the group.
    if (_group1Docs->isEmpty()) {
        _compareFile = nullptr;         // stop the teardown guard double-acting
        tearDownGroup1();
        closeDocumentFile(f);
        return;
    }

    if (closingActive) {
        Document *na = _group1Docs->active();
        if (na) {
            _suppressGroup1TabSignals = true;
            _group1TabBar->setCurrentIndex(_group1Docs->activeIndex());
            _suppressGroup1TabSignals = false;
            _compareMatrixWidget->setFile(na->file());
            _compareFile = na->file();
            // The pane must show the successor either way, but only take over the
            // active document when this group actually had the focus.
            if (g1WasFocused) {
                setActiveDocument(na->file());
            }
        }
    }

    // Hand the active document back to the focused group BEFORE deleting f:
    // the save prompt above may have made f the active document, and the
    // sidebars' setFile() disconnect from the PREVIOUS file's protocol - that
    // must happen while f is still alive.
    restoreFocusedGroup();
    // The closed file is no longer bound to any group/view, so tear it down.
    closeDocumentFile(f);
}

DocumentManager *MainWindow::managerForTabBar(QTabBar *bar) const {
    if (bar == _documentTabBar) {
        return _documentManager;
    }
    if (bar == _group1TabBar) {
        return _group1Docs;
    }
    return nullptr;
}

QWidget *MainWindow::activeViewContainer() const {
    if (_activeView == _compareMatrixWidget && _compareMatrixWidget) {
        return _compareMatrixWidget;
    }
    return _matrixWidgetContainer;
}

MatrixWidget *MainWindow::scrollbarSourceInner() const {
    // The inner MatrixWidget that emits sizeChanged/scrollChanged for the pane the
    // shared scrollbars represent. In a sync-lock the bars always track the left
    // (master); otherwise they track the focused pane's inner widget.
    if (_syncViews) {
        return mw_matrixWidget;
    }
    if (_activeView == _compareMatrixWidget && _compareMatrixWidget) {
        return _compareMatrixWidget;
    }
    return mw_matrixWidget;
}

void MainWindow::refreshScrollbarsForFocus() {
    // After a focus switch the shared scrollbars must reflect the newly-focused
    // pane. The view re-emits sizeChanged/scrollChanged on its next relayout/paint;
    // matrixSizeChanged()/scrollPositionsChanged() then accept it (the sender is now
    // the scrollbar source) and update the bar range + position.
    MatrixWidget *src = scrollbarSourceInner();
    if (!src) {
        return;
    }
    // calcSizes() (a public slot) recomputes and SYNCHRONOUSLY re-emits sizeChanged
    // -> matrixSizeChanged() (whose sender==scrollbarSourceInner() guard then writes
    // the bar range+value). A bare update() can't do this: it only repaints (and in
    // the default OpenGL build mw_matrixWidget is the HIDDEN inner widget, so its
    // update() schedules no paint at all), and paintEvent never re-emits sizeChanged.
    src->calcSizes();
}

void MainWindow::setTabBarDimmed(QWidget *w, bool dim) {
    if (!w) {
        return;
    }
    QGraphicsOpacityEffect *eff =
        qobject_cast<QGraphicsOpacityEffect *>(w->graphicsEffect());
    if (dim) {
        if (!eff) {
            eff = new QGraphicsOpacityEffect(w);
            w->setGraphicsEffect(eff); // takes ownership
        }
        eff->setOpacity(0.45);
        eff->setEnabled(true);
    } else if (eff) {
        eff->setEnabled(false); // back to full opacity (effect kept for reuse)
    }
}

void MainWindow::updateActiveGroupHighlight() {
    // Grey out the tab bar of the NON-focused editor group so the active group is
    // obvious. Only meaningful while actually split (two groups visible); with a
    // single group everything stays at full opacity.
    const bool split = (_group1TabBar && _group1Container && !_group1Collapsed);
    if (!split) {
        setTabBarDimmed(_documentTabBar, false);
        setTabBarDimmed(_group1TabBar, false);
        return;
    }
    const bool group1Active = (_activeView == _compareMatrixWidget);
    setTabBarDimmed(_documentTabBar, group1Active);  // dim group 0 when group 1 is active
    setTabBarDimmed(_group1TabBar, !group1Active);   // dim group 1 when group 0 is active
}

void MainWindow::scrollActiveViewToTickMs(int ms) {
    QWidget *vc = activeViewContainer();
    if (OpenGLMatrixWidget *gl = qobject_cast<OpenGLMatrixWidget *>(vc)) {
        gl->timeMsChanged(ms, true);
    } else if (MatrixWidget *m = qobject_cast<MatrixWidget *>(vc)) {
        m->timeMsChanged(ms, true);
    }
}

void MainWindow::zoomToFit() {
    zoomActiveView("zoomToFit");
}

void MainWindow::zoomActiveView(const char *method) {
    QWidget *vc = activeViewContainer();
    if (vc) {
        QMetaObject::invokeMethod(vc, method);
    }
    // Comparison sync-lock: zoom the secondary view by the same step so the two
    // stay on the same zoom level (and thus aligned).
    if (_syncViews && _compareMatrixWidget && vc != _compareMatrixWidget) {
        QMetaObject::invokeMethod(_compareMatrixWidget, method);
    }
}

QToolBar *MainWindow::buildTabToolsBar(QWidget *parent, int iconSize) {
    // The tab-tools row that sits under the essential (New/Open/Save/Undo/Redo)
    // toolbar in two-row mode: New Tab / Split / Clone. Styled like the essential
    // bar (text beside icon) so it reads as a labelled second row.
    QToolBar *bar = new QToolBar("TabTools", parent);
    bar->setObjectName("tabToolsBar");
    bar->setFloatable(false);
    bar->setMovable(false);
    bar->setContentsMargins(0, 0, 0, 0);
    bar->layout()->setSpacing(3);
    bar->setIconSize(QSize(iconSize, iconSize));
    bar->setStyleSheet("QToolBar { border: 0px }");
    bar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    // The toolbar is rebuilt at runtime; a bar built during a live session must
    // start frozen like the tab strips (see setCollabTabLock).
    bar->setEnabled(!_collabTabsLocked);

    QAction *newTabAct = new QAction(tr("New Tab"), bar);
    Appearance::setActionIcon(newTabAct, ":/run_environment/graphics/tool/add.png");
    newTabAct->setToolTip(tr("Open a new empty document in a tab (in the focused group)"));
    connect(newTabAct, &QAction::triggered, this, [this] { newFile(); });
    bar->addAction(newTabAct);

    QAction *splitAct = new QAction(tr("Split", "verb: split the editor area"), bar);
    splitAct->setIcon(makeSplitViewIcon(iconSize));
    splitAct->setToolTip(tr("Split into a second editor group / close it again"));
    connect(splitAct, &QAction::triggered, this, &MainWindow::toggleCompareView);
    bar->addAction(splitAct);

    QAction *cloneAct = new QAction(tr("Clone", "verb: duplicate the document into a new tab"), bar);
    Appearance::setActionIcon(cloneAct, ":/run_environment/graphics/tool/copy.png");
    cloneAct->setToolTip(tr("Duplicate the current document into a new tab"));
    connect(cloneAct, &QAction::triggered, this, &MainWindow::cloneCurrentDocument);
    bar->addAction(cloneAct);

    QAction *closeAllAct = new QAction(tr("Close All Tabs"), bar);
    closeAllAct->setToolTip(tr("Close all tabs in both editor groups (with save prompts), then start fresh"));
    connect(closeAllAct, &QAction::triggered, this, &MainWindow::closeAllTabs);
    bar->addAction(closeAllAct);

    return bar;
}

QIcon MainWindow::makeSplitViewIcon(int size) const {
    if (size <= 0) {
        size = 16;
    }
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QColor fg = Appearance::foregroundColor();
    const qreal penW = qMax(1.0, size / 16.0);
    const qreal pad = qMax(2.0, size * 0.16);
    const QRectF frame(pad, pad, size - 2 * pad, size - 2 * pad);
    const qreal radius = qMax(2.0, size * 0.14);
    const qreal midX = frame.center().x();

    // Subtle fill in the right pane so the glyph clearly reads as two panes.
    QPainterPath clip;
    clip.addRoundedRect(frame, radius, radius);
    p.setClipPath(clip);
    QColor paneFill = fg;
    paneFill.setAlpha(55);
    p.fillRect(QRectF(midX, frame.top(), frame.right() - midX, frame.height()), paneFill);
    p.setClipping(false);

    // Rounded frame + the vertical divider between the two panes.
    p.setPen(QPen(fg, penW));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(frame, radius, radius);
    p.drawLine(QPointF(midX, frame.top()), QPointF(midX, frame.bottom()));
    p.end();

    return QIcon(pm);
}

void MainWindow::cloneCurrentDocument() {
    if (!file) {
        return;
    }
    // The UI path: the shared work below, its failure as a message box (the
    // clone_document tool reports the same failure as a tool error instead).
    if (cloneDocumentToNewTab(file) < 0) {
        QMessageBox::warning(this, tr("Clone Tab"),
                             tr("Could not duplicate the current document."));
    }
}

int MainWindow::cloneDocumentToNewTab(MidiFile *original, QString *error) {
    auto fail = [error](const QString &why) {
        if (error) *error = why;
        return -1;
    };
    if (!original) {
        return fail(QStringLiteral("There is no document to duplicate."));
    }
    // Round-trip the document through a temp .mid to get an independent
    // copy. save() sets the original's saved-flag, so preserve+restore it -
    // cloning must not make unsaved work look saved.
    // The copy is the document, not a variant that is only placed in it for
    // listening: in the copy that one would be ordinary notes nobody chose.
    takeBackListeningVariants(original);
    // Remember the source's name now (cloning blanks the copy's path below).
    const QString cloneTitle = documentTabTitle(original) + copyMark(); // shown by documentTitleDisplay()
    const QString tmp = QDir::temp().filePath(
        QStringLiteral("midieditor_clone_%1.mid").arg(QDateTime::currentMSecsSinceEpoch()));
    const bool wasSaved = original->saved();
    const bool savedOk = original->save(tmp, false, QHash<QString, int>(), /*markSaved=*/false);
    original->setSaved(wasSaved);
    if (!savedOk) {
        QFile::remove(tmp); // a partly written temp file, if any
        return fail(QStringLiteral("The document could not be duplicated: its temporary copy "
                                   "could not be written (the temp folder may be full or "
                                   "read-only). Nothing was changed."));
    }

    bool loadOk = false;
    QStringList log;
    MidiFile *clone = new MidiFile(tmp, &loadOk, &log);
    QFile::remove(tmp);
    if (!loadOk) {
        MidiFile::destroyDetached(clone);
        return fail(QStringLiteral("The document could not be duplicated: its temporary copy "
                                   "could not be read back. Nothing was changed."));
    }
    // A fresh, untitled copy the user saves explicitly under a new name; the tab
    // is labelled "<original> (copy)" so it is distinguishable from a blank New.
    clone->setPath(QString());
    clone->setSaved(false);
    openInNewTab(clone, cloneTitle);
    // Unsaved from the start, without an undo step that would tell auto-save.
    markEditedFor(clone);
    return documentListIndexOf(clone);
}

#ifdef MIDIEDITOR_GENERATOR_ENABLED
// The model a generated document comes from (as in the model lists): its
// first Save As appends it to the suggested name, like the marks of AI saves.
static const char *const kGeneratedBy = "generatedBy";

MidiFile *MainWindow::openGeneratedDocument(const QByteArray &smf, const QString &title,
                                            UiText *error, const QString &model) {
    // Same round trip as cloneCurrentDocument(): temp .mid -> MidiFile ->
    // untitled, unsaved tab the user saves explicitly.
    if (_shuttingDown) {
        if (error) *error = UiText::translate("MainWindow", "The editor is shutting down.");
        return nullptr;
    }
    // A live collaboration session stays on its one document: the tab strips
    // are frozen, so a tab opened now would take the editor away from the
    // session document with no way back to it - and none to close the new
    // tab. Every caller keeps its result (a variant, a transcription) and can
    // open it after the session.
    if (_collabTabsLocked || collabLiveActive()) {
        if (error) *error = UiText::translate("MainWindow", "A live collaboration session keeps the editor on one document - the "
                               "result can be opened as a tab when the session has ended.");
        return nullptr;
    }
    // Read from memory: a temp file named by the clock could be the one another
    // editor window writes in the same millisecond.
    MidiFile *generated = MidiFile::fromSmf(smf);
    if (!generated) {
        if (error) *error = UiText::translate("MainWindow", "The generated file could not be read.");
        return nullptr;
    }
    generated->setPath(QString());
    generated->setSaved(false);
    if (!model.isEmpty()) generated->setProperty(kGeneratedBy, model);
    // The tab shows the name its file will get - Save As suggests the same:
    // the title made file-name safe, the model that made it, ".mid".
    QString shown = title;
    QString base = AiFileNaming::fileNameForTitle(title);
    if (!base.isEmpty()) {
        const QString mark = AiFileNaming::modelMark(model);
        if (!mark.isEmpty()) base += QLatin1Char('.') + mark;
        shown = base + QStringLiteral(".mid");
    }
    openInNewTab(generated, shown);
    // Unsaved from the start, but no undo step says so: without this the
    // result - minutes of transcription, a generated song - had no backup
    // until something happened to edit it.
    markEditedFor(generated);
    return generated;
}

QString MainWindow::generatorRefusal() const {
    return GeneratorService::instance()->liveSessionRefusal().display();
}

void MainWindow::settleGeneratorForLiveSession() {
    GeneratorService *service = GeneratorService::instance();
    // No variant stays placed for listening - in any document: from now on
    // every edit of the session document travels to the peers, and a variant
    // nobody chose would arrive there as an edit like any other.
    service->takeBackPreviews();

    // The generator features are refused while the session runs, so a pick
    // that waits could neither generate again nor be listened to: it ends
    // with none kept, and whoever asked (MidiPilot's run) gets that answer.
    bool ended = false;
    CreatorSession *creator = CreatorSession::instance();
    if (creator->isWaitingForPick()) {
        UiText ignored;
        ended = creator->discard(&ignored);
    } else if (creator->isBusy()) {
        // Its model is still writing: the variants would be placed for
        // listening the moment they arrive. The cancelled job ends the
        // session with an answer for the asker.
        service->cancel();
        ended = true;
    }
    // A song build edits its own tab and brings it to the front for every
    // preview. It stops; "Resume" continues it after the session.
    SongBuilder *builder = SongBuilder::instance();
    if (builder->isRunning()) {
        builder->stop();
        ended = true;
    }
    if (ended) {
        statusBar()->showMessage(tr("A live session began: what the generator had under way was stopped. "
                                    "A song build can be resumed after the session."), 10000);
    }
}

void MainWindow::showMidiCreatorForSelection() {
    if (!_midiPilotDock || !_midiPilotTabs || !_midiCreatorWidget) {
        return;
    }
    const QString refusal = generatorRefusal();
    if (!refusal.isEmpty()) {
        statusBar()->showMessage(refusal, 8000);
        return;
    }
    _midiPilotDock->setVisible(true);
    _midiPilotDock->raise();
    _midiPilotTabs->setCurrentWidget(_midiCreatorWidget);
    _midiCreatorWidget->prepareContinueSelection();
}

void MainWindow::showMidiCreatorAtTick(int tick) {
    if (!_midiPilotDock || !_midiPilotTabs || !_midiCreatorWidget) {
        return;
    }
    const QString refusal = generatorRefusal();
    if (!refusal.isEmpty()) {
        statusBar()->showMessage(refusal, 8000);
        return;
    }
    _midiPilotDock->setVisible(true);
    _midiPilotDock->raise();
    _midiPilotTabs->setCurrentWidget(_midiCreatorWidget);
    _midiCreatorWidget->prepareContinueFromTick(tick);
    activeViewContainer()->update(); // the cursor line where it was moved to
}

bool MainWindow::creatorPickWaiting(MidiFile *document) const {
    CreatorSession *creator = CreatorSession::instance();
    return creator->isBusy() && (!document || creator->document() == document);
}

void MainWindow::showCreatorPickWindow() {
    if (!CreatorSession::instance()->showPickWindow()) {
        statusBar()->showMessage(tr("No variants of MidiPilot's Creator wait for a pick."), 6000);
    }
}

QString MainWindow::localModelRefusal() const {
    return NativeRuntime::built()
        ? QString()
        : tr("This build has no ONNX Runtime, so it cannot run models on this PC: re-pitching needs an Orpheus "
             "model running here.");
}

bool MainWindow::creatorPromptReady(const QString &draft, const QString &hint) {
    // Said by its real reason, not one sentence for all of them.
    if (!isMidiPilotUsable()) {
        statusBar()->showMessage(tr("MidiPilot has no AI provider yet - set one up in Settings > MidiPilot AI."),
                                 8000);
        return false;
    }
    if (_midiPilotWidget->isAgentRunning()) {
        if (CreatorSession::instance()->isBusy()) {
            // the Creator's run waits for the variants or the pick: that window first
            showCreatorPickWindow();
            statusBar()->showMessage(tr("MidiPilot's Creator still works on other bars - pick a variant (or keep "
                                        "none) first."),
                                     8000);
        } else {
            statusBar()->showMessage(tr("MidiPilot is still answering - wait for it, or click Stop."), 6000);
        }
        return false;
    }
    if (!_midiPilotWidget->prepareCreatorPrompt(draft, hint)) {
        statusBar()->showMessage(tr("MidiPilot stays in its current chat (the Creator mode starts a new one), or it "
                                    "is busy."),
                                 6000);
        return false;
    }
    return true;
}

void MainWindow::regenerateWithMidiPilot() {
    if (!file || !_midiPilotDock || !_midiPilotWidget) {
        return;
    }
    const QString refusal = generatorRefusal();
    if (!refusal.isEmpty()) {
        statusBar()->showMessage(refusal, 8000);
        return;
    }
    int first = -1, last = -1;
    for (MidiEvent *ev : Selection::instance()->selectedEvents()) {
        if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev)) {
            first = first < 0 ? on->midiTime() : qMin(first, on->midiTime());
            last = qMax(last, on->midiTime());
        }
    }
    if (first < 0) {
        statusBar()->showMessage(tr("Select notes of the bars to write anew first."), 6000);
        return;
    }
    int s = 0, e = 0; // measure() needs real sinks for both
    const int firstBar = file->measure(first, &s, &e);
    const int lastBar = file->measure(last, &s, &e);
    _midiPilotDock->setVisible(true);
    _midiPilotDock->raise();
    if (_midiPilotTabs) _midiPilotTabs->setCurrentWidget(_midiPilotWidget);
    const QString bars = firstBar == lastBar ? tr("bar %1").arg(firstBar) : tr("bars %1-%2").arg(firstBar).arg(lastBar);
    creatorPromptReady(tr("Write %1 anew: ").arg(bars),
                       tr("Creator mode: say how %1 should sound - e.g. \"more drive\", \"calmer\", \"like before "
                          "but wilder\". With only some instruments' notes selected, only those are written anew; "
                          "the MIDI model writes variants, you listen and keep one or none.")
                           .arg(bars));
}

void MainWindow::continueWithMidiPilotAtTick(int tick) {
    if (!file || !_midiPilotDock || !_midiPilotWidget) {
        return;
    }
    const QString refusal = generatorRefusal();
    if (!refusal.isEmpty()) {
        statusBar()->showMessage(refusal, 8000);
        return;
    }
    // "Here" is the nearest bar line, as for "Continue from Here with
    // MidiCreator" on the same menu: a click in the second half of a bar
    // continues after it instead of rewriting it.
    int s = 0, e = 0;
    file->measure(qMax(0, tick), &s, &e);
    const int lineTick = qMax(0, tick) - s <= e - qMax(0, tick) ? s : e;
    int lineStart = 0, lineEnd = 0;
    const int bar = file->measure(lineTick, &lineStart, &lineEnd);
    _midiPilotDock->setVisible(true);
    _midiPilotDock->raise();
    if (_midiPilotTabs) _midiPilotTabs->setCurrentWidget(_midiPilotWidget);
    // The draft names the bar and the length: write_passage gets both as
    // numbers, so notes still selected elsewhere do not decide the range.
    if (creatorPromptReady(tr("From bar %1, write 8 bars: ").arg(bar),
                           tr("Creator mode: say what should come from bar %1 on - e.g. \"a calm interlude\", "
                              "\"4 bars, build up to the chorus\". The MIDI model continues the music before it; you "
                              "listen and keep one or none.")
                               .arg(bar))) {
        // moved only once MidiPilot took the request: a refusal leaves it where it was
        file->setCursorTick(lineStart);
        activeViewContainer()->update();
    }
}

void MainWindow::showTranscribe(const QString &audioPath) {
    if (!_midiPilotDock || !_midiPilotTabs || !_transcribeWidget) {
        return;
    }
    // A transcription ends in a new tab, and a live session keeps the editor
    // on its one document: refused before the file dialog opens.
    const QString refusal = generatorRefusal();
    if (!refusal.isEmpty()) {
        statusBar()->showMessage(refusal, 8000);
        return;
    }
    _midiPilotDock->setVisible(true);
    _midiPilotDock->raise();
    _midiPilotTabs->setCurrentWidget(_transcribeWidget);
    if (audioPath.isEmpty()) {
        _transcribeWidget->browse();
    } else {
        _transcribeWidget->setAudioFile(audioPath);
    }
}

void MainWindow::showDockTab(QWidget *tab) {
    if (!_midiPilotDock || !_midiPilotTabs || !tab) {
        return;
    }
    _midiPilotDock->setVisible(true);
    _midiPilotDock->raise();
    _midiPilotTabs->setCurrentWidget(tab);
}

bool MainWindow::isTranscription(MidiFile *document) const {
    if (!document) {
        return false;
    }
    if (TranscribeService::instance()->resultDocument() == document) {
        return true;
    }
    // a transcription saved and opened again: written with its delay markers
    bool marked = false;
    TranscribeCheck::markedOffset(document, &marked);
    return marked;
}

bool MainWindow::hasUnsureTranscribedNotes(MidiFile *document) const {
    TranscribeService *service = TranscribeService::instance();
    return document && service->resultDocument() == document && !service->isBusy()
           && TranscribeService::unsureNotes(service->lastResult()) > 0;
}

void MainWindow::selectUnsureTranscribedNotes() {
    if (!_transcribeWidget) {
        return;
    }
    const QString said = _transcribeWidget->selectUnsure();
    if (!said.isEmpty()) {
        statusBar()->showMessage(said, 8000);
    }
}

void MainWindow::checkAgainstRecording(MidiFile *document, int fromMeasure, int toMeasure, int trackIndex) {
    MidiFile *target = document ? document : file;
    if (!target) {
        return;
    }
    // its clean-up would reach the peers as edits: not during a live session
    const QString refusal = generatorRefusal();
    if (!refusal.isEmpty()) {
        statusBar()->showMessage(refusal, 8000);
        return;
    }
    TranscribeCheckDialog *dialog = qobject_cast<TranscribeCheckDialog *>(_transcribeCheckDialog.data());
    if (dialog && dialog->isRunning()) {
        // one check at a time: the open one keeps its document until it is done
        dialog->show();
        dialog->raise();
        dialog->activateWindow();
        statusBar()->showMessage(tr("A check against the recording is still listening - wait for it or cancel it."),
                                 6000);
        return;
    }
    if (!dialog) {
        dialog = new TranscribeCheckDialog(this, this);
        _transcribeCheckDialog = dialog;
    }
    dialog->setTarget(target, fromMeasure, toMeasure, trackIndex);
    dialog->show();
    dialog->raise();
    dialog->activateWindow();
}

void MainWindow::showMidiCreatorRepitch() {
    if (!_midiPilotDock || !_midiPilotTabs || !_midiCreatorWidget) {
        return;
    }
    const QString refusal = generatorRefusal();
    if (!refusal.isEmpty()) {
        statusBar()->showMessage(refusal, 8000);
        return;
    }
    const QString noRuntime = localModelRefusal();
    if (!noRuntime.isEmpty()) {
        statusBar()->showMessage(noRuntime, 8000);
        return;
    }
    _midiPilotDock->setVisible(true);
    _midiPilotDock->raise();
    _midiPilotTabs->setCurrentWidget(_midiCreatorWidget);
    _midiCreatorWidget->prepareRepitchSelection();
}
#else
void MainWindow::settleGeneratorForLiveSession() {
    // No generator in this build: nothing is under way.
}
#endif

void MainWindow::closeAllTabs() {
    if (!_documentManager) {
        return;
    }
    // Prompt to save every dirty document across both groups (same as closing
    // each tab by hand); abort the whole operation if the user cancels.
    if (!promptSaveAllDirtyTabs()) {
        return;
    }
    stop();

    // Collect every open file from both groups; they are deleted only after we
    // have switched the views/active document to a fresh document below.
    QList<MidiFile *> oldFiles;
    if (_group1Docs) {
        for (Document *d : _group1Docs->documents()) {
            if (d->file()) oldFiles.append(d->file());
        }
    }
    for (Document *d : _documentManager->documents()) {
        if (d->file() && !oldFiles.contains(d->file())) {
            oldFiles.append(d->file());
        }
    }

    // Drop the secondary group entirely (its view/handles; files freed below).
    if (_group1Docs) {
        _compareFile = nullptr;
        tearDownGroup1();
    }

    // Empty the primary group's tab bar + manager (detach only - the MidiFiles
    // are in oldFiles and deleted at the end).
    _suppressTabSignals = true;
    while (_documentTabBar->count() > 0) {
        _documentTabBar->removeTab(0);
    }
    _suppressTabSignals = false;
    while (_documentManager->count() > 0) {
        _documentManager->removeAt(0);
    }

    // Start fresh with a single empty document (creates the first tab + binds
    // the primary view + makes it active).
    _activeView = mw_matrixWidget;
    newFile();

    // Nothing references the old files anymore, so tear them down.
    for (MidiFile *f : oldFiles) {
        closeDocumentFile(f);
    }

    statusBar()->showMessage(tr("Closed all tabs"), 3000);
}

bool MainWindow::collabLiveActive() const {
#ifdef MIDIEDITOR_COLLAB_ENABLED
    return LanLiveSession::instance()->role() != LanLiveSession::Role::Idle;
#else
    return false;
#endif
}

void MainWindow::setCollabTabLock(bool lock) {
    if (_collabTabsLocked == lock) {
        return;
    }
    _collabTabsLocked = lock;

    // Freeze/unfreeze both tab strips (tab bar + New-Tab / Split / Clone /
    // Close-All / collapse / close buttons) so the session stays single-document.
    if (_group0Strip) _group0Strip->setEnabled(!lock);
    if (_group1Strip) _group1Strip->setEnabled(!lock);

    // No new documents while collab is single-doc.
    if (QAction *a = getActionById("new")) a->setEnabled(!lock);
    if (QAction *a = getActionById("open")) a->setEnabled(!lock);
    // WHY: View > Compare View and the two-row toolbar's tab-tools row (New Tab /
    // Split / Clone / Close All - local QActions outside _actionMap and the group
    // strips) could still open a split or a new tab in a locked session. The bar
    // is rebuilt with the toolbar, so it is looked up by object name, not cached.
    if (QAction *a = getActionById("compare_view")) a->setEnabled(!lock);
    const QList<QToolBar *> tabToolBars = findChildren<QToolBar *>(QStringLiteral("tabToolsBar"));
    for (QToolBar *bar : tabToolBars) bar->setEnabled(!lock);

    // In a split, freeze the NON-session pane so it can't grab the tools or
    // selection (the session document is the one in the focused view at lock
    // time). On unlock, both panes are editable again.
    if (_compareMatrixWidget) {
        if (lock) {
            MatrixWidget *other = (_activeView == _compareMatrixWidget)
                                      ? mw_matrixWidget : _compareMatrixWidget;
            if (other) other->setClaimsToolTarget(false);
        } else {
            if (mw_matrixWidget) mw_matrixWidget->setClaimsToolTarget(true);
            _compareMatrixWidget->setClaimsToolTarget(true);
        }
    }

    statusBar()->showMessage(lock
        ? tr("Tabs are locked for the live collaboration session")
        : tr("Collaboration session ended - tabs unlocked"), 4000);
}

void MainWindow::setSyncViews(bool on) {
    _syncViews = on;
    if (_syncViewsButton && _syncViewsButton->isChecked() != on) {
        _syncViewsButton->setChecked(on);
    }
    if (!_compareMatrixWidget) {
        return;
    }

    if (on) {
        // The secondary group becomes a read-only comparison mirror for NOTES
        // (editingLocked), but it stays focusable so you can still select its tab
        // and adjust ITS track/channel visibility via the side panels (visibility
        // is per-document, not synced). Note edits happen on the left. Scroll /
        // cursor / playback stay anchored to the left regardless of focus.
        _compareMatrixWidget->setClaimsToolTarget(true);
        _compareMatrixWidget->setEditingLocked(true);
        _activeView = mw_matrixWidget;
        if (Document *a = _documentManager ? _documentManager->active() : nullptr) {
            activateDocument(a->file());
        }
        // Snap the secondary to the primary's current viewport + cursor. Read
        // the LEFT view itself, not the shared scrollbars: those track whichever
        // pane was focused, so switching Sync on with the right pane focused
        // pushed the right pane's own position back onto itself. (The left
        // view keeps its position through the re-activation above: setFile()
        // no longer resets a view that is bound again to the same document.)
        snapSecondaryToPrimary();
        statusBar()->showMessage(
            tr("Sync on - the right view follows the left (scroll, cursor & playback); right is read-only"), 5000);
    } else {
        _compareMatrixWidget->setClaimsToolTarget(true);
        // Sync off restores the pane's own lock state - a Show-mode viewer stays locked.
        _compareMatrixWidget->setEditingLocked(_showModeViewerLocked);
        statusBar()->showMessage(tr("Sync off - both views are independent again"), 3000);
    }
    // The scrollbar source view changed (master while synced, focused otherwise) -
    // make the bars reflect it.
    refreshScrollbarsForFocus();
}

void MainWindow::snapSecondaryToPrimary() {
    if (!_compareMatrixWidget) {
        return;
    }
    _syncInProgress = true;
    if (mw_matrixWidget) {
        // Zoom first, then position: the mirroring works in ms / lines,
        // which only lines the two panes up when they share the zoom. A
        // fresh right pane sits at zoom 1 while the left may be zoomed
        // out to the whole song; without this the right showed the first
        // few seconds with the cursor far off-screen. (Before SYNC-JUMP-001
        // the left was reset to zoom 1 here by accident, which hid this.)
        _compareMatrixWidget->applyZoom(mw_matrixWidget->currentScaleX(),
                                        mw_matrixWidget->currentScaleY());
        _compareMatrixWidget->scrollXChanged(mw_matrixWidget->viewStartTimeMs());
        _compareMatrixWidget->scrollYChanged(mw_matrixWidget->viewStartLine());
        // The LEFT document's cursor - after a right-side tab switch the
        // active document is the right one.
        MidiFile *left = mw_matrixWidget->midiFile();
        if (_compareFile && left && left != _compareFile) {
            _compareFile->setCursorTick(left->cursorTick());
        }
    }
    _compareMatrixWidget->update();
    _syncInProgress = false;
}

void MainWindow::syncSecondaryCursor() {
    if (!_syncViews || _syncInProgress || !_compareMatrixWidget || !_compareFile) {
        return;
    }
    // The master is the PRIMARY (left) group's document, regardless of which pane
    // currently has focus (you may focus the right to adjust its visibility). The
    // secondary always follows the master's cursor.
    Document *masterDoc = _documentManager ? _documentManager->active() : nullptr;
    MidiFile *master = masterDoc ? masterDoc->file() : nullptr;
    if (!master || master == _compareFile) {
        return;
    }
    _syncInProgress = true;
    if (_compareFile->cursorTick() != master->cursorTick()) {
        _compareFile->setCursorTick(master->cursorTick());
    }
    _compareMatrixWidget->update();
    _syncInProgress = false;
}

void MainWindow::rebuildTabBar(QTabBar *bar, DocumentManager *mgr) {
    if (!bar || !mgr) {
        return;
    }
    const bool group1 = (bar == _group1TabBar);
    bool &suppress = group1 ? _suppressGroup1TabSignals : _suppressTabSignals;
    suppress = true;
    while (bar->count() > 0) {
        bar->removeTab(0);
    }
    for (int i = 0; i < mgr->count(); ++i) {
        bar->addTab(documentTitleDisplay(mgr->at(i)->title()));
    }
    if (mgr->activeIndex() >= 0) {
        bar->setCurrentIndex(mgr->activeIndex());
    }
    suppress = false;
}

void MainWindow::onTabMoveRequested(DocumentTabBar *source, int sourceIndex,
                                    DocumentTabBar *target, int targetIndex) {
    // A drop ends any drag feedback (group highlight + both bars' carets).
    highlightDropGroup(nullptr);
    if (DocumentTabBar *g0 = qobject_cast<DocumentTabBar *>(_documentTabBar)) {
        g0->clearDropIndicator();
    }
    if (DocumentTabBar *g1 = qobject_cast<DocumentTabBar *>(_group1TabBar)) {
        g1->clearDropIndicator();
    }
    DocumentManager *srcMgr = managerForTabBar(source);
    DocumentManager *tgtMgr = managerForTabBar(target);
    if (!srcMgr || !tgtMgr) {
        return;
    }
    Document *srcDoc = srcMgr->at(sourceIndex);
    if (!srcDoc) {
        return;
    }

    // ----- in-bar reorder ------------------------------------------------
    if (source == target) {
        // targetIndex is an insertion GAP (0..count); map it to the move() index
        // (removing the dragged tab shifts items after it left by one). Pure,
        // unit-tested logic - see DocumentManager::gapToMoveIndex.
        const int to = DocumentManager::gapToMoveIndex(sourceIndex, targetIndex, srcMgr->count());
        if (to == sourceIndex) {
            return;
        }
        srcMgr->move(sourceIndex, to);
        rebuildTabBar(source, srcMgr);
        return;
    }

    // ----- move between groups -------------------------------------------
    MidiFile *f = srcDoc->file();
    const QString title = srcDoc->title();

    // The primary group (group 0) must always keep at least one document - the
    // primary editor view needs something to show.
    if (srcMgr == _documentManager && srcMgr->count() <= 1) {
        statusBar()->showMessage(tr("The primary group must keep at least one tab"), 3000);
        return;
    }

    stop();
    // The document keeps its zoom and scroll position in the other group: the
    // view that shows it now hands them over before the target view binds it.
    for (MatrixWidget *view : {mw_matrixWidget, _compareMatrixWidget}) {
        if (view && view->midiFile() == f) {
            view->rememberViewState();
        }
    }
    srcMgr->removeAt(sourceIndex);            // detaches the file (Document deleted)
    Document *nd = tgtMgr->insert(targetIndex, f, title);
    tgtMgr->setActive(nd);                    // the dropped tab is active in its new group

    rebuildTabBar(source, srcMgr);
    rebuildTabBar(target, tgtMgr);

    // The drop focuses the target group and shows the moved document there.
    if (target == _group1TabBar && _compareMatrixWidget) {
        _activeView = _compareMatrixWidget;
        _compareMatrixWidget->setFile(f);
        _compareFile = f;
        setActiveDocument(f);
    } else { // target is the primary group
        _activeView = mw_matrixWidget;
        activateDocument(f);                  // binds primary view + makes f active
    }

    // Refresh the SOURCE group's view to its new active document - or collapse
    // the secondary group if it just lost its last tab.
    if (srcMgr == _group1Docs) {
        if (_group1Docs->isEmpty()) {
            _compareFile = nullptr;
            tearDownGroup1();
        } else if (_compareMatrixWidget) {
            Document *sa = _group1Docs->active();
            if (sa) {
                _compareMatrixWidget->setFile(sa->file());
                _compareFile = sa->file();
            }
        }
    } else { // source is the primary group: keep its pane on group 0's active
        Document *sa = _documentManager->active();
        if (sa) {
            bindPrimaryView(sa->file());      // view only - the active doc is in the target group
        }
    }
}

void MainWindow::onDocumentTabCloseRequested(int index) {
    if (!_documentManager || !_documentTabBar) {
        return;
    }
    // Keep at least one document open.
    if (_documentManager->count() <= 1) {
        return;
    }
    Document *d = _documentManager->at(index);
    if (!d) {
        return;
    }
    MidiFile *f = d->file();

    // A variant that is only placed for listening goes out before the saved
    // state is read: it must neither be saved nor cause the prompt.
    if (f) takeBackListeningVariants(f);

    // Prompt to save if the tab being closed has unsaved changes. saveBeforeClose
    // acts on the active file, so make the closing tab active first.
    if (f && !f->saved()) {
        if (file != f) {
            _suppressTabSignals = true;
            _documentTabBar->setCurrentIndex(index);
            _suppressTabSignals = false;
            _documentManager->setActiveIndex(index);
            activateDocument(f);
        }
        // The prompt is modal, but the event loop keeps running under it: an
        // MCP client or MidiPilot can save and close tabs, and a finished job
        // can open one. The index asked for may name another tab afterwards,
        // and the closing document may be gone already.
        const QPointer<MidiFile> closing(f);
        if (!saveBeforeClose()) {
            return; // user cancelled
        }
        if (!closing || !_documentManager || !_documentTabBar) {
            return; // closed meanwhile by another path
        }
        index = _documentManager->indexOfFile(f);
        if (index < 0 || _documentManager->count() <= 1) {
            return; // moved away, or the last tab now: it stays
        }
    }

    const bool closingActive = (index == _documentManager->activeIndex());

    // The closing document is deleted below and PlayerThread keeps reading the
    // playing MidiFile on its own thread. Stop for EVERY committed close, not
    // only the active tab's: a playing document can sit in a background tab
    // (clone opens tabs without stopping) and the player exposes no "which
    // file" accessor - same rule as the second group's handler.
    stop();

    _documentManager->removeAt(index);
    _suppressTabSignals = true;
    _documentTabBar->removeTab(index);
    _suppressTabSignals = false;

    if (closingActive) {
        Document *na = _documentManager->active();
        if (na) {
            _suppressTabSignals = true;
            _documentTabBar->setCurrentIndex(_documentManager->activeIndex());
            _suppressTabSignals = false;
            activateDocument(na->file());
        }
    }

    // The closed file is no longer bound to any panel/active document, so tear
    // it down (delete + forget). Guard against deleting the still-active file.
    if (f && f != file) {
        closeDocumentFile(f);
    }

    // If the secondary group is the focused/visible one, closing a primary-group
    // tab must NOT have stolen the active document: restore group 1's document as
    // active (its view already shows it) while the primary view keeps group 0's.
    if (_group1Docs && !_group1Collapsed && _activeView == _compareMatrixWidget &&
        _compareFile) {
        setActiveDocument(_compareFile);
    }
}

MidiFile *MainWindow::getFile() {
    return file;
}

QJsonArray MainWindow::listOpenDocumentsJson() const {
    QJsonArray arr;
    int listIndex = 0;
    auto addDocs = [&](DocumentManager *mgr, int group) {
        if (!mgr) return;
        for (int i = 0; i < mgr->count(); ++i) {
            Document *doc = mgr->at(i);
            if (!doc || !doc->file()) continue;
            QJsonObject o;
            o["index"] = listIndex++;
            o["title"] = doc->title();
            o["path"] = doc->file()->path();
            o["group"] = group;
            o["active"] = (doc->file() == file);
            o["modified"] = !doc->file()->saved();
            arr.append(o);
        }
    };
    addDocs(_documentManager, 0);
    addDocs(_group1Docs, 1);
    return arr;
}

bool MainWindow::isDocumentOpen(MidiFile *f) const {
    if (!f) {
        return false;
    }
    if (_documentManager && _documentManager->indexOfFile(f) >= 0) {
        return true;
    }
    return _group1Docs && _group1Docs->indexOfFile(f) >= 0;
}

MidiFile *MainWindow::documentFileByListIndex(int index) const {
    // MUST mirror listOpenDocumentsJson()'s flattening exactly (including the
    // skip of documents without a file) - the index the tools hand around is
    // positional in that listing.
    if (index < 0) {
        return nullptr;
    }
    int listIndex = 0;
    MidiFile *found = nullptr;
    auto scan = [&](DocumentManager *mgr) {
        if (!mgr || found) return;
        for (int i = 0; i < mgr->count(); ++i) {
            Document *doc = mgr->at(i);
            if (!doc || !doc->file()) continue;
            if (listIndex++ == index) {
                found = doc->file();
                return;
            }
        }
    };
    scan(_documentManager);
    scan(_group1Docs);
    return found;
}

bool MainWindow::activateDocumentByListIndex(int index) {
    // Refused during shutdown: MCP's switch_document and a queued agent step
    // land here while performEarlyCleanup() pumps the loop (SP-01).
    if (index < 0 || _shuttingDown) {
        return false;
    }
    // A live collaboration session stays on its one document. The tab strips
    // are frozen for the user; the callers of this function (an MCP client's
    // switch_document, a preview that brings its tab to the front) must not
    // get around that - once another tab is active nothing leads back.
    if (_collabTabsLocked && documentFileByListIndex(index) != file) {
        return false;
    }
    const int group0Count = _documentManager ? _documentManager->count() : 0;
    if (index < group0Count) {
        if (_documentTabBar && _documentTabBar->currentIndex() == index) {
            onDocumentTabChanged(index); // already current: re-activate + focus
        } else if (_documentTabBar) {
            _documentTabBar->setCurrentIndex(index); // fires the tab-click path
        } else {
            return false;
        }
        return true;
    }
    const int g1Index = index - group0Count;
    const int group1Count = _group1Docs ? _group1Docs->count() : 0;
    if (g1Index < group1Count && _group1TabBar) {
        if (_group1Collapsed) {
            restoreGroup1(); // a hidden pane can't meaningfully be "active"
        }
        if (_group1TabBar->currentIndex() == g1Index) {
            onGroup1TabChanged(g1Index);
        } else {
            _group1TabBar->setCurrentIndex(g1Index);
        }
        return true;
    }
    return false;
}

int MainWindow::documentListIndexOf(MidiFile *f) const {
    // MUST mirror listOpenDocumentsJson()'s flattening (see
    // documentFileByListIndex()).
    if (!f) {
        return -1;
    }
    int listIndex = 0;
    int found = -1;
    auto scan = [&](DocumentManager *mgr) {
        if (!mgr || found >= 0) return;
        for (int i = 0; i < mgr->count(); ++i) {
            Document *doc = mgr->at(i);
            if (!doc || !doc->file()) continue;
            if (doc->file() == f) {
                found = listIndex;
                return;
            }
            ++listIndex;
        }
    };
    scan(_documentManager);
    scan(_group1Docs);
    return found;
}

// ---------------------------------------------------------------------------
// Phase 51 (v2.5.0): document tools for MidiPilot and MCP
// ---------------------------------------------------------------------------

QString MainWindow::aiActorLabel(const QString &source) {
    // Same three forms as ToolDefinitions::protocolActorPrefix, shorter.
    if (!source.startsWith(QLatin1String("mcp"))) {
        return QStringLiteral("MidiPilot");
    }
    const int colon = source.indexOf(QLatin1Char(':'));
    if (colon > 0 && colon + 1 < source.length()) {
        return QStringLiteral("MCP (") + source.mid(colon + 1) + QLatin1Char(')');
    }
    return QStringLiteral("MCP");
}

QString MainWindow::aiDefaultFolder() const {
    if (!startDirectory.isEmpty() && QFileInfo(startDirectory).isDir()) {
        return QDir::cleanPath(QFileInfo(startDirectory).absoluteFilePath());
    }
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
}

bool MainWindow::isOpenDocumentPath(const QString &path) const {
    if (path.isEmpty()) {
        return false;
    }
#ifdef Q_OS_WIN
    const Qt::CaseSensitivity cs = Qt::CaseInsensitive;
#else
    const Qt::CaseSensitivity cs = Qt::CaseSensitive;
#endif
    const QString wanted = QDir::cleanPath(QFileInfo(path).absoluteFilePath());
    auto scan = [&](DocumentManager *mgr) {
        if (!mgr) return false;
        for (int i = 0; i < mgr->count(); ++i) {
            Document *doc = mgr->at(i);
            if (!doc || !doc->file() || doc->file()->path().isEmpty()) continue;
            const QString p = QDir::cleanPath(QFileInfo(doc->file()->path()).absoluteFilePath());
            if (p.compare(wanted, cs) == 0) return true;
        }
        return false;
    };
    return scan(_documentManager) || scan(_group1Docs);
}

QJsonObject MainWindow::aiSaveDocument(MidiFile *f, const QString &name,
                                       const QString &source, bool asNewCopy,
                                       const QString &mode) {
    QJsonObject r;
    r["success"] = false;
    if (_shuttingDown) {
        r["error"] = QStringLiteral("The editor is shutting down.");
        return r;
    }
    if (!f || !isDocumentOpen(f)) {
        r["error"] = QStringLiteral("The document is not open any more. Call list_documents "
                                    "for the current list.");
        return r;
    }

    const QString oldPath = f->path();
    const QString mark = AiFileNaming::markFor(source);
    // "Taken" = a file on disk OR the path of an open document (whose file
    // may be gone from disk): neither is ever written over by the AI.
    auto isTaken = [this](const QString &candidate) {
        return QFileInfo::exists(candidate) || isOpenDocumentPath(candidate);
    };

    // A document opened from a MIDI file: overwrite that file or keep it and
    // write a marked copy? The user decides - through the AI's question (mode,
    // then remembered for this tab: the property dies with the document) or
    // once for all in the settings. Without a decision nothing is written and
    // the result carries the question for the AI to ask.
    // The question, the answer and the file each was about are kept on the
    // document, so an answer never carries over to another file: another tab
    // bound in between, or this tab after a Save As (AiFileNaming::
    // resolveExistingFileSave).
    bool overwrite = false;
    if (!asNewCopy && AiFileNaming::offersOverwrite(oldPath, mark)) {
        static const char *kDecisionProperty = "aiExistingFileSave";
        const QVariantMap stored = f->property(kDecisionProperty).toMap();
        AiFileNaming::ExistingFileDecision decision;
        decision.askedPath = stored.value(QStringLiteral("askedPath")).toString();
        decision.answeredPath = stored.value(QStringLiteral("answeredPath")).toString();
        decision.answer = stored.value(QStringLiteral("answer")).toString();
        const QString setting = _settings->value(QStringLiteral("AI/existing_file_save"),
                                                 QStringLiteral("ask")).toString();
        const AiFileNaming::ExistingFileSave outcome =
            AiFileNaming::resolveExistingFileSave(oldPath, mode, decision, setting);
        auto storeDecision = [&]() {
            QVariantMap m;
            m.insert(QStringLiteral("askedPath"), decision.askedPath);
            m.insert(QStringLiteral("answeredPath"), decision.answeredPath);
            m.insert(QStringLiteral("answer"), decision.answer);
            f->setProperty(kDecisionProperty, m);
        };
        if (outcome == AiFileNaming::ExistingFileSave::Ask) {
            decision.askedPath = oldPath;
            storeDecision();
            const AiFileNaming::SavePlan copyPlan = AiFileNaming::planSave(
                oldPath, name, mark, false, aiDefaultFolder(), isTaken);
            const QString fileName = QFileInfo(oldPath).fileName();
            r["decisionNeeded"] = QStringLiteral("overwrite_or_copy");
            // Concatenated, never .arg()-substituted (file names are input).
            r["question"] = QStringLiteral("Overwrite ") + fileName
                + QStringLiteral(" with the changes, or keep it and save a copy")
                + (copyPlan.ok ? QStringLiteral(" as ") + QFileInfo(copyPlan.targetPath).fileName()
                               : QString())
                + QStringLiteral("?");
            r["overwritePath"] = QDir::toNativeSeparators(oldPath);
            if (copyPlan.ok) {
                r["copyPath"] = QDir::toNativeSeparators(copyPlan.targetPath);
            }
            r["next"] = QStringLiteral(
                "Nothing was saved yet. Put this question to the user in your reply and wait "
                "for the answer, then call save_document again with mode \"overwrite\" or "
                "\"copy\". The answer is remembered for this file until its tab is closed.");
            if (mode == QLatin1String("overwrite")) {
                // Checked before anything is written: an "overwrite" given for
                // another file (another tab, or before a Save As) is not taken.
                r["note"] = QStringLiteral(
                    "mode \"overwrite\" was not taken: the user has not been asked about "
                    "this file yet.");
            }
            return r;
        }
        overwrite = (outcome == AiFileNaming::ExistingFileSave::Overwrite);
        if (!mode.isEmpty()) {
            decision.answeredPath = oldPath; // the user's answer, for this file
            decision.answer = mode;
            storeDecision();
        }
    }

    const AiFileNaming::SavePlan plan = AiFileNaming::planSave(
        oldPath, name, mark, asNewCopy, aiDefaultFolder(), isTaken, overwrite);
    if (!plan.ok) {
        r["error"] = plan.error;
        return r;
    }

    if (!writeDocumentTo(f, plan.targetPath)) {
        r["error"] = QStringLiteral("Could not write ") + QDir::toNativeSeparators(plan.targetPath)
            + QStringLiteral(" - the folder may be read-only or the disk full. The document "
                             "was not marked saved.");
        return r;
    }

    const QString nativePath = QDir::toNativeSeparators(plan.targetPath);
    const bool overwrote = overwrite && plan.inPlace;
    r["success"] = true;
    r["path"] = nativePath;
    r["fileName"] = QFileInfo(plan.targetPath).fileName();
    r["documentIndex"] = documentListIndexOf(f);
    r["savedInPlace"] = plan.inPlace;
    r["overwritten"] = overwrote;
    r["modified"] = !f->saved();
    QStringList notes;
    if (!oldPath.isEmpty() && !plan.inPlace) {
        r["previousPath"] = QDir::toNativeSeparators(oldPath);
        notes << QStringLiteral("The tab now continues on the new file; the previous file "
                                "was not changed.");
    }
    if (overwrote) {
        notes << QStringLiteral("The document's own file was overwritten, as the user chose; "
                                "later saves of this file overwrite it again.");
    } else if (mode == QLatin1String("overwrite") && !asNewCopy && !plan.inPlace
               && _settings->value(QStringLiteral("AI/existing_file_save")).toString()
                      == QLatin1String("copy")
               && AiFileNaming::offersOverwrite(oldPath, mark)) {
        notes << QStringLiteral("Overwriting is turned off: Settings > MidiPilot AI > \"AI saves "
                                "your file\" is set to \"Always save a copy\", so a copy was "
                                "saved. Only the user can change that setting.");
    } else if (mode == QLatin1String("overwrite") && !asNewCopy && !plan.inPlace) {
        // (In place = the AI's own marked copy was rewritten: nothing to explain.)
        notes << QStringLiteral("Overwriting was not possible - only a MIDI file the document "
                                "was opened from can be overwritten - so the file above was "
                                "written instead.");
    }
    if (plan.nameIgnored) {
        notes << (plan.inPlace
            ? QStringLiteral("The name was not used: this document was saved in place. Use "
                             "save_document_as for a new file under another name.")
            : QStringLiteral("The name was not used: this document has a source file, so the "
                             "copy is named after it. Use save_document_as to choose another "
                             "name."));
    }
    if (!notes.isEmpty()) {
        r["note"] = notes.join(QLatin1Char(' '));
    }
    if (hasSilencedParts(f)) {
        r["warning"] = QStringLiteral("Some channels or tracks are muted or hidden in the "
                                      "editor; they are audible in the saved file.");
    }
    // Multi-arg arg(): one pass, so a '%1' inside a file name stays literal.
    statusBar()->showMessage((overwrote ? tr("%1 overwrote %2") : tr("%1 saved %2"))
                                 .arg(aiActorLabel(source), nativePath), 8000);
    return r;
}

QJsonObject MainWindow::aiNewDocument(int ticksPerQuarter, const QString &source) {
    QJsonObject r;
    r["success"] = false;
    if (_shuttingDown) {
        r["error"] = QStringLiteral("The editor is shutting down.");
        return r;
    }
    if (_collabTabsLocked) {
        r["error"] = QStringLiteral("A live collaboration session keeps the editor on one "
                                    "document; no new document can be created until it ends.");
        return r;
    }
    if (ticksPerQuarter > 32767) {
        r["error"] = QStringLiteral("ppq must be between 1 and 32767 (common values: 96, 192, "
                                    "480, 960), or null for the default.");
        return r;
    }

    // Same sequence as File > New (newFile()), minus nothing: stop playback
    // before the active file changes (PlayerThread reads it).
    stop();
    MidiFile *f = new MidiFile();
    if (ticksPerQuarter > 0 && !f->initTicksPerQuarter(ticksPerQuarter)) {
        delete f; // fresh, fully constructed and never shown - safe to delete
        r["error"] = QStringLiteral("The resolution could not be set.");
        return r;
    }
    openInNewTab(f);
    editTrack(1);
    setWindowTitle(tr("%1 v%2 - Untitled Document[*]").arg(QApplication::applicationName(), QApplication::applicationVersion()));

    r["success"] = true;
    r["documentIndex"] = documentListIndexOf(f);
    r["title"] = documentTabTitle(f);
    r["ticksPerQuarter"] = f->ticksPerQuarter();
    r["path"] = QString();
    statusBar()->showMessage(tr("%1 created a new document").arg(aiActorLabel(source)), 8000);
    return r;
}

QJsonObject MainWindow::aiCloneDocument(MidiFile *original, const QString &source) {
    QJsonObject r;
    r["success"] = false;
    if (_shuttingDown) {
        r["error"] = QStringLiteral("The editor is shutting down.");
        return r;
    }
    if (_collabTabsLocked) {
        r["error"] = QStringLiteral("A live collaboration session keeps the editor on one "
                                    "document; no copy can be opened in a new tab until it ends.");
        return r;
    }
    if (!original || !isDocumentOpen(original)) {
        r["error"] = QStringLiteral("The document to duplicate is not open any more - call "
                                    "list_documents for the current list.");
        return r;
    }

    // Like new_document: stop playback before the active file changes
    // (PlayerThread reads it). The Clone button itself does not stop.
    stop();
    QString why;
    const int index = cloneDocumentToNewTab(original, &why);
    MidiFile *clone = index >= 0 ? documentFileByListIndex(index) : nullptr;
    if (!clone) {
        r["error"] = why.isEmpty() ? QStringLiteral("The document could not be duplicated.") : why;
        return r;
    }

    const QString originalTitle = documentTabTitle(original);
    r["success"] = true;
    r["documentIndex"] = index;
    r["title"] = documentShownTitle(clone);
    // Read after the clone: a new tab in the left group moves the indexes of
    // the right group's tabs up by one.
    r["sourceDocumentIndex"] = documentListIndexOf(original);
    r["ticksPerQuarter"] = clone->ticksPerQuarter();
    r["path"] = QString();
    r["modified"] = true;
    r["note"] = QStringLiteral("The original document was not changed. The copy has no file "
                               "yet - save it with save_document_as and a name.");
    // Multi-arg arg(): one pass, so a '%1' inside a file name stays literal.
    //: %1 = MidiPilot or the MCP client, %2 = the title of the duplicated document
    statusBar()->showMessage(tr("%1 cloned %2 into a new tab")
                                 .arg(aiActorLabel(source), documentTitleDisplay(originalTitle)),
                             8000);
    return r;
}

QJsonObject MainWindow::aiOpenDocument(const QString &path, const QString &source) {
    QJsonObject r;
    r["success"] = false;
    if (_shuttingDown) {
        r["error"] = QStringLiteral("The editor is shutting down.");
        return r;
    }
    if (_collabTabsLocked) {
        r["error"] = QStringLiteral("A live collaboration session keeps the editor on one "
                                    "document; no other file can be opened until it ends.");
        return r;
    }

    QString requested = path.trimmed();
    if (requested.size() >= 2 && requested.startsWith(QLatin1Char('"'))
        && requested.endsWith(QLatin1Char('"'))) {
        requested = requested.mid(1, requested.size() - 2).trimmed();
    }
    if (requested.isEmpty()) {
        r["error"] = QStringLiteral("No path was given.");
        return r;
    }
    // Judged as text, before the file system is asked: looking up a path on
    // another machine makes Windows log on there with the user's account, and
    // what the model was told to open may come from a document or a web page.
    if (AiFileNaming::isNetworkOrDevicePath(requested)) {
        r["error"] = QStringLiteral("Only files on a drive of this PC are opened: network and device "
                                    "paths (\\\\server\\share, \\\\?\\...) are not taken. Ask the user "
                                    "to open the file from File > Open.");
        return r;
    }
    QFileInfo fi(QDir::fromNativeSeparators(requested));
    if (!fi.isAbsolute()) {
        // A bare name is looked up where the user last opened a file.
        fi = QFileInfo(QDir(aiDefaultFolder()).absoluteFilePath(fi.filePath()));
    }
    const QString abs = QDir::cleanPath(fi.absoluteFilePath());
    if (!fi.exists() || !fi.isFile()) {
        r["error"] = QStringLiteral("File not found: ") + QDir::toNativeSeparators(abs);
        return r;
    }
    const QString suffix = fi.suffix().toLower();
    if (suffix == QLatin1String("sid")) {
        r["error"] = QStringLiteral("SID tunes are opened from the menu (File > Open): their "
                                    "import can ask for a song length and renders for a while. "
                                    "Ask the user to open it.");
        return r;
    }
    const bool isMidi = suffix == QLatin1String("mid") || suffix == QLatin1String("midi");
    if (!isMidi && !ImportFormats::isImportOnlySuffix(suffix)) {
        r["error"] = QStringLiteral("Not a file MidiEditor opens. Supported: .mid, .midi, Guitar "
                                    "Pro (.gp3-.gp8, .gpx, .gp, .gtp), MusicXML (.musicxml, .xml, "
                                    ".mxl), MuseScore (.mscz, .mscx), MML (.mml, .3mle).");
        return r;
    }

    // Already open: report that tab instead of opening the file twice (two
    // tabs on one path would make every later save ambiguous).
#ifdef Q_OS_WIN
    const Qt::CaseSensitivity cs = Qt::CaseInsensitive;
#else
    const Qt::CaseSensitivity cs = Qt::CaseSensitive;
#endif
    for (int i = 0;; ++i) {
        MidiFile *open = documentFileByListIndex(i);
        if (!open) break;
        if (open->path().isEmpty()) continue;
        if (QDir::cleanPath(QFileInfo(open->path()).absoluteFilePath()).compare(abs, cs) == 0) {
            r["success"] = true;
            r["alreadyOpen"] = true;
            r["documentIndex"] = i;
            r["title"] = documentTabTitle(open);
            r["path"] = QDir::toNativeSeparators(abs);
            r["modified"] = !open->saved();
            return r;
        }
    }

    // Same importer dispatch as openFile(), without its dialogs: no auto-save
    // recovery prompt (reported below instead), no SID (refused above).
    bool ok = true;
    MidiFile *mf = nullptr;
    if (suffix == QLatin1String("gtp") || suffix.startsWith(QLatin1String("gp"))) {
        mf = GpImporter::loadFile(abs, &ok);
    } else if (suffix == QLatin1String("mml") || suffix == QLatin1String("3mle")) {
        mf = MmlImporter::loadFile(abs, &ok);
    } else if (suffix == QLatin1String("musicxml") || suffix == QLatin1String("xml")
               || suffix == QLatin1String("mxl")) {
        mf = MusicXmlImporter::loadFile(abs, &ok);
    } else if (suffix == QLatin1String("mscz") || suffix == QLatin1String("mscx")) {
        mf = MsczImporter::loadFile(abs, &ok);
    } else {
        mf = new MidiFile(abs, &ok);
        if (!ok) {
            // freed with what it read so far (a plain delete leaves events and protocol)
            MidiFile::destroyDetached(mf);
            mf = nullptr;
        }
    }
    if (!ok || !mf) {
        r["error"] = QStringLiteral("The file could not be read: ") + QDir::toNativeSeparators(abs)
            + QStringLiteral(". It may be damaged or use an unsupported version.");
        return r;
    }

    stop();
    openInNewTab(mf);
    addRecentPath(abs);
    // The folder last used for Open, like File -> Open: a later bare name
    // (open_document, an untitled save) resolves against it.
    startDirectory = QFileInfo(abs).absoluteDir().path() + "/";
    C64SoundFontHelper::normalizeDefaultSoundFont(this);

    r["success"] = true;
    r["documentIndex"] = documentListIndexOf(mf);
    r["title"] = documentTabTitle(mf);
    r["path"] = QDir::toNativeSeparators(abs);
    r["ticksPerQuarter"] = mf->ticksPerQuarter();
    if (!isMidi) {
        r["imported"] = true;
        r["note"] = QStringLiteral("Imported from a format MidiEditor cannot write back; "
                                   "save_document writes a marked .mid copy next to it.");
    }
    const QString sidecar = abs + QStringLiteral(".autosave");
    if (QFile::exists(sidecar)
        && QFileInfo(sidecar).lastModified() > QFileInfo(abs).lastModified()) {
        r["autoSaveBackup"] = QDir::toNativeSeparators(sidecar);
        r["warning"] = QStringLiteral("A newer auto-save backup of this file exists; the saved "
                                      "file was opened. Tell the user: opening the file from "
                                      "File > Open offers to recover the backup.");
    }
    statusBar()->showMessage(tr("%1 opened %2").arg(aiActorLabel(source), QDir::toNativeSeparators(abs)), 8000);
    return r;
}

QJsonObject MainWindow::aiCloseDocument(int index, const QString &source) {
    QJsonObject r;
    r["success"] = false;
    if (_shuttingDown) {
        r["error"] = QStringLiteral("The editor is shutting down.");
        return r;
    }
    if (_collabTabsLocked) {
        r["error"] = QStringLiteral("A live collaboration session keeps the editor on one "
                                    "document; tabs cannot be closed until it ends.");
        return r;
    }
    MidiFile *f = documentFileByListIndex(index);
    if (!f) {
        r["error"] = QStringLiteral("Invalid document index - call list_documents for the "
                                    "current list.");
        return r;
    }
    // Title and path concatenated, never .arg()-substituted (file-name input).
    const QString title = documentTabTitle(f);
    const QString path = f->path();
    // a variant placed for listening is no unsaved change of the user's
    takeBackListeningVariants(f);
    if (!f->saved()) {
        r["error"] = QStringLiteral("'") + title + QStringLiteral("' has unsaved changes and "
            "was not closed. Save it first with save_document, or ask the user - the AI "
            "never discards changes.");
        return r;
    }
    // closeDocumentFile() would abort a MidiPilot run working on this file.
    if (_midiPilotWidget && _midiPilotWidget->isAgentRunningOn(f)) {
        r["error"] = QStringLiteral("MidiPilot is working on '") + title
            + QStringLiteral("' right now; it can be closed after that run ends.");
        return r;
    }

    const int g0 = _documentManager ? _documentManager->indexOfFile(f) : -1;
    if (g0 >= 0) {
        if (_documentManager->count() <= 1) {
            r["error"] = QStringLiteral("'") + title + QStringLiteral("' is the last tab of the "
                "left editor group, which always keeps one document open.");
            return r;
        }
        onDocumentTabCloseRequested(g0);
    } else {
        const int g1 = _group1Docs ? _group1Docs->indexOfFile(f) : -1;
        if (g1 < 0) {
            r["error"] = QStringLiteral("The document is not open any more.");
            return r;
        }
        onGroup1TabCloseRequested(g1);
    }
    // Identity check only - f is deleted when the close went through.
    if (isDocumentOpen(f)) {
        r["error"] = QStringLiteral("'") + title + QStringLiteral("' could not be closed.");
        return r;
    }

    r["success"] = true;
    r["closedIndex"] = index;
    r["title"] = title;
    r["path"] = QDir::toNativeSeparators(path);
    r["note"] = QStringLiteral("Document indexes after this one moved down by one - call "
                               "list_documents before using an index again.");
    statusBar()->showMessage(tr("%1 closed %2").arg(aiActorLabel(source), documentTitleDisplay(title)), 8000);
    return r;
}

MatrixWidget *MainWindow::matrixWidget() {
    // Phase 28 (editor groups): return the FOCUSED pane's view. Every caller pairs
    // this with the active document's Selection (SelectionNavigator, TweakTarget,
    // MidiPilot context capture), so they must use the same document's matrix or
    // they'd snap/navigate against the wrong pane when a split is focused on the
    // right. With no split _activeView is the primary, so single-view is unchanged.
    return _activeView ? _activeView : mw_matrixWidget;
}

void MainWindow::matrixSizeChanged(int maxScrollTime, int maxScrollLine,
                                   int vX, int vY) {
    // Phase 28 (editor groups): only the pane the shared scrollbars represent
    // updates their range/value (see scrollPositionsChanged). With no split this
    // is always the primary, so single-view behaviour is unchanged.
    if (QObject::sender() == nullptr || QObject::sender() == scrollbarSourceInner()) {
        // Set scroll bar ranges
        vert->setMaximum(maxScrollLine);
        hori->setMinimum(0);
        hori->setMaximum(maxScrollTime);

        // Set scroll bar values - ensure horizontal starts at 0 for new files
        vert->setValue(qMax(0, qMin(vY, maxScrollLine)));
        // For horizontal: clamp small values to 0 to eliminate dead space
        int clampedVX = (vX < 10) ? 0 : vX;
        hori->setValue(qMax(0, qMin(clampedVX, maxScrollTime)));
    }

    // Update the matrix widget
    refreshMatrixView();
}

void MainWindow::playStop() {
    if (MidiPlayer::isPlaying()) {
        stop();
    } else {
        play();
    }
}

// Mirror the editor's mute state onto the 3 authentic-SID voices: voice ch
// (= MIDI channel ch) is silenced if the channel is muted OR every track that
// carries notes on that channel is muted/hidden.
static void syncSidVoiceMutes(MidiFile *file) {
    if (!file) return;
    SidAudioPlayer *sid = SidAudioPlayer::instance();
    for (int ch = 0; ch < 3; ++ch) {
        bool silenced = file->channelMuted(ch);
        if (!silenced) {
            bool sawEvent = false, anyAudible = false;
            const QMultiMap<int, MidiEvent *> *map = file->channel(ch)->eventMap();
            if (map) {
                for (MidiEvent *e : map->values()) {
                    MidiTrack *t = e ? e->track() : nullptr;
                    if (!t) continue;
                    sawEvent = true;
                    // Only the track's mute (speaker) silences the SID voice;
                    // hiding a track is purely visual, like channel hide.
                    if (!t->muted()) { anyAudible = true; break; }
                }
            }
            if (sawEvent && !anyAudible) silenced = true;
        }
        sid->setVoiceMuted(ch, silenced);
    }
}

void MainWindow::feedSidVisualizer(int ms) {
    if (!file) return;
    const int tick = file->tick(ms);
    for (int ch = 0; ch < 16; ++ch) {
        int level = 0;
        if (!file->channelMuted(ch)) {
            const QMultiMap<int, MidiEvent *> *map = file->channel(ch)->eventMap();
            if (map) {
                for (auto it = map->begin(); it != map->end(); ++it) {
                    if (it.key() > tick) break; // tick-ordered: nothing later is active yet
                    NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
                    if (!on) continue;
                    OffEvent *off = on->offEvent();
                    if (on->midiTime() <= tick && off && off->midiTime() > tick)
                        level = std::max(level, on->velocity());
                }
            }
        }
        MidiOutput::channelActivity[ch].store(level, std::memory_order_relaxed);
    }
}

void MainWindow::play() {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // A generated variant heard on its own leaves the editor usable: Play ends it
    // and plays the document instead of doing nothing while it sounds.
    if (MidiPlayer::isPlaying() && !MidiPlayer::playsDocument()) {
        VariantPreview::instance()->stop();
        if (MidiPlayer::isPlaying() && !MidiPlayer::playsDocument()) {
            MidiPlayer::stop();
        }
    }
#endif
    // Comparison sync-lock: playback is ALWAYS the left (master) document - the
    // right is only a synced reference ("cheat sheet"). If the right was focused
    // (e.g. to adjust its visibility), switch back to the left before playing.
    if (_syncViews && _compareMatrixWidget && _documentManager) {
        if (Document *m = _documentManager->active()) {
            if (m->file() && m->file() != file) {
                _activeView = mw_matrixWidget;
                activateDocument(m->file());
            }
        }
    }
    // Authentic SID playback: when Emulation mode is armed (C64 button) and a
    // .sid is loaded, the normal Play button plays the ORIGINAL tune through
    // libsidplayfp from the cursor position; the matrix cursor follows along.
    {
        SidAudioPlayer *sid = SidAudioPlayer::instance();
        if (file && sid->isArmed() && sid->hasSource() && !MidiInput::recording()
            && !MidiPlayer::isPlaying() && !sid->isPlaying()) {
            const int fromMs = file->msOfTick(file->cursorTick());
            // Phase 28 (editor groups): route the SID cursor to the FOCUSED pane.
            // sid is a singleton, so (like the MIDI player path below) drop any
            // prior pane's connection first - otherwise a UniqueConnection made
            // while the other pane was focused stays live and both cursors move.
            disconnect(sid, SIGNAL(positionChanged(int)), _matrixWidgetContainer, SLOT(timeMsChanged(int)));
            if (_compareMatrixWidget) {
                disconnect(sid, SIGNAL(positionChanged(int)), _compareMatrixWidget, SLOT(timeMsChanged(int)));
            }
            connect(sid, SIGNAL(positionChanged(int)),
                    activeViewContainer(), SLOT(timeMsChanged(int)),
                    Qt::UniqueConnection);
            // Drive the MIDI Visualizer from the SID position (no MIDI is sent
            // to the output in Emulation mode, so its bars would stay empty).
            connect(sid, &SidAudioPlayer::positionChanged,
                    this, &MainWindow::feedSidVisualizer, Qt::UniqueConnection);
            // Same for the retro time display - it's normally fed by the MIDI
            // player thread, which doesn't run in Emulation mode.
            if (_timeDisplay)
                connect(sid, &SidAudioPlayer::positionChanged,
                        _timeDisplay, &TimeDisplayWidget::onPlaybackPositionChanged,
                        Qt::UniqueConnection);
            // Stop at the end of the note roll (real playback, not an endless loop).
            connect(sid, SIGNAL(finished()), this, SLOT(stop()), Qt::UniqueConnection);
            // Mirror the editor's channel + track mutes onto the 3 SID voices.
            syncSidVoiceMutes(file);
            // maxTime() (ms) is the right unit here — lengthMs is the auto-stop
            // position in milliseconds. Surface a failure instead of a silent
            // dead transport (BUG-C64-002).
            if (!sid->play(fromMs, file->maxTime())) {
                statusBar()->showMessage(
                    tr("Could not start SID playback — check the audio output device."), 5000);
            }
            return;
        }
    }
    if (!MidiOutput::isConnected()) {
        CompleteMidiSetupDialog *d = new CompleteMidiSetupDialog(this, false, true);
        d->setModal(true);
        d->exec();
        delete d;
        return;
    }
    if (file && !MidiInput::recording() && !MidiPlayer::isPlaying()) {
        // Position the FOCUSED view's cursor at the play start.
        scrollActiveViewToTickMs(file->msOfTick(file->cursorTick()));

        // UX-PLAY-001: keep tracks/channels/event/protocol panels live during playback
        // by default so the user can toggle visibility while listening. Opt-out via
        // System & Performance settings ("Lock side panels during playback").
        const bool lockPanelsDuringPlayback =
            _settings->value("playback/lock_panels", false).toBool();
        if (lockPanelsDuringPlayback) {
            _miscWidgetContainer->setEnabled(false);
            channelWidget->setEnabled(false);
            protocolWidget->setEnabled(false);
            _trackWidget->setEnabled(false);
            eventWidget()->setEnabled(false);
        }
        // PERFORMANCE: Don't disable matrix widget during playback to allow mouse wheel scrolling
        // The widget itself handles playback state checks for editing operations
        // _matrixWidgetContainer->setEnabled(false);

        MidiPlayer::play(file);
        connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), this, SLOT(stop()));
#ifdef MIDIEDITOR_COLLAB_ENABLED
        // Show-mode follow-the-host: presenter's Play click → broadcast
        // so viewers can play along in their own editor. Guarded
        // against re-entry from a remote-trigger application path.
        if (!_applyingRemotePlayback) {
            LanLiveSession::instance()->broadcastPlayback(
                QStringLiteral("start"), file->cursorTick());
        }
#endif

        // Connect playback cursor updates for all platforms (not just Windows)
        // This is essential for the playback cursor to move during playback
        // Disconnect first to prevent accumulating connections across play/stop cycles
        // Route the playback cursor to the FOCUSED view (the pane showing the
        // file being played), clearing any stale connection on either view first.
        disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _matrixWidgetContainer, SLOT(timeMsChanged(int)));
        if (_compareMatrixWidget) {
            disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _compareMatrixWidget, SLOT(timeMsChanged(int)));
        }
        connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), activeViewContainer(), SLOT(timeMsChanged(int)));
        // Phase 28: comparison sync-lock - run the playback cursor in BOTH panes
        // (regardless of which is focused) so they scroll along together; audio is
        // the active document only.
        if (_syncViews && _compareMatrixWidget) {
            if (activeViewContainer() != _matrixWidgetContainer) {
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _matrixWidgetContainer, SLOT(timeMsChanged(int)));
            }
            if (activeViewContainer() != _compareMatrixWidget) {
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _compareMatrixWidget, SLOT(timeMsChanged(int)));
            }
        }

        // Connect lyric timeline playback cursor
        disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricTimeline, SLOT(onPlaybackPositionChanged(int)));
        connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricTimeline, SLOT(onPlaybackPositionChanged(int)));

        // 1.6.1 (UX-VOICE-LANE-001): keep the FFXIV Voices lane's playback
        // cursor in sync with the matrix widget. Re-establish on every
        // play() because PlayerThread is recreated on Windows.
        if (_voiceLaneWidget) {
            disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _voiceLaneWidget, SLOT(onPlaybackPositionChanged(int)));
            connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _voiceLaneWidget, SLOT(onPlaybackPositionChanged(int)));
            disconnect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _voiceLaneWidget, SLOT(update()));
            connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _voiceLaneWidget, SLOT(update()));
        }

        // Connect lyric visualizer playback signals
        // On Windows, PlayerThread is destroyed/recreated each play(), breaking toolbar-time connections
        if (_lyricVisualizer) {
            disconnect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
            connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
            disconnect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
            connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
            disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
            connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
        }

        // Phase 41: cursor-time display follows playback. Re-establish on
        // every play() because PlayerThread is recreated on Windows.
        if (_timeDisplay) {
            disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
            connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
            disconnect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
            connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
        }
    }
}

void MainWindow::record() {
    if (!MidiOutput::isConnected() || !MidiInput::isConnected()) {
        CompleteMidiSetupDialog *d = new CompleteMidiSetupDialog(this, !MidiInput::isConnected(), !MidiOutput::isConnected());
        d->setModal(true);
        d->exec();
        delete d;
        return;
    }

    if (!file) {
        newFile();
    }

    if (!MidiInput::recording() && !MidiPlayer::isPlaying()) {
        // play current file
        if (file) {
            if (file->pauseTick() >= 0) {
                file->setCursorTick(file->pauseTick());
                file->setPauseTick(-1);
            }

            // Update playback cursor position using the appropriate widget type
            if (OpenGLMatrixWidget *openglMatrix = qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer)) {
                openglMatrix->timeMsChanged(file->msOfTick(file->cursorTick()), true);
            } else if (MatrixWidget *matrixWidget = qobject_cast<MatrixWidget*>(_matrixWidgetContainer)) {
                matrixWidget->timeMsChanged(file->msOfTick(file->cursorTick()), true);
            }

            // UX-PLAY-001: see play() - same opt-out toggle gates panel locking here.
            const bool lockPanelsDuringPlayback =
                _settings->value("playback/lock_panels", false).toBool();
            if (lockPanelsDuringPlayback) {
                _miscWidgetContainer->setEnabled(false);
                channelWidget->setEnabled(false);
                protocolWidget->setEnabled(false);
                _trackWidget->setEnabled(false);
                eventWidget()->setEnabled(false);
            }
            // PERFORMANCE: Don't disable matrix widget during playback to allow mouse wheel scrolling
            // The widget itself handles playback state checks for editing operations
            // _matrixWidgetContainer->setEnabled(false);
            MidiPlayer::play(file);
            MidiInput::startInput();
            connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), this, SLOT(stop()));
            // Connect playback cursor updates for all platforms (not just Windows)
            // This is essential for the playback cursor to move during playback
            // Disconnect first to prevent accumulating connections across play/stop cycles
            disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _matrixWidgetContainer, SLOT(timeMsChanged(int)));
            connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _matrixWidgetContainer, SLOT(timeMsChanged(int)));

            // Connect lyric timeline playback cursor (record mode)
            disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricTimeline, SLOT(onPlaybackPositionChanged(int)));
            connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricTimeline, SLOT(onPlaybackPositionChanged(int)));

            // 1.6.1 (UX-VOICE-LANE-001): same FFXIV voice-lane reconnect for record mode.
            if (_voiceLaneWidget) {
                disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _voiceLaneWidget, SLOT(onPlaybackPositionChanged(int)));
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _voiceLaneWidget, SLOT(onPlaybackPositionChanged(int)));
                disconnect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _voiceLaneWidget, SLOT(update()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _voiceLaneWidget, SLOT(update()));
            }

            // Connect lyric visualizer playback signals (record mode)
            if (_lyricVisualizer) {
                disconnect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
                disconnect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
                disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
            }

            // Phase 41: cursor-time display follows playback (record mode).
            if (_timeDisplay) {
                disconnect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
                disconnect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
            }
        }
    }
}

void MainWindow::pause() {
    if (file) {
        // Authentic SID: remember the position so the next Play resumes there.
        SidAudioPlayer *sid = SidAudioPlayer::instance();
        if (sid->isPlaying()) {
            file->setCursorTick(file->tick(sid->positionMs()));
            sid->stop();
            return;
        }
        if (MidiPlayer::isPlaying()) {
            file->setPauseTick(file->tick(MidiPlayer::timeMs()));
            stop(false, false, false);
        }
    }
}

void MainWindow::stop(bool autoConfirmRecord, bool addEvents, bool resetPause) {
    if (!file) {
        return;
    }

    // Authentic SID playback (Emulation mode): stop it too. The rest of this
    // function is a no-op when the MIDI player isn't running.
    SidAudioPlayer::instance()->stop();
    // Clear the visualizer's channel activity (the SID feed has stopped; bars
    // decay from here). Harmless for the MIDI path (already cleared on stop).
    MidiOutput::resetChannelActivity();
    // Snap the retro time display back to the cursor (the SID position feed
    // emits no "stopped" of its own; idempotent for the MIDI path).
    if (_timeDisplay)
        _timeDisplay->onPlaybackStopped();

    disconnect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), this, SLOT(stop()));
#ifdef MIDIEDITOR_COLLAB_ENABLED
    // Show-mode follow-the-host: presenter's Stop → broadcast. Same
    // re-entry guard as the play() path.
    if (!_applyingRemotePlayback && MidiPlayer::isPlaying()) {
        LanLiveSession::instance()->broadcastPlayback(
            QStringLiteral("stop"), file->cursorTick());
    }
#endif

    if (resetPause) {
        file->setPauseTick(-1);
        // refreshMatrixView() instead of a bare deref: the editor views are gone
        // (pointers nulled) once performEarlyCleanup() has run, and this slot is
        // reachable from a queued playerStopped().
        refreshMatrixView();
    }
    if (!MidiInput::recording() && MidiPlayer::isPlaying()) {
        MidiPlayer::stop();
        if (_miscWidgetContainer) _miscWidgetContainer->setEnabled(true);
        channelWidget->setEnabled(true);
        _trackWidget->setEnabled(true);
        protocolWidget->setEnabled(true);
        // Matrix widget was never disabled, so no need to re-enable
        // _matrixWidgetContainer->setEnabled(true);
        eventWidget()->setEnabled(true);
        // Update playback cursor position using the appropriate widget type
        if (OpenGLMatrixWidget *openglMatrix = qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer)) {
            openglMatrix->timeMsChanged(MidiPlayer::timeMs(), true);
        } else if (MatrixWidget *matrixWidget = qobject_cast<MatrixWidget*>(_matrixWidgetContainer)) {
            matrixWidget->timeMsChanged(MidiPlayer::timeMs(), true);
        }
        // Reset lyric timeline playback position
        if (_lyricTimeline) _lyricTimeline->onPlaybackPositionChanged(-1);
        _trackWidget->setEnabled(true);
        panic();
    }

    MidiTrack *track = file->track(NewNoteTool::editTrack());
    if (!track) {
        return;
    }

    if (MidiInput::recording()) {
        MidiPlayer::stop();
        panic();
        if (_miscWidgetContainer) _miscWidgetContainer->setEnabled(true);
        channelWidget->setEnabled(true);
        protocolWidget->setEnabled(true);
        if (_matrixWidgetContainer) _matrixWidgetContainer->setEnabled(true);
        _trackWidget->setEnabled(true);
        eventWidget()->setEnabled(true);
        QMultiMap<int, MidiEvent *> events = MidiInput::endInput(track);

        if (events.isEmpty() && !autoConfirmRecord) {
            QMessageBox::information(this, tr("Information"), tr("No events recorded."));
        } else {
            RecordDialog *dialog = new RecordDialog(file, events, _settings, this);
            dialog->setModal(true);
            if (!autoConfirmRecord) {
                dialog->show();
            } else {
                if (addEvents) {
                    dialog->enter();
                }
            }
        }
    }
}

void MainWindow::forward() {
    if (!file)
        return;

    QList<TimeSignatureEvent *> *eventlist = nullptr;
    int ticksleft;
    int oldTick = file->cursorTick();
    if (file->pauseTick() >= 0) {
        oldTick = file->pauseTick();
    }
    if (MidiPlayer::isPlaying() && !MidiInput::recording()) {
        oldTick = file->tick(MidiPlayer::timeMs());
        stop(true);
    }
    file->measure(oldTick, oldTick, &eventlist, &ticksleft);

    int newTick = oldTick - ticksleft + eventlist->last()->ticksPerMeasure();
    delete eventlist;
    file->setPauseTick(-1);
    if (newTick <= file->endTick()) {
        file->setCursorTick(newTick);
        scrollActiveViewToTickMs(file->msOfTick(newTick)); // follow the FOCUSED view
    }
    activeViewContainer()->update();
}

void MainWindow::back() {
    if (!file)
        return;

    QList<TimeSignatureEvent *> *eventlist = nullptr;
    int ticksleft;
    int oldTick = file->cursorTick();
    if (file->pauseTick() >= 0) {
        oldTick = file->pauseTick();
    }
    if (MidiPlayer::isPlaying() && !MidiInput::recording()) {
        oldTick = file->tick(MidiPlayer::timeMs());
        stop(true);
    }
    file->measure(oldTick, oldTick, &eventlist, &ticksleft);
    int newTick = oldTick;
    if (ticksleft > 0) {
        newTick -= ticksleft;
    } else {
        newTick -= eventlist->last()->ticksPerMeasure();
    }
    file->measure(newTick, newTick, &eventlist, &ticksleft);
    if (ticksleft > 0) {
        newTick -= ticksleft;
    }
    delete eventlist;
    file->setPauseTick(-1);
    if (newTick >= 0) {
        file->setCursorTick(newTick);
        scrollActiveViewToTickMs(file->msOfTick(newTick)); // follow the FOCUSED view
    }
    activeViewContainer()->update();
}

void MainWindow::backToBegin() {
    if (!file)
        return;

    file->setPauseTick(0);
    file->setCursorTick(0);

    activeViewContainer()->update();
}

void MainWindow::forwardMarker() {
    if (!file)
        return;

    int oldTick = file->cursorTick();
    if (file->pauseTick() >= 0) {
        oldTick = file->pauseTick();
    }
    if (MidiPlayer::isPlaying() && !MidiInput::recording()) {
        oldTick = file->tick(MidiPlayer::timeMs());
        stop(true);
    }

    int newTick = -1;

    foreach(MidiEvent* event, file->channel(16)->eventMap()->values()) {
        int eventTick = event->midiTime();
        if (eventTick <= oldTick) continue;
        TextEvent *textEvent = dynamic_cast<TextEvent *>(event);

        if (textEvent && textEvent->type() == TextEvent::MARKER) {
            newTick = eventTick;
            break;
        }
    }

    if (newTick < 0) return;
    file->setPauseTick(newTick);
    file->setCursorTick(newTick);
    scrollActiveViewToTickMs(file->msOfTick(newTick)); // follow the FOCUSED view
    activeViewContainer()->update();
}

void MainWindow::backMarker() {
    if (!file)
        return;

    int oldTick = file->cursorTick();
    if (file->pauseTick() >= 0) {
        oldTick = file->pauseTick();
    }
    if (MidiPlayer::isPlaying() && !MidiInput::recording()) {
        oldTick = file->tick(MidiPlayer::timeMs());
        stop(true);
    }

    int newTick = 0;
    QList<MidiEvent *> events = file->channel(16)->eventMap()->values();

    for (int eventNumber = events.size() - 1; eventNumber >= 0; eventNumber--) {
        MidiEvent *event = events.at(eventNumber);
        int eventTick = event->midiTime();
        if (eventTick >= oldTick) continue;
        TextEvent *textEvent = dynamic_cast<TextEvent *>(event);

        if (textEvent && textEvent->type() == TextEvent::MARKER) {
            newTick = eventTick;
            break;
        }
    }

    file->setPauseTick(newTick);
    file->setCursorTick(newTick);
    scrollActiveViewToTickMs(file->msOfTick(newTick)); // follow the FOCUSED view
    activeViewContainer()->update();
}

void MainWindow::save() {
    if (!file)
        return;

    // Import-only formats can't be written back: MidiFile::save() emits Standard
    // MIDI bytes, which would overwrite the original (a .sid / .gp5 / .musicxml /
    // …) with garbage under its native extension - and the .sid would no longer
    // re-import. Redirect to Save As (forces .mid); the original stays intact.
    // (Classifier shared with the collab copy path + unit tests - see
    // ImportOnlyFormats.h.)
    if (ImportFormats::isImportOnly(file->path())) {
        QMessageBox::information(
            this, tr("Save as MIDI"),
            tr("This file was imported from a format that can't be saved back in "
               "place (SID / Guitar Pro / MusicXML / MuseScore).\n\n"
               "It will be saved as a Standard MIDI file (.mid). Your original "
               "file stays untouched."));
        saveas();
        return;
    }

    if (QFile(file->path()).exists()) {
        bool printMuteWarning = false;

        for (int i = 0; i < 16; i++) {
            MidiChannel *ch = file->channel(i);
            if (ch->mute()) {
                printMuteWarning = true;
            }
        }
        foreach(MidiTrack* track, *(file->tracks())) {
            if (track->muted()) {
                printMuteWarning = true;
            }
        }

        if (printMuteWarning) {
            QMessageBox::information(this, tr("Channels/Tracks mute"), tr("One or more channels/tracks are not audible. They will be audible in the saved file."), QMessageBox::Ok);
        }

        if (!writeDocumentTo(file, file->path())) {
            QMessageBox::warning(this, tr("Error"), QString(tr("The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.")));
        }
    } else {
        saveas();
    }
}

bool MainWindow::writeDocumentTo(MidiFile *f, const QString &path) {
    if (!f || path.isEmpty()) {
        return false;
    }
    const QString oldPath = f->path();
    // Save, Save As and the AI's save_document all come through here. A
    // variant that a pick window placed for listening is not part of the
    // document yet: written now it would replace the bars it stands in for on
    // disk, and taking it back afterwards would leave the document marked as
    // saved with other notes than its file. It goes out first; the pick stays
    // open and the variant can be placed again.
    const bool hadListeningVariant = hasListeningVariant(f);
    if (hadListeningVariant) {
        takeBackListeningVariants(f);
    }
    if (!f->save(path)) {
        return false;
    }
    if (hadListeningVariant) {
        statusBar()->showMessage(tr("Saved without the variant that was placed for listening - select it "
                                    "again in the pick window to hear it"), 10000);
    }
    if (path != oldPath) {
        f->setPath(path);
        refreshDocumentTabTitle(f); // rename the tab to match the new filename
        addRecentPath(path);
    }
    // The "[*]" marker and the title belong to the ACTIVE document only - an
    // AI save of a background tab must not touch them.
    if (f == file) {
        setWindowTitle(QApplication::applicationName() + " v" + QApplication::applicationVersion() + " - " + f->path() + "[*]");
        setWindowModified(false);
    }
    // WHY oldPath: the backup was written for the path the document had BEFORE
    // a rename (oldPath + ".autosave", or the untitled slot); cleaning the NEW
    // path orphaned it and re-offered a stale recovery on every open.
    cleanupAutoSaveFor(f, oldPath);
#ifdef MIDIEDITOR_COLLAB_ENABLED
    CollabService::instance()->onFileSaved(f, path);
#endif
    return true;
}

bool MainWindow::hasSilencedParts(MidiFile *f) const {
    if (!f) {
        return false;
    }
    for (int i = 0; i < 16; i++) {
        MidiChannel *ch = f->channel(i);
        if (ch->mute() || !ch->visible()) {
            return true;
        }
    }
    foreach(MidiTrack* track, *(f->tracks())) {
        // hiddenByUser(): a temporary focus overlay is not a property of
        // the saved file, so it must not raise the "not audible" warning
        // (FOCUS-DEADEYE-001).
        if (track->muted() || track->hiddenByUser()) {
            return true;
        }
    }
    return false;
}

bool MainWindow::saveas() {
    if (!file)
        return false;

    QString oldPath = file->path();
    QFileInfo oldInfo(oldPath);
    QString dir = startDirectory;
    if (oldInfo.exists()) {
        dir = oldInfo.dir().path();
    }
    if (!QFileInfo(dir).isDir()) dir = QDir::homePath(); // a folder that is gone since
    // Pre-fill the dialog with the original song name + .mid so the user doesn't
    // have to retype it. Matters most when save() routed an import-only file
    // (SID / Guitar Pro / MusicXML / MuseScore) here: we already know its name,
    // so suggest "<original>.mid" instead of an empty field. A document without
    // a file suggests the title its tab shows - a song build, a transcription or
    // a generated variant has a name of its own; a plain new one has none.
    QString base = oldInfo.completeBaseName();
    if (base.isEmpty()) {
        // the title as the tab shows it (a clone's mark in the interface language)
        const QString title = documentShownTitle(file);
        if (title != untitledDocumentTitle())
            base = AiFileNaming::fileNameForTitle(documentTitleDisplay(title));
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        // made by a model: its name goes with the file, as ".midipilot" / ".mcp" do for AI saves
        // (the tab's title carries it already since it opened; a title from before does not)
        const QString mark = AiFileNaming::modelMark(file->property(kGeneratedBy).toString());
        if (!base.isEmpty() && !mark.isEmpty() && !base.endsWith(QLatin1Char('.') + mark))
            base += QLatin1Char('.') + mark;
#endif
    }
    QString startLocation = dir;
    if (!base.isEmpty()) {
        startLocation = QDir(dir).filePath(base + QStringLiteral(".mid"));
    }
    QString newPath = QFileDialog::getSaveFileName(this, tr("Save file as..."), startLocation,
                                                   tr("MIDI files (*.mid *.midi);;All files (*)"));

    if (newPath == "") {
        return false; // user cancelled the dialog
    }

    // automatically add '.mid' extension
    if (!newPath.endsWith(".mid", Qt::CaseInsensitive) && !newPath.endsWith(".midi", Qt::CaseInsensitive)) {
        newPath.append(".mid");
    }

    if (writeDocumentTo(file, newPath)) {
        if (hasSilencedParts(file)) {
            QMessageBox::information(this, tr("Channels/Tracks mute"), tr("One or more channels/tracks are not audible. They will be audible in the saved file."), QMessageBox::Ok);
        }
        return true;
    } else {
        QMessageBox::warning(this, tr("Error"), QString(tr("The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.")));
        return false;
    }
}

void MainWindow::load() {
    // Phase 28: Open loads the chosen file into a new tab; the current document
    // stays open, so no save-prompt here (it lives on tab close). oldPath is
    // still used to seed the dialog's starting directory.
    QString oldPath = startDirectory;
    if (file) {
        oldPath = file->path();
    }

    QFile f(oldPath);
    QString dir = startDirectory;
    if (f.exists()) {
        dir = QFileInfo(f).dir().path();
    }
    QString midi = "*.mid *.midi";
#ifdef GP678_SUPPORT
    QString gp   = "*.gtp *.gp3 *.gp4 *.gp5 *.gp6 *.gp7 *.gp8 *.gpx *.gp";
#else
    QString gp   = "*.gtp *.gp3 *.gp4 *.gp5";
#endif
    QString mml  = "*.mml *.3mle";
    QString xml  = "*.musicxml *.xml *.mxl";
    QString msc  = "*.mscz *.mscx";
    QString sid  = "*.sid";
    //: the file type list of the Open dialog: names before the brackets, ";;" between the types;
    //: %1-%6 = the file patterns
    QString filter = tr(
        "Music Files (%1 %2 %3 %4 %5 %6);;"
        "MIDI Files (%1);;"
        "Guitar Pro Files (%2);;"
        "MML Files (%3);;"
        "MusicXML Files (%4);;"
        "MuseScore Files (%5);;"
        "C64 SID Files (%6);;"
        "All Files (*)")
        .arg(midi, gp, mml, xml, msc, sid);

    QString newPath = QFileDialog::getOpenFileName(this, tr("Open file"), dir, filter);

    if (!newPath.isEmpty()) {
        openFile(newPath);
    }
}

void MainWindow::loadFile(QString nfile) {
    // Phase 28: loads into a new tab (see load()); no save-prompt for the
    // current document here.
    if (!nfile.isEmpty()) {
        openFile(nfile);
    }
}

void MainWindow::openFile(QString filePath) {
    bool ok = true;

    QFile nf(filePath);

    if (!nf.exists()) {
        QMessageBox::warning(this, tr("Error"), tr("The file [%1] does not exist!").arg(filePath));
        return;
    }

    startDirectory = QFileInfo(nf).absoluteDir().path() + "/";

    // Check for auto-save recovery sidecar
    QString autoPath = filePath + ".autosave";
    bool useAutoSave = false;
    if (QFile::exists(autoPath)) {
        QFileInfo autoInfo(autoPath);
        QFileInfo origInfo(filePath);
        if (autoInfo.lastModified() > origInfo.lastModified()) {
            auto result = QMessageBox::question(this, tr("Auto-Save Recovery"),
                tr("A more recent auto-saved backup was found for:\n%1\n\n"
                   "Backup from: %2\nOriginal from: %3\n\n"
                   "Would you like to recover the backup?")
                    .arg(filePath)
                    .arg(QLocale().toString(autoInfo.lastModified(), QLocale::ShortFormat))
                    .arg(QLocale().toString(origInfo.lastModified(), QLocale::ShortFormat)),
                QMessageBox::Yes | QMessageBox::No);
            useAutoSave = (result == QMessageBox::Yes);
            if (!useAutoSave) {
                QFile::remove(autoPath);
            }
        } else {
            QFile::remove(autoPath);  // Stale auto-save, clean up
        }
    }

    MidiFile *mf = nullptr;
    QString lowerPath = filePath.toLower();

    // WHY: every .autosave sidecar is a Standard MIDI file whatever the original
    // format, so recovery must read it through the MIDI loader - the importer
    // branches below re-import the UNEDITED original while the UI claimed
    // recovery. An unreadable sidecar falls back to the normal load and drops the
    // recovery claim (the sidecar stays on disk for the next open).
    if (useAutoSave) {
        mf = new MidiFile(autoPath, &ok);
        if (!ok || !mf) {
            MidiFile::destroyDetached(mf);
            mf = nullptr;
            ok = true;
            useAutoSave = false;
        }
    }

    // Detect Guitar Pro formats
    if (mf) {
        // Recovered from the auto-save sidecar - skip the format dispatch.
    } else if (lowerPath.endsWith(".gtp") || lowerPath.endsWith(".gp3") ||
        lowerPath.endsWith(".gp4") || lowerPath.endsWith(".gp5") ||
        lowerPath.endsWith(".gp6") || lowerPath.endsWith(".gp7") ||
        lowerPath.endsWith(".gp8") || lowerPath.endsWith(".gpx") ||
        lowerPath.endsWith(".gp")) {
        mf = GpImporter::loadFile(filePath, &ok);
    } else if (lowerPath.endsWith(".mml") || lowerPath.endsWith(".3mle")) {
        mf = MmlImporter::loadFile(filePath, &ok);
    } else if (lowerPath.endsWith(".musicxml") || lowerPath.endsWith(".xml") ||
               lowerPath.endsWith(".mxl")) {
        mf = MusicXmlImporter::loadFile(filePath, &ok);
    } else if (lowerPath.endsWith(".mscz") || lowerPath.endsWith(".mscx")) {
        mf = MsczImporter::loadFile(filePath, &ok);
    } else if (lowerPath.endsWith(".sid")) {
        // RSID tunes are transcribed via the cycle-accurate libsidplayfp engine
        // (~1-2 s); show a busy indicator so the pause reads as "rendering",
        // not a freeze. PSID is fast (and may pop its own length dialog), so
        // skip the indicator there.
        const bool slowRender = SidImporter::isInterruptPlayer(filePath);
        QScopedPointer<QProgressDialog> sidProgress;
        std::function<void(int, int)> onProgress;
        if (slowRender) {
            sidProgress.reset(new QProgressDialog(
                tr("Rendering SID via the libsidplayfp engine…"),
                QString() /* no cancel button */, 0, 100, this));
            sidProgress->setWindowTitle(tr("Importing SID"));
            sidProgress->setWindowModality(Qt::ApplicationModal);
            sidProgress->setMinimumDuration(0);
            sidProgress->setValue(0);
            QProgressDialog *dlg = sidProgress.data();
            onProgress = [dlg](int done, int total) {
                if (total > 0) dlg->setValue(qBound(0, done * 100 / total, 100));
                QApplication::processEvents(); // keep the bar animating
            };
            QApplication::setOverrideCursor(Qt::WaitCursor);
            QApplication::processEvents(); // paint the dialog before rendering
        }
        mf = SidImporter::loadFile(filePath, &ok, this, onProgress);
        if (slowRender)
            QApplication::restoreOverrideCursor();
    } else {
        mf = new MidiFile(filePath, &ok);
        if (!ok) {
            // freed with what it read so far (a plain delete leaves events and protocol)
            MidiFile::destroyDetached(mf);
            mf = nullptr;
        }
    }

    if (ok && mf) {
        stop();
        if (useAutoSave) {
            mf->setPath(filePath);   // Point to original file path
            mf->setSaved(false);     // Mark as dirty - user should save explicitly
        }
        openInNewTab(mf);            // Phase 28: open the loaded file in a new tab
        if (useAutoSave) {
            setWindowModified(true);
            statusBar()->showMessage(tr("Recovered from auto-save backup"), 5000);
            // Unsaved from the start, without an undo step that would tell
            // auto-save: its backup is kept up from here on.
            markEditedFor(mf);
        }
        updateRecentPathsList();
        // The authentic-SID source follows the ACTIVE document now -
        // setActiveDocument() rebinds SidAudioPlayer on every tab switch
        // (openInNewTab above already activated this document).
        // If no special mode is active, make sure a C64/FFXIV SoundFont left over
        // from a previous file doesn't keep playing the newly-loaded song (e.g.
        // a Guitar Pro file opened after a SID) - fall back to GM, else GS.
        C64SoundFontHelper::normalizeDefaultSoundFont(this);
    } else {
        QString detail;
        if (lowerPath.endsWith(".musicxml") || lowerPath.endsWith(".xml") ||
            lowerPath.endsWith(".mxl")) {
            detail = tr("The MusicXML file could not be imported. "
                        "It may be malformed, empty, or use unsupported features.");
        } else if (lowerPath.endsWith(".mscz") || lowerPath.endsWith(".mscx")) {
            detail = tr("The MuseScore file could not be imported. "
                        "It may be malformed, password-protected, or use an "
                        "unsupported version.");
        } else if (lowerPath.endsWith(".gtp") || lowerPath.endsWith(".gp3") ||
                   lowerPath.endsWith(".gp4") || lowerPath.endsWith(".gp5") ||
                   lowerPath.endsWith(".gp6") || lowerPath.endsWith(".gp7") ||
                   lowerPath.endsWith(".gp8") || lowerPath.endsWith(".gpx") ||
                   lowerPath.endsWith(".gp")) {
            detail = tr("The Guitar Pro file could not be imported. "
                        "It may be damaged or use an unsupported version.");
        } else if (lowerPath.endsWith(".mml") || lowerPath.endsWith(".3mle")) {
            detail = tr("The MML file could not be imported. "
                        "It may contain syntax errors.");
        } else if (lowerPath.endsWith(".sid")) {
            detail = tr("The SID tune could not be imported. It may use a "
                        "player the converter can't run yet (e.g. an RSID "
                        "that installs its own IRQ with no play address).");
        } else {
            detail = tr("The file is damaged and cannot be opened.");
        }
        QMessageBox::warning(this, tr("Error"), detail);
    }
}

void MainWindow::redo() {
    if (file)
        file->protocol()->redo(true);
    updateTrackMenu();
}

void MainWindow::undo() {
    if (file)
        file->protocol()->undo(true);
    updateTrackMenu();
}

EventWidget *MainWindow::eventWidget() {
    return _eventWidget;
}

void MainWindow::muteAllChannels() {
    if (!file)
        return;
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Mute all channels"));
    for (int i = 0; i < 19; i++) {
        file->channel(i)->setMute(true);
    }
    file->protocol()->endAction();
    channelWidget->update();
}

void MainWindow::unmuteAllChannels() {
    if (!file)
        return;
    file->protocol()->startNewAction(UiText::translate("MainWindow", "All channels audible"));
    for (int i = 0; i < 19; i++) {
        file->channel(i)->setMute(false);
    }
    file->protocol()->endAction();
    channelWidget->update();
}

void MainWindow::allChannelsVisible() {
    if (!file)
        return;
    file->protocol()->startNewAction(UiText::translate("MainWindow", "All channels visible"));

    // Use global visibility manager to avoid corrupted MidiChannel access
    for (int i = 0; i < 19; i++) {
        ChannelVisibilityManager::instance().setChannelVisible(i, true);

        // Also try to update MidiChannel object (with safety)
        try {
            file->channel(i)->setVisible(true);
        } catch (...) {
            // Ignore if MidiChannel is corrupted
        }
    }

    file->protocol()->endAction();
    channelWidget->update();
}

void MainWindow::allChannelsInvisible() {
    if (!file)
        return;
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Hide all channels"));

    // Use global visibility manager to avoid corrupted MidiChannel access
    for (int i = 0; i < 19; i++) {
        ChannelVisibilityManager::instance().setChannelVisible(i, false);

        // Also try to update MidiChannel object (with safety)
        try {
            file->channel(i)->setVisible(false);
        } catch (...) {
            // Ignore if MidiChannel is corrupted
        }
    }

    file->protocol()->endAction();
    channelWidget->update();
}

void MainWindow::closeEvent(QCloseEvent *event) {
    bool shouldClose = false;

    // Auto-update in progress: skip save dialogs, just close
    if (_forceCloseForUpdate) {
        shouldClose = true;
        event->accept();
    } else if (promptSaveAllDirtyTabs()) {
        // Phase 28: prompt for EVERY dirty tab across both editor groups, not
        // just the active one (returns true immediately when nothing is dirty).
        shouldClose = true;
        event->accept();
    } else {
        event->ignore();
    }

    // Persist the view preferences BEFORE the teardown below: under hardware
    // acceleration performEarlyCleanup() destroys the piano roll and nulls
    // mw_matrixWidget, so the guarded write further down silently skipped and the
    // grid division / screen lock / colouring never survived a restart.
    if (mw_matrixWidget) {
        _settings->setValue("screen_locked", mw_matrixWidget->screenLocked());
        _settings->setValue("div", mw_matrixWidget->div());
        _settings->setValue("colors_from_channel", mw_matrixWidget->colorsByChannel());
    }

    // Only perform early cleanup if we're actually closing
    if (shouldClose) {
        // First thing once the close is committed: no document may be activated
        // any more, and the MCP server / MidiPilot request stop feeding the
        // event loop that performEarlyCleanup() pumps after the views are gone.
        beginShutdown();
        saveSession(); // persist open tabs/groups for next launch (before teardown)
        cleanupAutoSave();
        performEarlyCleanup();
    }

    if (MidiOutput::outputPort() != "") {
        _settings->setValue("out_port", MidiOutput::outputPort());
    }
    if (MidiInput::inputPort() != "") {
        _settings->setValue("in_port", MidiInput::inputPort());
    }

    bool ok;
    int numStart = _settings->value("numStart_v3.5", -1).toInt(&ok);
    _settings->setValue("numStart_v3.5", numStart + 1);

    // save the current Path
    _settings->setValue("open_path", startDirectory);
    _settings->setValue("alt_stop", MidiOutput::isAlternativePlayer);
    _settings->setValue("ticks_per_quarter", MidiFile::defaultTimePerQuarter);

    // (screen_locked / div / colors_from_channel are written above, while the
    // matrix widget is guaranteed to be alive.)

    _settings->setValue("magnet", EventTool::magnetEnabled());
    _settings->setValue("metronome", Metronome::enabled());
    _settings->setValue("metronome_loudness", Metronome::loudness());
    _settings->setValue("thru", MidiInput::thru());
    _settings->setValue("quantization", _quantizationGrid);

#ifdef FLUIDSYNTH_SUPPORT
    FluidSynthEngine::instance()->saveSettings(_settings);
#endif

    Appearance::writeSettings(_settings);
    _settings->sync();

    // WHY: cleanup() tears down the cross-instance clipboard segment (and its
    // payload), so it must not run when the close was cancelled at the save
    // prompt - only on a real close (the destructor repeats it harmlessly).
    if (shouldClose) {
        SharedClipboard::instance()->cleanup();
    }

    // Launch pending auto-update if scheduled
    if (shouldClose && _autoUpdater && _autoUpdater->hasPendingUpdate()) {
        QString midiPath = file ? file->path() : QString();
        _autoUpdater->launchPendingUpdate(midiPath);
    }
}

void MainWindow::about() {
    AboutDialog *d = new AboutDialog(this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->setModal(true);

    // Ensure the about dialog inherits the current application style and palette
    d->setPalette(QApplication::palette());

    // Apply the same style as the application
    QApplication *app = qobject_cast<QApplication *>(QApplication::instance());
    if (app) {
        QString appStyleSheet = app->styleSheet();
        if (!appStyleSheet.isEmpty()) {
            d->setStyleSheet(appStyleSheet);
        }
    }

    // Force style refresh on the dialog
    QTimer::singleShot(0, [d]() {
        if (d) {
            d->style()->polish(d);
            d->update();
        }
    });

    d->show();
}

void MainWindow::setFileLengthMs() {
    if (!file)
        return;

    FileLengthDialog *d = new FileLengthDialog(file, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->setModal(true);
    d->show();
}

void MainWindow::setStartDir(QString dir) {
    startDirectory = dir;
}

bool MainWindow::saveBeforeClose() {
    if (!file) {
        return true;
    }
    // A variant that a pick window placed for listening is not part of the
    // document: "Save" below would write it over the bars it stands in for,
    // and the session that takes it back only hears of the close afterwards.
    // Out first - and a document that only the variant had marked unsaved is
    // not asked about at all.
    takeBackListeningVariants(file);
    if (file->saved()) {
        return true;
    }

    // The prompt is modal, but the event loop keeps running under it: a job
    // that ends meanwhile (a transcription, a generated variant) can open a
    // tab and make it the active document. The answer is for the document
    // that was asked about.
    const QPointer<MidiFile> target(file);

    const QString name = file->path().isEmpty()
        ? tr("Untitled document")
        : QFileInfo(file->path()).fileName();
    QMessageBox msgBox(this);
    msgBox.setWindowTitle(tr("Save file?"));
    msgBox.setText(tr("Save \"%1\" before closing?").arg(name));
    msgBox.addButton(tr("Save"), QMessageBox::AcceptRole);
    msgBox.addButton(tr("Close without saving"), QMessageBox::DestructiveRole);
    msgBox.addButton(tr("Cancel"), QMessageBox::RejectRole);
    msgBox.setDefaultButton(qobject_cast<QPushButton *>(msgBox.buttons().at(2))); // Cancel is default

    int result = msgBox.exec();

    // Map button roles to actions
    QAbstractButton *clickedButton = msgBox.clickedButton();
    QMessageBox::ButtonRole role = msgBox.buttonRole(clickedButton);

    if (!target) {
        return true; // the document went away while the prompt was open
    }
    // Save and Save As below work on the member `file`: point it at the
    // document asked about for the rest of this call, and give it back.
    QScopedValueRollback<MidiFile *> askedAbout(file, target.data());
    // Placed by a job that finished while the prompt was open.
    takeBackListeningVariants(file);

    switch (role) {
        case QMessageBox::AcceptRole:
            // Save; only proceed with the close when the save actually succeeds.
            // A failed write or a cancelled "Save As" must NOT discard the
            // document (this is what makes a Cancel in the file dialog safe).
            //
            // WHY: same guard as save() - an imported .sid/.gp5/.musicxml/.mscz/.mml
            // keeps its ORIGINAL path, so the in-place write below would overwrite
            // the user's source file with SMF bytes. Route it to Save As instead.
            if (ImportFormats::isImportOnly(file->path())) {
                QMessageBox::information(
                    this, tr("Save as MIDI"),
                    tr("This file was imported from a format that can't be saved back in "
                       "place (SID / Guitar Pro / MusicXML / MuseScore).\n\n"
                       "It will be saved as a Standard MIDI file (.mid). Your original "
                       "file stays untouched."));
                return saveas();
            }
            if (QFile(file->path()).exists()) {
                // Through the same path as Save: it also drops the document's
                // auto-save backups and records the save in the collaboration
                // history - a bare MidiFile::save() did neither.
                if (writeDocumentTo(file, file->path())) {
                    return true;
                }
                // The close stops here; without a word the tab simply stayed open.
                QMessageBox::warning(this, tr("Error"), QString(tr("The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.")));
                return false;
            }
            return saveas();

        case QMessageBox::RejectRole:
            // cancel - break
            return false;

        default: // DestructiveRole - close without saving
            return true;
    }
}

bool MainWindow::promptSaveAllDirtyTabs() {
    // Variants that pick windows placed for listening are not part of their
    // documents: out before any of them is asked about (see saveBeforeClose()).
    takeBackListeningVariants();

    // The next open document with unsaved changes, both groups in tab order
    // (group 0 first), that was not already discarded in this round.
    //
    // WHY looked up anew for every prompt instead of from one list collected
    // up front: each prompt runs the event loop, and a job that ends
    // meanwhile can open a tab (a transcription, a built song) or go on
    // editing a document that was already saved. A fixed list closed those
    // without asking.
    QSet<MidiFile *> discarded;
    auto nextDirty = [this, &discarded]() -> MidiFile * {
        for (DocumentManager *m : {_documentManager, _group1Docs}) {
            for (int i = 0; m && i < m->count(); ++i) {
                Document *d = m->at(i);
                MidiFile *f = d ? d->file() : nullptr;
                if (f && !f->saved() && !discarded.contains(f)) {
                    return f;
                }
            }
        }
        return nullptr;
    };

    // saveBeforeClose() prompts/saves the member `file`, so point it at each
    // dirty document in turn. (We are closing, so the heavier per-view rebind of
    // setActiveDocument() is unnecessary - save() works on the MidiFile itself.)
    MidiFile *originalActive = file;
    bool savedAnother = false;
    while (MidiFile *f = nextDirty()) {
        file = f;
        const bool proceed = saveBeforeClose();
        if (file == f) {
            // Back to the document that was active - unless a tool closed it
            // during the prompt (close_document): then the one asked about is
            // the active one, the tab bar has moved to it.
            if (isDocumentOpen(originalActive)) {
                file = originalActive;
            } else {
                originalActive = file;
            }
        } else {
            // A tab that opened during the prompt is the active document now.
            originalActive = file;
        }
        // A save gives the window title and its modified marker to the
        // document it wrote, and here that need not be the active one.
        if (f != file && isDocumentOpen(f) && f->saved()) {
            savedAnother = true;
        }
        if (!proceed) {
            // The quit is off and the editor stays: the title shows the
            // active document again.
            if (savedAnother && file) {
                setWindowTitle(QApplication::applicationName() + " v" + QApplication::applicationVersion() + " - " + file->path() + "[*]");
                setWindowModified(!file->saved());
            }
            return false; // user cancelled -> abort the quit
        }
        // Still unsaved after a "go on": closed without saving. Not asked
        // again; a saved document that changes later is.
        if (isDocumentOpen(f) && !f->saved()) {
            discarded.insert(f);
        }
    }
    return true;
}

void MainWindow::newFile() {
    // Phase 28: New opens a fresh document in its own tab; the current document
    // stays open in its tab, so there is nothing to save-prompt about here
    // (that prompt now lives on tab close).

    // Stop playback before switching the active file to prevent use-after-free
    // (PlayerThread runs on a separate thread and accesses the MidiFile)
    stop();

    // create new File
    MidiFile *f = new MidiFile();

    openInNewTab(f);

    editTrack(1);
    setWindowTitle(tr("%1 v%2 - Untitled Document[*]").arg(QApplication::applicationName(), QApplication::applicationVersion()));
}

void MainWindow::panic() {
    MidiPlayer::panic();
}

void MainWindow::screenLockPressed(bool enable) {
    mw_matrixWidget->setScreenLocked(enable);
}

void MainWindow::scaleSelection() {
    bool ok;
    double scale = QInputDialog::getDouble(this, tr("Scalefactor"), tr("Scalefactor:"), 1.0, 0, 2147483647, 17, &ok);
    if (ok && scale > 0 && Selection::instance()->selectedEvents().size() > 0 && file) {
        // find minimum
        int minTime = 2147483647;
        foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
            if (e->midiTime() < minTime) {
                minTime = e->midiTime();
            }
        }

        // WHY: the dialog allows factors up to INT_MAX, so the scaled tick can
        // exceed int range; a double->int overflow lands the event at INT_MIN,
        // i.e. before tick 0 (invisible, negative delta on save). Truncate as
        // before but in 64 bit and clamp into [0, INT_MAX].
        auto scaledTick = [&](int tick) -> int {
            const qint64 t = qint64((tick - minTime) * scale) + minTime;
            return int(qBound(qint64(0), t, qint64(INT_MAX)));
        };
        file->protocol()->startNewAction(UiText::translate("MainWindow", "Scale events"), 0);
        foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
            e->setMidiTime(scaledTick(e->midiTime()));
            OnEvent *on = dynamic_cast<OnEvent *>(e);
            if (on) {
                MidiEvent *off = on->offEvent();
                off->setMidiTime(scaledTick(off->midiTime()));
            }
        }
        file->protocol()->endAction();
    }
}

void MainWindow::alignLeft() {
    if (Selection::instance()->selectedEvents().size() > 1 && file) {
        // find minimum
        int minTime = 2147483647;
        foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
            if (e->midiTime() < minTime) {
                minTime = e->midiTime();
            }
        }

        { QImage icon(":/run_environment/graphics/tool/align_left.png"); file->protocol()->startNewAction(UiText::translate("MainWindow", "Align left"), &icon); }  // icon copied by ProtocolStep - no heap QImage
        foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
            int onTime = e->midiTime();
            e->setMidiTime(minTime);
            OnEvent *on = dynamic_cast<OnEvent *>(e);
            if (on) {
                MidiEvent *off = on->offEvent();
                off->setMidiTime(minTime + (off->midiTime() - onTime));
            }
        }
        file->protocol()->endAction();
    }
}

void MainWindow::alignRight() {
    if (Selection::instance()->selectedEvents().size() > 1 && file) {
        // find maximum
        int maxTime = 0;
        foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
            OnEvent *on = dynamic_cast<OnEvent *>(e);
            if (on) {
                MidiEvent *off = on->offEvent();
                if (off->midiTime() > maxTime) {
                    maxTime = off->midiTime();
                }
            }
        }

        { QImage icon(":/run_environment/graphics/tool/align_right.png"); file->protocol()->startNewAction(UiText::translate("MainWindow", "Align right"), &icon); }  // icon copied by ProtocolStep - no heap QImage
        foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
            int onTime = e->midiTime();
            OnEvent *on = dynamic_cast<OnEvent *>(e);
            if (on) {
                MidiEvent *off = on->offEvent();
                e->setMidiTime(maxTime - (off->midiTime() - onTime));
                off->setMidiTime(maxTime);
            }
        }
        file->protocol()->endAction();
    }
}

void MainWindow::equalize() {
    if (Selection::instance()->selectedEvents().size() > 1 && file) {
        // find average
        // WHY: summing thousands of start ticks overflows a plain int (UB, in
        // practice a negative sum) and dumped the whole selection before tick 0.
        // Accumulate in 64 bit and clamp the per-note results into int range.
        qint64 avgStart = 0;
        qint64 avgTime = 0;
        int count = 0;
        foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
            OnEvent *on = dynamic_cast<OnEvent *>(e);
            if (on) {
                MidiEvent *off = on->offEvent();
                avgStart += e->midiTime();
                avgTime += (off->midiTime() - e->midiTime());
                count++;
            }
        }
        if (count > 1) {
            avgStart /= count;
            avgTime /= count;
            const int startTick = int(qBound(qint64(0), avgStart, qint64(INT_MAX)));
            const int endTick = int(qBound(qint64(0), avgStart + avgTime, qint64(INT_MAX)));

            { QImage icon(":/run_environment/graphics/tool/equalize.png"); file->protocol()->startNewAction(UiText::translate("MainWindow", "Equalize"), &icon); }  // icon copied by ProtocolStep - no heap QImage
            foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
                OnEvent *on = dynamic_cast<OnEvent *>(e);
                if (on) {
                    MidiEvent *off = on->offEvent();
                    e->setMidiTime(startTick);
                    off->setMidiTime(endTick);
                }
            }
            file->protocol()->endAction();
        }
    }
}

void MainWindow::glueSelection() {
    if (!file) {
        return;
    }

    // Ensure the current file is set for the tool
    Tool::setFile(file);

    // Create a temporary GlueTool instance to perform the operation
    // Respect channels (only merge notes within the same channel)
    GlueTool glueTool;
    glueTool.performGlueOperation(true); // true = respect channels
    updateAll();
}

void MainWindow::glueSelectionAllChannels() {
    if (!file) {
        return;
    }

    // Ensure the current file is set for the tool
    Tool::setFile(file);

    // Create a temporary GlueTool instance to perform the operation
    // Don't respect channels (merge notes across all channels on the same track)
    GlueTool glueTool;
    glueTool.performGlueOperation(false); // false = ignore channels
    updateAll();
}

void MainWindow::strumNotes() {
    if (!file) {
        return;
    }

    StrummerDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Tool::setFile(file);

        StrummerTool strummerTool;
        strummerTool.performStrum(
            dialog.getStartStrength(),
            dialog.getStartTension(),
            dialog.getEndStrength(),
            dialog.getEndTension(),
            dialog.getVelocityStrength(),
            dialog.getVelocityTension(),
            dialog.getPreserveEnd(),
            dialog.getAlternateDirection(),
            dialog.getUseStepStrength(),
            dialog.getIgnoreTrack()
        );
        updateAll();
    }
}

void MainWindow::fixFFXIVChannels() {
    if (!file) {
        QMessageBox::warning(this, tr("Fix X|V Channels"), tr("No file loaded."));
        return;
    }

    // Analyze file and show tier selection dialog
    QJsonObject analysis = FFXIVChannelFixer::analyzeFile(file);

    // v2.4.0 (review F066): the fixer's own eligibility gate decides whether
    // this is an FFXIV MIDI at all - one renamed track in a General MIDI file
    // no longer gets Rebuild past this point. Same gate, same reason text as
    // the AI tool; refused before any Protocol action is opened.
    const QJsonObject eligibility = analysis["eligibility"].toObject();
    if (!analysis["valid"].toBool() || !eligibility["eligible"].toBool()) {
        UiText reason = FFXIVChannelFixer::eligibilityReason(eligibility);
        if (reason.isEmpty()) {
            QJsonObject noNames;
            noNames["reasonCode"] = QStringLiteral("no_ffxiv_names");
            reason = FFXIVChannelFixer::eligibilityReason(noNames);
        }
        QMessageBox::warning(this, tr("Fix X|V Channels"), reason.display());
        return;
    }

    FFXIVFixerDialog dialog(analysis, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    int tier = dialog.selectedTier();
    if (tier == 0)
        return;

    // Show progress dialog during the fix operation.
    //
    // WHY: the event loop must NOT be re-entered while the Protocol action
    // below is open - a nested startNewAction() (agent/MCP/collab step, or a
    // user click after Esc hid the dialog) would end the fixer's action and
    // every undo item the fixer commits at the end of its run would be dropped.
    // A modal QProgressDialog pumps the loop inside setValue() by itself, so the
    // dialog is non-modal and is repainted synchronously instead; the one
    // processEvents() that shows it runs BEFORE the action opens.
    QProgressDialog progressDlg(tr("Fixing channels..."), QString(), 0, 100, this);
    progressDlg.setWindowTitle(tr("Fix X|V Channels"));
    progressDlg.setWindowModality(Qt::NonModal);
    progressDlg.setMinimumDuration(0);
    progressDlg.setValue(0);
    QApplication::processEvents();

    file->protocol()->startNewAction(UiText::translate("MainWindow", "Fix X|V Channels"));

    const bool resyncNonGuitar = (tier == 3) && dialog.resyncNonGuitarInstruments();
    QJsonObject result = FFXIVChannelFixer::fixChannels(file, tier,
        [&](int pct, const QString &msg) {
            progressDlg.setLabelText(msg);
            progressDlg.setValue(pct);
            progressDlg.repaint(); // no event-loop re-entry while the action is open
        },
        resyncNonGuitar);

    progressDlg.close();
    file->protocol()->endAction();

    if (result["success"].toBool()) {
        updateAll();

        // Build rich HTML result summary
        QString mode = FFXIVChannelFixer::tierName(result["tier"].toInt()).display();
        int trackCount = result["trackCount"].toInt();
        int removedPCs = result["removedProgramChanges"].toInt();
        int switchPCs  = result["guitarSwitchProgramChanges"].toInt();
        int velNorm    = result["velocityNormalized"].toInt();
        QJsonArray channelMap = result["channelMap"].toArray();
        QJsonArray renames    = result["trackRenames"].toArray();

        // The texts in the interface language; markup and values outside them.
        QString html = QStringLiteral(
            "<h3 style='color:#2e7d32; margin-bottom:4px;'>&#x2705; %1</h3>"
            "<p style='margin-top:0;'><b>%2</b> %3<br>"
            "<b>%4</b> %5</p>")
            .arg(tr("Success", "Fix X|V Channels result: heading"),
                 tr("Mode:", "Fix X|V Channels result"),
                 mode.toHtmlEscaped(),
                 tr("Tracks processed:", "Fix X|V Channels result"),
                 QString::number(trackCount));

        // Channel mapping table
        html += QStringLiteral(
            "<table cellpadding='3' cellspacing='0' style='border-collapse:collapse; font-size:11px; margin-bottom:8px;'>"
            "<tr style='background:#e0e0e0; color:#111111;'>"
            "<th align='left' style='padding:3px 8px;'>%1</th>"
            "<th align='left' style='padding:3px 8px;'>%2</th>"
            "<th align='center' style='padding:3px 8px;'>%3</th>"
            "<th align='center' style='padding:3px 8px;'>%4</th></tr>")
            .arg(tr("Track", "Fix X|V Channels result: column"),
                 tr("Instrument", "Fix X|V Channels result: column"),
                 tr("Channel", "Fix X|V Channels result: column"),
                 tr("Program", "Fix X|V Channels result: column"));
        // WHY: track names come from the file and land in rich text - escape
        // them, and substitute all placeholders in ONE arg() call so a "%N"
        // inside a name is not re-expanded by the next chained arg().
        for (const auto &val : channelMap) {
            QJsonObject entry = val.toObject();
            html += QString(
                "<tr style='border-bottom:1px solid #ddd;'>"
                "<td style='padding:2px 8px;'>T%1</td>"
                "<td style='padding:2px 8px;'>%2</td>"
                "<td align='center' style='padding:2px 8px;'>CH%3</td>"
                "<td align='center' style='padding:2px 8px;'>%4</td></tr>")
                .arg(QString::number(entry["track"].toInt()),
                     entry["name"].toString().toHtmlEscaped(),
                     QString::number(entry["channel"].toInt()),
                     QString::number(entry["program"].toInt()));
        }
        html += QStringLiteral("</table>");

        // Changes summary
        html += QStringLiteral("<p style='font-size:11px; margin:4px 0;'>");
        // A track row: T<number> <name>: <notes> ... - the name from the file,
        // escaped, and all values in ONE arg() call (a "%N" in a name stays text).
        const QString indent = QStringLiteral("<br>&nbsp;&nbsp;&nbsp;");
        html += QStringLiteral("&#x1F5D1; ")
                + tr("Removed <b>%n</b> old program change(s)", nullptr, removedPCs);
        // What FFXIV ignores but the editor would play (both modes).
        const int removedExtra = result["removedExtraEvents"].toInt();
        if (removedExtra > 0)
            html += QStringLiteral("<br>&#x1F5D1; ")
                    + tr("Removed <b>%n</b> controller, pitch bend and aftertouch "
                         "event(s) - FFXIV ignores them", nullptr, removedExtra);
        const int removedSysEx = result["removedSysEx"].toInt();
        if (removedSysEx > 0) {
            const int resets = result["removedSystemResets"].toInt();
            html += QStringLiteral("<br>&#x1F5D1; ")
                    + tr("Removed <b>%n</b> SysEx message(s) - FFXIV ignores them", nullptr, removedSysEx);
            // how many of them were resets: a line of its own, with its own count
            if (resets > 0) {
                html += QStringLiteral("<br>&#x21AA; ")
                        + (resets >= removedSysEx ?
                               //: the line below "Removed N SysEx messages": every removed message was a reset
                               tr("All %n of them were GM/GS/XG resets that switched every channel to piano in "
                                    "playback", nullptr, resets) :
                               //: the line below "Removed N SysEx messages": %n of those messages were resets
                               tr("%n of them were GM/GS/XG resets that switched every channel to piano in playback",
                                    nullptr, resets));
            }
        }
        // Preserve with the resync: non-guitar notes taken off guitar channels.
        const QJsonArray movedTracks = result["nonGuitarNotesMoved"].toArray();
        if (!movedTracks.isEmpty()) {
            html += QStringLiteral("<br>&#x1F500; ")
                    + tr("Moved the notes of <b>%n</b> track(s) off guitar channels:", nullptr,
                         int(movedTracks.size()));
            for (const auto &v : movedTracks) {
                const QJsonObject e = v.toObject();
                const int from = e["fromChannel"].toInt();
                const int to = e["channel"].toInt();
                const int notes = e["notes"].toInt();
                html += indent
                        + (from != to
                               //: T = track, CH = channel; %1 = track number, %2 = track name, %3/%4 = channels
                               ? tr("T%1 %2: %n note(s) &rarr; CH%3 (new channel, was CH%4)", nullptr, notes)
                                     .arg(QString::number(e["track"].toInt()),
                                          e["trackName"].toString().toHtmlEscaped(),
                                          QString::number(to), QString::number(from))
                               //: T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel
                               : tr("T%1 %2: %n note(s) &rarr; CH%3", nullptr, notes)
                                     .arg(QString::number(e["track"].toInt()),
                                          e["trackName"].toString().toHtmlEscaped(),
                                          QString::number(to)));
            }
        }
        const QJsonArray noFreeChannel = result["nonGuitarTracksWithoutFreeChannel"].toArray();
        if (!noFreeChannel.isEmpty()) {
            html += QStringLiteral("<br><span style='color:#c62828;'>&#x26A0; %1</span>")
                        .arg(tr("No free channel left for these tracks - they still play on a guitar channel:"));
            for (const auto &v : noFreeChannel) {
                const QJsonObject e = v.toObject();
                //: T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel
                html += indent + tr("T%1 %2: %n note(s) on CH%3", nullptr, e["notes"].toInt())
                                     .arg(QString::number(e["track"].toInt()),
                                          e["trackName"].toString().toHtmlEscaped(),
                                          QString::number(e["channel"].toInt()));
            }
        }
        if (switchPCs > 0)
            html += QStringLiteral("<br>&#x1F3B8; ")
                    + tr("Inserted <b>%n</b> mid-song guitar switch(es)", nullptr, switchPCs);
        if (velNorm > 0)
            html += QStringLiteral("<br>&#x1F50A; ")
                    + tr("Set the velocity of <b>%n</b> note(s) to 127", nullptr, velNorm);
        if (!renames.isEmpty()) {
            html += QStringLiteral("<br>&#x1F4DD; ")
                    + tr("Renamed <b>%n</b> track(s):", nullptr, int(renames.size()));
            for (const auto &r : renames) {
                QJsonObject re = r.toObject();
                html += QString("<br>&nbsp;&nbsp;&nbsp;%1 &rarr; %2")
                    .arg(re["oldName"].toString().toHtmlEscaped(),
                         re["newName"].toString().toHtmlEscaped());
            }
        }
        // Preserve took a channel's program from the guitar track's own name
        // (no guitar program was there yet) - show it like the renames.
        const QJsonArray fallbacks = result["guitarProgramFallbackLog"].toArray();
        if (!fallbacks.isEmpty()) {
            html += QStringLiteral("<br>&#x1F3B8; ")
                    + tr("Program taken from the track name on <b>%n</b> channel(s):", nullptr,
                         int(fallbacks.size()));
            for (const auto &v : fallbacks) {
                QJsonObject fb = v.toObject();
                //: T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel, %4 = program number
                html += indent + tr("T%1 %2 &rarr; CH%3 program %4")
                                     .arg(QString::number(fb["track"].toInt()),
                                          fb["trackName"].toString().toHtmlEscaped(),
                                          QString::number(fb["channel"].toInt()),
                                          QString::number(fb["program"].toInt()));
            }
        }
        // Preserve: guitar notes on a channel that is no guitar channel get no
        // switch program change - point the user at them.
        const QJsonArray offChannel = result["guitarNotesOnOtherChannels"].toArray();
        if (!offChannel.isEmpty()) {
            html += QStringLiteral("<br><span style='color:#c62828;'>&#x26A0; %1</span>")
                        .arg(tr("Guitar notes on a channel without a guitar program - no switch was written "
                                "for them; move them onto a guitar channel:"));
            for (const auto &v : offChannel) {
                const QJsonObject e = v.toObject();
                const QString shared = e["sharedWith"].toString();
                const int notes = e["notes"].toInt();
                html += indent
                        + (shared.isEmpty()
                               ? tr("T%1 %2: %n note(s) on CH%3", nullptr, notes)
                                     .arg(QString::number(e["track"].toInt()),
                                          e["trackName"].toString().toHtmlEscaped(),
                                          QString::number(e["channel"].toInt()))
                               //: T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel, %4 = the instrument it shares the channel with
                               : tr("T%1 %2: %n note(s) on CH%3 (%4)", nullptr, notes)
                                     .arg(QString::number(e["track"].toInt()),
                                          e["trackName"].toString().toHtmlEscaped(),
                                          QString::number(e["channel"].toInt()),
                                          shared.toHtmlEscaped()));
            }
        }
        html += QStringLiteral("</p>");
        html += QStringLiteral("<p style='font-size:10px; color:gray; margin-top:8px;'>%1</p>")
                    .arg(tr("Press Ctrl+Z to undo all changes."));

        QMessageBox infoBox(this);
        infoBox.setWindowTitle(tr("Fix X|V Channels - Result"));
        infoBox.setTextFormat(Qt::RichText);
        infoBox.setText(html);
        infoBox.setIcon(QMessageBox::Information);
        infoBox.exec();
    } else {
        QMessageBox::warning(this, tr("Fix X|V Channels"),
                             FFXIVChannelFixer::errorText(result).display());
    }
}

void MainWindow::openFfxivEqualizer() {
#ifdef FLUIDSYNTH_SUPPORT
    // Modal — the dialog is live-preview but reverts on Cancel, so a
    // user can twiddle while playing back without leaving stale state.
    FfxivEqualizerDialog dlg(this);
    dlg.exec();
#else
    QMessageBox::information(this, tr("FFXIV SoundFont Equalizer"),
        tr("FluidSynth support is not compiled in."));
#endif
}

// 1.6.1 (UX-VOICE-LANE-002): central visibility rule for the FFXIV Voice
// Lane. The lane is visible if EITHER the user explicitly turned it on in
// the View menu (View/showVoiceLane = "always show"), OR auto-follow is
// enabled (View/voiceLaneAutoFollowFfxiv, default on) AND FFXIV SoundFont
// Mode is currently active. This lets the lane appear/hide together with
// the FFXIV toolbar toggle without forcing users who want it permanently
// visible to give that up.
void MainWindow::updateVoiceLaneVisibility() {
    if (!_voiceLaneArea) return;

    auto sPtr = AppPaths::settings();
    QSettings &s = *sPtr;
    bool alwaysShow = s.value("View/showVoiceLane", false).toBool();
    bool autoFollow = s.value("View/voiceLaneAutoFollowFfxiv", true).toBool();

    bool ffxivOn = false;
#ifdef FLUIDSYNTH_SUPPORT
    if (FluidSynthEngine *engine = FluidSynthEngine::instance()) {
        ffxivOn = engine->ffxivSoundFontMode();
    }
#endif

    const bool shouldShow = alwaysShow || (autoFollow && ffxivOn);
    if (_voiceLaneArea->isVisible() != shouldShow) {
        _voiceLaneArea->setVisible(shouldShow);
    }
}

void MainWindow::deleteOverlaps() {
    if (!file) {
        return;
    }

    // Show the delete overlaps dialog
    DeleteOverlapsDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        // Ensure the current file is set for the tool
        Tool::setFile(file);

        // Get user selections from dialog
        DeleteOverlapsTool::OverlapMode mode = dialog.getSelectedMode();
        bool respectChannels = dialog.getRespectChannels();
        bool respectTracks = dialog.getRespectTracks();

        // Create a temporary DeleteOverlapsTool instance to perform the operation
        DeleteOverlapsTool deleteOverlapsTool;
        deleteOverlapsTool.performDeleteOverlapsOperation(mode, respectChannels, respectTracks);
        updateAll();
    }
}

void MainWindow::resetView() {
    if (!file) {
        return;
    }

    // Call the matrix widget's reset view function using the appropriate widget type
    if (OpenGLMatrixWidget *openglMatrix = qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer)) {
        openglMatrix->resetView();
    } else if (MatrixWidget *matrixWidget = qobject_cast<MatrixWidget*>(_matrixWidgetContainer)) {
        matrixWidget->resetView();
    }
}

void MainWindow::deleteSelectedEvents() {
    bool showsSelected = false;
    if (Tool::currentTool()) {
        EventTool *eventTool = dynamic_cast<EventTool *>(Tool::currentTool());
        if (eventTool) {
            showsSelected = eventTool->showsSelection();
        }
    }
    if (showsSelected && Selection::instance()->selectedEvents().size() > 0 && file) {
        file->protocol()->startNewAction(UiText::translate("MainWindow", "Remove event(s)"));

        // Group events by channel to minimize protocol entries
        QMap<int, QList<MidiEvent *> > eventsByChannel;
        foreach(MidiEvent* ev, Selection::instance()->selectedEvents()) {
            eventsByChannel[ev->channel()].append(ev);
        }

        // Remove events channel by channel to create fewer protocol entries
        foreach(int channelNum, eventsByChannel.keys()) {
            MidiChannel *channel = file->channel(channelNum);
            ProtocolEntry *toCopy = channel->copy();

            // Remove all events from this channel at once
            foreach(MidiEvent* ev, eventsByChannel[channelNum]) {
                // 1.6.1 (upstream 21fe86b crash-fix slice): refuse to delete
                // the very last TempoChange (CH17) or TimeSignature (CH18)
                // event if it lives at tick 0 and is the only event on its
                // channel. MidiFile invariants assume at least one tempo /
                // time-signature anchor at tick 0; removing it crashed
                // playback and saving in upstream issue reports.
                if (channelNum == 17 || channelNum == 18) {
                    if (ev->midiTime() == 0
                        && channel->eventMap()->count(0) <= 1) {
                        continue;
                    }
                }

                // Handle track name events
                if (channelNum == 16 && (MidiEvent *) (ev->track()->nameEvent()) == ev) {
                    ev->track()->setNameEvent(0);
                }

                // Remove the event and its off event if it exists
                channel->eventMap()->remove(ev->midiTime(), ev);
                OnEvent *on = dynamic_cast<OnEvent *>(ev);
                if (on && on->offEvent()) {
                    channel->eventMap()->remove(on->offEvent()->midiTime(), on->offEvent());
                }
            }

            // Create single protocol entry for this channel
            channel->protocol(toCopy, channel);
        }

        Selection::instance()->clearSelection();
        eventWidget()->reportSelectionChangedByTool();
        file->protocol()->endAction();
    }
}

void MainWindow::deleteChannel(QAction *action) {
    if (!file) {
        return;
    }

    int num = action->data().toInt();
    file->protocol()->startNewAction(UndoNames::removeAllEventsFromChannel(num));
    foreach(MidiEvent* event, file->channel(num)->eventMap()->values()) {
        if (Selection::instance()->selectedEvents().contains(event)) {
            EventTool::deselectEvent(event);
        }
    }
    Selection::instance()->setSelection(Selection::instance()->selectedEvents());

    file->channel(num)->deleteAllEvents();
    file->protocol()->endAction();
}

void MainWindow::moveSelectedEventsToChannel(QAction *action) {
    if (!file) {
        return;
    }

    int num = action->data().toInt();

    // Program changes stay on their channel (MidiFile::moveEventsToChannel):
    // Select All picks up every program change of the visible channels - in a
    // file set up by Fix X|V Channels the program of EVERY channel sits in
    // every track - and moving them stacked them all onto the target and left
    // their own channels without an instrument. No action when nothing moves:
    // an empty one still clears the redo history and marks the file modified.
    int stayed = 0;
    const QList<MidiEvent *> movable = MidiFile::channelMoveCandidates(
        Selection::instance()->selectedEvents(), num, &stayed);
    if (!movable.isEmpty()) {
        file->protocol()->startNewAction(UndoNames::moveEventsToChannel(num));
        file->moveEventsToChannel(movable, num);
        file->protocol()->endAction();
    }
    if (stayed > 0) {
        statusBar()->showMessage(
            tr("%n program change(s) stayed on their channel - a channel keeps its instrument",
               "", stayed), 6000);
    }
}

void MainWindow::moveSelectedEventsToTrack(QAction *action) {
    if (!file) {
        return;
    }

    int num = action->data().toInt();
    MidiTrack *track = file->track(num);

    if (Selection::instance()->selectedEvents().size() > 0) {
        file->protocol()->startNewAction(UndoNames::moveEventsToTrack(num));
        foreach(MidiEvent* ev, Selection::instance()->selectedEvents()) {
            ev->setTrack(track, true);
            OnEvent *onevent = dynamic_cast<OnEvent *>(ev);
            if (onevent) {
                onevent->offEvent()->setTrack(track);
            }
        }

        file->protocol()->endAction();
    }
}

// --------------------------------------------------------------------------
// Phase 36 -- Copy to Track / Copy to Channel slots.
// Thin wrappers that hand the chosen target index to EventTool, which
// owns the duplication + Protocol bookkeeping.
// --------------------------------------------------------------------------
void MainWindow::copySelectedEventsToChannel(QAction *action) {
    if (!file || !action) return;
    const int num = action->data().toInt();
    int programs = 0;
    for (MidiEvent *ev : Selection::instance()->selectedEvents()) {
        if (MidiFile::isForeignProgramChange(ev, num))
            ++programs;
    }
    EventTool::copySelectionToChannel(num);
    if (programs > 0) {
        statusBar()->showMessage(
            tr("%n program change(s) not copied - the channel keeps its instrument",
               "", programs), 6000);
    }
}

void MainWindow::copySelectedEventsToTrack(QAction *action) {
    if (!file || !action) return;
    const int num = action->data().toInt();
    MidiTrack *track = file->track(num);
    if (!track) return;
    EventTool::copySelectionToTrack(track);
}

void MainWindow::updateRecentPathsList() {
    // if file opened put it at the top of the list
    addRecentPath(file ? file->path() : QString());
}

void MainWindow::addRecentPath(const QString &path) {
    if (!path.isEmpty()) {
        QStringList newList;
        newList.append(path);

        foreach(QString str, _recentFilePaths) {
            if (str != path && newList.size() < 10) {
                newList.append(str);
            }
        }

        _recentFilePaths = newList;
    }

    // save list
    QVariant list(_recentFilePaths);
    _settings->setValue("recent_file_list", list);

    // update menu
    _recentPathsMenu->clear();
    foreach(QString path, _recentFilePaths) {
        QFile f(path);
        QString name = QFileInfo(f).fileName();

        QVariant variant(path);
        QAction *openRecentFileAction = new QAction(name, this);
        openRecentFileAction->setData(variant);
        _recentPathsMenu->addAction(openRecentFileAction);
    }
}

void MainWindow::openRecent(QAction *action) {
    QString path = action->data().toString();

    // File > Open is disabled during a live collaboration session; the recent
    // files open a tab the same way and the session keeps the editor on one
    // document.
    if (_collabTabsLocked) {
        statusBar()->showMessage(tr("Tabs are locked for the live collaboration session"), 4000);
        return;
    }

    // openFile() opens the file in a NEW tab and closes nothing (same as
    // load()/newFile()), so the pre-tabs "Save before closing?" prompt here
    // announced a close that never happened - the prompt lives on tab close.
    openFile(path);
}

void MainWindow::updateChannelMenu() {
    // delete channel events menu
    foreach(QAction* action, _deleteChannelMenu->actions()) {
        int channel = action->data().toInt();
        if (file) {
            action->setText(QString::number(channel) + " " + MidiFile::instrumentName(file->channel(channel)->progAtTick(0)));
        }
    }

    // move events to channel...
    foreach(QAction* action, _moveSelectedEventsToChannelMenu->actions()) {
        int channel = action->data().toInt();
        if (file) {
            action->setText(QString::number(channel) + " " + MidiFile::instrumentName(file->channel(channel)->progAtTick(0)));
        }
    }

    // Phase 36 -- copy events to channel... mirror Move-to formatting
    // and add eye icons that mark hidden channels (same convention as
    // the matrix right-click menu).
    if (_copySelectedEventsToChannelMenu) {
        QIcon visIcon(":/run_environment/graphics/tool/all_visible.png");
        QIcon hidIcon(":/run_environment/graphics/tool/all_invisible.png");
        foreach(QAction* action, _copySelectedEventsToChannelMenu->actions()) {
            int channel = action->data().toInt();
            if (!file) continue;
            QString label = QString::number(channel) + ": "
                + MidiFile::instrumentName(file->channel(channel)->progAtTick(0));
            // Decided on the English name: a translation may write its brackets
            // differently (or none), the GM names that carry one do not change.
            if (channel == 9 && !MidiFile::instrumentNameEnglish(file->channel(channel)->progAtTick(0)).contains('('))
                label = tr("%1 (Drums)", "a channel in a menu: the drum channel").arg(label);
            action->setText(label);
            action->setIcon(file->channel(channel)->visible() ? visIcon : hidIcon);
        }
    }

    // paste events to channel...
    foreach(QAction* action, _pasteToChannelMenu->actions()) {
        int channel = action->data().toInt();
        if (file && channel >= 0) {
            action->setText(QString::number(channel) + " " + MidiFile::instrumentName(file->channel(channel)->progAtTick(0)));
        }
    }

    // select all events from channel...
    foreach(QAction* action, _selectAllFromChannelMenu->actions()) {
        int channel = action->data().toInt();
        if (file) {
            action->setText(QString::number(channel) + " " + MidiFile::instrumentName(file->channel(channel)->progAtTick(0)));
        }
    }

    _chooseEditChannel->setCurrentIndex(NewNoteTool::editChannel());
}

void MainWindow::updateTrackMenu() {
    _moveSelectedEventsToTrackMenu->clear();
    if (_copySelectedEventsToTrackMenu) {
        _copySelectedEventsToTrackMenu->clear();
    }
    _chooseEditTrack->clear();
    _selectAllFromTrackMenu->clear();

    if (!file) {
        _trackMenuOrder.clear();
        return;
    }
    // The edit track and the paste target are stored as POSITIONS, chosen in
    // the list as it was at the previous refresh (every reorder triggers one,
    // see the actionFinished hook in setActiveDocument). They follow their
    // TRACK into its new place - also when the user never picked a track in
    // this document - or new notes go into whatever track moved into the old
    // position (track-order review TR-01). The list of another document (tab
    // switch) or a removed track keeps the position.
    const QList<MidiTrack *> chosenIn = _trackMenuOrder;
    _trackMenuOrder = *file->tracks();
    NewNoteTool::setEditTrack(
        TrackPositionFollow::follow(chosenIn, _trackMenuOrder, NewNoteTool::editTrack()));
    EventTool::setPasteTrack(
        TrackPositionFollow::follow(chosenIn, _trackMenuOrder, EventTool::pasteTrack()));

    for (int i = 0; i < file->numTracks(); i++) {
        QVariant variant(i);
        // PHASE36-016: parent QAction to the menu, not to MainWindow,
        // so that QMenu::clear() at the top of updateTrackMenu() actually
        // deletes the previous batch (otherwise we leak numTracks
        // QActions per refresh).
        QAction *moveToTrackAction = new QAction(QString::number(i) + " " + TrackNames::shown(file->tracks()->at(i)), _moveSelectedEventsToTrackMenu);
        moveToTrackAction->setData(variant);

        QString formattedKeySequence = QString("Shift+%1").arg(i);
        moveToTrackAction->setShortcut(QKeySequence::fromString(formattedKeySequence));

        _moveSelectedEventsToTrackMenu->addAction(moveToTrackAction);

        if (_copySelectedEventsToTrackMenu) {
            QIcon visIcon(":/run_environment/graphics/tool/all_visible.png");
            QIcon hidIcon(":/run_environment/graphics/tool/all_invisible.png");
            MidiTrack *trk = file->tracks()->at(i);
            QAction *copyToTrackAction = new QAction(
                QString::number(i) + ": " + TrackNames::shown(trk), _copySelectedEventsToTrackMenu);
            copyToTrackAction->setData(variant);
            copyToTrackAction->setIcon(trk->hidden() ? hidIcon : visIcon);
            _copySelectedEventsToTrackMenu->addAction(copyToTrackAction);
        }
    }

    for (int i = 0; i < file->numTracks(); i++) {
        QVariant variant(i);
        // Parent to the menu (not MainWindow) so the clear() at the top of
        // this function deletes the previous batch instead of leaking it
        // on every trackChanged refresh (same as the move-to-track loop).
        QAction *select = new QAction(QString::number(i) + " " + TrackNames::shown(file->tracks()->at(i)), _selectAllFromTrackMenu);
        select->setData(variant);
        _selectAllFromTrackMenu->addAction(select);
    }

    for (int i = 0; i < file->numTracks(); i++) {
        _chooseEditTrack->addItem(tr("Track %1: %2").arg(QString::number(i), TrackNames::shown(file->tracks()->at(i))));
    }
    if (NewNoteTool::editTrack() >= file->numTracks()) {
        NewNoteTool::setEditTrack(0);
    }
    _chooseEditTrack->setCurrentIndex(NewNoteTool::editTrack());

    _pasteToTrackMenu->clear();
    // One exclusive group for the lifetime of the window: a fresh
    // QActionGroup(this) per refresh was never released (a deleted QAction
    // removes itself from its group, so the group can be reused as-is).
    if (!_pasteTrackGroup) {
        _pasteTrackGroup = new QActionGroup(this);
        _pasteTrackGroup->setExclusive(true);
    }
    QActionGroup *pasteTrackGroup = _pasteTrackGroup;

    bool checked = false;
    for (int i = -2; i < file->numTracks(); i++) {
        QVariant variant(i);
        QString text = QString::number(i);
        if (i == -2) {
            text = tr("Same as selected for new events");
        } else if (i == -1) {
            text = tr("Keep track");
        } else {
            text = tr("Track %1: %2").arg(QString::number(i), TrackNames::shown(file->tracks()->at(i)));
        }
        // Menu-parented so _pasteToTrackMenu->clear() deletes it (see above).
        QAction *pasteToTrackAction = new QAction(text, _pasteToTrackMenu);
        pasteToTrackAction->setData(variant);
        pasteToTrackAction->setCheckable(true);
        _pasteToTrackMenu->addAction(pasteToTrackAction);
        pasteTrackGroup->addAction(pasteToTrackAction);
        if (i == EventTool::pasteTrack()) {
            pasteToTrackAction->setChecked(true);
            checked = true;
        }
    }
    if (!checked) {
        // Default: "Keep track" (-1) - check the matching menu entry, not
        // blindly the first action (that one is -2 "Same as selected").
        for (QAction *a : _pasteToTrackMenu->actions()) {
            if (a->data().toInt() == -1) {
                a->setChecked(true);
                break;
            }
        }
        EventTool::setPasteTrack(-1);
    }
}

void MainWindow::muteChannel(QAction *action) {
    int channel = action->data().toInt();
    if (file) {
        file->protocol()->startNewAction(UiText::translate("MainWindow", "Mute channel"));
        file->channel(channel)->setMute(action->isChecked());
        updateChannelMenu();
        channelWidget->update();
        file->protocol()->endAction();
    }
}

void MainWindow::soloChannel(QAction *action) {
    int channel = action->data().toInt();
    if (file) {
        file->protocol()->startNewAction(UiText::translate("MainWindow", "Select solo channel"));
        for (int i = 0; i < 16; i++) {
            file->channel(i)->setSolo(i == channel && action->isChecked());
        }
        file->protocol()->endAction();
    }
    channelWidget->update();
    updateChannelMenu();
}

void MainWindow::viewChannel(QAction *action) {
    int channel = action->data().toInt();
    if (file) {
        file->protocol()->startNewAction(UiText::translate("MainWindow", "Channel visibility changed"));
        file->channel(channel)->setVisible(action->isChecked());
        updateChannelMenu();
        channelWidget->update();
        file->protocol()->endAction();
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    // First, let Qt handle any shortcuts
    QMainWindow::keyPressEvent(event);

    // If the event wasn't accepted by a shortcut, forward it to the matrix widget
    if (!event->isAccepted()) {
        if (OpenGLMatrixWidget *openglMatrix = qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer)) {
            openglMatrix->takeKeyPressEvent(event);
        } else if (MatrixWidget *matrixWidget = qobject_cast<MatrixWidget*>(_matrixWidgetContainer)) {
            matrixWidget->takeKeyPressEvent(event);
        }
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event) {
    // First, let Qt handle any shortcuts
    QMainWindow::keyReleaseEvent(event);

    // If the event wasn't accepted by a shortcut, forward it to the matrix widget
    if (!event->isAccepted()) {
        if (OpenGLMatrixWidget *openglMatrix = qobject_cast<OpenGLMatrixWidget*>(_matrixWidgetContainer)) {
            openglMatrix->takeKeyReleaseEvent(event);
        } else if (MatrixWidget *matrixWidget = qobject_cast<MatrixWidget*>(_matrixWidgetContainer)) {
            matrixWidget->takeKeyReleaseEvent(event);
        }
    }
}

void MainWindow::showEventWidget(bool show) {
    if (show) {
        lowerTabWidget->setCurrentIndex(1);
    } else {
        lowerTabWidget->setCurrentIndex(0);
    }
}

void MainWindow::renameTrackMenuClicked(QAction *action) {
    int track = action->data().toInt();
    renameTrack(track);
}

void MainWindow::renameTrack(int tracknumber) {
    if (!file) {
        return;
    }
    if (tracknumber < 0 || tracknumber >= file->numTracks()) {
        return;
    }

    // Ask FIRST, open the Protocol action only for a confirmed, non-empty
    // name: startNewAction() wipes the redo stack and endAction() marks the
    // file modified even for an empty step, so Cancel used to cost the
    // Redo history and set a phantom "unsaved" flag. The modal dialog also
    // pumps the event loop - an agent/MCP action arriving meanwhile would
    // have closed an already-open rename action and the rename would have
    // been recorded nowhere. The document is pinned across the dialog and
    // the index re-checked after it (a background action may have removed
    // the track).
    MidiFile *f = file;
    bool ok;
    QString text = QInputDialog::getText(this, tr("Set Track Name"), tr("Track name (Track %1)").arg(tracknumber), QLineEdit::Normal, f->tracks()->at(tracknumber)->name(), &ok);
    if (!ok || text.isEmpty()) {
        return;
    }
    if (!isDocumentOpen(f) || tracknumber >= f->numTracks()) {
        return; // document closed / track removed while the dialog was up
    }

    f->protocol()->startNewAction(UiText::translate("MainWindow", "Edit Track Name"));
    f->tracks()->at(tracknumber)->setName(text);
    f->protocol()->endAction();
    updateTrackMenu();
}

void MainWindow::removeTrackMenuClicked(QAction *action) {
    int track = action->data().toInt();
    removeTrack(track);
}

void MainWindow::removeTrack(int tracknumber) {
    if (!file) {
        return;
    }
    MidiTrack *track = file->track(tracknumber);
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Remove track"));
    foreach(MidiEvent* event, Selection::instance()->selectedEvents()) {
        if (event->track() == track) {
            EventTool::deselectEvent(event);
        }
    }
    Selection::instance()->setSelection(Selection::instance()->selectedEvents());
    if (!file->removeTrack(track)) {
        QMessageBox::warning(this, tr("Error"), QString(tr("The selected track can\'t be removed!\n It\'s the last track of the file.")));
    }
    file->protocol()->endAction();
    updateTrackMenu();
}

void MainWindow::addTrack() {
    if (file) {
        bool ok;
        // The pre-filled name is what the document gets when it is accepted:
        // English like every name the editor makes up (Phase 54).
        QString text = QInputDialog::getText(this, tr("Set Track Name"), tr("Track name (New Track)"), QLineEdit::Normal, TrackNames::newTrack(), &ok);
        if (ok && !text.isEmpty()) {
            file->protocol()->startNewAction(UiText::translate("MainWindow", "Add track"));
            file->addTrack();
            file->tracks()->at(file->numTracks() - 1)->setName(text);
            file->protocol()->endAction();

            updateTrackMenu();
        }
    }
}

void MainWindow::muteAllTracks() {
    if (!file)
        return;
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Mute all tracks"));
    foreach(MidiTrack* track, *(file->tracks())) {
        track->setMuted(true);
    }
    file->protocol()->endAction();
    _trackWidget->update();
}

void MainWindow::unmuteAllTracks() {
    if (!file)
        return;
    file->protocol()->startNewAction(UiText::translate("MainWindow", "All tracks audible"));
    foreach(MidiTrack* track, *(file->tracks())) {
        track->setMuted(false);
    }
    file->protocol()->endAction();
    _trackWidget->update();
}

void MainWindow::allTracksVisible() {
    if (!file)
        return;
    // FOCUS-DEADEYE-001: if no track is hidden in the DOCUMENT, the only thing
    // hiding anything is the playability workbench's view overlay - releasing
    // that is not an edit, so no protocol action is opened (an empty action
    // still wipes the redo stack and marks the file modified). As soon as one
    // track really is hidden, the normal undoable path runs and setHidden()
    // ends the overlay along the way.
    bool anyHiddenByUser = false;
    foreach(MidiTrack* track, *(file->tracks())) {
        if (track->hiddenByUser()) {
            anyHiddenByUser = true;
            break;
        }
    }
    if (!anyHiddenByUser) {
        foreach(MidiTrack* track, *(file->tracks())) {
            track->setFocusHidden(false);
        }
        updateAll(); // includes _trackWidget->update()
        return;
    }
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Show all tracks"));
    foreach(MidiTrack* track, *(file->tracks())) {
        track->setHidden(false);
    }
    file->protocol()->endAction();
    _trackWidget->update();
}

void MainWindow::allTracksInvisible() {
    if (!file)
        return;
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Hide all tracks"));
    foreach(MidiTrack* track, *(file->tracks())) {
        track->setHidden(true);
    }
    file->protocol()->endAction();
    _trackWidget->update();
}

void MainWindow::showTrackMenuClicked(QAction *action) {
    int track = action->data().toInt();
    if (file) {
        file->protocol()->startNewAction(UiText::translate("MainWindow", "Show track"));
        file->track(track)->setHidden(!(action->isChecked()));
        updateTrackMenu();
        _trackWidget->update();
        file->protocol()->endAction();
    }
}

void MainWindow::muteTrackMenuClicked(QAction *action) {
    int track = action->data().toInt();
    if (file) {
        file->protocol()->startNewAction(UiText::translate("MainWindow", "Mute track"));
        file->track(track)->setMuted(action->isChecked());
        updateTrackMenu();
        _trackWidget->update();
        file->protocol()->endAction();
    }
}

void MainWindow::selectAllFromChannel(QAction *action) {
    if (!file) {
        return;
    }
    int channel = action->data().toInt();
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Select all events from channel %1").arg(channel));
    EventTool::clearSelection();
    file->channel(channel)->setVisible(true);

    // Collect events for batch selection
    QList<MidiEvent *> eventsToSelect;
    // SELECTCH-CHURN-001 / FOCUS-DEADEYE-001: un-hide each affected track ONCE
    // instead of once per event. The old loop asked setHidden(false) per event,
    // which is a full protocol item plus a track-menu rebuild per event
    // (thousands on a dense channel) - and under the playability workbench's
    // focus mode hidden() never converged, because the view overlay stayed on
    // no matter how often the document flag was cleared. Reading the raw
    // document flag makes the test converge; setHidden() clears the overlay.
    QSet<MidiTrack *> tracksToShow;
    foreach(MidiEvent* e, file->channel(channel)->eventMap()->values()) {
        if (e->track() && e->track()->hidden()) {
            tracksToShow.insert(e->track());
        }

        // Skip OffEvents
        OffEvent *offevent = dynamic_cast<OffEvent *>(e);
        if (!offevent) {
            eventsToSelect.append(e);
        }
    }
    for (MidiTrack *t : tracksToShow) {
        if (t->hiddenByUser()) {
            t->setHidden(false); // ONE protocol item; also ends the overlay
        } else {
            t->setFocusHidden(false); // view-only overlay: no undo step needed
        }
    }

    // Batch select all events
    EventTool::batchSelectEvents(eventsToSelect);

    file->protocol()->endAction();
}

void MainWindow::selectAllFromTrack(QAction *action) {
    if (!file) {
        return;
    }

    int track = action->data().toInt();
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Select all events from track %1").arg(track));
    EventTool::clearSelection();
    file->track(track)->setHidden(false);

    // Collect events for batch selection
    QList<MidiEvent *> eventsToSelect;
    for (int channel = 0; channel < 16; channel++) {
        foreach(MidiEvent* e, file->channel(channel)->eventMap()->values()) {
            if (e->track()->number() == track) {
                file->channel(e->channel())->setVisible(true);

                // Skip OffEvents
                OffEvent *offevent = dynamic_cast<OffEvent *>(e);
                if (!offevent) {
                    eventsToSelect.append(e);
                }
            }
        }
    }

    // Batch select all events
    EventTool::batchSelectEvents(eventsToSelect);
    file->protocol()->endAction();
}

void MainWindow::selectAll() {
    if (!file) {
        return;
    }

    file->protocol()->startNewAction(UiText::translate("MainWindow", "Select all"));

    // Collect all valid events in a single pass for better performance
    QList<MidiEvent *> eventsToSelect;

    // Estimate total events across all channels for better memory allocation
    int estimatedEvents = 0;
    for (int i = 0; i < 16; i++) {
        if (ChannelVisibilityManager::instance().isChannelVisible(i)) {
            estimatedEvents += file->channel(i)->eventMap()->size();
        }
    }
    eventsToSelect.reserve(estimatedEvents); // Reserve based on actual event count

    for (int i = 0; i < 16; i++) {
        // Only process visible channels using the global visibility manager
        if (!ChannelVisibilityManager::instance().isChannelVisible(i)) {
            continue;
        }

        const QMultiMap<int, MidiEvent *> *eventMap = file->channel(i)->eventMap();
        foreach(MidiEvent* event, eventMap->values()) {
            // Pre-filter events to avoid redundant checks later
            if (event->track()->hidden()) {
                continue;
            }

            // Skip OffEvents as they're handled by EventTool::selectEvent anyway
            OffEvent *offevent = dynamic_cast<OffEvent *>(event);
            if (offevent) {
                continue;
            }

            eventsToSelect.append(event);
        }
    }

    // Batch select all events at once to minimize UI updates
    EventTool::batchSelectEvents(eventsToSelect);

    file->protocol()->endAction();
}

void MainWindow::convertPitchBendToNotes() {
    if (!file) {
        return;
    }

    // Collect selected note-on events
    QList<NoteOnEvent *> notes;
    foreach (MidiEvent *event, Selection::instance()->selectedEvents()) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(event);
        if (on && on->offEvent()) {
            notes.append(on);
        }
    }

    if (notes.isEmpty()) {
        return;
    }

    // Prompt user for pitch bend range
    bool ok;
    QStringList items;
    items << tr("±2 semitones (General MIDI default)")
          << tr("±12 semitones (Guitar/Bass VSTs)")
          << tr("±24 semitones (Extreme pitch modulation)")
          << tr("Custom...");
    
    QString item = QInputDialog::getItem(this, 
                                         tr("Pitch Bend Range"),
                                         tr("Select pitch bend sensitivity range:"),
                                         items, 0, false, &ok);
    
    if (!ok) {
        return; // User cancelled
    }
    
    double bendRangeSemis = 2.0; // default
    
    if (item == items[0]) {
        bendRangeSemis = 2.0;
    } else if (item == items[1]) {
        bendRangeSemis = 12.0;
    } else if (item == items[2]) {
        bendRangeSemis = 24.0;
    } else { // Custom
        bendRangeSemis = QInputDialog::getDouble(this,
                                                  tr("Custom Pitch Bend Range"),
                                                  tr("Enter pitch bend range in semitones (±):"),
                                                  2.0, 1.0, 96.0, 1, &ok);
        if (!ok) {
            return; // User cancelled
        }
    }

    file->protocol()->startNewAction(UiText::translate("MainWindow", "Convert pitch bends to notes"));

    // Every event this pass unlinks from a channel map - it must leave the
    // Selection too (see below).
    QSet<MidiEvent *> removedFromMaps;

    foreach (NoteOnEvent *on, notes) {
        int ch = on->channel();
        MidiChannel *channel = file->channel(ch);
        if (!channel) continue;

        int t0 = on->midiTime();
        int t1 = on->offEvent()->midiTime();
        if (t1 <= t0) continue;

        // Gather pitch bend events on this channel within [t0, t1)
        QMultiMap<int, MidiEvent *> *emap = channel->eventMap();

        // Find last pitch bend value at or before t0
        int startValue = 8192; // neutral
        if (emap && !emap->isEmpty()) {
            QMultiMap<int, MidiEvent *>::const_iterator it = emap->upperBound(t0);
            if (it != emap->begin()) {
                do {
                    --it;
                    PitchBendEvent *pb = dynamic_cast<PitchBendEvent *>(it.value());
                    if (pb) {
                        startValue = pb->value();
                        break;
                    }
                } while (it != emap->begin());
            }
        }

        // Collect change points (segment boundaries)
        QList<int> boundaries;
        boundaries.append(t0);
        QMap<int, int> bendAtTime; // time -> value

        if (emap && !emap->isEmpty()) {
            QMultiMap<int, MidiEvent *>::const_iterator it2 = emap->lowerBound(t0);
            while (it2 != emap->end() && it2.key() < t1) {
                PitchBendEvent *pb = dynamic_cast<PitchBendEvent *>(it2.value());
                if (pb) {
                    int tick = it2.key();
                    // Avoid duplicate consecutive boundaries at same tick
                    if (boundaries.isEmpty() || boundaries.last() != tick) {
                        boundaries.append(tick);
                    }
                    bendAtTime.insert(tick, pb->value());
                }
                ++it2;
            }
        }
        if (boundaries.last() != t1) {
            boundaries.append(t1);
        }

        // Helper to convert bend value to nearest semitone offset
        auto bendToSemi = [bendRangeSemis](int value) -> int {
            double norm = (static_cast<double>(value) - 8192.0) / 8192.0; // approx -1..+1
            double semis = norm * bendRangeSemis;
            int offset = static_cast<int>(semis >= 0 ? std::floor(semis + 0.5) : std::ceil(semis - 0.5));
            return offset;
        };

        // Create replacement notes for each segment
        for (int i = 0; i < boundaries.size() - 1; ++i) {
            int segStart = boundaries.at(i);
            int segEnd = boundaries.at(i + 1);
            if (segEnd <= segStart) continue;

            int bendVal = (i == 0 ? startValue : bendAtTime.value(segStart, startValue));
            int offset = bendToSemi(bendVal);
            int newNote = on->note() + offset;
            if (newNote < 0) newNote = 0;
            if (newNote > 127) newNote = 127;

            channel->insertNote(newNote, segStart, segEnd, on->velocity(), on->track());
        }

        // Remove original note (removeEvent unlinks its OffEvent as well)
        channel->removeEvent(on);
        removedFromMaps.insert(on);
        removedFromMaps.insert(on->offEvent());

        // Remove pitch bend events in [t0, t1) - they're now represented as discrete notes
        // Note: Each selected note is processed independently, so overlapping notes
        // will each remove only the pitch bends within their own time range
        QList<MidiEvent *> removeList;
        if (emap && !emap->isEmpty()) {
            QMultiMap<int, MidiEvent *>::const_iterator it3 = emap->lowerBound(t0);
            while (it3 != emap->end() && it3.key() < t1) {
                PitchBendEvent *pb = dynamic_cast<PitchBendEvent *>(it3.value());
                if (pb) {
                    removeList.append(pb);
                }
                ++it3;
            }
        }
        foreach (MidiEvent *ev, removeList) {
            channel->removeEvent(ev);
            removedFromMaps.insert(ev);
        }
    }

    // The source notes came straight from the Selection and are now unlinked
    // from the channel maps but still selected: any later selection edit
    // (drag, navigate, quantize - setMidiTime() inserts unconditionally) would
    // re-insert them next to their replacement segments. Drop exactly the
    // removed events, once, inside this action so undo re-selects them.
    {
        const QList<MidiEvent *> before = Selection::instance()->selectedEvents();
        QList<MidiEvent *> kept;
        kept.reserve(before.size());
        for (MidiEvent *ev : before) {
            if (!removedFromMaps.contains(ev)) kept.append(ev);
        }
        if (kept.size() != before.size()) {
            Selection::instance()->setSelection(kept);
            eventWidget()->reportSelectionChangedByTool();
        }
    }

    file->protocol()->endAction();

    updateAll();
}

void MainWindow::explodeChordsToTracks() {
    if (!file) {
        return;
    }
    // No-arg entry (menu / shortcut): operate on the current edit track.
    explodeChordsToTracks(file->track(NewNoteTool::editTrack()));
}

void MainWindow::explodeChordsToTracks(MidiTrack *sourceTrack) {
    if (!file || !sourceTrack) {
        return;
    }

    // Show dialog
    ExplodeChordsDialog *dialog = new ExplodeChordsDialog(file, sourceTrack, this);
    if (dialog->exec() != QDialog::Accepted) {
        delete dialog;
        return;
    }

    // Get settings from dialog
    typedef ExplodeChordsDialog::SplitStrategy SplitStrategy;
    typedef ExplodeChordsDialog::GroupMode GroupMode;
    
    SplitStrategy strategy = dialog->splitStrategy();
    GroupMode groupMode = dialog->groupMode();
    int minNotes = dialog->minimumNotes();
    bool insertAtEnd = dialog->insertAtEnd();
    bool keepOriginal = dialog->keepOriginalNotes();
    
    delete dialog;

    // Collect candidate notes
    QList<NoteOnEvent *> selectedNotes;
    foreach (MidiEvent *ev, Selection::instance()->selectedEvents()) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
        if (on && on->offEvent() && on->track() == sourceTrack) {
            selectedNotes.append(on);
        }
    }

    bool useSelection = !selectedNotes.isEmpty();

    // Build map: key -> list of notes (a chord group)
    // key is either start tick or start tick + length encoded
    struct NoteWrap { NoteOnEvent *on; int tick; int len; };
    QMap<qint64, QList<NoteWrap>> groups;

    auto addNoteToGroups = [&](NoteOnEvent *on){
        int t = on->midiTime();
        int l = on->offEvent() ? (on->offEvent()->midiTime() - on->midiTime()) : 0;
        if (l < 0) l = 0;
        qint64 key = (strategy == SplitStrategy::SAME_START) ? qint64(t) : ( (qint64(t) << 32) | qint64(l & 0xFFFFFFFF) );
        groups[key].append({on, t, l});
    };

    if (useSelection) {
        for (NoteOnEvent *on : selectedNotes) addNoteToGroups(on);
    } else {
        // All notes on source track across channels 0..15
        for (int ch = 0; ch < 16; ++ch) {
            QMultiMap<int, MidiEvent *> *emap = file->channel(ch)->eventMap();
            for (auto it = emap->begin(); it != emap->end(); ++it) {
                NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
                if (on && on->offEvent() && on->track() == sourceTrack) {
                    addNoteToGroups(on);
                }
            }
        }
    }

    // Filter to only groups with at least minNotes and same start (and length if chosen)
    QList<QList<NoteWrap>> chordGroups;
    for (auto it = groups.begin(); it != groups.end(); ++it) {
        QList<NoteWrap> list = it.value();
        if (list.size() >= minNotes) {
            chordGroups.append(list);
        }
    }
    if (chordGroups.isEmpty()) {
        return; // Nothing to do
    }

    file->protocol()->startNewAction(UiText::translate("MainWindow", "Explode chords to tracks"));

    // Find source track index for insertion
    int sourceTrackIdx = file->tracks()->indexOf(sourceTrack);
    QList<MidiTrack*> newTracks;

    // Helper to sort by pitch descending (top voice first)
    auto sortByPitchDesc = [](const NoteWrap &a, const NoteWrap &b){
        NoteOnEvent *A = a.on; NoteOnEvent *B = b.on;
        return A->note() > B->note();
    };

    // Helper to copy or move note
    auto processNote = [&](NoteOnEvent *on, MidiTrack *dst) {
        if (!on || !on->offEvent()) return;
        if (keepOriginal) {
            // Copy note to new track
            int ch = on->channel();
            file->channel(ch)->insertNote(on->note(), on->midiTime(), 
                                          on->offEvent()->midiTime(), 
                                          on->velocity(), dst);
        } else {
            // Move note to new track
            on->setTrack(dst);
            on->offEvent()->setTrack(dst);
        }
    };

    if (groupMode == ExplodeChordsDialog::ALL_CHORDS_ONE_TRACK) {
        // Single destination track
        file->addTrack();
        MidiTrack *dst = file->tracks()->last();
        dst->setName(TrackNames::chord(sourceTrack->name(), 1)); // document content: English
        newTracks.append(dst);
        for (const auto &grp : chordGroups) {
            for (const NoteWrap &nw : grp) {
                processNote(nw.on, dst);
            }
        }
    } else if (groupMode == ExplodeChordsDialog::EACH_CHORD_OWN_TRACK) {
        int idx = 1;
        for (auto grp : chordGroups) {
            std::sort(grp.begin(), grp.end(), sortByPitchDesc);
            file->addTrack();
            MidiTrack *dst = file->tracks()->last();
            dst->setName(TrackNames::chord(sourceTrack->name(), idx++));
            newTracks.append(dst);
            for (const NoteWrap &nw : grp) {
                processNote(nw.on, dst);
            }
        }
    } else { // VOICES_ACROSS_CHORDS
        // Determine max chord size
        int maxSize = 0;
        for (const auto &grp : chordGroups) maxSize = std::max(maxSize, static_cast<int>(grp.size()));
        // Create destination tracks per voice
        QVector<MidiTrack*> voiceTracks;
        voiceTracks.reserve(maxSize);
        for (int v = 0; v < maxSize; ++v) {
            file->addTrack();
            MidiTrack *dst = file->tracks()->last();
            dst->setName(TrackNames::chord(sourceTrack->name(), v + 1));
            voiceTracks.append(dst);
            newTracks.append(dst);
        }
        // Process notes: for each chord, sort and map nth by pitch to nth track
        for (auto grp : chordGroups) {
            std::sort(grp.begin(), grp.end(), sortByPitchDesc);
            for (int i = 0; i < grp.size(); ++i) {
                MidiTrack *dst = voiceTracks[i];
                processNote(grp[i].on, dst);
            }
        }
    }

    // Reorder tracks if not inserting at end
    if (!insertAtEnd && sourceTrackIdx >= 0) {
        // Move new tracks to directly after source track
        QList<MidiTrack*> *trackList = file->tracks();
        
        // Remove new tracks from their current positions (at end)
        for (MidiTrack *newTrack : newTracks) {
            trackList->removeOne(newTrack);
        }
        
        // Insert them right after the source track
        int insertPos = sourceTrackIdx + 1;
        for (MidiTrack *newTrack : newTracks) {
            trackList->insert(insertPos++, newTrack);
        }
        
        // Renumber all tracks
        int n = 0;
        foreach(MidiTrack* track, *trackList) {
            track->setNumber(n++);
        }
    }

    file->protocol()->endAction();

    updateAll();
}

// True when removing the track would lose events: anything left on the
// musical channels, or channel-16..18 meta events such as lyrics or other text
// other than the track's own TRACKNAME event. Used by the remove-empty-source
// options of both split tools. Song-wide events (tempo, time and key
// signatures, markers - MidiFile::isSongWideEvent) do not count: removeTrack()
// hands them to the next first track, so a split first track that only held
// the tempo map is removed like any other emptied source.
static bool trackHasResidualEvents(MidiFile *file, MidiTrack *track) {
    for (int ch = 0; ch < 16; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = file->channel(ch)->eventMap();
        for (auto it = emap->begin(); it != emap->end(); ++it) {
            if (it.value()->track() == track) return true;
        }
    }
    const int metaChannels[] = {16, 17, 18};
    for (int ch : metaChannels) {
        QMultiMap<int, MidiEvent *> *emap = file->channelEvents(ch);
        if (!emap) continue;
        for (auto it = emap->begin(); it != emap->end(); ++it) {
            if (it.value()->track() != track) continue;
            if (ch == 16 && it.value() == track->nameEvent()) continue;
            if (MidiFile::isSongWideEvent(it.value())) continue;
            return true;
        }
    }
    return false;
}

void MainWindow::splitChannelsToTracks() {
    if (!file) {
        return;
    }
    // No-arg entry (menu / shortcut): operate on the current edit track.
    splitChannelsToTracks(file->track(NewNoteTool::editTrack()));
}

void MainWindow::splitChannelsToTracks(MidiTrack *sourceTrack) {
    if (!file || !sourceTrack) {
        return;
    }

    // Phase 1: Analyze - collect channel info for events on the source track
    QList<SplitChannelsDialog::ChannelInfo> activeChannels;

    for (int ch = 0; ch < 16; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = file->channel(ch)->eventMap();
        int eventCount = 0;
        int noteCount = 0;
        int prog = -1;

        for (auto it = emap->begin(); it != emap->end(); ++it) {
            MidiEvent *ev = it.value();
            if (ev->track() != sourceTrack) {
                continue;
            }
            eventCount++;
            if (dynamic_cast<NoteOnEvent *>(ev)) {
                noteCount++;
            }
            if (prog < 0) {
                ProgChangeEvent *pc = dynamic_cast<ProgChangeEvent *>(ev);
                if (pc) {
                    prog = pc->program();
                }
            }
        }

        if (eventCount > 0) {
            // The name the new track gets - document content, English (the
            // dialog's "Track Name" column shows exactly what is written).
            const QString name = TrackNames::forChannel(ch, prog);
            activeChannels.append({ch, eventCount, noteCount, prog, name});
        }
    }

    if (activeChannels.size() <= 1) {
        QMessageBox::information(this, tr("Split Channels to Tracks"),
            tr("This track only uses one channel - nothing to split."));
        return;
    }

    // Phase 2: Show dialog
    SplitChannelsDialog *dialog = new SplitChannelsDialog(file, sourceTrack, activeChannels, this);
    if (dialog->exec() != QDialog::Accepted) {
        delete dialog;
        return;
    }

    bool skipDrums = dialog->keepDrumsOnSource();
    bool removeSource = dialog->removeEmptySource();
    bool insertAtEnd = dialog->insertAtEnd();
    bool useDrumPreset = dialog->hasDrumPreset();
    DrumKitPreset drumPreset;
    if (useDrumPreset) drumPreset = dialog->selectedDrumPreset();
    delete dialog;

    // Phase 3: Create tracks and move events
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Split channels to tracks"));

    int sourceTrackIdx = file->tracks()->indexOf(sourceTrack);
    QList<MidiTrack *> newTracks;
    int movedEvents = 0;

    for (const auto &info : activeChannels) {
        if (skipDrums && info.channel == 9) {
            continue;
        }

        // Drum preset: split channel 9 into multiple group-based tracks
        if (info.channel == 9 && useDrumPreset) {
            QMultiMap<int, MidiEvent *> *emap = file->channel(9)->eventMap();

            // Create a track for each drum group
            for (const DrumGroup &group : drumPreset.groups) {
                QSet<int> noteSet(group.noteNumbers.begin(), group.noteNumbers.end());
                QList<MidiEvent *> toMove;

                for (auto it = emap->begin(); it != emap->end(); ++it) {
                    MidiEvent *ev = it.value();
                    if (ev->track() != sourceTrack) continue;
                    NoteOnEvent *noteOn = dynamic_cast<NoteOnEvent *>(ev);
                    if (noteOn && noteSet.contains(noteOn->note())) {
                        toMove.append(ev);
                        // Also move paired off-event
                        if (noteOn->offEvent()) toMove.append(noteOn->offEvent());
                    }
                }
                if (toMove.isEmpty()) continue;

                file->addTrack();
                MidiTrack *dst = file->tracks()->last();
                dst->setName(group.name);
                dst->assignChannel(9);
                newTracks.append(dst);

                for (MidiEvent *ev : toMove) {
                    ev->setTrack(dst);
                    movedEvents++;
                }
            }

            // Move remaining ch9 events (non-note or unmatched notes)
            QList<MidiEvent *> remaining;
            for (auto it = emap->begin(); it != emap->end(); ++it) {
                if (it.value()->track() == sourceTrack) {
                    remaining.append(it.value());
                }
            }
            if (!remaining.isEmpty()) {
                file->addTrack();
                MidiTrack *dst = file->tracks()->last();
                dst->setName(TrackNames::drumsOther());
                dst->assignChannel(9);
                newTracks.append(dst);
                for (MidiEvent *ev : remaining) {
                    ev->setTrack(dst);
                    movedEvents++;
                }
            }
            continue;
        }

        file->addTrack();
        MidiTrack *dst = file->tracks()->last();
        dst->setName(info.instrumentName);
        dst->assignChannel(info.channel);
        newTracks.append(dst);

        // Move all events on this channel from source track to new track
        QMultiMap<int, MidiEvent *> *emap = file->channel(info.channel)->eventMap();
        QList<MidiEvent *> toMove;
        for (auto it = emap->begin(); it != emap->end(); ++it) {
            if (it.value()->track() == sourceTrack) {
                toMove.append(it.value());
            }
        }
        for (MidiEvent *ev : toMove) {
            ev->setTrack(dst);
            movedEvents++;
        }
    }

    // Reorder tracks if not inserting at end
    if (!insertAtEnd && sourceTrackIdx >= 0) {
        QList<MidiTrack *> *trackList = file->tracks();
        for (MidiTrack *newTrack : newTracks) {
            trackList->removeOne(newTrack);
        }
        int insertPos = sourceTrackIdx + 1;
        for (MidiTrack *newTrack : newTracks) {
            trackList->insert(insertPos++, newTrack);
        }
        int n = 0;
        foreach (MidiTrack *track, *trackList) {
            track->setNumber(n++);
        }
    }

    // Remove empty source track if requested (only when NO events would be
    // lost - incl. time signatures, tempo and ch-16 meta events; removeTrack
    // deletes across all channels).
    if (removeSource && !trackHasResidualEvents(file, sourceTrack)) {
        file->removeTrack(sourceTrack);
    }

    file->protocol()->endAction();

    statusBar()->showMessage(tr("Split %1 into %2 (%3 moved)", "split channels: channels, tracks, events")
        .arg(tr("%n channel(s)", "Split %1 into %2 (%3 moved)", int(activeChannels.size())),
             tr("%n track(s)", "Split %1 into %2 (%3 moved)", int(newTracks.size())),
             tr("%n event(s)", "Split %1 into %2 (%3 moved)", int(movedEvents))), 5000);

    updateAll();
}

void MainWindow::ffxivDrumSplit() {
    if (!file) {
        return;
    }

    // Source = the current edit track (same convention as Split channels to tracks).
    MidiTrack *sourceTrack = file->track(NewNoteTool::editTrack());
    if (!sourceTrack) {
        return;
    }

    // Re-run guard: kit target pitches collide with other groups' GM source
    // notes (e.g. Mog Amp bass targets 55/57 = its Cymbal sources), so
    // splitting a previous split product again would silently re-map notes
    // that are already correct. This is easy to hit accidentally: after
    // "remove original track" the edit-track index lands on the first new
    // kit track.
    static const QStringList splitProductNames = {
        QStringLiteral("Bass Drum"), QStringLiteral("Snare Drum"),
        QStringLiteral("Cymbal"), QStringLiteral("Bongo"),
        TrackNames::otherPercussion(), QStringLiteral("Overlaps")};
    if (splitProductNames.contains(sourceTrack->name())) {
        if (QMessageBox::warning(this, tr("FFXIV Drum Split"),
                tr("This track looks like the result of a previous drum split. "
                   "Splitting it again can re-map notes that are already correct.\n\n"
                   "Continue anyway?"),
                QMessageBox::Yes | QMessageBox::No,
                QMessageBox::No) != QMessageBox::Yes) {
            return;
        }
    }

    // Channel-9 NoteOn histogram of the source track - drives the dialog's
    // per-group note counts for whichever pitch mapping the user selects.
    QHash<int, int> histogram;
    int totalDrumNotes = 0;
    QMultiMap<int, MidiEvent *> *emap = file->channel(9)->eventMap();
    for (auto it = emap->begin(); it != emap->end(); ++it) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
        if (!on || on->track() != sourceTrack) {
            continue;
        }
        histogram[on->note()] += 1;
        totalDrumNotes++;
    }

    if (totalDrumNotes == 0) {
        QMessageBox::information(this, tr("FFXIV Drum Split"),
            tr("The current track has no drum notes on channel 10 to split."));
        return;
    }

    FFXIVDrumSplitDialog dialog(histogram, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const bool transpose = dialog.transposeMode();
    const bool keepOther = dialog.includeOtherPercussion();
    const bool removeSource = dialog.removeEmptySource();
    const FFXIVDrumSplitDialog::OverlapAction overlapAction = dialog.overlapAction();

    // ---- Transpose mode planning (before opening the undo action) ----------
    // The kit groups STAY on channel 9: percussion tracks recognised by NAME
    // get their FFXIV program injected per hit from the track name (live:
    // MidiOutput; export: MidiFile::save's name map) - the GM-note fallback,
    // where the note number selects the drum, only applies to UNNAMED tracks.
    // So transposing the pitches needs no channel moves and no program events;
    // only the track split + per-note transpose.
    struct TransposePlan {
        FfxivDrumMapGroup group;
        QList<NoteOnEvent *> notes;
    };
    QList<TransposePlan> plan;
    QList<DrumGroup> cosmeticGroups;

    if (transpose) {
        const QList<FfxivDrumMapGroup> mapGroups = dialog.selectedMapGroups();
        for (const FfxivDrumMapGroup &g : mapGroups) {
            QSet<int> sources;
            for (const FfxivDrumNoteMap &m : g.mappings) {
                sources.insert(m.sourceNote);
            }
            QList<NoteOnEvent *> notes;
            for (auto it = emap->begin(); it != emap->end(); ++it) {
                if (it.value()->track() != sourceTrack) continue;
                NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
                if (on && sources.contains(on->note())) {
                    notes.append(on);
                }
            }
            if (!notes.isEmpty()) {
                plan.append({g, notes});
            }
        }
        if (plan.isEmpty() && !keepOther) {
            return;
        }
    } else {
        cosmeticGroups = dialog.selectedGroups();
        if (cosmeticGroups.isEmpty() && !keepOther) {
            return;
        }
    }

    file->protocol()->startNewAction(UiText::translate("MainWindow", "FFXIV drum split"));

    int sourceTrackIdx = file->tracks()->indexOf(sourceTrack);
    QList<MidiTrack *> newTracks;

    if (transpose) {
        // Kit mode: split each kit group onto its own TRACK and transpose the
        // drums onto the kit's pitches. Everything stays on channel 9 - the
        // per-hit name-keyed program injection plays the transposed pitches on
        // the right FFXIV percussion preset. Per-note cost: two small event
        // copies (setTrack + setNote), same style as the cosmetic path; the
        // channel map is never touched.
        for (const TransposePlan &p : plan) {
            QHash<int, int> targetFor;
            for (const FfxivDrumNoteMap &m : p.group.mappings) {
                targetFor.insert(m.sourceNote, m.targetNote);
            }
            file->addTrack();
            MidiTrack *dst = file->tracks()->last();
            dst->setName(p.group.trackName);
            dst->assignChannel(9); // STAYS on channel 9 - the name picks the sound
            newTracks.append(dst);
            for (NoteOnEvent *on : p.notes) {
                const int target = targetFor.value(on->note(), -1);
                on->setTrack(dst);
                if (on->offEvent()) {
                    on->offEvent()->setTrack(dst);
                }
                if (target >= 0 && target != on->note()) {
                    on->setNote(target);
                }
            }
        }
    } else {
        // Cosmetic mode: tracks stay on channel 9, pitches untouched. Track
        // names match FluidSynthEngine::drumProgramForTrackName() so playback/
        // export inject the right FFXIV percussion program automatically.
        for (const DrumGroup &group : cosmeticGroups) {
            QSet<int> noteSet(group.noteNumbers.begin(), group.noteNumbers.end());
            QList<MidiEvent *> toMove;
            for (auto it = emap->begin(); it != emap->end(); ++it) {
                MidiEvent *ev = it.value();
                if (ev->track() != sourceTrack) {
                    continue;
                }
                NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
                if (on && noteSet.contains(on->note())) {
                    toMove.append(ev);
                    if (on->offEvent()) {
                        toMove.append(on->offEvent());
                    }
                }
            }
            if (toMove.isEmpty()) {
                continue;
            }
            file->addTrack();
            MidiTrack *dst = file->tracks()->last();
            dst->setName(group.name);
            dst->assignChannel(9); // STAYS on channel 9 - cosmetic only
            newTracks.append(dst);
            for (MidiEvent *ev : toMove) {
                ev->setTrack(dst);
            }
        }
    }

    // Sweep everything still on channel 9 of the source track (the
    // "Other Percussion" notes + any out-of-range / non-note events) into one
    // track, when that group is kept.
    if (keepOther) {
        QList<MidiEvent *> remaining;
        for (auto it = emap->begin(); it != emap->end(); ++it) {
            if (it.value()->track() == sourceTrack) {
                remaining.append(it.value());
            }
        }
        if (!remaining.isEmpty()) {
            file->addTrack();
            MidiTrack *dst = file->tracks()->last();
            dst->setName(TrackNames::otherPercussion()); // the re-run guard above knows this name
            dst->assignChannel(9);
            newTracks.append(dst);
            for (MidiEvent *ev : remaining) {
                ev->setTrack(dst);
            }
        }
    }

    // ---- Overlap polish pass ----------------------------------------------
    // Drum lines stack same-pitch notes to reinforce a hit; FFXIV can only
    // sound one at a time, so stacked overlaps play sequentially and change
    // the beat. Per output track and pitch, keep the earliest note of each
    // overlapping cluster and either delete or relocate the rest. (In kit
    // mode this also collapses two GM kicks that both transpose onto the same
    // target pitch.) Runs AFTER any transpose so it works on the final
    // pitches. Same-pitch definition mirrors DeleteOverlapsTool::notesOverlap.
    int overlapsHandled = 0;
    if (overlapAction != FFXIVDrumSplitDialog::KeepOverlaps && !newTracks.isEmpty()) {
        QSet<MidiTrack *> outputSet(newTracks.begin(), newTracks.end());
        MidiChannel *ch9 = file->channel(9);
        QMap<QPair<MidiTrack *, int>, QList<NoteOnEvent *>> byTrackPitch;
        for (auto it = ch9->eventMap()->begin(); it != ch9->eventMap()->end(); ++it) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (!on || !outputSet.contains(on->track())) continue;
            byTrackPitch[qMakePair(on->track(), on->note())].append(on);
        }

        QList<NoteOnEvent *> extras;
        for (auto it = byTrackPitch.begin(); it != byTrackPitch.end(); ++it) {
            QList<NoteOnEvent *> &group = it.value();
            if (group.size() < 2) continue;
            // Tie-break equal starts by longest, then loudest, so the accented
            // main hit of a same-tick reinforcement stack is the one kept
            // (QMultiMap iterates equal keys in reverse insertion order, so
            // without this the ghost layer would systematically win).
            std::sort(group.begin(), group.end(),
                      [](NoteOnEvent *a, NoteOnEvent *b) {
                          if (a->midiTime() != b->midiTime())
                              return a->midiTime() < b->midiTime();
                          const int aEnd = a->offEvent() ? a->offEvent()->midiTime() : a->midiTime();
                          const int bEnd = b->offEvent() ? b->offEvent()->midiTime() : b->midiTime();
                          if (aEnd != bEnd)
                              return aEnd > bEnd;
                          return a->velocity() > b->velocity();
                      });
            int keptStart = group.first()->midiTime();
            int keptEnd = group.first()->offEvent() ? group.first()->offEvent()->midiTime()
                                                     : keptStart;
            for (int i = 1; i < group.size(); ++i) {
                NoteOnEvent *n = group.at(i);
                const int s = n->midiTime();
                const int e = n->offEvent() ? n->offEvent()->midiTime() : s;
                if (s < keptEnd || s == keptStart) {
                    extras.append(n); // overlaps the kept hit -> redundant in FFXIV
                } else {
                    keptStart = s;
                    keptEnd = e;
                }
            }
        }

        overlapsHandled = extras.size();
        if (!extras.isEmpty()) {
            if (overlapAction == FFXIVDrumSplitDialog::MoveOverlaps) {
                file->addTrack();
                MidiTrack *ovl = file->tracks()->last();
                // Untranslated on purpose: FluidSynthEngine keys FFXIV presets
                // off exact track names, and the re-run guard compares this
                // name too. Muted: these notes were pulled precisely because
                // playing them corrupts the beat (and the name matches no
                // FFXIV preset, so playback would fall back to GM programs
                // picked from the transposed pitches).
                ovl->setName(QStringLiteral("Overlaps"));
                ovl->assignChannel(9);
                ovl->setMuted(true);
                newTracks.append(ovl);
                for (NoteOnEvent *n : extras) {
                    n->setTrack(ovl);
                    if (n->offEvent()) n->offEvent()->setTrack(ovl);
                }
            } else { // RemoveOverlaps
                // Deleted events must leave the Selection first - stale
                // selection pointers get re-inserted into the channel map by
                // any later selection edit (setMidiTime inserts uncondition-
                // ally), resurrecting "removed" notes.
                for (NoteOnEvent *n : extras) {
                    if (Selection::instance()->selectedEvents().contains(n))
                        EventTool::deselectEvent(n);
                    if (n->offEvent() &&
                        Selection::instance()->selectedEvents().contains(n->offEvent()))
                        EventTool::deselectEvent(n->offEvent());
                }
                Selection::instance()->setSelection(Selection::instance()->selectedEvents());
                eventWidget()->reportSelectionChangedByTool();
                // Bulk snapshot (few clones), unprotocolled removals committed once.
                ProtocolEntry *snap = ch9->copy();
                for (NoteOnEvent *n : extras) {
                    if (n->offEvent()) ch9->removeEvent(n->offEvent(), false);
                    ch9->removeEvent(n, false);
                }
                ch9->protocol(snap, ch9);
            }
        }
    }

    // Insert the new tracks right after the source track.
    if (sourceTrackIdx >= 0 && !newTracks.isEmpty()) {
        QList<MidiTrack *> *trackList = file->tracks();
        for (MidiTrack *t : newTracks) {
            trackList->removeOne(t);
        }
        int insertPos = sourceTrackIdx + 1;
        for (MidiTrack *t : newTracks) {
            trackList->insert(insertPos++, t);
        }
        int n = 0;
        foreach (MidiTrack *t, *trackList) {
            t->setNumber(n++);
        }
    }

    // Remove the source track if it is now empty (only when NO events would
    // be lost - incl. time signatures, tempo and ch-16 meta events;
    // removeTrack deletes across all channels).
    if (removeSource && !trackHasResidualEvents(file, sourceTrack)) {
        file->removeTrack(sourceTrack);
    }

    file->protocol()->endAction();
    const QString created = tr("%n percussion track(s)", "FFXIV drum split: created ...", int(newTracks.size()));
    QString msg;
    if (overlapsHandled <= 0) {
        msg = tr("FFXIV drum split: created %1").arg(created);
    } else if (overlapAction == FFXIVDrumSplitDialog::MoveOverlaps) {
        msg = tr("FFXIV drum split: created %1, moved %n overlapping note(s)", nullptr, overlapsHandled).arg(created);
    } else {
        msg = tr("FFXIV drum split: created %1, removed %n overlapping note(s)", nullptr, overlapsHandled).arg(created);
    }
    statusBar()->showMessage(msg, 5000);
    updateAll();
}

void MainWindow::autoFitVoiceLoad() {
    autoFitVoiceLoadRange(-1, -1);
}

void MainWindow::autoFitVoiceLoadRange(int startTick, int endTick) {
    openAutoFitDialog(startTick, endTick, QList<MidiEvent *>());
}

void MainWindow::autoFitVoiceLoadSelection() {
    if (!file) {
        return;
    }
    // Capture the selected NOTES (the service only ever matches NoteOns;
    // off-events and non-note events would just be dead weight in the set).
    QList<MidiEvent *> notes;
    for (MidiEvent *ev : Selection::instance()->selectedEvents()) {
        if (dynamic_cast<NoteOnEvent *>(ev)) {
            notes.append(ev);
        }
    }
    if (notes.isEmpty()) {
        statusBar()->showMessage(
            tr("Auto-Fit Voice Load: no notes selected"), 5000);
        return;
    }
    openAutoFitDialog(-1, -1, notes);
}

bool MainWindow::isMidiPilotUsable() const {
    return _midiPilotWidget && _midiPilotWidget->isConfigured();
}

void MainWindow::askMidiPilotAboutSelection() {
    if (_midiPilotDock) {
        _midiPilotDock->setVisible(true);
        _midiPilotDock->raise();
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        if (_midiPilotTabs) _midiPilotTabs->setCurrentWidget(_midiPilotWidget);
#endif
    }
    if (!_midiPilotWidget) {
        return;
    }
    // Callers hide the action when no provider is configured, but keep the
    // guard: the panel then shows the setup prompt with a DISABLED input, so
    // seeding a question would leave the user with an unanswerable draft.
    // Revealing the dock above already puts the setup prompt in front of them.
    if (!_midiPilotWidget->isConfigured()) {
        statusBar()->showMessage(
            tr("MidiPilot has no AI provider yet - use \"Open Settings\" in the "
               "panel to set one up."), 8000);
        return;
    }
    // Describe WHAT the user is pointing at, so the question does not start
    // with the user retyping context the editor already knows. Note-only:
    // a selection of control events has no meaningful bar/pitch summary.
    QList<NoteOnEvent *> notes;
    for (MidiEvent *ev : Selection::instance()->selectedEvents()) {
        if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev)) notes.append(on);
    }
    if (notes.isEmpty() || !file) {
        _midiPilotWidget->focusInput();
        return;
    }

    int firstTick = notes.first()->midiTime();
    int lastTick = firstTick;
    int loPitch = notes.first()->note();
    int hiPitch = loPitch;
    QSet<int> trackNumbers;
    for (NoteOnEvent *on : notes) {
        firstTick = qMin(firstTick, on->midiTime());
        lastTick = qMax(lastTick, on->midiTime());
        loPitch = qMin(loPitch, on->note());
        hiPitch = qMax(hiPitch, on->note());
        if (on->track()) trackNumbers.insert(on->track()->number());
    }
    // MidiFile::measure() dereferences BOTH out-params unconditionally
    // (MidiFile.cpp:817-818) - passing nullptr crashes with an access
    // violation. Always hand it real sinks.
    int measureStart = 0;
    int measureEnd = 0;
    const int firstBar = file->measure(firstTick, &measureStart, &measureEnd);
    const int lastBar = file->measure(lastTick, &measureStart, &measureEnd);

    // The question goes to the model as it is: English, like every text an
    // AI reads (Phase 54, I18N-307); the prompts of the playability check are
    // English as well.
    QString where = (firstBar == lastBar)
        ? QStringLiteral("bar %1").arg(firstBar)
        : QStringLiteral("bars %1-%2").arg(firstBar).arg(lastBar);
    QString onWhat;
    if (trackNumbers.size() == 1) {
        const int n = *trackNumbers.constBegin();
        MidiTrack *t = file->track(n);
        const QString name = (t && !t->name().isEmpty()) ? t->name() : QString();
        onWhat = name.isEmpty() ? QStringLiteral(" on track %1").arg(n)
                                : QStringLiteral(" on track %1 (%2)").arg(n).arg(name);
    } else {
        onWhat = QStringLiteral(" across %1 tracks").arg(trackNumbers.size());
    }
    // Sent IMMEDIATELY as a neutral analysis request - one right-click, one
    // answer (per user feedback; the first iteration only prefilled the
    // input and read as "nothing happened"). The question deliberately asks
    // for observations, not edits: the selection travels along as serialized
    // events through the normal send path, and specific requests work best
    // as follow-ups once the context is in the conversation.
    // submitPrompt REFUSES while a request or an agent run is in flight - say
    // so instead of silently dropping the question (same reporting channel as
    // the "no provider" case above).
    const bool accepted = _midiPilotWidget->submitPrompt(
        QStringLiteral("About my selection of %1 note(s) in %2%3, range %4-%5: "
                       "what stands out, and is there anything worth improving?")
            .arg(notes.size())
            .arg(where)
            .arg(onWhat)
            .arg(MidiEventSerializer::noteName(loPitch))
            .arg(MidiEventSerializer::noteName(hiPitch)));
    if (!accepted) {
        statusBar()->showMessage(
            tr("MidiPilot is busy - try again when the current request "
               "finishes."), 8000);
    }
}

// Phase 46: compose the full workbench report - the dependency-free
// validator plus the dialog-side voice-limit / note-rate synthesis (Auto-Fit
// dry run with every removal pass off = the raw truth, and the analyzer's
// rate hotspots).
static FfxivPlayabilityReport buildPlayabilityReport(MidiFile *f,
                                                     FfxivPlayabilityDialog *dialog) {
    FfxivPlayabilityReport report =
        FfxivPlayabilityValidator::validate(f, dialog->selectedChecks());
    if (!report.ok || !dialog->voiceLoadEnabled()) {
        return report;
    }

    AutoFitOptions rawOpts;
    rawOpts.dryRun = true;
    rawOpts.ratePercent = 0;
    rawOpts.chordLimit = 0;
    rawOpts.desaturateRates = false;
    const AutoFitResult rawR = AutoFitVoiceLoadService::apply(f, rawOpts);
    if (rawR.ok && rawR.overflowRangeCount > 0) {
        FfxivPlayabilityIssue issue;
        issue.type = FfxivPlayabilityIssue::Type::VoiceCeiling;
        issue.track = -1;
        issue.events = rawR.victims; // what Auto-Fit would thin - clickable
        // VOICE-TICK-001: without a tick the double-click jump lands at 0;
        // aim at the earliest note Auto-Fit would thin.
        issue.tick = -1;
        for (MidiEvent *v : rawR.victims) {
            if (v && (issue.tick < 0 || v->midiTime() < issue.tick))
                issue.tick = v->midiTime();
        }
        if (issue.tick < 0) issue.tick = 0;
        // English for the AI prompt, translated in the dialog (I18N-308/309)
        issue.details = UiText::translate("MainWindow",
            "Raw peak %1/16 voices in %n overflow range(s) - more notes "
            "sound at once than the game mixes; Auto-Fit can thin them", nullptr, rawR.overflowRangeCount)
                .arg(rawR.peakBefore);
        report.issues.append(issue);
    }

    const FfxivVoiceAnalyzer::Result ar =
        FfxivVoiceAnalyzer::instance()->recomputeNow(f);
    if (ar.valid) {
        for (const auto &h : ar.rateHotspots) {
            FfxivPlayabilityIssue issue;
            issue.type = FfxivPlayabilityIssue::Type::NoteRate;
            issue.track = -1;
            issue.tick = h.startTick;
            issue.details = UiText::translate("MainWindow",
                "Channel %1: %2 notes/sec around tick %3 (cap %4) - the game "
                "drops notes above the rate; Auto-Fit's density thinning helps")
                    .arg(h.channel)
                    .arg(h.notesPerSecond, 'f', 1)
                    .arg(h.startTick)
                    .arg(int(FfxivVoiceAnalyzer::kNoteRateCeilingPerChannel));
            report.issues.append(issue);
        }
    }
    return report;
}

void MainWindow::checkFfxivPlayability() {
    if (!file) {
        return;
    }
    // Single instance, modeless (same pattern as Auto-Fit): the fix buttons
    // hand off to tools that need a usable editor - Auto-Fit itself opens a
    // modeless dialog a modal parent would freeze.
    if (_playabilityDialog) {
        _playabilityDialog->raise();
        _playabilityDialog->activateWindow();
        return;
    }
    MidiFile *checkedFile = file;
    FfxivPlayabilityDialog *dialog = new FfxivPlayabilityDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    _playabilityDialog = dialog;
    dialog->setMidiPilotAvailable(isMidiPilotUsable());

    auto rerun = [this, dialog, checkedFile]() {
        if (file != checkedFile) return;
        // ANALYZE-AVAIL-001: MidiPilot may have been configured (or its key
        // removed) since the dialog opened - re-evaluate on every re-check
        // so the analyze button doesn't stay stuck in its opening state.
        dialog->setMidiPilotAvailable(isMidiPilotUsable());
        dialog->refresh(buildPlayabilityReport(checkedFile, dialog));
    };

    connect(dialog, &FfxivPlayabilityDialog::runChecksRequested, this, rerun);

    // --- Focus mode state -------------------------------------------------
    // Double-click focus mode: show ONLY the affected track, so the finding is
    // not buried under seven other tracks' notes. FOCUS-UNDO-001: this uses
    // the _focusHidden overlay, not _hidden - the overlay is never part of an
    // undo snapshot, so Ctrl+Z while focused can neither bake the focus state
    // into history nor resurface it later.
    // FOCUS-REMOVED-001: the overlay is released through the REMEMBERED list
    // of dimmed track objects instead of walking track(0..numTracks-1) at
    // close time. A track REMOVED while focus was active has left the file,
    // but its MidiTrack object stays alive for undo (MidiFile::reloadState
    // restores the very same pointer) - the close-time walk missed exactly
    // that track, and it came back permanently invisible after Ctrl+Z. Held
    // as QPointer, so a track object that really is destroyed leaves a null
    // rather than a dangling pointer. Tracks ADDED mid-focus are never dimmed
    // in the first place (FOCUS-NEWTRACK-001).
    auto focusActive = std::make_shared<bool>(false);
    auto focusHiddenTracks = std::make_shared<QList<QPointer<MidiTrack>>>();
    auto clearFocus = [focusActive, focusHiddenTracks]() {
        for (const QPointer<MidiTrack> &t : *focusHiddenTracks) {
            if (t) t->setFocusHidden(false);
        }
        focusHiddenTracks->clear();
        *focusActive = false;
    };
    auto applyFocus = [checkedFile, focusActive, focusHiddenTracks,
                       clearFocus](int trackNumber) {
        clearFocus(); // re-aiming focus releases the previous set first
        for (int i = 0; i < checkedFile->numTracks(); ++i) {
            MidiTrack *t = checkedFile->track(i);
            if (!t || i == trackNumber) continue;
            t->setFocusHidden(true);
            focusHiddenTracks->append(t);
        }
        *focusActive = true;
    };

    // FOCUS-SELECT-001: a selection on a focus-hidden track is INVISIBLE
    // (EventTool::paintSelectedEvents skips hidden tracks) and Delete would
    // then remove notes the user cannot see. So a click on a finding outside
    // the focused track re-aims focus at what was just selected: one track ->
    // focus that track, several tracks (a group row, a file-level finding) ->
    // leave focus mode altogether. Nothing to do when focus is off.
    connect(dialog, &FfxivPlayabilityDialog::selectEventsRequested, this,
            [this, checkedFile, focusActive, clearFocus, applyFocus](
                const QList<MidiEvent *> &events) {
                if (*focusActive && file == checkedFile) {
                    QSet<int> selectedTracks;
                    bool anyDimmed = false;
                    for (MidiEvent *ev : events) {
                        MidiTrack *t = ev ? ev->track() : nullptr;
                        if (!t) continue;
                        selectedTracks.insert(t->number());
                        if (t->focusHidden()) anyDimmed = true;
                    }
                    if (anyDimmed) {
                        if (selectedTracks.size() == 1)
                            applyFocus(*selectedTracks.constBegin());
                        else
                            clearFocus();
                    }
                }
                Selection::instance()->setSelection(events);
                eventWidget()->reportSelectionChangedByTool();
                updateAll();
            });
    connect(dialog, &FfxivPlayabilityDialog::jumpToTickRequested, this,
            [this, checkedFile](int tick) {
                if (file != checkedFile) return;
                checkedFile->setCursorTick(tick);
                updateAll();
            });
    // Double-click: scroll the piano roll to the spot. timeMsChanged is the
    // playback-follow path - it moves the REAL scrollbars via scrollChanged,
    // so the bars never desync from the view (the ZOOM-ANCHOR-001 lesson);
    // ignoreLocked, because an explicit jump is the user's own navigation.
    // REVEAL-VERTICAL-001: the horizontal jump alone left an out-of-range note
    // off screen whenever its line sat outside the visible pitch band - which
    // is precisely the Range finding's own case. revealLine centres the line
    // (and no-ops when it is already visible); line < 0 = no vertical target.
    connect(dialog, &FfxivPlayabilityDialog::revealTickRequested, this,
            [this, checkedFile](int tick, int line) {
                if (file != checkedFile) return;
                if (MatrixWidget *mw = matrixWidget()) {
                    mw->timeMsChanged(checkedFile->msOfTick(tick), true);
                    if (line >= 0) mw->revealLine(line);
                }
            });
    // Double-click focus mode (state + helpers above).
    connect(dialog, &FfxivPlayabilityDialog::focusTrackRequested, this,
            [this, checkedFile, applyFocus](int trackNumber) {
                if (file != checkedFile) return;
                if (trackNumber < 0 || trackNumber >= checkedFile->numTracks())
                    return;
                applyFocus(trackNumber);
                updateAll();
            });
    // finished() fires SYNCHRONOUSLY inside close() - setActiveDocument
    // closes this dialog before any document teardown, so the tracks are
    // still alive here (destroyed() would arrive via deleteLater, too late).
    // Releasing through the remembered list leaves NO MidiTrack anywhere
    // carrying the overlay - a removed-but-undoable track included.
    connect(dialog, &QDialog::finished, this,
            [this, focusActive, clearFocus](int) {
                if (!*focusActive) return;
                clearFocus();
                updateAll();
            });
    // One-click collision repair (second QA: the button must DELETE, not
    // route through the Tools-menu mode dialog). Same bulk idiom as
    // deleteSelectedEvents: ONE channel snapshot per touched channel - not
    // one per event, which the undo-memory analysis showed costs ~1 MB per
    // note on dense channels.
    connect(dialog, &FfxivPlayabilityDialog::deleteEventsRequested, this,
            [this, checkedFile](const QList<MidiEvent *> &victims) {
                if (file != checkedFile || victims.isEmpty()) return;
                checkedFile->protocol()->startNewAction(UiText::translate("MainWindow", "Delete colliding notes"));
                // The removal the delete_ffxiv_collisions tool uses as well.
                ffxivRemoveNotes(checkedFile, victims);
                Selection::instance()->clearSelection();
                eventWidget()->reportSelectionChangedByTool();
                checkedFile->protocol()->endAction();
                updateAll();
                // endAction fires actionFinished -> the workbench re-checks
                // and the fixed findings disappear from the list.
            });
    // Contextual repairs that hand off to their own tools.
    connect(dialog, &FfxivPlayabilityDialog::fixRequested, this,
            [this, checkedFile](const QString &actionId) {
                if (file != checkedFile) return;
                if (actionId == QLatin1String("auto_fit_voice_load")) {
                    autoFitVoiceLoad();
                } else if (actionId == QLatin1String("fix_ffxiv_channels")) {
                    fixFFXIVChannels();
                } else if (_actionMap.contains(actionId)) {
                    _actionMap[actionId]->trigger();
                }
                // The repair's protocol action triggers the re-validate below.
            });
    // AI assessment: through the normal chat path; the reply is mirrored
    // back while the dialog is waiting for one (unrelated chat stays out).
    connect(dialog, &FfxivPlayabilityDialog::analyzeRequested, this,
            [this, dialog](const QString &prompt) {
                if (_midiPilotDock) {
                    _midiPilotDock->setVisible(true);
                    _midiPilotDock->raise();
#ifdef MIDIEDITOR_GENERATOR_ENABLED
                    if (_midiPilotTabs) _midiPilotTabs->setCurrentWidget(_midiPilotWidget);
#endif
                }
                // ANALYZE-LATCH-001: the dialog latches "waiting" BEFORE this
                // signal fires. If the send is refused (busy, agent running,
                // not configured) no reply will ever arrive - un-latch NOW,
                // or the button stays dead and the next unrelated chat reply
                // would be mis-shown as the analysis.
                const bool accepted =
                    _midiPilotWidget && _midiPilotWidget->submitPrompt(prompt);
                if (!accepted) {
                    dialog->showAnalysis(tr(
                        "MidiPilot could not take the request right now "
                        "(busy or not configured). Try again in a moment."));
                }
            });
    connect(_midiPilotWidget, &MidiPilotWidget::assistantReplied, dialog,
            [dialog](const QString &text) {
                if (dialog->awaitingAnalysis()) dialog->showAnalysis(text);
            });
    // Modeless: MCP/agent edits keep flowing while the dialog is open, and
    // the fix buttons mutate the file themselves. Re-validate after every
    // finished protocol action so the tree never holds freed note pointers -
    // and repairs show their effect immediately.
    connect(checkedFile->protocol(), &Protocol::actionFinished, dialog, rerun);

    rerun();
    dialog->show();
}

void MainWindow::openAutoFitDialog(int startTick, int endTick,
                                   const QList<MidiEvent *> &selectionScope) {
    if (!file) {
        return;
    }
    // Available in every mode: dense-passage thinning is useful for any MIDI
    // file - the dialog merely speaks FFXIV terms while the limiter is on.
    // Modeless: the editor stays usable (scroll/zoom/track panel) while the
    // dialog is open. Only one instance at a time; re-invoking raises it.
    if (_autoFitDialog) {
        _autoFitDialog->raise();
        _autoFitDialog->activateWindow();
        return;
    }
    AutoFitVoiceLoadDialog *dialog =
        new AutoFitVoiceLoadDialog(file, startTick, endTick, selectionScope, this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    _autoFitDialog = dialog;
    MidiFile *dialogFile = file;
    connect(dialog, &AutoFitVoiceLoadDialog::previewSelectionRequested, this,
            [this, dialogFile](const QList<MidiEvent *> &events) {
                Selection::instance()->setSelection(events);
                eventWidget()->reportSelectionChangedByTool();
                // Mirror the what-if into the voice lane: grey "before"
                // bars with the predicted curve on top, live while the
                // intensity slider is dragged. Only while the limiter is
                // on - otherwise the lane is hidden and the per-tick
                // recompute would be wasted on every slider move.
                if (_voiceLaneWidget && FfxivVoiceAnalyzer::instance()->isEnabled()) {
                    if (events.isEmpty()) {
                        _voiceLaneWidget->clearPreview();
                    } else {
                        const QSet<MidiEvent *> excluded(events.begin(), events.end());
                        _voiceLaneWidget->setPreviewSamples(
                            FfxivVoiceAnalyzer::resultExcluding(dialogFile, excluded)
                                .voiceSamples);
                    }
                }
                updateAll();
            });
    connect(dialog, &QDialog::finished, this, [this, dialog, dialogFile](int rc) {
        if (_voiceLaneWidget) {
            _voiceLaneWidget->clearPreview();
        }
        // The live preview keeps the victim set selected; after an apply
        // those pointers are dangling, after a cancel the highlight is just
        // noise - drop the selection in both cases. forFile, not instance():
        // when the close comes from a tab switch the active selection may
        // already belong to the NEW document.
        // EXCEPTION: "Select in editor" closes precisely IN ORDER to hand the
        // analysed notes over untouched, so the user can transform them with
        // any editor operation - keep that selection alive.
        if (!dialog->keepSelectionOnClose()) {
            Selection *dialogSel = Selection::forFile(dialogFile);
            if (dialogSel) {
                dialogSel->clearSelection();
            }
        }
        eventWidget()->reportSelectionChangedByTool();
        // AUTOFIT-ACTIONS-001: nothing here goes through the Protocol, so the
        // actionFinished -> checkEnableActionsForSelection chain never fires.
        // Without this call "Select in editor" hands over a live selection
        // while Transpose / Quantize / Copy / Delete / the move-to submenus
        // stay greyed out (and their shortcuts dead) - and after the clearing
        // branch they would stay ENABLED on an empty selection.
        checkEnableActionsForSelection();
        if (rc == QDialog::Accepted) {
            statusBar()->showMessage(dialog->resultSummary(), 5000);
        }
        updateAll();
    });
    // The constructor's initial dry run emitted previewSelectionRequested
    // before these connections existed; refresh again now that the wiring is
    // in place so the live preview (editor highlight + lane ghost) shows
    // right on open.
    dialog->refreshPreview();
    dialog->show();
}

// ---------------------------------------------------------------------------
// v2.0 #3: per-track context-menu operations (ported from the reference build,
// made multi-document- and meta-channel-safe). Each resolves the track's OWN
// document via track->file() and wraps its work in one Protocol action. Quantize
// and Move-to-Channel skip the meta channels (16-18) so tempo / time-signature /
// key events are never re-timed or re-channeled; the context menu additionally
// disables the destructive ops on the tempo/meta track.
// ---------------------------------------------------------------------------

void MainWindow::cloneTrack(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;

    f->protocol()->startNewAction(UiText::translate("MainWindow", "Clone Track"));

    f->addTrack();
    MidiTrack *newTrack = f->tracks()->last();
    newTrack->setName(TrackNames::copyOf(track->name())); // document content: English
    newTrack->assignChannel(track->assignedChannel());

    int originalIndex = f->tracks()->indexOf(track);
    if (originalIndex >= 0) {
        f->tracks()->removeOne(newTrack);
        f->tracks()->insert(originalIndex + 1, newTrack);
        for (int i = 0; i < f->tracks()->size(); ++i)
            f->tracks()->at(i)->setNumber(i);
    }

    // BULK-OP UNDO: one MidiChannel snapshot per touched channel, inner
    // inserts with toProtocol=false, committed once at the end - a per-note
    // insertNote(toProtocol=true) would deep-clone the growing channel map on
    // every call (the documented O(events x map) blowup; see
    // MidiFile::removeTrack). The snapshot also makes undo remove the copied
    // non-note events (they'd otherwise be orphaned in the map).
    for (int ch = 0; ch < 19; ++ch) {
        MidiChannel *channel = f->channel(ch);
        QMultiMap<int, MidiEvent *> *emap = channel->eventMap();
        // Collect BEFORE mutating (the inserts below grow this very map).
        QList<QPair<int, MidiEvent *>> sourceEvents;
        for (auto it = emap->begin(); it != emap->end(); ++it) {
            if (it.value()->track() == track)
                sourceEvents.append({it.key(), it.value()});
        }
        if (sourceEvents.isEmpty()) continue;

        ProtocolEntry *snapshot = channel->copy();
        for (const auto &pair : sourceEvents) {
            MidiEvent *ev = pair.second;
            // Skip the source's TRACKNAME meta event - setName() above
            // already created the clone's own name event; copying this one
            // would leave TWO TRACKNAME events on the clone (last one wins
            // on save/reload, renaming the clone back to the source name).
            if (ev == track->nameEvent()) continue;
            // The song-wide events (tempo, meter, key, markers) exist once
            // per song - cloning the first track doubled the whole tempo map
            // and every marker (track-order review TR-08).
            if (MidiFile::isSongWideEvent(ev)) continue;
            if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev)) {
                if (on->offEvent())
                    channel->insertNote(on->note(), on->midiTime(),
                                        on->offEvent()->midiTime(),
                                        on->velocity(), newTrack, false);
            } else if (!dynamic_cast<OffEvent *>(ev)) {
                ProtocolEntry *pe = ev->copy();
                MidiEvent *copy = dynamic_cast<MidiEvent *>(pe);
                if (copy) {
                    copy->setTrack(newTrack, false);
                    channel->insertEvent(copy, pair.first, false);
                }
            }
        }
        channel->protocol(snapshot, channel);
    }

    f->protocol()->endAction();
    updateAll();
}

void MainWindow::mergeTrack(MidiTrack *source, MidiTrack *destination) {
    MidiFile *f = source ? source->file() : nullptr;
    if (!f || !destination || source == destination) return;

    f->protocol()->startNewAction(UiText::translate("MainWindow", "Merge Track"));

    // Drop any selection on the source track before its events move / it is removed.
    for (MidiEvent *event : Selection::instance()->selectedEvents()) {
        if (event->track() == source)
            EventTool::deselectEvent(event);
    }
    Selection::instance()->setSelection(Selection::instance()->selectedEvents());

    for (int ch = 0; ch < 19; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = f->channel(ch)->eventMap();
        const QList<int> ticks = emap->uniqueKeys();
        for (int tick : ticks) {
            const QList<MidiEvent *> events = emap->values(tick);
            for (MidiEvent *ev : events) {
                if (ev->track() != source) continue;
                // Keep the source's TRACKNAME meta event on the source, so
                // removeTrack() below disposes of it - moving it would give
                // the destination TWO TRACKNAME events (last one wins on
                // save/reload, renaming the destination to the source name).
                if (ev == source->nameEvent()) continue;
                // Song-wide events (tempo, meter, key, markers) stay behind
                // too: removeTrack() hands them to the first track, which
                // keeps the tempo map in slot 0 when the first track is
                // merged away (track-order review TR-09).
                if (MidiFile::isSongWideEvent(ev)) continue;
                ev->setTrack(destination, true);
            }
        }
    }

    if (!f->removeTrack(source))
        QMessageBox::warning(this, tr("Merge Track"), tr("The selected track can't be removed."));

    f->protocol()->endAction();
    updateAll();
}

void MainWindow::moveTrackUp(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;

    f->protocol()->startNewAction(UiText::translate("MainWindow", "Move Track Up"));
    f->moveTrack(track, -1); // protocolled list reorder (undo restores order)
    f->protocol()->endAction();
    updateAll();
    // The track menus and the "Add new events to" track box list the tracks
    // by position; nothing else rebuilds them after a reorder, and the edit
    // track has to follow its track (track-order review TR-06).
    updateTrackMenu();
}

void MainWindow::moveTrackDown(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;

    f->protocol()->startNewAction(UiText::translate("MainWindow", "Move Track Down"));
    f->moveTrack(track, +1); // protocolled list reorder (undo restores order)
    f->protocol()->endAction();
    updateAll();
    updateTrackMenu(); // see moveTrackUp()
}

void MainWindow::quantizeTrack(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;
    QList<int> ticks = f->quantization(_quantizationGrid);
    f->protocol()->startNewAction(UiText::translate("MainWindow", "Quantize Track"),
                                  new QImage(":/run_environment/graphics/tool/quantize.png"));
    // Musical channels only (0-15): never re-time tempo / time-sig / key events.
    for (int ch = 0; ch < 16; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = f->channel(ch)->eventMap();
        const QList<MidiEvent *> events = emap->values();
        for (MidiEvent *e : events) {
            if (e->track() != track) continue;
            // Note ends are ONLY ever set through their OnEvent (grid-1
            // convention + zero-length fixup below); quantizing the OffEvent
            // itself would snap it back onto the grid line.
            if (dynamic_cast<OffEvent *>(e)) continue;
            e->setMidiTime(quantize(e->midiTime(), ticks));
            OnEvent *on = dynamic_cast<OnEvent *>(e);
            if (on && on->offEvent()) {
                MidiEvent *off = on->offEvent();
                off->setMidiTime(quantize(off->midiTime(), ticks) - 1);
                if (off->midiTime() <= on->midiTime()) {
                    int idx = ticks.indexOf(off->midiTime() + 1);
                    if ((idx >= 0) && (ticks.size() > idx + 1))
                        off->setMidiTime(ticks.at(idx + 1) - 1);
                }
            }
        }
    }
    f->protocol()->endAction();
    updateAll();
}

void MainWindow::transposeTrack(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;
    QList<NoteOnEvent *> events;
    for (int ch = 0; ch < 19; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = f->channel(ch)->eventMap();
        const QList<MidiEvent *> all = emap->values();
        for (MidiEvent *ev : all) {
            if (ev->track() != track) continue;
            if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev)) events.append(on);
        }
    }
    if (events.isEmpty()) return;
    // TransposeDialog opens its own Protocol action on accept.
    TransposeDialog *d = new TransposeDialog(events, f, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->setModal(true);
    d->show();
}

void MainWindow::transposeTrackOctaveUp(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;
    f->protocol()->startNewAction(UiText::translate("MainWindow", "Transpose Octave Up"),
                                  new QImage(":/run_environment/graphics/tool/transpose_up.png"));
    for (int ch = 0; ch < 19; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = f->channel(ch)->eventMap();
        const QList<MidiEvent *> all = emap->values();
        for (MidiEvent *ev : all) {
            if (ev->track() != track) continue;
            if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev)) {
                int n = on->note() + 12;
                if (n <= 127) on->setNote(n);
            }
        }
    }
    f->protocol()->endAction();
    updateAll();
}

void MainWindow::transposeTrackOctaveDown(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;
    f->protocol()->startNewAction(UiText::translate("MainWindow", "Transpose Octave Down"),
                                  new QImage(":/run_environment/graphics/tool/transpose_down.png"));
    for (int ch = 0; ch < 19; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = f->channel(ch)->eventMap();
        const QList<MidiEvent *> all = emap->values();
        for (MidiEvent *ev : all) {
            if (ev->track() != track) continue;
            if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev)) {
                int n = on->note() - 12;
                if (n >= 0) on->setNote(n);
            }
        }
    }
    f->protocol()->endAction();
    updateAll();
}

void MainWindow::selectTrackEvents(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;
    QList<MidiEvent *> events;
    // Musical channels only (0-15): never expose tempo / time-signature /
    // meta events to generic selection ops (matches selectAllFromTrack).
    for (int ch = 0; ch < 16; ++ch) {
        QMultiMap<int, MidiEvent *> *emap = f->channel(ch)->eventMap();
        const QList<MidiEvent *> all = emap->values();
        for (MidiEvent *ev : all) {
            if (ev->track() == track && !dynamic_cast<OffEvent *>(ev))
                events.append(ev);
        }
    }
    Selection::instance()->setSelection(events);
    updateAll();
}

void MainWindow::clearTrackEvents(MidiTrack *track) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f) return;
    f->protocol()->startNewAction(UiText::translate("MainWindow", "Clear Track Events"),
                                  new QImage(":/run_environment/graphics/tool/eraser.png"));
    // Musical channels only (0-15): the track's name event (ch 16) and the
    // tempo/time-signature maps (17/18) are never wiped by this op.
    // BULK-OP UNDO: one snapshot per touched channel + removeEvent(ev, false)
    // - removeEvent with toProtocol=true would deep-clone the whole channel
    // map per event (documented O(events x map) blowup).
    QSet<MidiEvent *> removed;
    for (int ch = 0; ch < 16; ++ch) {
        MidiChannel *channel = f->channel(ch);
        QMultiMap<int, MidiEvent *> *emap = channel->eventMap();
        QList<MidiEvent *> toRemove;
        const QList<MidiEvent *> all = emap->values();
        for (MidiEvent *ev : all) {
            if (ev->track() == track) toRemove.append(ev);
        }
        if (toRemove.isEmpty()) continue;
        ProtocolEntry *snapshot = channel->copy();
        for (MidiEvent *ev : toRemove) {
            channel->removeEvent(ev, false);
            removed.insert(ev);
        }
        channel->protocol(snapshot, channel);
    }
    // The unlinked events must leave the Selection inside this action: they
    // stay alive (the snapshot needs them) and any later selection edit
    // (drag, navigate, quantize - setMidiTime() inserts unconditionally)
    // would re-insert them, resurrecting the cleared track. Only the events
    // actually removed are dropped (ch 16-18 events of the track stay
    // selected), in ONE setSelection() so the bulk-op undo stays a handful of
    // items; forFile() because the caller may target a background document.
    if (!removed.isEmpty()) {
        Selection *selection = Selection::forFile(f);
        if (selection) {
            const QList<MidiEvent *> before = selection->selectedEvents();
            QList<MidiEvent *> kept;
            kept.reserve(before.size());
            for (MidiEvent *ev : before) {
                if (!removed.contains(ev)) kept.append(ev);
            }
            if (kept.size() != before.size()) {
                selection->setSelection(kept);
                if (Selection::_eventWidget && selection == Selection::instance()) {
                    Selection::_eventWidget->reportSelectionChangedByTool();
                }
            }
        }
    }
    f->protocol()->endAction();
    updateAll();
}

void MainWindow::moveTrackEventsToChannel(MidiTrack *track, int channel) {
    MidiFile *f = track ? track->file() : nullptr;
    if (!f || channel < 0 || channel >= 16) return;
    // Musical channels only (0-15): never re-channel meta events. The track's
    // program changes stay on their channels (see moveSelectedEventsToChannel).
    QList<MidiEvent *> events;
    for (int ch = 0; ch < 16; ++ch) {
        const QMultiMap<int, MidiEvent *> *emap = f->channel(ch)->eventMap();
        for (auto it = emap->cbegin(); it != emap->cend(); ++it) {
            if (it.value()->track() == track) events.append(it.value());
        }
    }
    int stayed = 0;
    const QList<MidiEvent *> movable = MidiFile::channelMoveCandidates(events, channel, &stayed);
    if (!movable.isEmpty()) {
        f->protocol()->startNewAction(UiText::translate("MainWindow", "Move Track Events to Channel"));
        f->moveEventsToChannel(movable, channel);
        f->protocol()->endAction();
    }
    if (stayed > 0) {
        statusBar()->showMessage(
            tr("%n program change(s) stayed on their channel - a channel keeps its instrument",
               "", stayed), 6000);
    }
    updateAll();
}

void MainWindow::transposeNSemitones() {
    if (!file) {
        return;
    }

    QList<NoteOnEvent *> events;
    foreach(MidiEvent* event, Selection::instance()->selectedEvents()) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(event);
        if (on) {
            events.append(on);
        }
    }

    if (events.isEmpty()) {
        return;
    }

    TransposeDialog *d = new TransposeDialog(events, file, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->setModal(true);
    d->show();
}

// --------------------------------------------------------------------------
// Phase 34 — Paste Special session state.
//
// When the user ticks "Don't ask again — use this for the rest of the
// session" inside PasteSpecialDialog we silence the modal for any further
// Ctrl+V / Edit → Paste / Edit → Paste Special invocations until the app
// restarts. The persistent default lives in QSettings ("Editing/pasteSpecialDefault")
// and is handled separately via the dialog's "Make this the new default" toggle.
// --------------------------------------------------------------------------
static bool s_pasteSpecialDontAskSession = false;
static PasteAssignment s_pasteSpecialSessionAssignment =
    PasteAssignment::PreserveSourceMapping;

void MainWindow::copy() {
    EventTool::copyAction();
}

void MainWindow::paste() {
#ifdef MIDIEDITOR_COLLAB_ENABLED
    // First-pass discriminator: if the clipboard text is a smart-paste
    // collab token, divert to the PR review flow. Anything that doesn't
    // start with the unique scheme prefix falls through to the existing
    // paste handler below — cross-instance event paste, etc.
    if (file && CollabService::instance()->isEnabled()) {
        QString cb = QApplication::clipboard()->text();
        // BUG-COLLAB-028: Discord wraps tokens in triple backticks (per
        // WebhookClient.cpp), and users frequently paste with trailing
        // newlines or surrounding spaces. looksLikeToken is strict
        // (text.startsWith), so without cleanup the most common Discord
        // copy-flow silently falls through to the regular paste path.
        cb = cb.trimmed();
        // Strip surrounding markdown code fences if present.
        if (cb.startsWith(QStringLiteral("```")) && cb.endsWith(QStringLiteral("```"))
            && cb.length() >= 6) {
            cb = cb.mid(3, cb.length() - 6).trimmed();
        }
        // Some clients use single backticks for inline code.
        else if (cb.startsWith(QLatin1Char('`')) && cb.endsWith(QLatin1Char('`'))
                 && cb.length() >= 2) {
            cb = cb.mid(1, cb.length() - 2).trimmed();
        }
        if (PrBundle::looksLikeToken(cb)) {
            QString error;
            PrBundle bundle = PrBundle::fromInlineToken(cb, &error);
            if (!bundle.isValid()) {
                // Decode failed (truncated payload, wrong base64, oversized
                // expansion, etc.). Don't swallow the user's paste — show a
                // brief warning and fall through to the regular paste path
                // so harmless near-tokens or accidental copies can't lock
                // out Ctrl+V on the matrix.
                QMessageBox::warning(this, tr("PR token"),
                    tr("Could not decode the smart-paste token.\n\n%1\n\nFalling back to a regular paste.").arg(error));
                // intentional fallthrough: do NOT return here
            } else {
                // Phase 9.5i transport-agnostic lookup: if the
                // bundle's sessionId belongs to a different local
                // file, offer to switch to it before reviewing.
                // Otherwise fall through to the existing flow where
                // PrReviewDialog shows the cross-session warning.
                QString currentSession = CollabService::instance()->sessionId();
                if (!bundle.sessionId.isEmpty()
                    && bundle.sessionId != currentSession) {
                    QString matchPath = CollabService::instance()
                                           ->findFileBySessionId(bundle.sessionId);
                    if (!matchPath.isEmpty()
                        && (!file || file->path() != matchPath)) {
                        auto answer = QMessageBox::question(this,
                            tr("Smart-paste token"),
                            tr("This PR was created against a different file "
                               "you have locally:\n\n%1\n\n"
                               "Switch to it and apply the PR there?")
                                .arg(matchPath),
                            QMessageBox::Yes | QMessageBox::No,
                            QMessageBox::Yes);
                        if (answer == QMessageBox::Yes) {
                            openFile(matchPath);
                            // Fall through with the now-active file.
                        }
                    }
                }
                // Plan §11.10n auto-init for the Ctrl+V token-paste
                // path — same rationale as the Import-PR menu and the
                // Live-Session entry points. The user is about to
                // merge a PR; any commit it produces should land in
                // this file's collaboration history.
                if (file && !CollabService::instance()->isCurrentFileInitialized()
                    && !file->path().isEmpty()
                    && QFile(file->path()).exists()) {
                    CollabService::instance()->initializeCurrentFile(
                        file, QStringLiteral("Auto-init for PR import")); // sidecar commit message: English
                }
                PrReviewDialog dlg(bundle, file, PrReviewDialog::Mode::PreApply, this);
                int result = dlg.exec();
                // After a successful merge the token is consumed — clear it
                // from the OS clipboard so subsequent Ctrl+V (e.g. an internal
                // event copy made between paste-and-paste) is not intercepted
                // again by the same stale token. We only clear when the
                // clipboard still holds the exact text we processed: if the
                // user copied something else in the meantime, we leave their
                // current clipboard alone.
                if (result == QDialog::Accepted) {
                    QClipboard *clipboard = QApplication::clipboard();
                    if (clipboard->text() == cb) {
                        clipboard->clear();
                    }
                }
                return;
            }
        }
    }
#endif

    // If the cross-instance clipboard has data, route Ctrl+V through the
    // Paste Special flow so the user picks a target mapping (or reuses
    // the silenced session/persistent default). The same dialog is also
    // shown when the local in-process clipboard contains a copy that
    // originated in a *different* MidiFile (e.g. user copied in file A,
    // opened file B in the same window, then pressed Ctrl+V) -- the
    // mapping question is just as relevant there as it is across
    // separate MidiEditor processes. Within the same file we keep the
    // legacy quick-paste behaviour so daily editing isn't interrupted.
    if (file && (EventTool::hasSharedClipboardData()
                 || EventTool::localCopyIsForeignTo(file))) {
        pasteSpecial();
        return;
    }
    EventTool::pasteAction();
}

void MainWindow::pasteSpecial() {
    if (!file) {
        return;
    }
    // Capture the intended paste target UP FRONT. The modal Paste Special dialog
    // below can hand keyboard focus back to a DIFFERENT pane when it closes (that
    // pane's focusInEvent re-activates its document), which would otherwise
    // redirect the paste to the wrong file. We re-assert this target right before
    // the actual paste runs. (Editor groups / Phase 28.)
    MidiFile *const targetFile = file;
    MatrixWidget *const targetView = _activeView;
    // Eligibility: either cross-process shared clipboard data, or a
    // local copy that originated in a different MidiFile in this same
    // process (Phase 36.x "copy in A, open B, paste" flow). When only
    // the latter applies we relax the cross-process guard inside
    // EventTool so the same buffer can be replayed through the dialog.
    const bool crossProcess = EventTool::hasSharedClipboardData();
    const bool localForeign = EventTool::localCopyIsForeignTo(file);
    if (!crossProcess && !localForeign) {
        QMessageBox::information(this, tr("Paste Special"),
                                 tr("No cross-instance clipboard data is available.\n"
                                    "Copy events in another MidiEditor window first."));
        return;
    }
    const bool allowSameProcess = !crossProcess && localForeign;

    // Build a summary purely from the clipboard metadata snapshot taken
    // when SharedClipboard last deserialized. The deserialize step runs
    // again inside EventTool::pasteFromSharedClipboardWithOptions(); we
    // intentionally peek the metadata here without consuming events.
    SharedClipboard *clipboard = SharedClipboard::instance();
    if (!clipboard->initialize()) {
        return;
    }
    // Trigger a metadata-only deserialize by doing a probe paste into a
    // throw-away list and then discarding it. We must keep this side
    // effect to a minimum: deserializeEvents() refreshes g_sourceTracks
    // and g_pasteSourceInfos.
    QList<MidiEvent *> probe;
    if (!clipboard->pasteEvents(file, probe, /*applyTempoConversion=*/false,
                                file->cursorTick())) {
        // PHASE36-002: deserializeEvents() can append events before
        // bailing on a sanity check (truncated buffer, bad nameLen,
        // etc.). Free them here so a malformed cross-process buffer
        // doesn't leak NoteOnEvents (which would also stay registered
        // in OffEvent::onEvents until process exit).
        qDeleteAll(probe);
        return;
    }
    PasteClipboardSummary summary;
    summary.totalEvents = probe.size();
    summary.sourceTracks = SharedClipboard::sourceTrackList();
    summary.sourceTrackCount = summary.sourceTracks.size();
    QSet<int> distinctChannels;
    int minTick = INT_MAX;
    int maxTick = INT_MIN;
    for (int i = 0; i < probe.size(); ++i) {
        const PasteSourceInfo info = SharedClipboard::getPasteSourceInfo(i);
        if (info.originalChannel >= 0) {
            distinctChannels.insert(info.originalChannel);
        }
        const int t = probe[i] ? probe[i]->midiTime() : -1;
        if (t >= 0) {
            minTick = qMin(minTick, t);
            maxTick = qMax(maxTick, t);
        }
    }
    summary.distinctChannels = distinctChannels.values();
    std::sort(summary.distinctChannels.begin(), summary.distinctChannels.end());
    if (minTick != INT_MAX && maxTick != INT_MIN) {
        const int spanTicks = qMax(0, maxTick - minTick);
        summary.approxDurationMs = file->msOfTick(spanTicks) - file->msOfTick(0);
        if (summary.approxDurationMs < 0) summary.approxDurationMs = 0;
    } else {
        summary.approxDurationMs = 0;
    }

    // Resolve default assignment from QSettings.
    const int storedDefault = _settings->value("Editing/pasteSpecialDefault", -1).toInt();
    PasteAssignment defaultAssignment = (storedDefault >= 0 && storedDefault <= 2)
        ? static_cast<PasteAssignment>(storedDefault)
        : PasteAssignment::PreserveSourceMapping;

    // Repeat-paste guard: count how many of these notes would land exactly on an
    // identical existing note in the target ("already pasted here"). Needs the probe
    // events, so compute it before discarding them. Use the assignment that will
    // ACTUALLY run if the dialog is suppressed (the session opt-out choice), not just
    // the persisted default - otherwise the channel mapping used for detection can
    // differ from the paste and a duplicate paste could slip through silently.
    const PasteAssignment effectiveAssignment =
        s_pasteSpecialDontAskSession ? s_pasteSpecialSessionAssignment : defaultAssignment;
    summary.duplicateNoteCount = EventTool::findDuplicatePasteNotes(
        file, probe, static_cast<int>(effectiveAssignment)).size();
    const bool hasDuplicates = summary.duplicateNoteCount > 0;

    // Discard the probe events so we don't leak memory before the real paste.
    qDeleteAll(probe);

    PasteAssignment chosen = defaultAssignment;
    bool skipDuplicates = false;
    // When duplicates are detected, ALWAYS show the dialog - even if the user opted
    // out for the session - so a repeated paste onto already-present notes is never
    // silent. Otherwise honour the session opt-out as before.
    if (s_pasteSpecialDontAskSession && !hasDuplicates) {
        // User opted out of the dialog earlier this session — reuse their
        // last choice silently. Persistent default still wins if the user
        // explicitly chose "Make this the new default" back then (it was
        // already written to QSettings at that point).
        chosen = s_pasteSpecialSessionAssignment;
    } else {
        PasteSpecialDialog dlg(summary, defaultAssignment, this);
        if (dlg.exec() != QDialog::Accepted) {
            return;
        }
        chosen = dlg.chosenAssignment();
        skipDuplicates = dlg.skipAlreadyPresent();

        if (dlg.makeThisTheNewDefault()) {
            _settings->setValue("Editing/pasteSpecialDefault",
                                static_cast<int>(chosen));
        }
        if (dlg.dontAskAgainThisSession()) {
            s_pasteSpecialDontAskSession = true;
            s_pasteSpecialSessionAssignment = chosen;
        }
    }

    // Re-assert the captured target: if the modal dialog flipped focus to the
    // other pane while it was open, restore the active document/tool target to the
    // file the user actually pasted into before EventTool reads currentFile().
    if (targetFile != file) {
        if (targetView) {
            _activeView = targetView;
            EditorTool::setMatrixWidget(targetView);
        }
        setActiveDocument(targetFile);
    }

    PasteSpecialOptions opts;
    opts.assignment = chosen;
    opts.applyTempoConversion = true;
    opts.targetCursorTick = targetFile->cursorTick();
    opts.skipDuplicates = skipDuplicates;
    EventTool::pasteFromSharedClipboardWithOptions(opts, allowSameProcess);

    // Reveal the pasted material so a cross-file paste is never "invisible": the
    // notes are inserted at the cursor (often tick 0) and at their own pitches,
    // which may sit outside the current scroll position. Scroll the active view to
    // the start + top pitch of the freshly-pasted (now-selected) events.
    const QList<MidiEvent *> pastedSel = Selection::instance()->selectedEvents();
    if (!pastedSel.isEmpty()) {
        int minTick = INT_MAX, minLine = INT_MAX;
        for (MidiEvent *e : pastedSel) {
            if (!e) continue;
            minTick = qMin(minTick, e->midiTime());
            if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(e)) {
                minLine = qMin(minLine, on->line());
            }
        }
        // Recalibrate the shared scrollbars to the focused pane FIRST. The paste may
        // have extended the timeline, and for a secondary-pane target the scrollbar
        // maximum is otherwise stale - so a setValue() below would clamp short and the
        // pasted notes would stay off-screen (the very thing the reveal prevents).
        refreshScrollbarsForFocus();
        if (minTick != INT_MAX && hori) {
            hori->setValue(qMax(0, targetFile->msOfTick(minTick) - 200));
        }
        if (minLine != INT_MAX && vert) {
            vert->setValue(qMax(0, minLine - 3));
        }
    }
}

void MainWindow::markEdited() {
    markEditedFor(file);
}

void MainWindow::markEditedFor(MidiFile *editedFile) {
    // Only the active document drives the window-modified marker; a background
    // document's edit still counts for the auto-save debounce below.
    if (editedFile == file) {
        setWindowModified(true);
    }

    // Re-arm the auto-save quiet period (saves after inactivity, not mid-edit).
    if (_autoSave) {
        _autoSave->noteEdit();
    }
}

QString MainWindow::autoSavePath() const {
    return autoSavePathFor(file);
}

bool MainWindow::hasFileOnDisk(MidiFile *f) {
    return f && !f->path().isEmpty() && QFile::exists(f->path());
}

QString MainWindow::untitledBackupId(MidiFile *f, bool create) const {
    // Kept on the document itself: it ends with the document, and a tab that
    // is renamed or moved to the other editor group keeps its backup.
    static const char *kIdProperty = "autoSaveBackupId";
    if (!f || !_untitledBackups) return QString();
    QString id = f->property(kIdProperty).toString();
    if (id.isEmpty() && create) {
        id = _untitledBackups->newId();
        f->setProperty(kIdProperty, id);
    }
    return id;
}

QString MainWindow::autoSavePathFor(MidiFile *f) const {
    if (!f) return QString();

    if (hasFileOnDisk(f)) {
        // Named file → sidecar: "MySong.mid" → "MySong.mid.autosave"
        return f->path() + ".autosave";
    }
    // No file of its own (untitled, or its file is gone): a backup file of
    // its own in the untitled backup folder, whether it is the active tab or
    // not. One shared file for all of them left every untitled tab but the
    // active one without a backup, and the active one replaced the others'.
    const QString id = untitledBackupId(f, true);
    return id.isEmpty() ? QString() : _untitledBackups->pathFor(id);
}

bool MainWindow::hasListeningVariant(MidiFile *f) const {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    return f && GeneratorService::instance()->hasTentativePreview(f);
#else
    Q_UNUSED(f);
    return false;
#endif
}

void MainWindow::takeBackListeningVariants(MidiFile *f) {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // A variant in a pick window is placed into the document so that it can be
    // heard in context - with real edits that mark the document unsaved. It
    // is not the user's choice yet: written to disk it would replace the bars
    // it stands in for. The service restores the saved state of a document
    // that only the variant had changed, so this comes BEFORE saved() is read.
    GeneratorService::instance()->takeBackPreviews(f);
#else
    Q_UNUSED(f);
#endif
}

bool MainWindow::writeAutoSaveBackup(MidiFile *f) {
    if (!f || f->saved()) return false;
    const QString backupPath = autoSavePathFor(f);
    if (backupPath.isEmpty()) return false;
    if (!f->save(backupPath, false, QHash<QString, int>(), /*markSaved=*/false)) {
        return false;
    }
    // CRITICAL: backup save must NOT mark the file as saved. Only when save()
    // changed it: setSaved(false) counts as an edit for a variant placed for
    // listening, and a backup is none.
    if (f->saved()) f->setSaved(false);
    // WHY: no Protocol::addEmptyAction() marker here - it pushed a step
    // with zero items onto the undo stack, so the first Ctrl+Z after an
    // auto-save silently did nothing. The status bar already reports it.
    if (!hasFileOnDisk(f) && _untitledBackups) {
        // The tab title goes into the index: recovery names the document and
        // gives its tab the same title ("Song: ...", a recording's name).
        _untitledBackups->noteWritten(untitledBackupId(f, false), documentShownTitle(f));
    }
    _backupOwed.remove(f);
    return true;
}

void MainWindow::performAutoSave() {
    // Back up EVERY unsaved open document, not just the active one - a
    // background document being edited by a running agent (or left dirty
    // before a tab switch) must be protected too.
    bool savedAny = false;
    bool putOff = false;
    bool tookBack = false;
    auto backupDoc = [this, &savedAny, &putOff, &tookBack](MidiFile *f) {
        if (!f) return;
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        // Nothing but the variant changed the document: there is nothing to
        // back up, and taking the variant out under the listener is not needed.
        if (GeneratorService::instance()->tentativePreviewIsOnlyChange(f)) {
            _backupOwed.remove(f);
            return;
        }
#endif
        bool tookOut = false;
        if (hasListeningVariant(f)) {
            // A variant that is only placed for listening must not get into
            // the backup: after a crash it would come back as ordinary notes
            // in place of the bars it stands in for. Taking it out under
            // someone who listens is not wanted either, so the backup is put
            // off ONCE - it is written the moment the variant is out again
            // (the tentativePreviewChanged connection).
            if (!_backupOwed.contains(f)) {
                _backupOwed.insert(f);
                putOff = true;
                return;
            }
            // Still there a whole period later: a pick has no time limit, and
            // the unsaved work behind the variant must not stay without a
            // backup for as long as its window is left open. The variant goes
            // out, the pick stays open and it can be placed again. (Removed
            // from the set first: the take-back reports itself, and that
            // report must not write the same backup a second time.)
            _backupOwed.remove(f);
            takeBackListeningVariants(f);
            tookOut = true;
        }
        if (writeAutoSaveBackup(f)) {
            savedAny = true;
            if (tookOut) tookBack = true;
        }
    };

    if (_documentManager) {
        for (int i = 0; i < _documentManager->count(); ++i) {
            Document *doc = _documentManager->at(i);
            if (doc) backupDoc(doc->file());
        }
    }
    if (_group1Docs) {
        for (int i = 0; i < _group1Docs->count(); ++i) {
            Document *doc = _group1Docs->at(i);
            if (doc) backupDoc(doc->file());
        }
    }
    if (!_documentManager && !_group1Docs) {
        backupDoc(file); // no document managers (shouldn't happen): active only
    }

    // A backup that was put off is due again after one more period, should
    // the variant still be in the document then.
    if (putOff && _autoSave) {
        _autoSave->noteEdit();
    }

    if (tookBack) {
        statusBar()->showMessage(tr("Auto-saved - the variant that was placed for listening was taken out "
                                    "for the backup; select it again in the pick window to hear it"), 10000);
    } else if (savedAny) {
        statusBar()->showMessage(tr("Auto-saved"), 3000);
    }
}

void MainWindow::checkpointAutoSave(MidiFile *f) {
    if (!f || _shuttingDown || !AutoSaveScheduler::enabledIn(_settings) || !isDocumentOpen(f)) {
        return;
    }
    // Not from here: the caller is a job in the middle of its work, and the
    // regular backup deals with a variant that is only placed for listening.
    if (hasListeningVariant(f)) {
        return;
    }
    writeAutoSaveBackup(f);
}

void MainWindow::discardAutoSaveBackup(MidiFile *f) {
    if (!f) return;
    _backupOwed.remove(f);
    // The sidecar belongs to the FILE: a second tab on the same file (still
    // open) writes the same one and keeps it.
    if (!f->path().isEmpty() && !isOpenDocumentPath(f->path())) {
        QFile::remove(f->path() + ".autosave");
    }
    if (_untitledBackups) {
        _untitledBackups->remove(untitledBackupId(f, false));
    }
}

void MainWindow::cleanupAutoSave() {
    if (_autoSave) {
        _autoSave->stop();
    }
    _backupOwed.clear();

    // Every open document was save-prompted - saved, or discarded on purpose:
    // none of their backups may be offered for recovery later. All of them,
    // not only the active tab's.
    auto removeSidecar = [](MidiFile *f) {
        if (f && !f->path().isEmpty()) {
            QFile::remove(f->path() + ".autosave");
        }
    };
    for (DocumentManager *m : {_documentManager, _group1Docs}) {
        for (int i = 0; m && i < m->count(); ++i) {
            Document *doc = m->at(i);
            if (doc) removeSidecar(doc->file());
        }
    }
    removeSidecar(file);

    // ... and this editor's backups of the documents without a file.
    if (_untitledBackups) {
        _untitledBackups->removeAll();
    }
}

void MainWindow::cleanupAutoSaveFor(MidiFile *f, const QString &pathBeforeSave) {
    // WHY: several open documents share the auto-save timer, so saving ONE
    // document must only drop that document's backups (the sidecar of its
    // pre-save path and its own backup as a document without a file) and
    // must keep the timer armed while another document is still dirty.
    if (!f) return;

    if (!pathBeforeSave.isEmpty()) {
        QFile::remove(pathBeforeSave + ".autosave");
    }
    // Its own backup file, whichever tab is active - a save of a background
    // tab (the AI's save_document) removes that tab's backup and no other.
    if (_untitledBackups) {
        _untitledBackups->remove(untitledBackupId(f, false));
    }
    _backupOwed.remove(f);
    // A stale sidecar next to the freshly written target would offer a bogus
    // recovery on the next open (this is what the old cleanup removed).
    if (!f->path().isEmpty() && f->path() != pathBeforeSave) {
        QFile::remove(f->path() + ".autosave");
    }
    // A sidecar belongs to the FILE (see discardAutoSaveBackup): a second tab
    // on one of these paths with unsaved changes of its own just lost its
    // backup with it - written again for it at once.
    for (DocumentManager *m : {_documentManager, _group1Docs}) {
        for (int i = 0; m && i < m->count(); ++i) {
            Document *d = m->at(i);
            MidiFile *other = d ? d->file() : nullptr;
            if (!other || other == f || other->saved() || other->path().isEmpty()) continue;
            if (AiFileNaming::samePath(other->path(), pathBeforeSave)
                || AiFileNaming::samePath(other->path(), f->path())) {
                checkpointAutoSave(other);
            }
        }
    }

    if (!_autoSave) return;
    auto anyDirty = [](DocumentManager *m) {
        if (!m) return false;
        for (int i = 0; i < m->count(); ++i) {
            Document *d = m->at(i);
            if (d && d->file() && !d->file()->saved()) return true;
        }
        return false;
    };
    if (!anyDirty(_documentManager) && !anyDirty(_group1Docs)) {
        _autoSave->stop();
    }
}

bool MainWindow::checkAutoSaveRecovery() {
    // The backups of documents without a file that no running editor owns:
    // what a crash left behind. A second editor that is open keeps its own.
    if (!_untitledBackups) return false;
    const QList<UntitledBackupStore::Backup> backups = _untitledBackups->claimOrphans();
    if (backups.isEmpty()) return false;

    // Titles are concatenated, never .arg()-substituted (they are input).
    const int kShown = 12;
    QStringList lines;
    for (int i = 0; i < backups.size() && i < kShown; ++i) {
        const UntitledBackupStore::Backup &b = backups.at(i);
        lines << QStringLiteral("  ") + documentTitleDisplay(b.title)
                     + QStringLiteral("  (")
                     + QLocale().toString(b.written, QLocale::ShortFormat) + QLatin1Char(')');
    }
    if (backups.size() > kShown) {
        lines << QStringLiteral("  ") + tr("... and %n more", nullptr, int(backups.size()) - kShown);
    }
    const QString question =
        tr("Auto-saved backups of %n document(s) that had not been saved to a file were found:",
           nullptr, int(backups.size()))
        + QStringLiteral("\n\n") + lines.join(QLatin1Char('\n')) + QStringLiteral("\n\n")
        + tr("Recover them? Each one opens in a tab of its own. \"No\" deletes the backups.");
    const auto result = QMessageBox::question(this, tr("Auto-Save Recovery"), question,
                                              QMessageBox::Yes | QMessageBox::No);

    if (result != QMessageBox::Yes) {
        // Declined - delete the backups
        for (const UntitledBackupStore::Backup &b : backups) {
            _untitledBackups->removeOrphan(b);
        }
        return false;
    }

    int recovered = 0;
    int unreadable = 0;
    for (const UntitledBackupStore::Backup &b : backups) {
        bool ok = true;
        MidiFile *mf = new MidiFile(b.path, &ok);
        if (!ok) {
            // A failed load is freed with what it read so far: a plain delete
            // leaves its events (and the protocol) behind. The backup cannot be
            // read and would be offered at every start: it goes. (Backups are
            // written whole or not at all, so this is a damaged file, not one
            // cut off by the crash.)
            MidiFile::destroyDetached(mf);
            _untitledBackups->removeOrphan(b);
            ++unreadable;
            continue;
        }
        stop();
        mf->setPath(QString());   // Clear path - this is an untitled recovered doc
        mf->setSaved(false);
        openInNewTab(mf, b.title); // its own tab, next to whatever is open
        ++recovered;
        // The recovered document is unsaved work once more. Its backup is
        // written anew - as this editor's - BEFORE the old one goes, so that a
        // second crash before the next edit does not lose it. Should that
        // write fail, the old backup stays and is offered again.
        const bool autoSaveOn = AutoSaveScheduler::enabledIn(_settings);
        if (!autoSaveOn || writeAutoSaveBackup(mf)) {
            _untitledBackups->removeOrphan(b);
        }
        markEditedFor(mf);
    }

    if (unreadable > 0) {
        // The prompt listed them all: say why fewer tabs opened.
        QMessageBox::warning(this, tr("Auto-Save Recovery"),
                             tr("%n backup(s) could not be read and were deleted.", nullptr, unreadable));
    }
    if (recovered > 0) {
        statusBar()->showMessage(tr("Recovered %n document(s) from auto-save backups", nullptr, recovered),
                                 8000);
    }
    return recovered > 0; // documents are open; loadInitFile must not add a blank one
}

void MainWindow::colorsByChannel() {
    mw_matrixWidget->setColorsByChannel();
    _colorsByChannel->setChecked(true);
    _colorsByTracks->setChecked(false);
    mw_matrixWidget->registerRelayout();
    refreshMatrixView();
    refreshMiscView();
    // Phase 28: colouring is a global view preference - keep the secondary
    // editor group in sync (otherwise it only changed the primary pane).
    if (_compareMatrixWidget) {
        _compareMatrixWidget->setColorsByChannel();
        _compareMatrixWidget->registerRelayout();
        _compareMatrixWidget->update();
    }
}

void MainWindow::colorsByTrack() {
    mw_matrixWidget->setColorsByTracks();
    _colorsByChannel->setChecked(false);
    _colorsByTracks->setChecked(true);
    mw_matrixWidget->registerRelayout();
    refreshMatrixView();
    refreshMiscView();
    // Phase 28: keep the secondary editor group in sync (see colorsByChannel).
    if (_compareMatrixWidget) {
        _compareMatrixWidget->setColorsByTracks();
        _compareMatrixWidget->registerRelayout();
        _compareMatrixWidget->update();
    }
}

void MainWindow::editChannel(int i, bool assign) {
    NewNoteTool::setEditChannel(i);

    // assign channel to track
    if (assign && file && file->track(NewNoteTool::editTrack())) {
        file->track(NewNoteTool::editTrack())->assignChannel(i);
    }

    MidiOutput::setStandardChannel(i);

    if (file && file->channel(i)) {
        int prog = file->channel(i)->progAtTick(file->cursorTick());
        MidiOutput::sendProgram(i, prog);
    }

    updateChannelMenu();
}

void MainWindow::editTrack(int i, bool assign) {
    NewNoteTool::setEditTrack(i);

    // assign channel to track
    if (assign && file && file->track(i)) {
        file->track(i)->assignChannel(NewNoteTool::editChannel());
    }
    updateTrackMenu();
}

void MainWindow::editTrackAndChannel(MidiTrack *track) {
    editTrack(track->number(), false);
    if (track->assignedChannel() > -1) {
        editChannel(track->assignedChannel(), false);
    }
}

void MainWindow::setInstrumentForChannel(int i) {
    InstrumentChooser *d = new InstrumentChooser(file, i, this);
    d->setModal(true);
    d->exec();

    if (i == NewNoteTool::editChannel()) {
        editChannel(i);
    }
    updateChannelMenu();
}

void MainWindow::instrumentChannel(QAction *action) {
    if (file) {
        setInstrumentForChannel(action->data().toInt());
    }
}

void MainWindow::spreadSelection() {
    if (!file) {
        return;
    }

    bool ok;
    float numMs = float(QInputDialog::getDouble(this, tr("Set spread-time"), tr("Spread time [ms]"), 10, 5, 500, 2, &ok));

    if (!ok) {
        // WHY: Cancel/Escape used to fall through and spread by 1 ms anyway.
        return;
    }

    QMultiMap<int, int> spreadChannel[19];

    foreach(MidiEvent* event, Selection::instance()->selectedEvents()) {
        if (!spreadChannel[event->channel()].values(event->line()).contains(event->midiTime())) {
            spreadChannel[event->channel()].insert(event->line(), event->midiTime());
        }
    }

    file->protocol()->startNewAction(UiText::translate("MainWindow", "Spread events"));
    int numSpreads = 0;
    for (int i = 0; i < 19; i++) {
        MidiChannel *channel = file->channel(i);

        QList<int> seenBefore;

        foreach(int line, spreadChannel[i].keys()) {
            if (seenBefore.contains(line)) {
                continue;
            }

            seenBefore.append(line);

            foreach(int position, spreadChannel[i].values(line)) {
                QList<MidiEvent *> eventsWithAllLines = channel->eventMap()->values(position);

                QList<MidiEvent *> events;
                foreach(MidiEvent* event, eventsWithAllLines) {
                    if (event->line() == line) {
                        events.append(event);
                    }
                }

                //spread events for the channel at the given position
                int num = events.count();
                if (num > 1) {
                    float timeToInsert = file->msOfTick(position) + numMs * num / 2;

                    for (int y = 0; y < num; y++) {
                        MidiEvent *toMove = events.at(y);

                        toMove->setMidiTime(file->tick(timeToInsert), true);
                        numSpreads++;

                        timeToInsert -= numMs;
                    }
                }
            }
        }
    }
    file->protocol()->endAction();

    QMessageBox::information(this, tr("Spreading done"), tr("Spread %n event(s)", nullptr, numSpreads));
}

void MainWindow::manual() {
    // Help > Manual opens the published site. While a release is being
    // prepared the local manual/ folder is ahead of it, so reviewing the
    // pages through the app was impossible without editing this URL. The
    // MIDIEDITOR_MANUAL_URL environment variable overrides the target for
    // exactly that case (e.g. http://127.0.0.1:8765/docs-index.html served
    // from manual/); unset it and the app points at the live site again.
    // Dev-only knob: not a setting, not persisted, not documented in the
    // manual itself.
    QString url = QStringLiteral("https://happytunesai.github.io/MidiEditor_AI/");
    const QByteArray override = qgetenv("MIDIEDITOR_MANUAL_URL");
    if (!override.trimmed().isEmpty()) {
        url = QString::fromUtf8(override.trimmed());
    }
    QDesktopServices::openUrl(QUrl(url, QUrl::TolerantMode));
}

void MainWindow::changeMiscMode(int mode) {
    // Use the container widget for UI operations (handles both OpenGL and software)
    if (OpenGLMiscWidget *openglMisc = qobject_cast<OpenGLMiscWidget*>(_miscWidgetContainer)) {
        openglMisc->setMode(mode);
    } else if (MiscWidget *miscWidget = qobject_cast<MiscWidget*>(_miscWidgetContainer)) {
        miscWidget->setMode(mode);
    }
    if (_compareMisc) {
        _compareMisc->setMode(mode); // keep the secondary lane on the same mode
    }
    if (mode == VelocityEditor || mode == TempoEditor) {
        _miscChannel->setEnabled(false);
    } else {
        _miscChannel->setEnabled(true);
    }
    if (mode == ControllEditor || mode == KeyPressureEditor) {
        _miscController->setEnabled(true);
        _miscController->clear();

        if (mode == ControllEditor) {
            for (int i = 0; i < 128; i++) {
                QString name = MidiFile::controlChangeName(i);
                if (MidiFile::controlChangeNameEnglish(i) == QLatin1String("undefined")) {
                    _miscController->addItem(QString::number(i) + ": ");
                } else {
                    _miscController->addItem(QString::number(i) + ": " + name);
                }
            }
        } else {
            for (int i = 0; i < 128; i++) {
                _miscController->addItem(tr("Note: %1").arg(i));
            }
        }

        _miscController->view()->setMinimumWidth(_miscController->minimumSizeHint().width());
    } else {
        _miscController->setEnabled(false);
    }
}

void MainWindow::selectModeChanged(QAction *action) {
    // Use the container widget for UI operations (handles both OpenGL and software)
    int mode = -1;
    if (action == setSingleMode) mode = SINGLE_MODE;
    if (action == setLineMode) mode = LINE_MODE;
    if (action == setFreehandMode) mode = MOUSE_MODE;
    if (mode < 0) return;

    if (OpenGLMiscWidget *openglMisc = qobject_cast<OpenGLMiscWidget*>(_miscWidgetContainer)) {
        openglMisc->setEditMode(mode);
    } else if (MiscWidget *miscWidget = qobject_cast<MiscWidget*>(_miscWidgetContainer)) {
        miscWidget->setEditMode(mode);
    }
    // The split view's secondary velocity lane edits the compare document
    // with the SAME toolbar mode - without this it stays stuck in the
    // constructor default (single mode) while the toolbar shows Line/Freehand.
    if (_compareMisc) {
        _compareMisc->setEditMode(mode);
    }
}

QWidget *MainWindow::setupActions(QWidget *parent) {
    // Menubar
    QMenu *fileMB = menuBar()->addMenu(tr("File"));
    QMenu *editMB = menuBar()->addMenu(tr("Edit"));
    QMenu *toolsMB = menuBar()->addMenu(tr("Tools"));
    QMenu *viewMB = menuBar()->addMenu(tr("View"));
    QMenu *playbackMB = menuBar()->addMenu(tr("Playback"));
    QMenu *midiMB = menuBar()->addMenu(tr("Midi"));
    QMenu *helpMB = menuBar()->addMenu(tr("Help"));

#ifdef MIDIEDITOR_COLLAB_ENABLED
    // Phase 9.9c §15.2: stash pointers so the applyShowModeLock lambda
    // (defined earlier in the constructor) can disable them when the
    // local peer is a Show-mode viewer. Edit / Tools / Midi all contain
    // MIDI-mutating actions; File stays enabled (Save, Collab submenu),
    // View / Playback / Help are read-only.
    _editMenuForShowLock  = editMB;
    _toolsMenuForShowLock = toolsMB;
    _midiMenuForShowLock  = midiMB;
#endif

    // File
    QAction *newAction = new QAction(tr("New"), this);
    newAction->setShortcut(QKeySequence::New);
    _defaultShortcuts["new"] = QList<QKeySequence>() << newAction->shortcut();
    Appearance::setActionIcon(newAction, ":/run_environment/graphics/tool/new.png");
    connect(newAction, SIGNAL(triggered()), this, SLOT(newFile()));
    fileMB->addAction(newAction);
    _actionMap["new"] = newAction;

    QAction *loadAction = new QAction(tr("Open..."), this);
    loadAction->setShortcut(QKeySequence::Open);
    _defaultShortcuts["open"] = QList<QKeySequence>() << loadAction->shortcut();
    Appearance::setActionIcon(loadAction, ":/run_environment/graphics/tool/load.png");
    connect(loadAction, SIGNAL(triggered()), this, SLOT(load()));
    fileMB->addAction(loadAction);
    _actionMap["open"] = loadAction;

    _recentPathsMenu = new QMenu(tr("Open recent..."), this);
    _recentPathsMenu->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/noicon.png"));
    fileMB->addMenu(_recentPathsMenu);
    connect(_recentPathsMenu, SIGNAL(triggered(QAction*)), this, SLOT(openRecent(QAction*)));

    updateRecentPathsList();

    fileMB->addSeparator();

    QAction *saveAction = new QAction(tr("Save"), this);
    saveAction->setShortcut(QKeySequence::Save);
    _defaultShortcuts["save"] = QList<QKeySequence>() << saveAction->shortcut();
    Appearance::setActionIcon(saveAction, ":/run_environment/graphics/tool/save.png");
    connect(saveAction, SIGNAL(triggered()), this, SLOT(save()));
    fileMB->addAction(saveAction);
    _actionMap["save"] = saveAction;

    QAction *saveAsAction = new QAction(tr("Save as..."), this);
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    _defaultShortcuts["save_as"] = QList<QKeySequence>() << saveAsAction->shortcut();
    Appearance::setActionIcon(saveAsAction, ":/run_environment/graphics/tool/saveas.png");
    connect(saveAsAction, SIGNAL(triggered()), this, SLOT(saveas()));
    fileMB->addAction(saveAsAction);
    _actionMap["save_as"] = saveAsAction;

#ifdef FLUIDSYNTH_SUPPORT
    fileMB->addSeparator();
    _exportAudioAction = new QAction(tr("Export Audio..."), this);
    // Ctrl+Shift+E is taken by "Split channels to tracks" (createMenubar, Tools);
    // use Ctrl+Shift+X ("eXport") so the two no longer clash as an ambiguous shortcut.
    // a key, not a text: never through a translation
    _exportAudioAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_X));
    _defaultShortcuts["export_audio"] = QList<QKeySequence>() << _exportAudioAction->shortcut();
    Appearance::setActionIcon(_exportAudioAction, ":/run_environment/graphics/tool/noicon.png");
    connect(_exportAudioAction, &QAction::triggered, this, &MainWindow::exportAudio);
    fileMB->addAction(_exportAudioAction);
    _actionMap["export_audio"] = _exportAudioAction;
    _exportAudioAction->setEnabled(false);
#else
    fileMB->addSeparator();
#endif

    // Notation export (no FluidSynth dependency): write the current file as
    // MusicXML, openable in MuseScore / Finale / Sibelius / Dorico.
    _exportMusicXmlAction = new QAction(tr("Export MusicXML..."), this);
    Appearance::setActionIcon(_exportMusicXmlAction, ":/run_environment/graphics/tool/noicon.png");
    connect(_exportMusicXmlAction, &QAction::triggered, this, &MainWindow::exportMusicXml);
    fileMB->addAction(_exportMusicXmlAction);
    _actionMap["export_musicxml"] = _exportMusicXmlAction;
    _exportMusicXmlAction->setEnabled(false);

#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // Audio transcription: a recording to MIDI.
    fileMB->addSeparator();
    QAction *transcribeAction = new QAction(tr("Transcribe Audio..."), this);
    transcribeAction->setStatusTip(tr("Turn a recording (wav, mp3, ...) into MIDI on this PC"));
    Appearance::setActionIcon(transcribeAction, ":/run_environment/graphics/tool/noicon.png");
    connect(transcribeAction, &QAction::triggered, this, [this]() { showTranscribe(); });
    if (!NativeRuntime::built()) {
        // the transcription model runs inside the editor: a build without its runtime cannot
        transcribeAction->setEnabled(false);
        transcribeAction->setStatusTip(tr("This build of the editor cannot run models on this PC, so it cannot "
                                          "transcribe recordings"));
    }
    fileMB->addAction(transcribeAction);
    // a shortcut and a toolbar button can be given to it like to its neighbours
    _actionMap["transcribe_audio"] = transcribeAction;
#endif

#ifdef MIDIEDITOR_COLLAB_ENABLED
    fileMB->addSeparator();
    QMenu *collabMenu = fileMB->addMenu(tr("Collaboration"));
    // Plan §11.10n: explicit "Initialize for this file…" action removed.
    // The master toggle in Settings is the user's opt-in; per-file
    // initialization is now done transparently the moment the file is
    // first used in a collab context (host/join session, Create PR).
    // Programmatic API stays in `CollabService::initializeCurrentFile`
    // for tests + the auto-init call sites below.

    QAction *collabCreatePrAction = new QAction(tr("Create PR..."), this);
    collabCreatePrAction->setStatusTip(tr("Create a shareable PR from the current file's latest commit — copy as token or save as bundle file."));
    collabMenu->addAction(collabCreatePrAction);
    connect(collabCreatePrAction, &QAction::triggered, this, [this]() {
        CollabService *svc = CollabService::instance();
        if (!svc->isEnabled()) return;
        // Auto-init on demand — clicking Create PR is itself the
        // explicit consent. Same rule as the live-session paths.
        if (!svc->isCurrentFileInitialized()) {
            if (!file || file->path().isEmpty() || !QFile(file->path()).exists()) {
                QMessageBox::information(this, tr("Save first"),
                    tr("Save the file first — collaboration history is stored in a sidecar next to the .mid on disk."));
                return;
            }
            if (!svc->initializeCurrentFile(file, QStringLiteral("Auto-init for PR"))) {
                QMessageBox::warning(this, tr("Could not initialize collaboration"),
                    tr("Could not write the collaboration sidecar. Check directory "
                       "permissions for the folder containing the MIDI file."));
                return;
            }
        }
        PrCreateDialog dlg(this);
        dlg.exec();
    });

    QAction *collabCompactAction = new QAction(tr("Compact history..."), this);
    collabCompactAction->setStatusTip(tr("Strip diff data from older commits to shrink the sidecar. Authors, messages, and the hash chain are preserved."));
    collabMenu->addAction(collabCompactAction);
    connect(collabCompactAction, &QAction::triggered, this, [this]() {
        CollabService *svc = CollabService::instance();
        if (!svc->isEnabled() || !svc->isCurrentFileInitialized()) return;
        const int kKeepLast = 50;
        QMessageBox::StandardButton reply = QMessageBox::question(this,
            tr("Compact collaboration history?"),
            tr("This strips diff data (hunks) from commits older than the last %1.\n\n"
               "Author, message, and hash chain are preserved — only the bulky "
               "before/after event arrays are dropped. This is one-way: removed "
               "hunks cannot be restored.\n\n"
               "Continue?").arg(kKeepLast),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (reply != QMessageBox::Yes) return;
        int n = svc->compactHistory(kKeepLast);
        QMessageBox::information(this, tr("Compact history"),
            n == 0 ? tr("No older commits had hunk data — nothing to compact.")
                   : tr("Stripped hunk data from %n commit(s).", nullptr, n));
    });

    QAction *collabImportPrAction = new QAction(tr("Import PR..."), this);
    collabImportPrAction->setStatusTip(tr("Import a PR bundle file (.midiedit-pr.json) and review its hunks before merging."));
    collabMenu->addAction(collabImportPrAction);
    connect(collabImportPrAction, &QAction::triggered, this, [this]() {
        CollabService *svc = CollabService::instance();
        if (!svc->isEnabled() || !file) return;
        QString path = QFileDialog::getOpenFileName(this,
            tr("Import PR bundle"),
            QString(),
            tr("MidiEditor PR bundle (*.midiedit-pr.json);;All files (*.*)"));
        if (path.isEmpty()) return;
        QString error;
        PrBundle bundle = PrBundle::fromBundleFile(path, &error);
        if (!bundle.isValid()) {
            QMessageBox::warning(this, tr("Import failed"),
                tr("Could not load the PR bundle.\n\n%1").arg(error));
            return;
        }
        // Plan §11.10n auto-init: importing a PR is a collab action,
        // so transparent init makes the merge land in this file's
        // history. Without this, the apply succeeds but the
        // Collaboration tab shows nothing because onFileSaved
        // short-circuits on uninitialised files.
        if (!svc->isCurrentFileInitialized()
            && !file->path().isEmpty()
            && QFile(file->path()).exists()) {
            svc->initializeCurrentFile(file, QStringLiteral("Auto-init for PR import")); // sidecar commit message: English
        }
        // Applying saves the document: without a variant that is only placed
        // in it for listening.
        takeBackListeningVariants(file);
        PrReviewDialog dlg(bundle, file, PrReviewDialog::Mode::PreApply, this);
        dlg.exec();
    });

    collabMenu->addSeparator();

    // Plan §11.10n hosting safety net: when `Collab/host/workOnCopy` is
    // ON, hosting saves the current file as Documents/MidiEditor_AI/shared/
    // <name>_shared.mid and switches the editor to the copy before the
    // session starts. Original stays untouched. Default off (existing
    // workflow keeps editing the original directly). Returns false if
    // the user wanted a copy but the save / open failed — caller bails.
    auto prepareHostFile = [this](const QString &flowName) -> bool {
        // The document is about to be shared (and copied, below): a variant
        // that is only placed in it for listening must be out before the
        // copy is written and the session takes its first snapshot.
        if (file) takeBackListeningVariants(file);
        auto probePtr = AppPaths::settings();
        QSettings &probe = *probePtr;
        // Default ON: no one has shipped a session against this build
        // yet (Plan §11.10n revision 2026-05-07), so the safer default
        // doesn't break anyone's existing workflow. Users who want the
        // original-edit behaviour explicitly turn it off in Settings.
        if (!probe.value(QStringLiteral("Collab/host/workOnCopy"), true).toBool())
            return true;  // setting off — host on the original
        if (!file || file->path().isEmpty()) {
            // Untitled file → no path to base the copy on. Tell the user
            // to save first; the copy lives next to the original on disk.
            QMessageBox::information(this, flowName,
                tr("This file hasn't been saved yet. Save it first — "
                   "\"work on a copy when hosting\" needs the original "
                   "on disk to base the copy off."));
            return false;
        }
        QString sharedRoot = QDir(QStandardPaths::writableLocation(
                                      QStandardPaths::DocumentsLocation))
                                 .filePath(QStringLiteral("MidiEditor_AI/shared"));
        QDir().mkpath(sharedRoot);

        QFileInfo origInfo(file->path());
        QString stem = origInfo.completeBaseName();
        QString suffix = origInfo.suffix();
        // Import-only formats route through dedicated importers in openFile
        // (GuitarPro / MML / MusicXML / MuseScore / SID). MidiFile::save() always
        // writes MIDI bytes, so a copy with the original suffix would be
        // rejected by the importer on re-open ("Guitar Pro file could not
        // be imported"). Force `.mid` for the shared copy in those cases —
        // the original on disk stays untouched in its native format. (Shared
        // helper, so this list can't drift from save()'s.)
        const QString effectiveSuffix = ImportFormats::isImportOnly(file->path())
            ? QStringLiteral("mid") : suffix;
        QString sharedName;
        if (stem.endsWith(QStringLiteral("_shared"), Qt::CaseInsensitive)) {
            sharedName = effectiveSuffix.isEmpty()
                ? stem
                : stem + QStringLiteral(".") + effectiveSuffix;
        } else if (effectiveSuffix.isEmpty()) {
            sharedName = stem + QStringLiteral("_shared");
        } else {
            sharedName = stem + QStringLiteral("_shared.") + effectiveSuffix;
        }
        QString basePath = QDir(sharedRoot).filePath(sharedName);
        // Don't clobber a previous session's copy — append a numeric
        // suffix until unique.
        QString sharedPath = basePath;
        int n = 2;
        while (QFile::exists(sharedPath)) {
            QFileInfo bp(basePath);
            sharedPath = bp.absolutePath() + QStringLiteral("/")
                + bp.completeBaseName() + QStringLiteral("_") + QString::number(n)
                + (bp.suffix().isEmpty() ? QString() : QStringLiteral(".") + bp.suffix());
            n++;
        }

        // markSaved=false: the session copy is a foreign path - writing it must
        // not mark the ORIGINAL document saved before openFile() switches over.
        if (!file->save(sharedPath, false, QHash<QString, int>(), /*markSaved=*/false)) {
            QMessageBox::warning(this, flowName,
                tr("Could not write the session copy to %1. The "
                   "session has not started.").arg(sharedPath));
            return false;
        }
        // Switch the editor to the copy. openFile updates `this->file`
        // via setFile so subsequent code sees the copy. The original is
        // preserved on disk untouched.
        openFile(sharedPath);
        if (!file || file->path() != sharedPath) {
            QMessageBox::warning(this, flowName,
                tr("Wrote the session copy to %1 but couldn't open it. "
                   "Try opening it manually.").arg(sharedPath));
            return false;
        }
        statusBar()->showMessage(
            tr("Hosting on a copy: %1 (original unchanged)").arg(sharedPath),
            6000);
        return true;
    };

    // Phase 9.9 §15.2: ask the user which editing-rights model to use
    // before spinning up the session. Returns std::nullopt if the user
    // cancelled. The picker is intentionally a small modal QMessageBox
    // here for the 9.9a MVP — once Phase 9.9d ships the hat-pass UI, the
    // existing LanLiveStartDialog / WebRtcStartDialog will absorb the
    // mode picker so the user only sees one dialog.
    auto pickSessionMode =
            [this](const QString &flowName) -> std::optional<LanLiveSession::SessionMode> {
        QMessageBox mb(this);
        mb.setIcon(QMessageBox::Question);
        mb.setWindowTitle(flowName);
        mb.setText(tr("How should peers be able to edit?"));
        mb.setInformativeText(
            tr("Edit mode: every peer can edit and broadcast changes "
               "(the original co-editing behaviour).\n\n"
               "Show mode: only you can edit; other peers see your "
               "edits live but cannot contribute. The hat (= editing "
               "rights) can be passed to a peer later, one at a time. "
               "Useful for tutorials, demos, and walkthroughs."));
        QPushButton *editBtn = mb.addButton(tr("Edit"), QMessageBox::AcceptRole);
        QPushButton *showBtn = mb.addButton(tr("Show"), QMessageBox::AcceptRole);
        mb.addButton(QMessageBox::Cancel);
        mb.setDefaultButton(editBtn);
        mb.exec();
        QAbstractButton *clicked = mb.clickedButton();
        if (clicked == editBtn) return LanLiveSession::SessionMode::Edit;
        if (clicked == showBtn) return LanLiveSession::SessionMode::Show;
        return std::nullopt;
    };

    QAction *lanStartAction = new QAction(tr("Start LAN Live Session..."), this);
    lanStartAction->setStatusTip(tr("Host a real-time co-editing session for peers on the same local network."));
    collabMenu->addAction(lanStartAction);
    connect(lanStartAction, &QAction::triggered, this, [this, prepareHostFile, pickSessionMode]() {
        if (!file) {
            QMessageBox::information(this, tr("LAN Live Session"),
                tr("Open a MIDI file first — there's nothing to sync yet."));
            return;
        }
        auto mode = pickSessionMode(tr("LAN Live Session"));
        if (!mode) return;  // user cancelled
        if (!prepareHostFile(tr("LAN Live Session"))) return;
        LanLiveSession *svc = LanLiveSession::instance();
        QString code = svc->startHosting(file, *mode);
        if (code.isEmpty()) {
            QMessageBox::warning(this, tr("LAN Live Session"),
                tr("Could not start the LAN session (TCP port or multicast bind failed)."));
            return;
        }
        // Non-modal — user keeps editing while the dialog is up.
        LanLiveStartDialog *dlg = new LanLiveStartDialog(this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        dlg->show();
    });

    QAction *lanJoinAction = new QAction(tr("Join LAN Live Session..."), this);
    lanJoinAction->setStatusTip(tr("Connect to a peer on the same local network using their pairing code."));
    collabMenu->addAction(lanJoinAction);
    connect(lanJoinAction, &QAction::triggered, this, [this]() {
        // file may be null — host will offer to ship its .mid in that case.
        LanLiveJoinDialog dlg(file, this);
        dlg.exec();
    });

    // File-transfer-on-join: host always ships its .mid so the joining peer
    // ends up editing the host's file. We never touch the user's existing
    // files on disk — bytes are written to a private per-session cache dir,
    // and the open file (if any) is detached from the LAN session before
    // the swap so the about-to-be-deleted MidiFile pointer never lingers in
    // LanLiveSession::_file.
    connect(LanLiveSession::instance(), &LanLiveSession::fileTransferOffered,
            this, [this](const QString &filename, const QByteArray &bytes) {
                QString prompt = file
                    ? tr("The host wants to share this MIDI file:\n\n%1\n\n"
                         "Open it? It will be saved to your shared folder as "
                         "\"<name>_shared.mid\" — your currently loaded file is "
                         "not touched.\nChoosing No ends the session.").arg(filename)
                    : tr("The host wants to share this MIDI file with you:\n\n%1\n\n"
                         "Open it? It will be saved to your shared folder as "
                         "\"<name>_shared.mid\".\nChoosing No ends the session — "
                         "there's nothing to edit without a file.").arg(filename);
                auto answer = QMessageBox::question(
                    this, tr("LAN Live Session"), prompt,
                    QMessageBox::Yes | QMessageBox::No,
                    QMessageBox::Yes);
                if (answer != QMessageBox::Yes) {
                    LanLiveSession::instance()->leaveSession();
                    return;
                }

                // Shared-files folder under Documents/MidiEditor_AI/shared/. Files
                // get a "_shared" suffix in the basename so the user can tell
                // at a glance they came from a peer rather than from their
                // own work. We never overwrite the user's own files because
                // this directory is only ever written to by the LAN flow.
                QString sharedRoot = QDir(QStandardPaths::writableLocation(
                                              QStandardPaths::DocumentsLocation))
                                         .filePath(QStringLiteral("MidiEditor_AI/shared"));
                QDir().mkpath(sharedRoot);

                // Sanitize the filename to avoid path traversal in case the
                // host sent something malicious, and append "_shared" to the
                // stem — but only if it's not already there. Without this
                // guard, re-sharing a previously-received file stacks the
                // suffix forever ("foo_shared_shared_shared.mid").
                QString rawName = QFileInfo(filename).fileName();
                if (rawName.isEmpty()) rawName = QStringLiteral("from-host.mid");
                QFileInfo rawInfo(rawName);
                QString stem = rawInfo.completeBaseName();
                QString suffix = rawInfo.suffix();
                // Defense against an older host that bundled MIDI bytes
                // under an import-only suffix (e.g. work-on-copy bug shipped
                // a `.gp3` whose contents were actually MIDI). Detect via
                // the SMF magic and rewrite the suffix to `.mid`, otherwise
                // openFile would route the bytes to GpImporter and fail.
                const bool isMidiBytes = bytes.startsWith("MThd");
                const QString lowerRawSuffix = suffix.toLower();
                static const QSet<QString> kImportOnlySuffixesRecv = {
                    QStringLiteral("gtp"),  QStringLiteral("gp3"),  QStringLiteral("gp4"),
                    QStringLiteral("gp5"),  QStringLiteral("gp6"),  QStringLiteral("gp7"),
                    QStringLiteral("gp8"),  QStringLiteral("gpx"),  QStringLiteral("gp"),
                    QStringLiteral("mml"),  QStringLiteral("3mle"),
                    QStringLiteral("musicxml"), QStringLiteral("xml"), QStringLiteral("mxl"),
                    QStringLiteral("mscz"), QStringLiteral("mscx"),
                };
                if (isMidiBytes && kImportOnlySuffixesRecv.contains(lowerRawSuffix)) {
                    suffix = QStringLiteral("mid");
                }
                QString sharedName;
                if (stem.endsWith(QStringLiteral("_shared"), Qt::CaseInsensitive)) {
                    sharedName = suffix.isEmpty()
                        ? stem
                        : stem + QStringLiteral(".") + suffix;
                } else if (suffix.isEmpty()) {
                    sharedName = stem + QStringLiteral("_shared");
                } else {
                    sharedName = stem + QStringLiteral("_shared.") + suffix;
                }
                QString savePath = QDir(sharedRoot).filePath(sharedName);

                QFile out(savePath);
                if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                    QMessageBox::warning(this, tr("LAN Live Session"),
                        tr("Could not write the received MIDI to %1.").arg(savePath));
                    LanLiveSession::instance()->leaveSession();
                    return;
                }
                out.write(bytes);
                out.close();

                // Detach LanLiveSession from the old MidiFile *before*
                // openFile() destroys it. Then re-attach to the new one.
                MidiFile *preOpen = file;
                LanLiveSession::instance()->setActiveFile(nullptr);
                openFile(savePath);
                if (file && file != preOpen) {
                    LanLiveSession::instance()->setActiveFile(file);
                } else {
                    // openFile() failed (parse error, AV blocked write, etc.):
                    // setFile() never ran, so this->file still points at the
                    // pre-swap MidiFile (or is null if we joined empty). Don't
                    // re-attach — that would stream the wrong file to the host.
                    QMessageBox::warning(this, tr("LAN Live Session"),
                        tr("Could not open the received MIDI file. "
                           "The session has been ended."));
                    LanLiveSession::instance()->leaveSession();
                }
            });

    // Returning-peer reconciliation (Phase 9.5g): host-side dialog when
    // a peer rejoins with commits we don't have.
    connect(LanLiveSession::instance(), &LanLiveSession::returningPeerArrived,
            this, [this](const QString &peerName, const QString &peerToken,
                          const PrBundle &bundle) {
                // Its review applies to the document and saves it: without a
                // variant that is only placed in it for listening.
                if (file) takeBackListeningVariants(file);
                ReturningPeerDialog *dlg = new ReturningPeerDialog(
                    peerName, peerToken, bundle, file, this);
                dlg->setAttribute(Qt::WA_DeleteOnClose);
                dlg->show();
            });

    // Welcome-back summary on the peer side after a fast-forward or
    // host-decided merge.
    connect(LanLiveSession::instance(), &LanLiveSession::welcomeBackOffered,
            this, [this](const QString &hostName, int acceptedHunkCount,
                          int rejectedCommitCount, const QString &divergedFilePath) {
                WelcomeBackDialog *dlg = new WelcomeBackDialog(
                    hostName, acceptedHunkCount, rejectedCommitCount,
                    divergedFilePath, this);
                dlg->setAttribute(Qt::WA_DeleteOnClose);
                dlg->show();
            });

    // Phase 9.5i: a host announcement matched a local sidecar — open
    // that file and bind it to LanLiveSession before the TCP connect
    // fires so `hello` carries the right sessionId. Synchronous slot:
    // by the time the emit returns in onPeerFound, the file is loaded
    // and bound, and connectToHost can proceed.
    connect(LanLiveSession::instance(), &LanLiveSession::switchToFileBeforeConnect,
            this, [this](const QString &midiPath) {
                if (file && file->path() == midiPath) return;  // already there
                openFile(midiPath);
                if (file && file->path() == midiPath) {
                    LanLiveSession::instance()->setActiveFile(file);
                    statusBar()->showMessage(
                        tr("Opened local copy of session file before connecting"),
                        4000);
                }
            });

    // The leave action serves both LAN and WAN sessions — its label
    // tracks the active transport so the menu doesn't say "LAN" while
    // you're on WAN. See Plan §11.10k. Placed at the bottom of the
    // collab menu (after Pause/Review entries) so destructive actions
    // sit furthest from the start/join entries that share a click
    // target — see the addAction call further down.
    QAction *lanLeaveAction = new QAction(tr("Leave Live Session"), this);
    lanLeaveAction->setStatusTip(tr("End the current Live Session."));
    connect(lanLeaveAction, &QAction::triggered, this, []() {
        LanLiveSession::instance()->leaveSession();
    });
    auto refreshLeaveLabel = [lanLeaveAction]() {
        LanLiveSession *svc = LanLiveSession::instance();
        switch (svc->transport()) {
            case LanLiveSession::Transport::Lan:
                lanLeaveAction->setText(tr("Leave Local Live Session"));
                lanLeaveAction->setStatusTip(tr("End the current Local Live Session."));
                break;
            case LanLiveSession::Transport::Wan:
                lanLeaveAction->setText(tr("Leave Online Live Session"));
                lanLeaveAction->setStatusTip(tr("End the current Online Live Session."));
                break;
            case LanLiveSession::Transport::None:
                lanLeaveAction->setText(tr("Leave Live Session"));
                lanLeaveAction->setStatusTip(tr("End the current Live Session."));
                break;
        }
    };
    connect(LanLiveSession::instance(), &LanLiveSession::roleChanged,
            this, [refreshLeaveLabel](LanLiveSession::Role) { refreshLeaveLabel(); });
    refreshLeaveLabel();

    // Hoisted to outer scope so the refreshCollabMenu lambda below can
    // grey them out during an active session. Left as nullptr in
    // non-WAN builds; lambda checks before dereferencing.
    QAction *rtcStartAction = nullptr;
    QAction *rtcJoinAction = nullptr;
#ifdef MIDIEDITOR_WEBRTC_ENABLED
    // Phase 9.6 — code-based WAN session entries. The 4-character code
    // is exchanged via the Cloudflare rendezvous worker; once the data
    // channel opens, edits flow over WebRTC peer-to-peer.
    collabMenu->addSeparator();
    rtcStartAction = new QAction(tr("Start WAN Live Session…"), this);
    rtcStartAction->setStatusTip(tr("Host a live session over the internet — "
                                     "share a 4-character code with one peer to connect."));
    collabMenu->addAction(rtcStartAction);
    // Plan §11.10l (Phase 9.7 polish): rendezvous pre-flight. Health-
    // check the configured URL with a 3 s budget before kicking off
    // ICE gathering so an unreachable rendezvous surfaces a clear
    // error in seconds, not after the full ICE+POST timeout (~15 s).
    auto preflightRendezvous = [this](const QString &flowName,
                                       std::function<void()> proceed) {
        statusBar()->showMessage(tr("Checking rendezvous…"));
        QApplication::setOverrideCursor(Qt::WaitCursor);
        auto *probe = new RtcRendezvousClient(this);
        connect(probe, &RtcRendezvousClient::pingResult, this,
            [this, probe, flowName, proceedFn = std::move(proceed)]
            (bool ok, qint64 latencyMs, const UiText &reason) mutable {
                QApplication::restoreOverrideCursor();
                statusBar()->clearMessage();
                probe->deleteLater();
                if (ok) {
                    qDebug() << "Rendezvous OK in" << latencyMs << "ms";
                    proceedFn();
                    return;
                }
                QMessageBox::warning(this, flowName,
                    tr("Could not reach the rendezvous service.\n\n"
                       "Reason: %1\n"
                       "URL:    %2\n\n"
                       "Open Settings → Collaboration → WAN Live Session — "
                       "rendezvous to switch to a different URL or clear "
                       "the field to use the bundled default.")
                        .arg(reason.display(), RtcRendezvousClient::configuredUrl()));
            });
        probe->ping();
    };

    connect(rtcStartAction, &QAction::triggered, this,
            [this, preflightRendezvous, prepareHostFile, pickSessionMode]() {
        if (!file) {
            QMessageBox::information(this, tr("WAN Live Session"),
                tr("Open a MIDI file first — there's nothing to sync yet."));
            return;
        }
        auto mode = pickSessionMode(tr("WAN Live Session"));
        if (!mode) return;  // user cancelled
        if (!prepareHostFile(tr("WAN Live Session"))) return;
        preflightRendezvous(tr("WAN Live Session"), [this, mode]() {
            LanLiveSession *svc = LanLiveSession::instance();
            if (!svc->startHostingWan(file, *mode)) {
                QMessageBox::warning(this, tr("WAN Live Session"),
                    tr("Could not start the WAN session (transport setup failed)."));
                return;
            }
            // Non-modal — user keeps editing while the dialog is up.
            WebRtcStartDialog *dlg = new WebRtcStartDialog(this);
            dlg->setAttribute(Qt::WA_DeleteOnClose);
            dlg->show();
        });
    });

    rtcJoinAction = new QAction(tr("Join WAN Live Session…"), this);
    rtcJoinAction->setStatusTip(tr("Connect to a peer over the internet using the "
                                    "4-character code they shared with you."));
    collabMenu->addAction(rtcJoinAction);
    connect(rtcJoinAction, &QAction::triggered, this,
            [this, preflightRendezvous]() {
        preflightRendezvous(tr("Join WAN Live Session"), [this]() {
            // file may be null — host will offer to ship its .mid in that case.
            WebRtcJoinDialog dlg(file, this);
            dlg.exec();
        });
    });
#endif

    // Review-mode toggle (§11.10c) — pause auto-apply of incoming live
    // edits so the user can review them in PrReviewDialog before they
    // land. Persisted across sessions via QSettings. Applies to both
    // LAN and WAN sessions; the QSettings key kept its `Collab/lan/`
    // prefix for backwards-compat with users who already enabled it.
    QAction *lanReviewModeAction = new QAction(tr("Pause incoming live edits for review"), this);
    lanReviewModeAction->setCheckable(true);
    lanReviewModeAction->setChecked(LanLiveSession::instance()->isReviewModeEnabled());
    lanReviewModeAction->setStatusTip(
        tr("Queue incoming live edits (LAN and WAN) instead of applying them "
           "immediately. Use 'Review pending live edits…' to inspect and apply."));
    collabMenu->addAction(lanReviewModeAction);
    connect(lanReviewModeAction, &QAction::toggled, this, [](bool on) {
        LanLiveSession::instance()->setReviewMode(on);
    });
    connect(LanLiveSession::instance(), &LanLiveSession::reviewModeChanged,
            this, [lanReviewModeAction](bool enabled) {
                if (lanReviewModeAction->isChecked() != enabled)
                    lanReviewModeAction->setChecked(enabled);
            });

    QAction *lanReviewPendingAction = new QAction(tr("Review pending live edits…"), this);
    lanReviewPendingAction->setStatusTip(
        tr("Open the cherry-pick review dialog for incoming live edits "
           "(LAN or WAN) that have been paused."));
    collabMenu->addAction(lanReviewPendingAction);
    connect(lanReviewPendingAction, &QAction::triggered, this, [this]() {
        LanLiveSession *svc = LanLiveSession::instance();
        if (svc->pendingReviewHunkCount() == 0) {
            QMessageBox::information(this, tr("Review pending live edits"),
                tr("No queued live edits to review."));
            return;
        }
        if (!file) {
            QMessageBox::warning(this, tr("Review pending live edits"),
                tr("Open a MIDI file first."));
            return;
        }
        PrBundle bundle = svc->pendingReviewBundle();
        // Applying saves the document: without a variant that is only placed
        // in it for listening.
        takeBackListeningVariants(file);
        PrReviewDialog dlg(bundle, file, PrReviewDialog::Mode::PreApply, this);
        if (dlg.exec() == QDialog::Accepted) {
            // PrReviewDialog applied the accepted hunks to our file
            // and recorded the merge in the collab log via
            // CollabService::onFileSaved. We just need to clear the
            // queue and re-baseline so the next sync tick doesn't
            // re-broadcast the just-applied delta to peers.
            svc->acknowledgeReviewApplied();
        }
        // Cancel: keep queue intact for later review.
    });

    // ---- Mid-session mode switch (host-only toggle) ------------------

    collabMenu->addSeparator();

    QAction *switchModeAction = new QAction(tr("Switch session mode"), this);
    switchModeAction->setStatusTip(
        tr("Host-only: flip the active session between Edit (everyone "
           "edits) and Show (you become the presenter, others watch). "
           "Useful for ad-hoc demos in the middle of a co-edit session."));
    switchModeAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_M)));
    _defaultShortcuts["switch_session_mode"] = QList<QKeySequence>() << switchModeAction->shortcut();
    _actionMap["switch_session_mode"] = switchModeAction;
    collabMenu->addAction(switchModeAction);
    connect(switchModeAction, &QAction::triggered, this, [this]() {
        LanLiveSession *svc = LanLiveSession::instance();
        if (svc->role() != LanLiveSession::Role::Hosting) return;
        LanLiveSession::SessionMode target =
            (svc->mode() == LanLiveSession::SessionMode::Show)
                ? LanLiveSession::SessionMode::Edit
                : LanLiveSession::SessionMode::Show;
        svc->switchSessionMode(target);
    });

    // ---- Hat-pass actions (Phase 9.9d §15.2) ------------------------

    collabMenu->addSeparator();

    // "Pass the hat to..." — visible only while we hold the hat.
    QAction *passHatAction = new QAction(tr("Pass the hat to..."), this);
    passHatAction->setStatusTip(
        tr("Show Mode: hand editing rights to a peer. Only the current "
           "presenter can transfer the hat."));
    collabMenu->addAction(passHatAction);
    connect(passHatAction, &QAction::triggered, this, [this]() {
        LanLiveSession *svc = LanLiveSession::instance();
        auto peers = svc->connectedPeerInfo();
        if (peers.isEmpty()) {
            QMessageBox::information(this, tr("Pass the hat"),
                tr("No peers are currently connected to pass the hat to."));
            return;
        }
        // Shown names: an unnamed peer gets the placeholder here (Phase 54).
        // Every label is unique - a repeated name gets a running number -
        // so the chosen text stands for exactly one peer.
        QStringList labels;
        for (const auto &p : peers) {
            const QString name = LanLiveSession::peerNameForScreen(p.second);
            QString label = name;
            for (int n = 2; labels.contains(label); ++n) {
                //: A peer name that occurs more than once in the list; %1 = the name, %2 = a running number
                label = tr("%1 (%2)").arg(name, QString::number(n));
            }
            labels.append(label);
        }
        bool ok = false;
        QString chosen = QInputDialog::getItem(this, tr("Pass the hat"),
            tr("Choose a peer to hand editing rights to:"),
            labels, 0, false, &ok);
        if (!ok || chosen.isEmpty()) return;
        int idx = labels.indexOf(chosen);
        if (idx < 0) return;
        // An unnamed peer goes out as the English placeholder: peers that
        // show the received name as it is then show a name, not nothing.
        svc->transferHatTo(peers[idx].first, LanLiveSession::peerNameForWire(peers[idx].second));
    });

    // "Yield the hat" — presenter (non-host) gives the hat back to
    // the host without a specific successor. The host then becomes
    // presenter and can re-distribute or hold.
    QAction *yieldHatAction = new QAction(tr("Yield the hat"), this);
    yieldHatAction->setStatusTip(
        tr("Show Mode: hand the hat back to the host without picking a "
           "specific successor. Useful when you're done presenting and "
           "have no particular next presenter in mind."));
    collabMenu->addAction(yieldHatAction);
    connect(yieldHatAction, &QAction::triggered, this, [this]() {
        LanLiveSession::instance()->yieldHat();
    });

    // "Request the hat" — visible only while we are a viewer.
    QAction *requestHatAction = new QAction(tr("Request the hat"), this);
    requestHatAction->setStatusTip(
        tr("Show Mode: ask the current presenter for editing rights. "
           "They will see a prompt and can accept or decline."));
    collabMenu->addAction(requestHatAction);
    connect(requestHatAction, &QAction::triggered, this, [this]() {
        LanLiveSession::instance()->requestHat();
        statusBar()->showMessage(tr("Hat request sent to the presenter."), 4000);
    });

    // "Take the hat" — host-only privilege when the presenter has been
    // silent past the heartbeat deadline.
    QAction *takeHatAction = new QAction(tr("Take the hat"), this);
    takeHatAction->setStatusTip(
        tr("Show Mode: host privilege — reclaim the hat when the current "
           "presenter has stopped responding."));
    collabMenu->addAction(takeHatAction);
    connect(takeHatAction, &QAction::triggered, this, [this]() {
        LanLiveSession::instance()->hostTakeHat();
    });

    // Presenter notification on incoming requestHat.
    connect(LanLiveSession::instance(), &LanLiveSession::hatRequested,
            this, [this](const QString &reqName, const QString &reqMid) {
                LanLiveSession *svc = LanLiveSession::instance();
                if (!svc->isPresenter()) return;  // not for us
                QMessageBox mb(this);
                mb.setIcon(QMessageBox::Question);
                mb.setWindowTitle(tr("Hat request"));
                mb.setText(tr("%1 is requesting the hat.").arg(reqName));
                mb.setInformativeText(
                    tr("Accept to hand them editing rights, or decline "
                       "to keep the hat."));
                QPushButton *acceptBtn = mb.addButton(tr("Accept"), QMessageBox::AcceptRole);
                mb.addButton(tr("Decline"), QMessageBox::RejectRole);
                mb.setDefaultButton(acceptBtn);
                mb.exec();
                if (mb.clickedButton() == acceptBtn) {
                    svc->transferHatTo(reqMid, reqName);
                } else {
                    statusBar()->showMessage(
                        tr("Hat request from %1 declined.").arg(reqName), 4000);
                }
            });

    // Transfer failed (e.g. target peer disconnected) — toast it.
    connect(LanLiveSession::instance(), &LanLiveSession::hatTransferRejected,
            this, [this](const QString &reason) {
                statusBar()->showMessage(reason, 6000);
            });

    // Successful transfer — toast on every peer (status bar already
    // refreshes via the connection wired earlier).
    connect(LanLiveSession::instance(), &LanLiveSession::hatTransferred,
            this, [this](const QString &mid, const QString &sentName, const QString &reason) {
                Q_UNUSED(mid);
                // empty and the English placeholder both mean "unnamed"
                const QString name = LanLiveSession::peerNameForScreen(sentName);
                if (reason == QLatin1String("host-takeover")) {
                    statusBar()->showMessage(
                        tr("Host took the hat (presenter was silent)."), 4000);
                } else if (reason == QLatin1String("yield")) {
                    statusBar()->showMessage(
                        tr("Presenter yielded the hat back to %1.").arg(name), 4000);
                } else {
                    statusBar()->showMessage(
                        tr("Hat is now held by %1.").arg(name), 4000);
                }
            });

    // ---- v1.7.2 §15.4: version-mismatch warnings -------------------
    //
    // Three distinct cases, each with a tailored message:
    //   1. Host (us) sees a joiner with empty appVersion → pre-1.7.2.
    //      That peer's UI has NO reverse warning, so the local user
    //      is the only one who can act. Long timeout (12 s) so they
    //      have time to read + act.
    //   2. Host sees a joiner on a different but-not-empty version
    //      → both sides will see warnings, lower urgency, 8 s.
    //   3. Joiner detects a legacy host (no sessionWelcome at all)
    //      OR a mismatched-version host. The legacy case carries
    //      the same "older than 1.7.2" emphasis as case 1.

    // bugfix 2026-05-21: in-flight statusMessage emits from the
    // reconciliation / snapshot / sidecar paths land in the status bar
    // RIGHT AFTER our version warning and overwrite it. Two-pronged fix:
    //   - Blind-generation case (peerVer empty / legacy host) ⇒ modal
    //     QMessageBox::information. Important enough to acknowledge,
    //     and modal can't be overwritten.
    //   - Matched-but-different versions ⇒ status bar with a small
    //     delay so the other immediate emits land first.

    connect(LanLiveSession::instance(), &LanLiveSession::peerVersionMismatch,
            this, [this](const QString &peerName, const QString &,
                         const QString &peerVer, const QString &ourVer) {
                if (peerVer.isEmpty()) {
                    // Pre-1.7.2 "blind generation" — modal so the host
                    // user has to acknowledge. They're the only one
                    // who can act because the joiner's build has no
                    // reverse-warning code.
                    QMessageBox::information(this,
                        tr("Older peer connected"),
                        tr("Peer %1 is on an older build (pre-%2).\n\n"
                           "They will not see chat messages, Show Mode "
                           "locks, or version warnings on their side. "
                           "Their local edits won't reach the rest of the "
                           "session if you're in Show Mode.\n\n"
                           "Consider asking them to update and reconnect.")
                            .arg(peerName, ourVer));
                } else {
                    QString msg = tr("Peer %1 is on v%2 — you are on v%3. "
                                     "Some features may behave differently "
                                     "between the two builds.")
                                      .arg(peerName, peerVer, ourVer);
                    QTimer::singleShot(600, this, [this, msg]() {
                        statusBar()->showMessage(msg, 12000);
                    });
                }
            });

    connect(LanLiveSession::instance(), &LanLiveSession::hostVersionMismatch,
            this, [this](const QString &hostVer, const QString &ourVer) {
                QString msg = tr("Host is on v%1 — you are on v%2. Some "
                                 "features may behave differently between "
                                 "the two builds.")
                                  .arg(hostVer, ourVer);
                QTimer::singleShot(600, this, [this, msg]() {
                    statusBar()->showMessage(msg, 12000);
                });
            });

    connect(LanLiveSession::instance(), &LanLiveSession::legacyHostDetected,
            this, [this]() {
                QString ourVer;
#ifdef MIDIEDITOR_RELEASE_VERSION_STRING_DEF
                ourVer = QStringLiteral(MIDIEDITOR_RELEASE_VERSION_STRING_DEF);
#endif
                // Pre-1.7.2 host — modal, same rationale as the
                // peer-side blind-generation case above. Legacy host
                // won't see ANY of our warnings either, so the local
                // user is the only one who can act.
                QMessageBox::information(this,
                    tr("Host is on an older build"),
                    tr("Host is on an older build (pre-%1).\n\n"
                       "Chat and Show Mode features won't work — they "
                       "also can't see any warnings on their side.\n\n"
                       "Ask them to update and rejoin to get the full "
                       "experience.")
                        .arg(ourVer.isEmpty() ? QStringLiteral("1.7.2") : ourVer));
            });

    // Leave Live Session at the very bottom of the collab menu so the
    // destructive action sits furthest from accidental clicks.
    collabMenu->addSeparator();
    collabMenu->addAction(lanLeaveAction);

    auto refreshCollabMenu = [collabMenu, collabCreatePrAction, collabCompactAction, collabImportPrAction,
                              lanStartAction, lanJoinAction, lanLeaveAction,
                              rtcStartAction, rtcJoinAction,
                              lanReviewModeAction, lanReviewPendingAction,
                              passHatAction, requestHatAction, takeHatAction,
                              switchModeAction, yieldHatAction]() {
        CollabService *svc = CollabService::instance();
        bool enabled = svc->isEnabled();
        collabMenu->menuAction()->setVisible(enabled);
        // Plan §11.10n: Create PR / Compact don't require pre-init —
        // they auto-init on first use. Stay enabled whenever there's
        // a file open. (Compact still requires _initialized to do
        // anything useful, but its handler already short-circuits in
        // that case, and the user-visible action shouldn't grey out
        // before they ever clicked it.)
        collabCreatePrAction->setEnabled(enabled && svc->hasCurrentFile());
        collabCompactAction->setEnabled(enabled && svc->isCurrentFileInitialized());
        collabImportPrAction->setEnabled(enabled && svc->hasCurrentFile());

        LanLiveSession::Role lanRole = LanLiveSession::instance()->role();
        bool lanIdle = (lanRole == LanLiveSession::Role::Idle);
        // Hosting still needs a file (we ship its bytes to clients), but
        // joining is always available — the host will provide the .mid.
        lanStartAction->setEnabled(enabled && lanIdle && svc->hasCurrentFile());
        lanJoinAction->setEnabled(enabled && lanIdle);
        // 2026-05-24: WAN equivalents were missing from the enable
        // gate, so they stayed clickable during an active session.
        // Nullptr-guarded so non-WAN builds still compile.
        if (rtcStartAction) rtcStartAction->setEnabled(enabled && lanIdle && svc->hasCurrentFile());
        if (rtcJoinAction)  rtcJoinAction->setEnabled(enabled && lanIdle);
        lanLeaveAction->setEnabled(enabled && !lanIdle);
        lanReviewModeAction->setEnabled(enabled);
        lanReviewPendingAction->setEnabled(
            enabled && LanLiveSession::instance()->pendingReviewHunkCount() > 0);

        // Phase 9.9d §15.2: hat-pass action visibility. Each action
        // hides entirely when not applicable so the menu doesn't grow
        // a wall of perpetually-greyed-out entries in Edit mode.
        LanLiveSession *live = LanLiveSession::instance();
        bool inShow = (!lanIdle
                       && live->mode() == LanLiveSession::SessionMode::Show);
        bool localIsPresenter = inShow && live->isPresenter();
        bool localIsViewer = inShow && !localIsPresenter;
        bool isHost = (lanRole == LanLiveSession::Role::Hosting);

        passHatAction->setVisible(localIsPresenter);
        passHatAction->setEnabled(localIsPresenter && live->peerCount() > 0);

        // Yield-the-hat: visible when we're presenter AND not host
        // (yield-to-self is meaningless — host can just keep the hat).
        yieldHatAction->setVisible(localIsPresenter && !isHost);
        yieldHatAction->setEnabled(localIsPresenter && !isHost);

        requestHatAction->setVisible(localIsViewer);
        requestHatAction->setEnabled(localIsViewer);

        takeHatAction->setVisible(inShow && isHost && !localIsPresenter);
        takeHatAction->setEnabled(live->hostCanTakeHat());

        // Mid-session mode-switch toggle (host-only). Text reflects
        // the target mode so the user reads what's about to happen.
        switchModeAction->setVisible(!lanIdle && isHost);
        switchModeAction->setEnabled(!lanIdle && isHost);
        switchModeAction->setText(inShow
            ? tr("Switch to Edit mode")
            : tr("Switch to Show mode"));
    };
    // Pending count changes during a session — refresh the menu so
    // "Review pending…" toggles enabled/disabled as hunks arrive.
    connect(LanLiveSession::instance(), &LanLiveSession::pendingReviewChanged,
            this, [refreshCollabMenu](int) { refreshCollabMenu(); });
    QObject::connect(LanLiveSession::instance(), &LanLiveSession::roleChanged,
                     this, [refreshCollabMenu]() { refreshCollabMenu(); });
    // Phase 9.9d §15.2: refresh the menu when the hat moves or the
    // peer list changes — passHatAction needs ≥1 peer to be enabled,
    // takeHatAction's enable state derives from hostCanTakeHat which
    // itself watches the peer list.
    connect(LanLiveSession::instance(), &LanLiveSession::hatTransferred,
            this, [refreshCollabMenu](const QString &, const QString &, const QString &) {
                refreshCollabMenu();
            });
    connect(LanLiveSession::instance(), &LanLiveSession::peerCountChanged,
            this, [refreshCollabMenu](int) { refreshCollabMenu(); });
    // 2026-05-24 bugfix: also refresh on session-mode flips so the
    // Switch-to-Show/Edit text + Pass/Yield/Request/Take hat visibility
    // all flip live when the host toggles via Ctrl+Shift+M.
    connect(LanLiveSession::instance(), &LanLiveSession::sessionModeChanged,
            this, [refreshCollabMenu]() { refreshCollabMenu(); });
    refreshCollabMenu();
    connect(CollabService::instance(), &CollabService::enabledChanged, this,
            [refreshCollabMenu](bool) { refreshCollabMenu(); });
    connect(CollabService::instance(), &CollabService::currentFileStateChanged, this,
            refreshCollabMenu);
#endif

    fileMB->addSeparator();

    QAction *quitAction = new QAction(tr("Quit"), this);
    quitAction->setShortcut(QKeySequence::Quit);
    _defaultShortcuts["quit"] = QList<QKeySequence>() << quitAction->shortcut();
    Appearance::setActionIcon(quitAction, ":/run_environment/graphics/tool/noicon.png");
    connect(quitAction, SIGNAL(triggered()), this, SLOT(close()));
    fileMB->addAction(quitAction);
    _actionMap["quit"] = quitAction;

    // Edit
    undoAction = new QAction(tr("Undo"), this);
    undoAction->setShortcut(QKeySequence::Undo);
    _defaultShortcuts["undo"] = QList<QKeySequence>() << undoAction->shortcut();
    Appearance::setActionIcon(undoAction, ":/run_environment/graphics/tool/undo.png");
    connect(undoAction, SIGNAL(triggered()), this, SLOT(undo()));
    editMB->addAction(undoAction);
    _actionMap["undo"] = undoAction;

    redoAction = new QAction(tr("Redo"), this);
    redoAction->setShortcut(QKeySequence::Redo);
    _defaultShortcuts["redo"] = QList<QKeySequence>() << redoAction->shortcut();
    Appearance::setActionIcon(redoAction, ":/run_environment/graphics/tool/redo.png");
    connect(redoAction, SIGNAL(triggered()), this, SLOT(redo()));
    editMB->addAction(redoAction);
    _actionMap["redo"] = redoAction;

    editMB->addSeparator();

    QAction *selectAllAction = new QAction(tr("Select all"), this);
    selectAllAction->setToolTip(tr("Select all visible events"));
    selectAllAction->setShortcut(QKeySequence::SelectAll);
    _defaultShortcuts["select_all"] = QList<QKeySequence>() << selectAllAction->shortcut();
    connect(selectAllAction, SIGNAL(triggered()), this, SLOT(selectAll()));
    editMB->addAction(selectAllAction);
    _actionMap["select_all"] = selectAllAction;

    _selectAllFromChannelMenu = new QMenu(tr("Select all events from channel..."), editMB);
    editMB->addMenu(_selectAllFromChannelMenu);
    connect(_selectAllFromChannelMenu, SIGNAL(triggered(QAction*)), this, SLOT(selectAllFromChannel(QAction*)));

    for (int i = 0; i < 16; i++) {
        QVariant variant(i);
        QAction *delChannelAction = new QAction(QString::number(i), this);
        delChannelAction->setData(variant);
        _selectAllFromChannelMenu->addAction(delChannelAction);
    }

    _selectAllFromTrackMenu = new QMenu(tr("Select all events from track..."), editMB);
    editMB->addMenu(_selectAllFromTrackMenu);
    connect(_selectAllFromTrackMenu, SIGNAL(triggered(QAction*)), this, SLOT(selectAllFromTrack(QAction*)));

    for (int i = 0; i < 16; i++) {
        QVariant variant(i);
        QAction *delChannelAction = new QAction(QString::number(i), this);
        delChannelAction->setData(variant);
        _selectAllFromTrackMenu->addAction(delChannelAction);
    }

    editMB->addSeparator();

    QAction *navigateSelectionUpAction = new QAction(tr("Navigate selection up"), editMB);
    navigateSelectionUpAction->setShortcut(QKeySequence(Qt::Key_Up));
    _defaultShortcuts["navigate_up"] = QList<QKeySequence>() << navigateSelectionUpAction->shortcut();
    connect(navigateSelectionUpAction, SIGNAL(triggered()), this, SLOT(navigateSelectionUp()));
    editMB->addAction(navigateSelectionUpAction);
    _actionMap["navigate_up"] = navigateSelectionUpAction;

    QAction *navigateSelectionDownAction = new QAction(tr("Navigate selection down"), editMB);
    navigateSelectionDownAction->setShortcut(QKeySequence(Qt::Key_Down));
    _defaultShortcuts["navigate_down"] = QList<QKeySequence>() << navigateSelectionDownAction->shortcut();
    connect(navigateSelectionDownAction, SIGNAL(triggered()), this, SLOT(navigateSelectionDown()));
    editMB->addAction(navigateSelectionDownAction);
    _actionMap["navigate_down"] = navigateSelectionDownAction;

    QAction *navigateSelectionLeftAction = new QAction(tr("Navigate selection left"), editMB);
    navigateSelectionLeftAction->setShortcut(QKeySequence(Qt::Key_Left));
    _defaultShortcuts["navigate_left"] = QList<QKeySequence>() << navigateSelectionLeftAction->shortcut();
    connect(navigateSelectionLeftAction, SIGNAL(triggered()), this, SLOT(navigateSelectionLeft()));
    editMB->addAction(navigateSelectionLeftAction);
    _actionMap["navigate_left"] = navigateSelectionLeftAction;

    QAction *navigateSelectionRightAction = new QAction(tr("Navigate selection right"), editMB);
    navigateSelectionRightAction->setShortcut(QKeySequence(Qt::Key_Right));
    _defaultShortcuts["navigate_right"] = QList<QKeySequence>() << navigateSelectionRightAction->shortcut();
    connect(navigateSelectionRightAction, SIGNAL(triggered()), this, SLOT(navigateSelectionRight()));
    editMB->addAction(navigateSelectionRightAction);
    _actionMap["navigate_right"] = navigateSelectionRightAction;

    editMB->addSeparator();

    QAction *copyAction = new QAction(tr("Copy events"), this);
    _activateWithSelections.append(copyAction);
    Appearance::setActionIcon(copyAction, ":/run_environment/graphics/tool/copy.png");
    copyAction->setShortcut(QKeySequence::Copy);
    _defaultShortcuts["copy"] = QList<QKeySequence>() << copyAction->shortcut();
    connect(copyAction, SIGNAL(triggered()), this, SLOT(copy()));
    editMB->addAction(copyAction);
    _actionMap["copy"] = copyAction;

    _pasteAction = new QAction(tr("Paste events"), this);
    _pasteAction->setToolTip(tr("Paste events at cursor position"));
    _pasteAction->setShortcut(QKeySequence::Paste);
    _defaultShortcuts["paste"] = QList<QKeySequence>() << _pasteAction->shortcut();
    Appearance::setActionIcon(_pasteAction, ":/run_environment/graphics/tool/paste.png");
    connect(_pasteAction, SIGNAL(triggered()), this, SLOT(paste()));
    _actionMap["paste"] = _pasteAction;

    _pasteToTrackMenu = new QMenu(tr("Paste to track..."));
    _pasteToChannelMenu = new QMenu(tr("Paste to channel..."));
    _pasteOptionsMenu = new QMenu(tr("Paste options..."));
    _pasteOptionsMenu->addMenu(_pasteToChannelMenu);
    QActionGroup *pasteChannelGroup = new QActionGroup(this);
    pasteChannelGroup->setExclusive(true);
    connect(_pasteToChannelMenu, SIGNAL(triggered(QAction*)), this, SLOT(pasteToChannel(QAction*)));
    connect(_pasteToTrackMenu, SIGNAL(triggered(QAction*)), this, SLOT(pasteToTrack(QAction*)));

    for (int i = -2; i < 16; i++) {
        QVariant variant(i);
        QString text = QString::number(i);
        if (i == -2) {
            text = tr("Same as selected for new events");
        }
        if (i == -1) {
            text = tr("Keep channel");
        }
        QAction *pasteToChannelAction = new QAction(text, this);
        pasteToChannelAction->setData(variant);
        pasteToChannelAction->setCheckable(true);
        _pasteToChannelMenu->addAction(pasteToChannelAction);
        pasteChannelGroup->addAction(pasteToChannelAction);
        pasteToChannelAction->setChecked(i < 0);
    }
    _pasteOptionsMenu->addMenu(_pasteToTrackMenu);
    editMB->addAction(_pasteAction);
    editMB->addMenu(_pasteOptionsMenu);

    QAction *pasteSpecialAction = new QAction(tr("Paste Special..."), this);
    pasteSpecialAction->setToolTip(tr("Choose how to map cross-instance clipboard tracks/channels"));
    connect(pasteSpecialAction, &QAction::triggered, this, &MainWindow::pasteSpecial);
    editMB->addAction(pasteSpecialAction);
    _actionMap["pasteSpecial"] = pasteSpecialAction;

    editMB->addSeparator();

    QAction *askMidiPilotAction = new QAction(tr("Ask MidiPilot..."), this);
    Appearance::setActionIcon(askMidiPilotAction, ":/run_environment/graphics/tool/midipilot.png");
    connect(askMidiPilotAction, &QAction::triggered, this, [this]() {
        if (_midiPilotDock) {
            _midiPilotDock->setVisible(true);
            _midiPilotDock->raise();
#ifdef MIDIEDITOR_GENERATOR_ENABLED
            if (_midiPilotTabs) _midiPilotTabs->setCurrentWidget(_midiPilotWidget);
#endif
        }
        if (_midiPilotWidget) {
            _midiPilotWidget->focusInput();
        }
    });
    editMB->addAction(askMidiPilotAction);
    _actionMap["ask_midipilot"] = askMidiPilotAction;

    editMB->addSeparator();

    QAction *configAction = new QAction(tr("Settings"), this);
    Appearance::setActionIcon(configAction, ":/run_environment/graphics/tool/config.png");
    connect(configAction, SIGNAL(triggered()), this, SLOT(openConfig()));
    editMB->addAction(configAction);

    // Tools
    QMenu *toolsToolsMenu = new QMenu(tr("Current tool..."), toolsMB);
    StandardTool *tool = new StandardTool();
    Tool::setCurrentTool(tool);
    stdToolAction = new ToolButton(tool, QKeySequence(Qt::Key_F1), toolsToolsMenu);
    _defaultShortcuts["standard_tool"] = QList<QKeySequence>() << stdToolAction->shortcut();
    toolsToolsMenu->addAction(stdToolAction);
    tool->buttonClick();
    _actionMap["standard_tool"] = stdToolAction;

    QAction *newNoteAction = new ToolButton(new NewNoteTool(), QKeySequence(Qt::Key_F2), toolsToolsMenu);
    _defaultShortcuts["new_note"] = QList<QKeySequence>() << newNoteAction->shortcut();
    toolsToolsMenu->addAction(newNoteAction);
    _actionMap["new_note"] = newNoteAction;
    QAction *removeNotesAction = new ToolButton(new EraserTool(), QKeySequence(Qt::Key_F3), toolsToolsMenu);
    _defaultShortcuts["remove_notes"] = QList<QKeySequence>() << removeNotesAction->shortcut();
    toolsToolsMenu->addAction(removeNotesAction);
    _actionMap["remove_notes"] = removeNotesAction;

    toolsToolsMenu->addSeparator();

    QAction *selectSingleAction = new ToolButton(new SelectTool(SELECTION_TYPE_SINGLE), QKeySequence(Qt::Key_F4), toolsToolsMenu);
    _defaultShortcuts["select_single"] = QList<QKeySequence>() << selectSingleAction->shortcut();
    toolsToolsMenu->addAction(selectSingleAction);
    _actionMap["select_single"] = selectSingleAction;
    QAction *selectBoxAction = new ToolButton(new SelectTool(SELECTION_TYPE_BOX), QKeySequence(Qt::Key_F5), toolsToolsMenu);
    _defaultShortcuts["select_box"] = QList<QKeySequence>() << selectBoxAction->shortcut();
    toolsToolsMenu->addAction(selectBoxAction);
    _actionMap["select_box"] = selectBoxAction;
    QAction *selectLeftAction = new ToolButton(new SelectTool(SELECTION_TYPE_LEFT), QKeySequence(Qt::Key_F6), toolsToolsMenu);
    _defaultShortcuts["select_left"] = QList<QKeySequence>() << selectLeftAction->shortcut();
    toolsToolsMenu->addAction(selectLeftAction);
    _actionMap["select_left"] = selectLeftAction;
    QAction *selectRightAction = new ToolButton(new SelectTool(SELECTION_TYPE_RIGHT), QKeySequence(Qt::Key_F7), toolsToolsMenu);
    _defaultShortcuts["select_right"] = QList<QKeySequence>() << selectRightAction->shortcut();
    toolsToolsMenu->addAction(selectRightAction);
    _actionMap["select_right"] = selectRightAction;

    toolsToolsMenu->addSeparator();

    QAction *moveAllAction = new ToolButton(new EventMoveTool(true, true), QKeySequence(Qt::Key_F8), toolsToolsMenu);
    _defaultShortcuts["move_all"] = QList<QKeySequence>() << moveAllAction->shortcut();
    _activateWithSelections.append(moveAllAction);
    toolsToolsMenu->addAction(moveAllAction);
    _actionMap["move_all"] = moveAllAction;

    QAction *moveLRAction = new ToolButton(new EventMoveTool(false, true), QKeySequence(Qt::Key_F9), toolsToolsMenu);
    _defaultShortcuts["move_lr"] = QList<QKeySequence>() << moveLRAction->shortcut();
    _activateWithSelections.append(moveLRAction);
    toolsToolsMenu->addAction(moveLRAction);
    _actionMap["move_lr"] = moveLRAction;

    QAction *moveUDAction = new ToolButton(new EventMoveTool(true, false), QKeySequence(Qt::Key_F10), toolsToolsMenu);
    _defaultShortcuts["move_ud"] = QList<QKeySequence>() << moveUDAction->shortcut();
    _activateWithSelections.append(moveUDAction);
    toolsToolsMenu->addAction(moveUDAction);
    _actionMap["move_ud"] = moveUDAction;

    QAction *sizeChangeAction = new ToolButton(new SizeChangeTool(), QKeySequence(Qt::Key_F11), toolsToolsMenu);
    _defaultShortcuts["size_change"] = QList<QKeySequence>() << sizeChangeAction->shortcut();
    _activateWithSelections.append(sizeChangeAction);
    toolsToolsMenu->addAction(sizeChangeAction);
    _actionMap["size_change"] = sizeChangeAction;

    toolsToolsMenu->addSeparator();

    QAction *measureAction = new ToolButton(new MeasureTool(), QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_F1)), toolsToolsMenu);
    _defaultShortcuts["measure"] = QList<QKeySequence>() << measureAction->shortcut();
    toolsToolsMenu->addAction(measureAction);
    _actionMap["measure"] = measureAction;
    QAction *timeSignatureAction = new ToolButton(new TimeSignatureTool(), QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_F2)), toolsToolsMenu);
    _defaultShortcuts["time_signature"] = QList<QKeySequence>() << timeSignatureAction->shortcut();
    toolsToolsMenu->addAction(timeSignatureAction);
    _actionMap["time_signature"] = timeSignatureAction;
    QAction *tempoAction = new ToolButton(new TempoTool(), QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_F3)), toolsToolsMenu);
    _defaultShortcuts["tempo"] = QList<QKeySequence>() << tempoAction->shortcut();
    toolsToolsMenu->addAction(tempoAction);
    _actionMap["tempo"] = tempoAction;

    toolsMB->addMenu(toolsToolsMenu);

    // Tweak

    QMenu *tweakMenu = new QMenu(tr("Tweak..."), toolsMB);

    QAction *tweakTimeAction = new QAction(tr("Time"), tweakMenu);
    tweakTimeAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_1)));
    _defaultShortcuts["tweak_time"] = QList<QKeySequence>() << tweakTimeAction->shortcut();
    tweakTimeAction->setCheckable(true);
    connect(tweakTimeAction, SIGNAL(triggered()), this, SLOT(tweakTime()));
    tweakMenu->addAction(tweakTimeAction);
    _actionMap["tweak_time"] = tweakTimeAction;

    QAction *tweakStartTimeAction = new QAction(tr("Start time"), tweakMenu);
    tweakStartTimeAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_2)));
    _defaultShortcuts["tweak_start_time"] = QList<QKeySequence>() << tweakStartTimeAction->shortcut();
    tweakStartTimeAction->setCheckable(true);
    connect(tweakStartTimeAction, SIGNAL(triggered()), this, SLOT(tweakStartTime()));
    tweakMenu->addAction(tweakStartTimeAction);
    _actionMap["tweak_start_time"] = tweakStartTimeAction;

    QAction *tweakEndTimeAction = new QAction(tr("End time"), tweakMenu);
    tweakEndTimeAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_3)));
    _defaultShortcuts["tweak_end_time"] = QList<QKeySequence>() << tweakEndTimeAction->shortcut();
    tweakEndTimeAction->setCheckable(true);
    connect(tweakEndTimeAction, SIGNAL(triggered()), this, SLOT(tweakEndTime()));
    tweakMenu->addAction(tweakEndTimeAction);
    _actionMap["tweak_end_time"] = tweakEndTimeAction;

    QAction *tweakNoteAction = new QAction(tr("Note"), tweakMenu);
    tweakNoteAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_4)));
    _defaultShortcuts["tweak_note"] = QList<QKeySequence>() << tweakNoteAction->shortcut();
    tweakNoteAction->setCheckable(true);
    connect(tweakNoteAction, SIGNAL(triggered()), this, SLOT(tweakNote()));
    tweakMenu->addAction(tweakNoteAction);
    _actionMap["tweak_note"] = tweakNoteAction;

    QAction *tweakValueAction = new QAction(tr("Value"), tweakMenu);
    tweakValueAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_5)));
    _defaultShortcuts["tweak_value"] = QList<QKeySequence>() << tweakValueAction->shortcut();
    tweakValueAction->setCheckable(true);
    connect(tweakValueAction, SIGNAL(triggered()), this, SLOT(tweakValue()));
    tweakMenu->addAction(tweakValueAction);
    _actionMap["tweak_value"] = tweakValueAction;

    QActionGroup *tweakTargetActionGroup = new QActionGroup(this);
    tweakTargetActionGroup->setExclusive(true);
    tweakTargetActionGroup->addAction(tweakTimeAction);
    tweakTargetActionGroup->addAction(tweakStartTimeAction);
    tweakTargetActionGroup->addAction(tweakEndTimeAction);
    tweakTargetActionGroup->addAction(tweakNoteAction);
    tweakTargetActionGroup->addAction(tweakValueAction);
    tweakTimeAction->setChecked(true);

    tweakMenu->addSeparator();

    QAction *tweakSmallDecreaseAction = new QAction(tr("Small decrease"), tweakMenu);
    tweakSmallDecreaseAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_9)));
    _defaultShortcuts["tweak_small_decrease"] = QList<QKeySequence>() << tweakSmallDecreaseAction->shortcut();
    connect(tweakSmallDecreaseAction, SIGNAL(triggered()), this, SLOT(tweakSmallDecrease()));
    tweakMenu->addAction(tweakSmallDecreaseAction);
    _actionMap["tweak_small_decrease"] = tweakSmallDecreaseAction;

    QAction *tweakSmallIncreaseAction = new QAction(tr("Small increase"), tweakMenu);
    tweakSmallIncreaseAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_0)));
    _defaultShortcuts["tweak_small_increase"] = QList<QKeySequence>() << tweakSmallIncreaseAction->shortcut();
    connect(tweakSmallIncreaseAction, SIGNAL(triggered()), this, SLOT(tweakSmallIncrease()));
    tweakMenu->addAction(tweakSmallIncreaseAction);
    _actionMap["tweak_small_increase"] = tweakSmallIncreaseAction;

    QAction *tweakMediumDecreaseAction = new QAction(tr("Medium decrease"), tweakMenu);
    tweakMediumDecreaseAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::ALT, Qt::Key_9)));
    _defaultShortcuts["tweak_medium_decrease"] = QList<QKeySequence>() << tweakMediumDecreaseAction->shortcut();
    connect(tweakMediumDecreaseAction, SIGNAL(triggered()), this, SLOT(tweakMediumDecrease()));
    tweakMenu->addAction(tweakMediumDecreaseAction);
    _actionMap["tweak_medium_decrease"] = tweakMediumDecreaseAction;

    QAction *tweakMediumIncreaseAction = new QAction(tr("Medium increase"), tweakMenu);
    tweakMediumIncreaseAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::ALT, Qt::Key_0)));
    _defaultShortcuts["tweak_medium_increase"] = QList<QKeySequence>() << tweakMediumIncreaseAction->shortcut();
    connect(tweakMediumIncreaseAction, SIGNAL(triggered()), this, SLOT(tweakMediumIncrease()));
    tweakMenu->addAction(tweakMediumIncreaseAction);
    _actionMap["tweak_medium_increase"] = tweakMediumIncreaseAction;

    QAction *tweakLargeDecreaseAction = new QAction(tr("Large decrease"), tweakMenu);
    tweakLargeDecreaseAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::ALT | Qt::SHIFT, Qt::Key_9)));
    _defaultShortcuts["tweak_large_decrease"] = QList<QKeySequence>() << tweakLargeDecreaseAction->shortcut();
    connect(tweakLargeDecreaseAction, SIGNAL(triggered()), this, SLOT(tweakLargeDecrease()));
    tweakMenu->addAction(tweakLargeDecreaseAction);
    _actionMap["tweak_large_decrease"] = tweakLargeDecreaseAction;

    QAction *tweakLargeIncreaseAction = new QAction(tr("Large increase"), tweakMenu);
    tweakLargeIncreaseAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::ALT | Qt::SHIFT, Qt::Key_0)));
    _defaultShortcuts["tweak_large_increase"] = QList<QKeySequence>() << tweakLargeIncreaseAction->shortcut();
    connect(tweakLargeIncreaseAction, SIGNAL(triggered()), this, SLOT(tweakLargeIncrease()));
    tweakMenu->addAction(tweakLargeIncreaseAction);
    _actionMap["tweak_large_increase"] = tweakLargeIncreaseAction;

    toolsMB->addMenu(tweakMenu);

    // Note Duration Presets
    QMenu *noteDurationMB = new QMenu(tr("Note Duration..."), toolsMB);
    QActionGroup *noteDurationGroup = new QActionGroup(this);
    connect(noteDurationGroup, &QActionGroup::triggered, this, &MainWindow::noteDurationSelected);

    QAction *dragModeAction = new QAction(tr("Drag Mode"), this);
    dragModeAction->setShortcut(QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_QuoteLeft)));
    dragModeAction->setData(0);
    dragModeAction->setCheckable(true);
    dragModeAction->setChecked(true);
    _defaultShortcuts["duration_drag"] = QList<QKeySequence>() << dragModeAction->shortcut();
    noteDurationMB->addAction(dragModeAction);
    noteDurationGroup->addAction(dragModeAction);
    _actionMap["duration_drag"] = dragModeAction;

    noteDurationMB->addSeparator();

    QList<QString> stdNames = {
        tr("Whole Note (1/1)"), tr("Half Note (1/2)"), tr("Quarter Note (1/4)"),
        tr("8th Note (1/8)"), tr("16th Note (1/16)"), tr("32nd Note (1/32)"), tr("64th Note (1/64)")
    };
    QList<int> stdDivs = {1, 2, 4, 8, 16, 32, 64};
    QList<QKeySequence> stdShortcuts = {
        QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_1)),
        QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_2)),
        QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_3)),
        QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_4)),
        QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_5)),
        QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_6)),
        QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_7))
    };

    for (int i = 0; i < stdNames.size(); ++i) {
        int divisor = stdDivs[i];
        QAction *durationAction = new QAction(stdNames[i], this);
        durationAction->setShortcut(stdShortcuts[i]);
        durationAction->setData(divisor);
        durationAction->setCheckable(true);
        QString actionId = QString("duration_") + QString::number(divisor);
        _defaultShortcuts[actionId] = QList<QKeySequence>() << durationAction->shortcut();
        noteDurationMB->addAction(durationAction);
        noteDurationGroup->addAction(durationAction);
        _actionMap[actionId] = durationAction;
    }

    noteDurationMB->addSeparator();

    QList<QString> tupNames = {
        tr("Triplet (1/3)"), tr("Quintuplet (1/5)"), tr("Sextuplet (1/6)"),
        tr("Septuplet (1/7)"), tr("Nonuplet (1/9)"), tr("8th Triplet (1/12)"),
        tr("16th Triplet (1/24)"), tr("32nd Triplet (1/48)")
    };
    QList<int> tupDivs = {3, 5, 6, 7, 9, 12, 24, 48};
    QList<QKeySequence> tupShortcuts = {
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_1)),
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_2)),
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_3)),
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_4)),
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_5)),
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_6)),
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_7)),
        QKeySequence(QKeyCombination(Qt::ALT | Qt::SHIFT, Qt::Key_8))
    };

    for (int i = 0; i < tupNames.size(); ++i) {
        int divisor = tupDivs[i];
        QAction *durationAction = new QAction(tupNames[i], this);
        durationAction->setShortcut(tupShortcuts[i]);
        durationAction->setData(divisor);
        durationAction->setCheckable(true);
        QString actionId = QString("duration_") + QString::number(divisor);
        _defaultShortcuts[actionId] = QList<QKeySequence>() << durationAction->shortcut();
        noteDurationMB->addAction(durationAction);
        noteDurationGroup->addAction(durationAction);
        _actionMap[actionId] = durationAction;
    }

    toolsMB->addMenu(noteDurationMB);

    QAction *deleteAction = new QAction(tr("Remove events"), this);
    _activateWithSelections.append(deleteAction);
    deleteAction->setToolTip(tr("Remove selected events"));
    deleteAction->setShortcut(QKeySequence::Delete);
    _defaultShortcuts["delete"] = QList<QKeySequence>() << deleteAction->shortcut();
    Appearance::setActionIcon(deleteAction, ":/run_environment/graphics/tool/eraser.png");
    connect(deleteAction, SIGNAL(triggered()), this, SLOT(deleteSelectedEvents()));
    toolsMB->addAction(deleteAction);
    _actionMap["delete"] = deleteAction;

    toolsMB->addSeparator();

    QAction *alignLeftAction = new QAction(tr("Align left"), this);
    _activateWithSelections.append(alignLeftAction);
    alignLeftAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Left)));
    _defaultShortcuts["align_left"] = QList<QKeySequence>() << alignLeftAction->shortcut();
    Appearance::setActionIcon(alignLeftAction, ":/run_environment/graphics/tool/align_left.png");
    connect(alignLeftAction, SIGNAL(triggered()), this, SLOT(alignLeft()));
    toolsMB->addAction(alignLeftAction);
    _actionMap["align_left"] = alignLeftAction;

    QAction *alignRightAction = new QAction(tr("Align right"), this);
    _activateWithSelections.append(alignRightAction);
    Appearance::setActionIcon(alignRightAction, ":/run_environment/graphics/tool/align_right.png");
    alignRightAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Right)));
    _defaultShortcuts["align_right"] = QList<QKeySequence>() << alignRightAction->shortcut();
    connect(alignRightAction, SIGNAL(triggered()), this, SLOT(alignRight()));
    toolsMB->addAction(alignRightAction);
    _actionMap["align_right"] = alignRightAction;

    QAction *equalizeAction = new QAction(tr("Equalize selection"), this);
    _activateWithSelections.append(equalizeAction);
    Appearance::setActionIcon(equalizeAction, ":/run_environment/graphics/tool/equalize.png");
    equalizeAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Up)));
    _defaultShortcuts["equalize"] = QList<QKeySequence>() << equalizeAction->shortcut();
    connect(equalizeAction, SIGNAL(triggered()), this, SLOT(equalize()));
    toolsMB->addAction(equalizeAction);
    _actionMap["equalize"] = equalizeAction;

    toolsMB->addSeparator();

    QAction *glueNotesAction = new QAction(tr("Glue notes (same channel)"), this);
    glueNotesAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_G)));
    _defaultShortcuts["glue"] = QList<QKeySequence>() << glueNotesAction->shortcut();
    Appearance::setActionIcon(glueNotesAction, ":/run_environment/graphics/tool/glue.png");
    connect(glueNotesAction, SIGNAL(triggered()), this, SLOT(glueSelection()));
    _activateWithSelections.append(glueNotesAction);
    toolsMB->addAction(glueNotesAction);
    _actionMap["glue"] = glueNotesAction;

    QAction *glueNotesAllChannelsAction = new QAction(tr("Glue notes (all channels)"), this);
    glueNotesAllChannelsAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_G)));
    _defaultShortcuts["glue_all_channels"] = QList<QKeySequence>() << glueNotesAllChannelsAction->shortcut();
    Appearance::setActionIcon(glueNotesAllChannelsAction, ":/run_environment/graphics/tool/glue.png");
    connect(glueNotesAllChannelsAction, SIGNAL(triggered()), this, SLOT(glueSelectionAllChannels()));
    _activateWithSelections.append(glueNotesAllChannelsAction);
    toolsMB->addAction(glueNotesAllChannelsAction);
    _actionMap["glue_all_channels"] = glueNotesAllChannelsAction;

    QAction *scissorsAction = new ToolButton(new ScissorsTool(), QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_X)), toolsMB);
    _defaultShortcuts["scissors"] = QList<QKeySequence>() << scissorsAction->shortcut();
    toolsMB->addAction(scissorsAction);
    _actionMap["scissors"] = scissorsAction;

    QAction *deleteOverlapsAction = new QAction(tr("Delete overlaps"), this);
    deleteOverlapsAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_D)));
    _defaultShortcuts["delete_overlaps"] = QList<QKeySequence>() << deleteOverlapsAction->shortcut();
    Appearance::setActionIcon(deleteOverlapsAction, ":/run_environment/graphics/tool/deleteoverlap.png");
    connect(deleteOverlapsAction, SIGNAL(triggered()), this, SLOT(deleteOverlaps()));
    _activateWithSelections.append(deleteOverlapsAction);
    toolsMB->addAction(deleteOverlapsAction);
    _actionMap["delete_overlaps"] = deleteOverlapsAction;

    toolsMB->addSeparator();

    QAction *convertPitchBendAction = new QAction(tr("Convert pitch bends to notes"), this);
    convertPitchBendAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_B)));
    _defaultShortcuts["convert_pitch_bend_to_notes"] = QList<QKeySequence>() << convertPitchBendAction->shortcut();
    connect(convertPitchBendAction, SIGNAL(triggered()), this, SLOT(convertPitchBendToNotes()));
    toolsMB->addAction(convertPitchBendAction);
    _actionMap["convert_pitch_bend_to_notes"] = convertPitchBendAction;

    QAction *explodeChordsAction = new QAction(tr("Explode chords to tracks"), this);
    Appearance::setActionIcon(explodeChordsAction, ":/run_environment/graphics/tool/explode_chords_to_tracks.png");
    explodeChordsAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_E)));
    _defaultShortcuts["explode_chords_to_tracks"] = QList<QKeySequence>() << explodeChordsAction->shortcut();
    connect(explodeChordsAction, SIGNAL(triggered()), this, SLOT(explodeChordsToTracks()));
    toolsMB->addAction(explodeChordsAction);
    _actionMap["explode_chords_to_tracks"] = explodeChordsAction;

    QAction *splitChannelsAction = new QAction(tr("Split channels to tracks"), this);
    Appearance::setActionIcon(splitChannelsAction, ":/run_environment/graphics/tool/channel_split_28.png");
    splitChannelsAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_E)));
    _defaultShortcuts["split_channels_to_tracks"] = QList<QKeySequence>() << splitChannelsAction->shortcut();
    connect(splitChannelsAction, SIGNAL(triggered()), this, SLOT(splitChannelsToTracks()));
    toolsMB->addAction(splitChannelsAction);
    _actionMap["split_channels_to_tracks"] = splitChannelsAction;

    QAction *strumAction = new QAction(tr("Strum selection"), this);
    strumAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::ALT, Qt::Key_S)));
    _defaultShortcuts["strum"] = QList<QKeySequence>() << strumAction->shortcut();
    connect(strumAction, SIGNAL(triggered()), this, SLOT(strumNotes()));
    toolsMB->addAction(strumAction);
    _actionMap["strum"] = strumAction;

    toolsMB->addSeparator();

    QAction *fixFFXIVAction = new QAction(tr("Fix X|V Channels"), this);
    Appearance::setActionIcon(fixFFXIVAction, ":/run_environment/graphics/tool/ffxiv_fix.png");
    connect(fixFFXIVAction, SIGNAL(triggered()), this, SLOT(fixFFXIVChannels()));
    toolsMB->addAction(fixFFXIVAction);
    _actionMap["fix_ffxiv_channels"] = fixFFXIVAction;

    QAction *ffxivDrumSplitAction = new QAction(tr("FFXIV drum split"), this);
    Appearance::setActionIcon(ffxivDrumSplitAction, ":/run_environment/graphics/tool/ffxiv_fix_drums.png");
    connect(ffxivDrumSplitAction, SIGNAL(triggered()), this, SLOT(ffxivDrumSplit()));
    toolsMB->addAction(ffxivDrumSplitAction);
    _actionMap["ffxiv_drum_split"] = ffxivDrumSplitAction;

    // Phase 46: the monophony/overlap check used to exist only inside the
    // AI's validate_ffxiv tool - hand arrangers found those spots by hearing
    // notes go missing in game. Placed next to the fixer: check, fix, check.
    QAction *ffxivPlayabilityAction = new QAction(tr("Check FFXIV Playability..."), this);
    Appearance::setActionIcon(ffxivPlayabilityAction, ":/run_environment/graphics/tool/ffxiv_check.png");
    connect(ffxivPlayabilityAction, &QAction::triggered,
            this, &MainWindow::checkFfxivPlayability);
    toolsMB->addAction(ffxivPlayabilityAction);
    _actionMap["check_ffxiv_playability"] = ffxivPlayabilityAction;

    QAction *autoFitVoiceAction = new QAction(tr("Auto-Fit Voice Load..."), this);
    connect(autoFitVoiceAction, SIGNAL(triggered()), this, SLOT(autoFitVoiceLoad()));
    toolsMB->addAction(autoFitVoiceAction);
    _actionMap["auto_fit_voice_load"] = autoFitVoiceAction;

#ifdef FLUIDSYNTH_SUPPORT
    // Phase 39 (FFXIV-EQ-001): per-instrument volume mixer.
    // Auto-enabled only while FFXIV SoundFont Mode is active so the
    // entry doesn't confuse non-FFXIV users.
    QAction *equalizerAction = new QAction(tr("FFXIV SoundFont Equalizer..."), this);
    connect(equalizerAction, &QAction::triggered, this, &MainWindow::openFfxivEqualizer);
    toolsMB->addAction(equalizerAction);
    _actionMap["ffxiv_equalizer"] = equalizerAction;
    {
        FluidSynthEngine *engine = FluidSynthEngine::instance();
        bool ffxivOn = engine && engine->ffxivSoundFontMode();
        equalizerAction->setEnabled(ffxivOn);
        if (engine) {
            connect(engine, &FluidSynthEngine::ffxivSoundFontModeChanged,
                    equalizerAction, [equalizerAction](bool on) {
                equalizerAction->setEnabled(on);
            });
        }
    }
#endif

    toolsMB->addSeparator();

    // Lyrics submenu
    QMenu *lyricsMenu = new QMenu(tr("Lyrics..."), toolsMB);

    QAction *importSrtAction = new QAction(tr("Import Lyrics (SRT)..."), this);
    importSrtAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_L)));
    _defaultShortcuts["import_lyrics_srt"] = QList<QKeySequence>() << importSrtAction->shortcut();
    connect(importSrtAction, &QAction::triggered, this, &MainWindow::importLyricsSrt);
    lyricsMenu->addAction(importSrtAction);
    _actionMap["import_lyrics_srt"] = importSrtAction;

    QAction *importTextAction = new QAction(tr("Import Lyrics (Text)..."), this);
    connect(importTextAction, &QAction::triggered, this, &MainWindow::importLyricsText);
    lyricsMenu->addAction(importTextAction);
    _actionMap["import_lyrics_text"] = importTextAction;

    QAction *syncLyricsAction = new QAction(tr("Sync Lyrics (Tap-to-Sync)..."), this);
    connect(syncLyricsAction, &QAction::triggered, this, &MainWindow::syncLyrics);
    lyricsMenu->addAction(syncLyricsAction);
    _actionMap["sync_lyrics"] = syncLyricsAction;

    QAction *importLrcAction = new QAction(tr("Import Lyrics (LRC)..."), this);
    connect(importLrcAction, &QAction::triggered, this, &MainWindow::importLyricsLrc);
    lyricsMenu->addAction(importLrcAction);
    _actionMap["import_lyrics_lrc"] = importLrcAction;

    QAction *exportSrtAction = new QAction(tr("Export Lyrics (SRT)..."), this);
    connect(exportSrtAction, &QAction::triggered, this, &MainWindow::exportLyricsSrt);
    lyricsMenu->addAction(exportSrtAction);
    _actionMap["export_lyrics_srt"] = exportSrtAction;

    QAction *exportLrcAction = new QAction(tr("Export Lyrics (LRC)..."), this);
    connect(exportLrcAction, &QAction::triggered, this, &MainWindow::exportLyricsLrc);
    lyricsMenu->addAction(exportLrcAction);
    _actionMap["export_lyrics_lrc"] = exportLrcAction;

    lyricsMenu->addSeparator();

    QAction *embedLyricsAction = new QAction(tr("Embed Lyrics in MIDI"), this);
    connect(embedLyricsAction, &QAction::triggered, this, &MainWindow::embedLyricsInMidi);
    lyricsMenu->addAction(embedLyricsAction);
    _actionMap["embed_lyrics_midi"] = embedLyricsAction;

    lyricsMenu->addSeparator();

    QAction *clearLyricsAction = new QAction(tr("Clear All Lyrics"), this);
    connect(clearLyricsAction, &QAction::triggered, this, &MainWindow::clearAllLyrics);
    lyricsMenu->addAction(clearLyricsAction);
    _actionMap["clear_lyrics"] = clearLyricsAction;

    toolsMB->addMenu(lyricsMenu);

    toolsMB->addSeparator();

    // Phase 33 — Tempo Tools submenu
    QMenu *tempoToolsMenu = new QMenu(tr("Tempo Tools"), toolsMB);
    QAction *convertTempoAction = new QAction(tr("Convert Tempo, Preserve Duration..."), this);
    connect(convertTempoAction, SIGNAL(triggered()), this, SLOT(convertTempoPreserveDuration()));
    tempoToolsMenu->addAction(convertTempoAction);
    _actionMap["convert_tempo_preserve_duration"] = convertTempoAction;

    // Phase 49 — the repair for DAW tempo ramps exported as thousands of
    // events. Next to Convert Tempo: both live in the tempo map, and a user
    // who came here for one of them is in the right place for the other.
    QAction *thinTempoMapAction = new QAction(tr("Thin Tempo Map..."), this);
    connect(thinTempoMapAction, &QAction::triggered, this, &MainWindow::thinTempoMap);
    tempoToolsMenu->addAction(thinTempoMapAction);
    _actionMap["thin_tempo_map"] = thinTempoMapAction;

    toolsMB->addMenu(tempoToolsMenu);

    toolsMB->addSeparator();

    QAction *quantizeAction = new QAction(tr("Quantify selection"), this);
    _activateWithSelections.append(quantizeAction);
    Appearance::setActionIcon(quantizeAction, ":/run_environment/graphics/tool/quantize.png");
    quantizeAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Q)));
    _defaultShortcuts["quantize"] = QList<QKeySequence>() << quantizeAction->shortcut();
    connect(quantizeAction, SIGNAL(triggered()), this, SLOT(quantizeSelection()));
    toolsMB->addAction(quantizeAction);
    _actionMap["quantize"] = quantizeAction;

    QMenu *quantMenu = new QMenu(tr("Quantization fractions..."), viewMB);
    QActionGroup *quantGroup = new QActionGroup(viewMB);
    quantGroup->setExclusive(true);

    // Regular Notes submenu
    QMenu *quantRegularMenu = new QMenu(tr("Regular Notes"), quantMenu);
    quantMenu->addMenu(quantRegularMenu);

    for (int i = 0; i <= 5; i++) {
        QVariant variant(i);
        QString text;
        if (i == 0) {
            text = tr("Whole note");
        } else if (i == 1) {
            text = tr("Half note");
        } else if (i == 2) {
            text = tr("Quarter note");
        } else {
            int noteValue = (int) qPow(2, i);
            if (noteValue == 32) {
                text = tr("32nd note");
            } else {
                text = tr("%1th note").arg(noteValue);
            }
        }
        QAction *a = new QAction(text, this);
        a->setData(variant);
        quantGroup->addAction(a);
        quantRegularMenu->addAction(a);
        a->setCheckable(true);
        a->setChecked(i == _quantizationGrid);
    }

    quantMenu->addSeparator();

    // Triplets submenu
    QMenu *quantTripletsMenu = new QMenu(tr("Triplets"), quantMenu);
    quantMenu->addMenu(quantTripletsMenu);

    QStringList tripletNames = QStringList()
                               << tr("Whole note triplets")
                               << tr("Half note triplets")
                               << tr("Quarter note triplets")
                               << tr("8th note triplets")
                               << tr("16th note triplets")
                               << tr("32nd note triplets");

    for (int i = 0; i < tripletNames.size(); i++) {
        QAction *tripletAction = new QAction(tripletNames[i], this);
        tripletAction->setData(QVariant(-100 - i));
        quantGroup->addAction(tripletAction);
        quantTripletsMenu->addAction(tripletAction);
        tripletAction->setCheckable(true);
        tripletAction->setChecked((-100 - i) == _quantizationGrid);
    }

    quantMenu->addSeparator();

    // Other Tuplets submenu
    QMenu *quantTupletsMenu = new QMenu(tr("Other Tuplets"), quantMenu);
    quantMenu->addMenu(quantTupletsMenu);

    // Quintuplets submenu (most commonly used tuplets after triplets)
    QMenu *quantQuintupletsMenu = new QMenu(tr("Quintuplets"), quantTupletsMenu);
    quantTupletsMenu->addMenu(quantQuintupletsMenu);

    QStringList quintupletNames = QStringList()
                                  << tr("Quarter quintuplets")
                                  << tr("8th quintuplets")
                                  << tr("16th quintuplets");
    for (int i = 0; i < quintupletNames.size(); i++) {
        QAction *quintupletAction = new QAction(quintupletNames[i], this);
        quintupletAction->setData(QVariant(-202 - i));
        quantGroup->addAction(quintupletAction);
        quantQuintupletsMenu->addAction(quintupletAction);
        quintupletAction->setCheckable(true);
        quintupletAction->setChecked((-202 - i) == _quantizationGrid);
    }

    // Sextuplets submenu (for advanced users)
    QMenu *quantSextupletsMenu = new QMenu(tr("Sextuplets"), quantTupletsMenu);
    quantTupletsMenu->addMenu(quantSextupletsMenu);

    QStringList quantSextupletNames = QStringList()
                                      << tr("Quarter sextuplets")
                                      << tr("8th sextuplets");
    for (int i = 0; i < quantSextupletNames.size(); i++) {
        QAction *sextupletAction = new QAction(quantSextupletNames[i], this);
        sextupletAction->setData(QVariant(-302 - i));
        quantGroup->addAction(sextupletAction);
        quantSextupletsMenu->addAction(sextupletAction);
        sextupletAction->setCheckable(true);
        sextupletAction->setChecked((-302 - i) == _quantizationGrid);
    }

    quantMenu->addSeparator();

    // Dotted Notes submenu (important for compound meters)
    QMenu *quantDottedMenu = new QMenu(tr("Dotted Notes"), quantMenu);
    quantMenu->addMenu(quantDottedMenu);

    QStringList quantDottedNames = QStringList()
                                   << tr("Dotted quarter notes")
                                   << tr("Dotted 8th notes");
    QList<int> quantDottedValues = QList<int>() << -502 << -503;

    for (int i = 0; i < quantDottedNames.size(); i++) {
        QAction *dottedAction = new QAction(quantDottedNames[i], this);
        dottedAction->setData(QVariant(quantDottedValues[i]));
        quantGroup->addAction(dottedAction);
        quantDottedMenu->addAction(dottedAction);
        dottedAction->setCheckable(true);
        dottedAction->setChecked(quantDottedValues[i] == _quantizationGrid);
    }

    connect(quantMenu, SIGNAL(triggered(QAction*)), this, SLOT(quantizationChanged(QAction*)));
    toolsMB->addMenu(quantMenu);

    QAction *quantizeNToleAction = new QAction(tr("Quantify tuplet"), this);
    _activateWithSelections.append(quantizeNToleAction);
    quantizeNToleAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_H)));
    _defaultShortcuts["quantize_ntuplet_dialog"] = QList<QKeySequence>() << quantizeNToleAction->shortcut();
    connect(quantizeNToleAction, SIGNAL(triggered()), this, SLOT(quantizeNtoleDialog()));
    toolsMB->addAction(quantizeNToleAction);
    _actionMap["quantize_ntuplet_dialog"] = quantizeNToleAction;

    QAction *quantizeNToleActionRepeat = new QAction(tr("Repeat tuplet quantization"), this);
    _activateWithSelections.append(quantizeNToleActionRepeat);
    quantizeNToleActionRepeat->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_H)));
    _defaultShortcuts["quantize_ntuplet_repeat"] = QList<QKeySequence>() << quantizeNToleActionRepeat->shortcut();
    connect(quantizeNToleActionRepeat, SIGNAL(triggered()), this, SLOT(quantizeNtole()));
    toolsMB->addAction(quantizeNToleActionRepeat);
    _actionMap["quantize_ntuplet_repeat"] = quantizeNToleActionRepeat;

    toolsMB->addSeparator();

    QAction *transposeAction = new QAction(tr("Transpose selection"), this);
    Appearance::setActionIcon(transposeAction, ":/run_environment/graphics/tool/transpose.png");
    _activateWithSelections.append(transposeAction);
    transposeAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_T)));
    _defaultShortcuts["transpose"] = QList<QKeySequence>() << transposeAction->shortcut();
    connect(transposeAction, SIGNAL(triggered()), this, SLOT(transposeNSemitones()));
    toolsMB->addAction(transposeAction);
    _actionMap["transpose"] = transposeAction;

    QAction *transposeOctaveUpAction = new QAction(tr("Transpose octave up"), this);
    Appearance::setActionIcon(transposeOctaveUpAction, ":/run_environment/graphics/tool/transpose_up.png");
    _activateWithSelections.append(transposeOctaveUpAction);
    transposeOctaveUpAction->setShortcut(QKeySequence(QKeyCombination(Qt::SHIFT, Qt::Key_Up)));
    _defaultShortcuts["transpose_up"] = QList<QKeySequence>() << transposeOctaveUpAction->shortcut();
    connect(transposeOctaveUpAction, SIGNAL(triggered()), this, SLOT(transposeSelectedNotesOctaveUp()));
    toolsMB->addAction(transposeOctaveUpAction);
    _actionMap["transpose_up"] = transposeOctaveUpAction;

    QAction *transposeOctaveDownAction = new QAction(tr("Transpose octave down"), this);
    Appearance::setActionIcon(transposeOctaveDownAction, ":/run_environment/graphics/tool/transpose_down.png");
    _activateWithSelections.append(transposeOctaveDownAction);
    transposeOctaveDownAction->setShortcut(QKeySequence(QKeyCombination(Qt::SHIFT, Qt::Key_Down)));
    _defaultShortcuts["transpose_down"] = QList<QKeySequence>() << transposeOctaveDownAction->shortcut();
    connect(transposeOctaveDownAction, SIGNAL(triggered()), this, SLOT(transposeSelectedNotesOctaveDown()));
    toolsMB->addAction(transposeOctaveDownAction);
    _actionMap["transpose_down"] = transposeOctaveDownAction;

    toolsMB->addSeparator();

    QAction *addTrackAction = new QAction(tr("Add track"), toolsMB);
    toolsMB->addAction(addTrackAction);
    connect(addTrackAction, SIGNAL(triggered()), this, SLOT(addTrack()));

    toolsMB->addSeparator();

    _deleteChannelMenu = new QMenu(tr("Remove events from channel..."), toolsMB);
    toolsMB->addMenu(_deleteChannelMenu);
    connect(_deleteChannelMenu, SIGNAL(triggered(QAction*)), this, SLOT(deleteChannel(QAction*)));

    for (int i = 0; i < 16; i++) {
        QVariant variant(i);
        QAction *delChannelAction = new QAction(QString::number(i), this);
        delChannelAction->setData(variant);
        _deleteChannelMenu->addAction(delChannelAction);
    }

    _moveSelectedEventsToChannelMenu = new QMenu(tr("Move events to channel..."), editMB);
    toolsMB->addMenu(_moveSelectedEventsToChannelMenu);
    connect(_moveSelectedEventsToChannelMenu, SIGNAL(triggered(QAction*)), this, SLOT(moveSelectedEventsToChannel(QAction*)));

    for (int i = 0; i < 16; i++) {
        QVariant variant(i);
        QAction *moveToChannelAction = new QAction(QString::number(i), this);
        moveToChannelAction->setData(variant);
        _moveSelectedEventsToChannelMenu->addAction(moveToChannelAction);
    }

    _moveSelectedEventsToTrackMenu = new QMenu(tr("Move events to track..."), editMB);
    toolsMB->addMenu(_moveSelectedEventsToTrackMenu);
    connect(_moveSelectedEventsToTrackMenu, SIGNAL(triggered(QAction*)), this, SLOT(moveSelectedEventsToTrack(QAction*)));

    // Phase 36 -- Copy to Channel / Copy to Track. Same Tools-menu slot,
    // disabled when the selection is empty (added to _activateWithSelections
    // below). Track menu is repopulated from updateTrackMenu().
    _copySelectedEventsToChannelMenu = new QMenu(tr("Copy events to channel..."), editMB);
    toolsMB->addMenu(_copySelectedEventsToChannelMenu);
    connect(_copySelectedEventsToChannelMenu, SIGNAL(triggered(QAction*)),
            this, SLOT(copySelectedEventsToChannel(QAction*)));
    for (int i = 0; i < 16; i++) {
        QVariant variant(i);
        QAction *copyToChannelAction = new QAction(QString::number(i), this);
        copyToChannelAction->setData(variant);
        _copySelectedEventsToChannelMenu->addAction(copyToChannelAction);
    }

    _copySelectedEventsToTrackMenu = new QMenu(tr("Copy events to track..."), editMB);
    toolsMB->addMenu(_copySelectedEventsToTrackMenu);
    connect(_copySelectedEventsToTrackMenu, SIGNAL(triggered(QAction*)),
            this, SLOT(copySelectedEventsToTrack(QAction*)));

    toolsMB->addSeparator();

    QAction *setFileLengthMs = new QAction(tr("Set file duration"), this);
    connect(setFileLengthMs, SIGNAL(triggered()), this, SLOT(setFileLengthMs()));
    toolsMB->addAction(setFileLengthMs);

    QAction *scaleSelection = new QAction(tr("Scale events"), this);
    _activateWithSelections.append(scaleSelection);
    connect(scaleSelection, SIGNAL(triggered()), this, SLOT(scaleSelection()));
    toolsMB->addAction(scaleSelection);
    _actionMap["scale_selection"] = scaleSelection;

    toolsMB->addSeparator();

    QAction *magnetAction = new QAction(tr("Magnet"), editMB);
    toolsMB->addAction(magnetAction);
    magnetAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_M)));
    _defaultShortcuts["magnet"] = QList<QKeySequence>() << magnetAction->shortcut();
    Appearance::setActionIcon(magnetAction, ":/run_environment/graphics/tool/magnet.png");
    magnetAction->setCheckable(true);
    magnetAction->setChecked(false);
    magnetAction->setChecked(EventTool::magnetEnabled());
    connect(magnetAction, SIGNAL(toggled(bool)), this, SLOT(enableMagnet(bool)));
    _actionMap["magnet"] = magnetAction;

    // View
    QMenu *zoomMenu = new QMenu(tr("Zoom..."), viewMB);
    QAction *zoomHorOutAction = new QAction(tr("Horizontal out"), this);
    zoomHorOutAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Minus)));
    _defaultShortcuts["zoom_hor_out"] = QList<QKeySequence>() << zoomHorOutAction->shortcut();
    Appearance::setActionIcon(zoomHorOutAction, ":/run_environment/graphics/tool/zoom_hor_out.png");
    connect(zoomHorOutAction, &QAction::triggered, this, [this] { zoomActiveView("zoomHorOut"); });
    zoomMenu->addAction(zoomHorOutAction);
    _actionMap["zoom_hor_out"] = zoomHorOutAction;

    QAction *zoomHorInAction = new QAction(tr("Horizontal in"), this);
    Appearance::setActionIcon(zoomHorInAction, ":/run_environment/graphics/tool/zoom_hor_in.png");
    zoomHorInAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Equal)));
    _defaultShortcuts["zoom_hor_in"] = QList<QKeySequence>() << zoomHorInAction->shortcut();
    connect(zoomHorInAction, &QAction::triggered, this, [this] { zoomActiveView("zoomHorIn"); });
    zoomMenu->addAction(zoomHorInAction);
    _actionMap["zoom_hor_in"] = zoomHorInAction;

    QAction *zoomVerOutAction = new QAction(tr("Vertical out"), this);
    Appearance::setActionIcon(zoomVerOutAction, ":/run_environment/graphics/tool/zoom_ver_out.png");
    zoomVerOutAction->setShortcut(QKeySequence(QKeyCombination(Qt::SHIFT, Qt::Key_Minus)));
    _defaultShortcuts["zoom_ver_out"] = QList<QKeySequence>() << zoomVerOutAction->shortcut();
    connect(zoomVerOutAction, &QAction::triggered, this, [this] { zoomActiveView("zoomVerOut"); });
    zoomMenu->addAction(zoomVerOutAction);
    _actionMap["zoom_ver_out"] = zoomVerOutAction;

    QAction *zoomVerInAction = new QAction(tr("Vertical in"), this);
    Appearance::setActionIcon(zoomVerInAction, ":/run_environment/graphics/tool/zoom_ver_in.png");
    zoomVerInAction->setShortcut(QKeySequence(QKeyCombination(Qt::SHIFT, Qt::Key_Equal)));
    _defaultShortcuts["zoom_ver_in"] = QList<QKeySequence>() << zoomVerInAction->shortcut();
    connect(zoomVerInAction, &QAction::triggered, this, [this] { zoomActiveView("zoomVerIn"); });
    zoomMenu->addAction(zoomVerInAction);
    _actionMap["zoom_ver_in"] = zoomVerInAction;

    zoomMenu->addSeparator();

    QAction *zoomStdAction = new QAction(tr("Restore default zoom"), this);
    zoomStdAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Backspace)));
    _defaultShortcuts["zoom_std"] = QList<QKeySequence>() << zoomStdAction->shortcut();
    connect(zoomStdAction, &QAction::triggered, this, [this] { zoomActiveView("zoomStd"); });
    zoomMenu->addAction(zoomStdAction);
    _actionMap["zoom_std"] = zoomStdAction;

    QAction *zoomFitAction = new QAction(tr("Zoom to fit"), this);
    zoomFitAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_F)));
    _defaultShortcuts["zoom_fit"] = QList<QKeySequence>() << zoomFitAction->shortcut();
    connect(zoomFitAction, &QAction::triggered, this, &MainWindow::zoomToFit);
    zoomMenu->addAction(zoomFitAction);
    _actionMap["zoom_fit"] = zoomFitAction;

    viewMB->addMenu(zoomMenu);

    viewMB->addSeparator();

    QAction *resetViewAction = new QAction(tr("Reset view"), this);
    resetViewAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT, Qt::Key_Backspace)));
    _defaultShortcuts["reset_view"] = QList<QKeySequence>() << resetViewAction->shortcut();
    resetViewAction->setToolTip(tr("Reset zoom, scroll position, and cursor to defaults"));
    connect(resetViewAction, SIGNAL(triggered()), this, SLOT(resetView()));
    viewMB->addAction(resetViewAction);
    _actionMap["reset_view"] = resetViewAction;

    viewMB->addSeparator();

    // Phase 28: side-by-side compare view (read-only second document).
    QAction *compareViewAction = new QAction(tr("Compare View (side by side)"), this);
    compareViewAction->setToolTip(tr("Show another open document next to the editor for comparison"));
    connect(compareViewAction, &QAction::triggered, this, &MainWindow::toggleCompareView);
    viewMB->addAction(compareViewAction);
    _actionMap["compare_view"] = compareViewAction;

    viewMB->addSeparator();

    viewMB->addAction(_allChannelsVisible);
    viewMB->addAction(_allChannelsInvisible);
    viewMB->addAction(_allTracksVisible);
    viewMB->addAction(_allTracksInvisible);

    viewMB->addSeparator();

    // MidiPilot toggle
    _toggleMidiPilotAction = _midiPilotDock->toggleViewAction();
    _toggleMidiPilotAction->setText(tr("MidiPilot"));
    Appearance::setActionIcon(_toggleMidiPilotAction, ":/run_environment/graphics/tool/midipilot.png");
    _toggleMidiPilotAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_I));
    _defaultShortcuts["toggle_midipilot"] = QList<QKeySequence>() << _toggleMidiPilotAction->shortcut();
    _toggleMidiPilotAction->setToolTip(tr("Toggle MidiPilot AI assistant panel (%1)")
                                           .arg(QKeySequence(Qt::CTRL | Qt::Key_I).toString(QKeySequence::NativeText)));
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    _toggleMidiPilotAction->setToolTip(tr("Toggle the MidiPilot dock - the AI chat and the Song Plan, MidiCreator, "
                                          "Transcribe and Monitor tabs (%1)")
                                           .arg(QKeySequence(Qt::CTRL | Qt::Key_I).toString(QKeySequence::NativeText)));
#endif
    connect(_toggleMidiPilotAction, &QAction::triggered, this, [this](bool checked) {
        if (checked && _midiPilotWidget) {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
            // the dock reopens on the tab it was closed on: the input to type into is the chat's
            if (_midiPilotTabs) _midiPilotTabs->setCurrentWidget(_midiPilotWidget);
#endif
            _midiPilotWidget->focusInput();
        }
    });
    viewMB->addAction(_toggleMidiPilotAction);
    _actionMap["toggle_midipilot"] = _toggleMidiPilotAction;

#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // The dock's other tabs by name - reachable from the menu, and in _actionMap so
    // that they can get a shortcut or a toolbar button like any other action.
    {
        struct DockTab {
            const char *id;
            QString text;
            QString tip;
            QWidget *tab;
        };
        const QList<DockTab> dockTabs = {
            {"show_song_plan", tr("Song Plan"), tr("Show the Song Plan tab: a whole song from a description"),
             _songPlanWidget},
            {"show_midicreator", tr("MidiCreator"),
             tr("Show the MidiCreator tab: continue, compose and re-pitch with MIDI models"), _midiCreatorWidget},
            {"show_transcribe", tr("Transcribe"), tr("Show the Transcribe tab: a recording to MIDI on this PC"),
             _transcribeWidget},
            {"show_monitor", tr("Monitor", "tab name: the resource monitor"),
             tr("Show the Monitor tab: processor, memory and graphics card, and what local models use"),
             _resourceMonitor},
        };
        for (const DockTab &d : dockTabs) {
            if (!d.tab) continue;
            QAction *action = new QAction(d.text, this);
            action->setStatusTip(d.tip);
            action->setToolTip(d.tip);
            QWidget *tab = d.tab;
            connect(action, &QAction::triggered, this, [this, tab]() { showDockTab(tab); });
            viewMB->addAction(action);
            _actionMap[QString::fromLatin1(d.id)] = action;
        }
    }
#endif

    // Lyric Timeline toggle
    _toggleLyricTimeline = new QAction(tr("Lyric Timeline"), this);
    _toggleLyricTimeline->setCheckable(true);
    _toggleLyricTimeline->setChecked(_lyricArea->isVisible());
    _toggleLyricTimeline->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_L));
    _defaultShortcuts["toggle_lyric_timeline"] = QList<QKeySequence>() << _toggleLyricTimeline->shortcut();
    _toggleLyricTimeline->setToolTip(tr("Toggle Lyric Timeline panel (Ctrl+L)"));
    connect(_toggleLyricTimeline, &QAction::toggled, this, [this](bool checked) {
        _lyricArea->setVisible(checked);
    });
    viewMB->addAction(_toggleLyricTimeline);
    _actionMap["toggle_lyric_timeline"] = _toggleLyricTimeline;

    // Phase 32.2 (matrix tint overlay) was removed in v1.5.4 — too noisy /
    // visually unreadable on dense scores.  The voice-load lane below the
    // velocity lane (Phase 32.3) remains the primary visualiser.  We still
    // make sure the overlay is force-disabled at startup so any leftover
    // state on existing installs cannot re-tint the piano roll.
    if (mw_matrixWidget) mw_matrixWidget->setShowVoiceLoadOverlay(false);
    {
        auto sPtr = AppPaths::settings();
        QSettings &s = *sPtr;
        s.remove("View/showVoiceLoad");
    }

    // Phase 32.3: voice-load lane toggle.
    // 1.6.1 (UX-VOICE-LANE-002): two cooperating switches now drive the
    // lane's visibility, combined via OR in updateVoiceLaneVisibility():
    //   1. "Show FFXIV Voice Lane"            (View/showVoiceLane,            default off)
    //         -> always show the lane regardless of FFXIV SoundFont Mode.
    //   2. "Auto-show with FFXIV SoundFont Mode" (View/voiceLaneAutoFollowFfxiv, default on)
    //         -> show the lane while FFXIV mode is on, hide it when off.
    //   With both unchecked the lane stays hidden until the user opts back in.
    _toggleVoiceLaneAction = new QAction(tr("Show FFXIV Voice Lane"), this);
    _toggleVoiceLaneAction->setCheckable(true);
    {
        auto _vlSettingsPtr = AppPaths::settings();
        QSettings &_vlSettings = *_vlSettingsPtr;
        _toggleVoiceLaneAction->setChecked(_vlSettings.value("View/showVoiceLane", false).toBool());
    }
    _toggleVoiceLaneAction->setToolTip(tr(
        "Always show the voice-load graph beneath the piano roll.\n"
        "Plots the simultaneous voice count vs the FFXIV 16-voice ceiling."));
    connect(_toggleVoiceLaneAction, &QAction::toggled, this, [this](bool checked) {
        auto sPtr = AppPaths::settings();
        QSettings &s = *sPtr;
        s.setValue("View/showVoiceLane", checked);
        updateVoiceLaneVisibility();
    });
    viewMB->addAction(_toggleVoiceLaneAction);
    _actionMap["view_voice_lane"] = _toggleVoiceLaneAction;

    // 1.6.1 (UX-VOICE-LANE-002): companion auto-follow toggle.
    _voiceLaneAutoFollowAction = new QAction(tr("Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode"), this);
    _voiceLaneAutoFollowAction->setCheckable(true);
    {
        auto _vlSettingsPtr = AppPaths::settings();
        QSettings &_vlSettings = *_vlSettingsPtr;
        _voiceLaneAutoFollowAction->setChecked(_vlSettings.value("View/voiceLaneAutoFollowFfxiv", true).toBool());
    }
    _voiceLaneAutoFollowAction->setToolTip(tr(
        "When enabled, the FFXIV Voice Lane appears automatically while\n"
        "FFXIV SoundFont Mode is on and hides again when you turn it off.\n"
        "Independent of the explicit \"Show FFXIV Voice Lane\" toggle above."));
    connect(_voiceLaneAutoFollowAction, &QAction::toggled, this, [this](bool checked) {
        auto sPtr = AppPaths::settings();
        QSettings &s = *sPtr;
        s.setValue("View/voiceLaneAutoFollowFfxiv", checked);
        updateVoiceLaneVisibility();
    });
    viewMB->addAction(_voiceLaneAutoFollowAction);
    _actionMap["view_voice_lane_auto"] = _voiceLaneAutoFollowAction;

#ifdef FLUIDSYNTH_SUPPORT
    // 1.6.1 (UX-VOICE-LANE-002): listen for the FFXIV SoundFont Mode flip
    // (toolbar XIV button, settings checkbox, or programmatic) and reapply
    // the visibility rule. Idempotent when auto-follow is off.
    if (FluidSynthEngine *engine = FluidSynthEngine::instance()) {
        connect(engine, &FluidSynthEngine::ffxivSoundFontModeChanged,
                this, [this](bool /*on*/) { updateVoiceLaneVisibility(); });
    }
#endif

    // Apply the rule once now that both actions exist.
    updateVoiceLaneVisibility();

    viewMB->addSeparator();

    QMenu *colorMenu = new QMenu(tr("Colors..."), viewMB);
    _colorsByChannel = new QAction(tr("From channels"), this);
    _colorsByChannel->setCheckable(true);
    connect(_colorsByChannel, SIGNAL(triggered()), this, SLOT(colorsByChannel()));
    colorMenu->addAction(_colorsByChannel);

    _colorsByTracks = new QAction(tr("From tracks"), this);
    _colorsByTracks->setCheckable(true);
    connect(_colorsByTracks, SIGNAL(triggered()), this, SLOT(colorsByTrack()));
    colorMenu->addAction(_colorsByTracks);

    viewMB->addMenu(colorMenu);

    viewMB->addSeparator();

    QMenu *divMenu = new QMenu(tr("Raster..."), viewMB);
    QActionGroup *divGroup = new QActionGroup(viewMB);
    divGroup->setExclusive(true);

    // Off option
    QAction *offAction = new QAction(tr("Off"), this);
    offAction->setData(QVariant(-1));
    divGroup->addAction(offAction);
    divMenu->addAction(offAction);
    offAction->setCheckable(true);
    offAction->setChecked(-1 == mw_matrixWidget->div());

    divMenu->addSeparator();

    // Regular Notes submenu
    QMenu *regularMenu = new QMenu(tr("Regular Notes"), divMenu);
    divMenu->addMenu(regularMenu);

    for (int i = 0; i <= 5; i++) {
        QVariant variant(i);
        QString text;
        if (i == 0) {
            text = tr("Whole note");
        } else if (i == 1) {
            text = tr("Half note");
        } else if (i == 2) {
            text = tr("Quarter note");
        } else {
            int noteValue = (int) qPow(2, i);
            if (noteValue == 32) {
                text = tr("32nd note");
            } else {
                text = tr("%1th note").arg(noteValue);
            }
        }
        QAction *a = new QAction(text, this);
        a->setData(variant);
        divGroup->addAction(a);
        regularMenu->addAction(a);
        a->setCheckable(true);
        a->setChecked(i == mw_matrixWidget->div());
    }

    divMenu->addSeparator();

    // Triplets submenu
    QMenu *tripletsMenu = new QMenu(tr("Triplets"), divMenu);
    divMenu->addMenu(tripletsMenu);

    QStringList rasterTripletNames = QStringList()
                                     << tr("Whole note triplets")
                                     << tr("Half note triplets")
                                     << tr("Quarter note triplets")
                                     << tr("8th note triplets")
                                     << tr("16th note triplets")
                                     << tr("32nd note triplets");

    for (int i = 0; i < rasterTripletNames.size(); i++) {
        QAction *tripletAction = new QAction(rasterTripletNames[i], this);
        tripletAction->setData(QVariant(-100 - i));
        divGroup->addAction(tripletAction);
        tripletsMenu->addAction(tripletAction);
        tripletAction->setCheckable(true);
        tripletAction->setChecked((-100 - i) == mw_matrixWidget->div());
    }

    divMenu->addSeparator();

    // Other Tuplets submenu
    QMenu *tupletsMenu = new QMenu(tr("Other Tuplets"), divMenu);
    divMenu->addMenu(tupletsMenu);

    // Quintuplets submenu
    QMenu *quintupletsMenu = new QMenu(tr("Quintuplets"), tupletsMenu);
    tupletsMenu->addMenu(quintupletsMenu);

    QStringList rasterQuintupletNames = QStringList()
                                        << tr("Quarter quintuplets")
                                        << tr("8th quintuplets")
                                        << tr("16th quintuplets");
    for (int i = 0; i < rasterQuintupletNames.size(); i++) {
        QAction *quintupletAction = new QAction(rasterQuintupletNames[i], this);
        quintupletAction->setData(QVariant(-202 - i)); // -202, -203, -204
        divGroup->addAction(quintupletAction);
        quintupletsMenu->addAction(quintupletAction);
        quintupletAction->setCheckable(true);
        quintupletAction->setChecked((-202 - i) == mw_matrixWidget->div());
    }

    // Sextuplets submenu
    QMenu *sextupletsMenu = new QMenu(tr("Sextuplets"), tupletsMenu);
    tupletsMenu->addMenu(sextupletsMenu);

    QStringList rasterSextupletNames = QStringList()
                                       << tr("Quarter sextuplets")
                                       << tr("8th sextuplets")
                                       << tr("16th sextuplets");
    for (int i = 0; i < rasterSextupletNames.size(); i++) {
        QAction *sextupletAction = new QAction(rasterSextupletNames[i], this);
        sextupletAction->setData(QVariant(-302 - i)); // -302, -303, -304
        divGroup->addAction(sextupletAction);
        sextupletsMenu->addAction(sextupletAction);
        sextupletAction->setCheckable(true);
        sextupletAction->setChecked((-302 - i) == mw_matrixWidget->div());
    }

    // Septuplets submenu
    QMenu *septupletsMenu = new QMenu(tr("Septuplets"), tupletsMenu);
    tupletsMenu->addMenu(septupletsMenu);

    QStringList rasterSeptupletNames = QStringList()
                                       << tr("Quarter septuplets")
                                       << tr("8th septuplets")
                                       << tr("16th septuplets");
    for (int i = 0; i < rasterSeptupletNames.size(); i++) {
        QAction *septupletAction = new QAction(rasterSeptupletNames[i], this);
        septupletAction->setData(QVariant(-402 - i)); // -402, -403, -404
        divGroup->addAction(septupletAction);
        septupletsMenu->addAction(septupletAction);
        septupletAction->setCheckable(true);
        septupletAction->setChecked((-402 - i) == mw_matrixWidget->div());
    }

    divMenu->addSeparator();

    // Dotted Notes submenu
    QMenu *dottedMenu = new QMenu(tr("Dotted Notes"), divMenu);
    divMenu->addMenu(dottedMenu);

    // Regular dotted notes
    QStringList rasterDottedNames = QStringList()
                                    << tr("Dotted half notes")
                                    << tr("Dotted quarter notes")
                                    << tr("Dotted 8th notes");
    QList<int> rasterDottedValues = QList<int>() << -501 << -502 << -503;

    for (int i = 0; i < rasterDottedNames.size(); i++) {
        QAction *dottedAction = new QAction(rasterDottedNames[i], this);
        dottedAction->setData(QVariant(rasterDottedValues[i]));
        divGroup->addAction(dottedAction);
        dottedMenu->addAction(dottedAction);
        dottedAction->setCheckable(true);
        dottedAction->setChecked(rasterDottedValues[i] == mw_matrixWidget->div());
    }

    dottedMenu->addSeparator();

    // Double dotted notes (1.75x duration)
    QAction *doubleDottedQuarter = new QAction(tr("Double dotted quarters"), this);
    doubleDottedQuarter->setData(QVariant(-602));
    divGroup->addAction(doubleDottedQuarter);
    dottedMenu->addAction(doubleDottedQuarter);
    doubleDottedQuarter->setCheckable(true);
    doubleDottedQuarter->setChecked(-602 == mw_matrixWidget->div());

    connect(divMenu, SIGNAL(triggered(QAction*)), this, SLOT(divChanged(QAction*)));
    viewMB->addMenu(divMenu);

    // Playback
    QAction *playStopAction = new QAction(tr("Play / Stop"), this);
    QList<QKeySequence> playStopActionShortcuts;
    playStopActionShortcuts << QKeySequence(Qt::Key_Space)
                            << QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_P));
    playStopAction->setShortcuts(playStopActionShortcuts);
    _defaultShortcuts["play_stop"] = playStopActionShortcuts;
    connect(playStopAction, SIGNAL(triggered()), this, SLOT(playStop()));
    playbackMB->addAction(playStopAction);
    _actionMap["play_stop"] = playStopAction;

    QAction *playAction = new QAction(tr("Play"), this);
    Appearance::setActionIcon(playAction, ":/run_environment/graphics/tool/play.png");
    connect(playAction, SIGNAL(triggered()), this, SLOT(play()));
    playbackMB->addAction(playAction);
    _actionMap["play"] = playAction;

    QAction *pauseAction = new QAction(tr("Pause"), this);
    Appearance::setActionIcon(pauseAction, ":/run_environment/graphics/tool/pause.png");
#ifdef Q_OS_MAC
    pauseAction->setShortcut(QKeySequence(QKeyCombination(Qt::META, Qt::Key_Space)));
#else
    pauseAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_Space)));
#endif
    _defaultShortcuts["pause"] = QList<QKeySequence>() << pauseAction->shortcut();
    connect(pauseAction, SIGNAL(triggered()), this, SLOT(pause()));
    playbackMB->addAction(pauseAction);
    _actionMap["pause"] = pauseAction;

    QAction *recAction = new QAction(tr("Record"), this);
    Appearance::setActionIcon(recAction, ":/run_environment/graphics/tool/record.png");
    recAction->setShortcut(QKeySequence(QKeyCombination(Qt::CTRL, Qt::Key_R)));
    _defaultShortcuts["record"] = QList<QKeySequence>() << recAction->shortcut();
    connect(recAction, SIGNAL(triggered()), this, SLOT(record()));
    playbackMB->addAction(recAction);
    _actionMap["record"] = recAction;

    QAction *stopAction = new QAction(tr("Stop"), this);
    Appearance::setActionIcon(stopAction, ":/run_environment/graphics/tool/stop.png");
    connect(stopAction, SIGNAL(triggered()), this, SLOT(stop()));
    playbackMB->addAction(stopAction);
    _actionMap["stop"] = stopAction;

    playbackMB->addSeparator();

    QAction *backToBeginAction = new QAction(tr("Back to begin"), this);
    Appearance::setActionIcon(backToBeginAction, ":/run_environment/graphics/tool/back_to_begin.png");
    QList<QKeySequence> backToBeginActionShortcuts;
    backToBeginActionShortcuts << QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_Up))
                               << QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_Home))
                               << QKeySequence(QKeyCombination(Qt::SHIFT, Qt::Key_J));
    backToBeginAction->setShortcuts(backToBeginActionShortcuts);
    _defaultShortcuts["back_to_begin"] = backToBeginActionShortcuts;
    connect(backToBeginAction, SIGNAL(triggered()), this, SLOT(backToBegin()));
    playbackMB->addAction(backToBeginAction);
    _actionMap["back_to_begin"] = backToBeginAction;

    QAction *backAction = new QAction(tr("Previous measure"), this);
    Appearance::setActionIcon(backAction, ":/run_environment/graphics/tool/back.png");
    QList<QKeySequence> backActionShortcuts;
    backActionShortcuts << QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_Left));
    backAction->setShortcuts(backActionShortcuts);
    _defaultShortcuts["back"] = backActionShortcuts;
    connect(backAction, SIGNAL(triggered()), this, SLOT(back()));
    playbackMB->addAction(backAction);
    _actionMap["back"] = backAction;

    QAction *forwAction = new QAction(tr("Next measure"), this);
    Appearance::setActionIcon(forwAction, ":/run_environment/graphics/tool/forward.png");
    QList<QKeySequence> forwActionShortcuts;
    forwActionShortcuts << QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_Right));
    forwAction->setShortcuts(forwActionShortcuts);
    _defaultShortcuts["forward"] = forwActionShortcuts;
    connect(forwAction, SIGNAL(triggered()), this, SLOT(forward()));
    playbackMB->addAction(forwAction);
    _actionMap["forward"] = forwAction;

    playbackMB->addSeparator();

    QAction *backMarkerAction = new QAction(tr("Previous marker"), this);
    Appearance::setActionIcon(backMarkerAction, ":/run_environment/graphics/tool/back_marker.png");
    QList<QKeySequence> backMarkerActionShortcuts;
    backMarkerAction->setShortcut(QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_Comma)));
    _defaultShortcuts["back_marker"] = QList<QKeySequence>() << backMarkerAction->shortcut();
    connect(backMarkerAction, SIGNAL(triggered()), this, SLOT(backMarker()));
    playbackMB->addAction(backMarkerAction);
    _actionMap["back_marker"] = backMarkerAction;

    QAction *forwMarkerAction = new QAction(tr("Next marker"), this);
    Appearance::setActionIcon(forwMarkerAction, ":/run_environment/graphics/tool/forward_marker.png");
    QList<QKeySequence> forwMarkerActionShortcuts;
    forwMarkerAction->setShortcut(QKeySequence(QKeyCombination(Qt::ALT, Qt::Key_Period)));
    _defaultShortcuts["forward_marker"] = QList<QKeySequence>() << forwMarkerAction->shortcut();
    connect(forwMarkerAction, SIGNAL(triggered()), this, SLOT(forwardMarker()));
    playbackMB->addAction(forwMarkerAction);
    _actionMap["forward_marker"] = forwMarkerAction;

    playbackMB->addSeparator();

    QMenu *speedMenu = new QMenu(tr("Playback speed..."));
    connect(speedMenu, SIGNAL(triggered(QAction*)), this, SLOT(setSpeed(QAction*)));

    QList<double> speeds;
    speeds.append(0.25);
    speeds.append(0.5);
    speeds.append(0.75);
    speeds.append(1);
    speeds.append(1.25);
    speeds.append(1.5);
    speeds.append(1.75);
    speeds.append(2);
    QActionGroup *speedGroup = new QActionGroup(this);
    speedGroup->setExclusive(true);

    foreach(double s, speeds) {
        QAction *speedAction = new QAction(QLocale().toString(s), this);  // shown: the locale's decimal mark
        speedAction->setData(QVariant::fromValue(s));
        speedMenu->addAction(speedAction);
        speedGroup->addAction(speedAction);
        speedAction->setCheckable(true);
        speedAction->setChecked(s == 1);
    }

    playbackMB->addMenu(speedMenu);

    playbackMB->addSeparator();

    playbackMB->addAction(_allChannelsAudible);
    playbackMB->addAction(_allChannelsMute);
    playbackMB->addAction(_allTracksAudible);
    playbackMB->addAction(_allTracksMute);

    playbackMB->addSeparator();

    QAction *lockAction = new QAction(tr("Lock screen while playing"), this);
    Appearance::setActionIcon(lockAction, ":/run_environment/graphics/tool/screen_unlocked.png");
    lockAction->setCheckable(true);
    connect(lockAction, SIGNAL(toggled(bool)), this, SLOT(screenLockPressed(bool)));
    playbackMB->addAction(lockAction);
    lockAction->setChecked(mw_matrixWidget->screenLocked());
    _actionMap["lock"] = lockAction;

    QAction *metronomeAction = new QAction(tr("Metronome"), this);
    Appearance::setActionIcon(metronomeAction, ":/run_environment/graphics/tool/metronome.png");
    metronomeAction->setCheckable(true);
    metronomeAction->setChecked(Metronome::enabled());
    connect(metronomeAction, SIGNAL(toggled(bool)), this, SLOT(enableMetronome(bool)));
    playbackMB->addAction(metronomeAction);
    _actionMap["metronome"] = metronomeAction;

    QAction *pianoEmulationAction = new QAction(tr("Piano emulation"), this);
    pianoEmulationAction->setCheckable(true);
    pianoEmulationAction->setChecked(mw_matrixWidget->getPianoEmulation());
    connect(pianoEmulationAction, SIGNAL(toggled(bool)), this, SLOT(togglePianoEmulation(bool)));
    playbackMB->addAction(pianoEmulationAction);

    // Midi
    QAction *configAction2 = new QAction(tr("Settings"), this);
    Appearance::setActionIcon(configAction2, ":/run_environment/graphics/tool/config.png");
    connect(configAction2, SIGNAL(triggered()), this, SLOT(openConfig()));
    midiMB->addAction(configAction2);

    QAction *thruAction = new QAction(tr("Connect Midi In/Out"), this);
    Appearance::setActionIcon(thruAction, ":/run_environment/graphics/tool/connection.png");
    thruAction->setCheckable(true);
    thruAction->setChecked(MidiInput::thru());
    connect(thruAction, SIGNAL(toggled(bool)), this, SLOT(enableThru(bool)));
    midiMB->addAction(thruAction);
    _actionMap["thru"] = thruAction;

    midiMB->addSeparator();

    QAction *panicAction = new QAction(tr("Midi panic"), this);
    Appearance::setActionIcon(panicAction, ":/run_environment/graphics/tool/panic.png");
    panicAction->setShortcut(QKeySequence(Qt::Key_Escape));
    _defaultShortcuts["panic"] = QList<QKeySequence>() << panicAction->shortcut();
    connect(panicAction, SIGNAL(triggered()), this, SLOT(panic()));
    midiMB->addAction(panicAction);
    _actionMap["panic"] = panicAction;

    // Help
    QAction *aboutAction = new QAction(tr("About MidiEditor"), this);
    connect(aboutAction, SIGNAL(triggered()), this, SLOT(about()));
    helpMB->addAction(aboutAction);

    QAction *manualAction = new QAction(tr("Manual"), this);
    connect(manualAction, SIGNAL(triggered()), this, SLOT(manual()));
    helpMB->addAction(manualAction);

    QAction *checkUpdatesAction = new QAction(tr("Check for updates"), this);
    connect(checkUpdatesAction, &QAction::triggered, this, [this](){ checkForUpdates(false); });
    helpMB->addAction(checkUpdatesAction);

#ifdef MIDIEDITOR_WEBRTC_ENABLED
    // Phase 9.6 / §11.10g: developer-only WebRTC diagnostics. End users
    // get the production-handshake "Test connection" button in
    // Settings → Collaboration instead. These two entries appear only
    // when MIDIEDITOR_DEV is set in the environment so contributors can
    // flip them on without rebuilding.
    if (qEnvironmentVariableIsSet("MIDIEDITOR_DEV")) {
        helpMB->addSeparator();
        QAction *webrtcSmokeAction = new QAction(tr("WebRTC STUN Test (debug)"), this);
        connect(webrtcSmokeAction, &QAction::triggered, this, [this]() {
            WebRtcSmokeTest::runStunPing();
            QMessageBox::information(this, tr("WebRTC STUN Test"),
                tr("ICE gathering started. Watch the log for 'midieditor.collab.rtc.smoke' "
                   "entries — a candidate with 'typ srflx' confirms STUN works."));
        });
        helpMB->addAction(webrtcSmokeAction);

        QAction *webrtcLoopbackAction = new QAction(tr("WebRTC Loopback Test (debug)"), this);
        connect(webrtcLoopbackAction, &QAction::triggered, this, [this]() {
            WebRtcSmokeTest::runLoopback();
            QMessageBox::information(this, tr("WebRTC Loopback Test"),
                tr("Two in-process transports started. Watch the log — "
                   "look for 'ROUND-TRIP COMPLETE' confirming framed "
                   "messages flow bidirectionally over DTLS."));
        });
        helpMB->addAction(webrtcLoopbackAction);
    }
#endif

    // Use full custom toolbar with settings integration
    // Apply any stored custom shortcuts from settings after defining defaults
    applyStoredShortcuts();

    _toolbarWidget = createCustomToolbar(parent);
    return _toolbarWidget;
}

QWidget *MainWindow::createSimpleCustomToolbar(QWidget *parent) {
    // Step 1: Simple custom toolbar with hard-coded safe layout
    // No settings dependencies, no complex logic - just basic customization

    QWidget *buttonBar = new QWidget(parent);
    QGridLayout *btnLayout = new QGridLayout(buttonBar);

    buttonBar->setLayout(btnLayout);
    btnLayout->setSpacing(0);
    buttonBar->setContentsMargins(0, 0, 0, 0);

    QToolBar *toolBar = new QToolBar("Custom", buttonBar);
    toolBar->setFloatable(false);
    toolBar->setContentsMargins(0, 0, 0, 0);
    toolBar->layout()->setSpacing(3);
    int iconSize = Appearance::toolbarIconSize();
    toolBar->setIconSize(QSize(iconSize, iconSize));
    toolBar->setStyleSheet(Appearance::toolbarInlineStyle());

    // Add actions manually to ensure proper layout and functionality
    // This replicates the essential parts of the original toolbar

    // File actions
    if (_actionMap.contains("new")) toolBar->addAction(_actionMap["new"]);

    // Simple open action (recent files menu will be added in later steps)
    if (_actionMap.contains("open")) {
        toolBar->addAction(_actionMap["open"]);
    }

    if (_actionMap.contains("save")) toolBar->addAction(_actionMap["save"]);
    toolBar->addSeparator();

    // Edit actions
    if (_actionMap.contains("undo")) toolBar->addAction(_actionMap["undo"]);
    if (_actionMap.contains("redo")) toolBar->addAction(_actionMap["redo"]);
    toolBar->addSeparator();

    // Tool actions
    if (_actionMap.contains("standard_tool")) toolBar->addAction(_actionMap["standard_tool"]);
    if (_actionMap.contains("new_note")) toolBar->addAction(_actionMap["new_note"]);
    if (_actionMap.contains("copy")) toolBar->addAction(_actionMap["copy"]);

    // Simple paste action (menu will be added in later steps)
    if (_actionMap.contains("paste")) {
        toolBar->addAction(_actionMap["paste"]);
    }

    toolBar->addSeparator();

    // Playback actions
    if (_actionMap.contains("play")) toolBar->addAction(_actionMap["play"]);
    if (_actionMap.contains("pause")) toolBar->addAction(_actionMap["pause"]);
    if (_actionMap.contains("stop")) toolBar->addAction(_actionMap["stop"]);

    // Remove any trailing separators
    removeTrailingSeparators(toolBar);

    btnLayout->setColumnStretch(4, 1);
    btnLayout->addWidget(toolBar, 0, 0, 1, 1);

    return buttonBar;
}

void MainWindow::pasteToChannel(QAction *action) {
    EventTool::setPasteChannel(action->data().toInt());
}

void MainWindow::pasteToTrack(QAction *action) {
    const int track = action->data().toInt();
    EventTool::setPasteTrack(track);
}

void MainWindow::divChanged(QAction *action) {
    mw_matrixWidget->setDiv(action->data().toInt());
    // WHY: the Raster menu is global (checkmarks come from mw_matrixWidget), so
    // the secondary editor group must draw and magnet-snap to the same grid.
    if (_compareMatrixWidget) {
        _compareMatrixWidget->setDiv(action->data().toInt()); // software pane: setDiv() repaints
    }
    // setDiv() only invalidates the cache and calls update() on the inner widget
    // (hidden under hardware acceleration) and emits no sizeChanged, so without
    // this the drawn raster kept the old division.
    refreshMatrixView();
}

void MainWindow::enableMagnet(bool enable) {
    EventTool::enableMagnet(enable);
}

void MainWindow::checkForUpdates(bool silent) {
    _silentUpdateCheck = silent;
    if (!_updateChecker) {
        _updateChecker = new UpdateChecker(this);
        connect(_updateChecker, &UpdateChecker::updateAvailable, this,
            [this](QString version, QString releaseUrl, QString zipDownloadUrl, qint64 zipSize){

            // Create the Update Available dialog. WHY stack-allocated: with
            // WA_DeleteOnClose, QDialog::exec() deletes the dialog before it
            // returns, so userChoice() below read _choice from freed memory.
            UpdateAvailableDialog updateDialog(version, QCoreApplication::applicationVersion(), this);
            auto *dlg = &updateDialog;
            dlg->setChangelogLoading();

            // Fetch changelog from website (async)
            auto *fetcher = new UpdateChecker(dlg);
            connect(fetcher, &UpdateChecker::changelogReady, dlg,
                [dlg](const ChangelogSummary &summary) {
                dlg->setChangelogSummary(summary);
            });
            connect(fetcher, &UpdateChecker::changelogFetchFailed, dlg,
                [dlg]() {
                dlg->setChangelogUnavailable();
            });
            fetcher->fetchChangelog(version);

            // Show dialog and handle result
            if (dlg->exec() == QDialog::Accepted) {
                auto choice = dlg->userChoice();

                if (choice == UpdateAvailableDialog::DownloadManual) {
                    QDesktopServices::openUrl(QUrl("https://midieditor-ai.de/download.html"));
                }
                else if (choice == UpdateAvailableDialog::UpdateNow ||
                         choice == UpdateAvailableDialog::AfterExit) {
                    bool updateNow = (choice == UpdateAvailableDialog::UpdateNow);

                    if (zipDownloadUrl.isEmpty()) {
                        QMessageBox::information(this, tr("Auto-Update"),
                            tr("No downloadable ZIP found in this release.\nOpening the release page instead."));
                        QDesktopServices::openUrl(QUrl(releaseUrl));
                        return;
                    }

                    if (!_autoUpdater) {
                        _autoUpdater = new AutoUpdater(this, _settings, this);

                        // WHY one permanent connection pair instead of a
                        // per-attempt Qt::SingleShotConnection: a single-shot
                        // connection is only consumed by its OWN signal, so a
                        // cancelled or failed download left the previous
                        // lambda (with its captured "Update Now" choice) armed
                        // on the session-long _autoUpdater, and it ran first on
                        // the next successful download - force-restarting the
                        // app over a later "After Exit" pick. The choice now
                        // lives in _pendingUpdateNow, set right before each
                        // downloadUpdate() call.
                        connect(_autoUpdater, &AutoUpdater::downloadComplete, this,
                            [this](const QString &zipPath) {
                            Q_UNUSED(zipPath);
                            if (_pendingUpdateNow) {
                                // Update-restart bypasses closeEvent, so do the same
                                // work here: prompt to save every dirty tab across
                                // both groups (abort the update if cancelled) and
                                // persist the session so the updated instance
                                // restores the full workspace, not just one file.
                                if (!promptSaveAllDirtyTabs()) {
                                    _forceCloseForUpdate = false;
                                    return;
                                }
                                saveSession(true); // the tabs come back as they are
                                // Every document was asked about: a backup left
                                // behind would be offered at the next start as
                                // if the editor had crashed.
                                cleanupAutoSave();
                                _settings->sync(); // flush: executeUpdateNow ExitProcess()es, no dtors run
                                _forceCloseForUpdate = true;
                                if (!_autoUpdater->executeUpdateNow(file ? file->path() : QString())) {
                                    // The update did not start (its error was shown)
                                    // and the editor keeps running: a later close must
                                    // ask about unsaved work again, and the one-shot
                                    // tab views must not reach a later start.
                                    _forceCloseForUpdate = false;
                                    _settings->remove("session/views");
                                    // ... and what stayed unsaved gets its
                                    // backup again after the usual wait.
                                    if (_autoSave) _autoSave->noteEdit();
                                }
                            } else {
                                _autoUpdater->scheduleUpdateOnExit();
                                QMessageBox::information(this, tr("Update Scheduled"),
                                    tr("The update will be applied when you close the application."));
                            }
                        });

                        connect(_autoUpdater, &AutoUpdater::downloadFailed, this,
                            [this](const QString &error) {
                            QMessageBox::warning(this, tr("Download Failed"), error);
                        });
                    }

                    _pendingUpdateNow = updateNow;
                    _autoUpdater->downloadUpdate(zipDownloadUrl, zipSize);
                }
            }
            // else: Skip - do nothing
        });
        connect(_updateChecker, &UpdateChecker::noUpdateAvailable, this, [this](){
            if (!_silentUpdateCheck) {
                QMessageBox::information(this, tr("Update Check"), tr("You are using the latest version."));
            }
        });
        connect(_updateChecker, &UpdateChecker::errorOccurred, this, [this](QString error){
            if (!_silentUpdateCheck) {
                QMessageBox::warning(this, tr("Update Check Failed"), tr("Could not check for updates: %1").arg(error));
            } else {
                qWarning() << "Silent update check failed:" << error;
            }
        });
    }
    _updateChecker->checkForUpdates();
}

void MainWindow::showPostUpdateDialog(const QString &updatedFromVersion) {
    QString currentVersion = QCoreApplication::applicationVersion();
    auto *dlg = new PostUpdateDialog(currentVersion, this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->setChangelogLoading();

    // Fetch changelog from website (async)
    auto *fetcher = new UpdateChecker(dlg);
    connect(fetcher, &UpdateChecker::changelogReady, dlg,
        [dlg](const ChangelogSummary &summary) {
        dlg->setChangelogSummary(summary);
    });
    connect(fetcher, &UpdateChecker::changelogFetchFailed, dlg,
        [dlg]() {
        dlg->setChangelogUnavailable();
    });
    fetcher->fetchChangelog(currentVersion);

    dlg->show();
}

SettingsDialog *MainWindow::buildSettingsDialog() {
    // ONE construction path for every "open Settings" entry point. Before
    // this, openConfigOnAppearanceTab() was a hand-copied variant of
    // openConfig() that had silently fallen behind - it never handed the MCP
    // server to the AI page, so that page showed no live status when the
    // dialog was opened via the theme-restart route. Every wiring lives here
    // exactly once; callers only choose the page.
    SettingsDialog *d = new SettingsDialog(tr("Settings"), _settings, this);
    connect(d, SIGNAL(settingsChanged()), this, SLOT(updateAll()));
    if (_midiPilotWidget) {
        connect(d, SIGNAL(settingsChanged()), _midiPilotWidget, SLOT(onSettingsChanged()));
    }
    // Note: We don't connect settingsChanged() to updateRenderingMode() here because
    // we connect directly to PerformanceSettingsWidget for immediate updates

    // Connect to PerformanceSettingsWidget for immediate updates
    // Find the PerformanceSettingsWidget in the dialog and connect to its renderingModeChanged signal
    QList<PerformanceSettingsWidget*> perfWidgets = d->findChildren<PerformanceSettingsWidget*>();
    if (!perfWidgets.isEmpty()) {
        PerformanceSettingsWidget *perfWidget = perfWidgets.first();
        connect(perfWidget, &PerformanceSettingsWidget::renderingModeChanged,
                this, &MainWindow::updateRenderingMode);
        qDebug() << "Connected PerformanceSettingsWidget for immediate rendering updates";
    }

    // Pass MCP server reference so the settings UI can show live status
    QList<AiSettingsWidget*> aiWidgets = d->findChildren<AiSettingsWidget*>();
    if (!aiWidgets.isEmpty() && _mcpServer) {
        aiWidgets.first()->setMcpServer(_mcpServer);
    }
    return d;
}

void MainWindow::openConfig() {
    buildSettingsDialog()->show();
}

void MainWindow::openConfigOnMidiPilotTab() {
    // The MidiPilot panel's gear menu says "MidiPilot Settings..." - landing
    // the user on the Midi I/O page (the dialog's first page) made that a lie
    // and cost a click and a hunt through eleven categories every time.
    SettingsDialog *d = buildSettingsDialog();
    d->setCurrentTabByType<AiSettingsWidget>();
    d->show();
}

void MainWindow::openConfigOnMidiModelsTab() {
    // The generator tabs show a one-line summary of their rarely changed
    // settings (servers, account, AI tools, device) with a link to this page.
    SettingsDialog *d = buildSettingsDialog();
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    d->setCurrentTabByType<MidiModelsSettingsWidget>();
#endif
    d->show();
}

void MainWindow::restartForThemeChange() {
    // Prompt to save every dirty tab across both groups (not just the active
    // one) - the restart bypasses closeEvent, so do it here too.
    if (!promptSaveAllDirtyTabs()) {
        return; // user cancelled - abort restart
    }

    // Persist the open tabs/groups so the restarted instance restores them - each
    // with its zoom, scroll position and cursor - plus all settings.
    saveSession(true);
    Appearance::writeSettings(_settings);
    _settings->sync();
    // Every document was asked about, and this restart never reaches
    // closeEvent(): a backup left behind would be offered at the next start
    // as if the editor had crashed - a discarded document among them.
    cleanupAutoSave();

    // Build command-line arguments for the restarted instance. We do NOT pass
    // --open here: the full session (all tabs + the split) is reopened from the
    // persisted session on startup instead of just the active file.
    QStringList args;
    args << "--open-settings";
    // Portable mode can rest on the --portable switch alone (no portable.txt
    // next to the exe), and this restart just wrote theme + session into the
    // portable INI. Dropping the switch would bring the new process up on the
    // system settings store, i.e. without the theme it restarted for.
    args << AppPaths::relaunchArgs();

    QString exePath = QCoreApplication::applicationFilePath();
    QString appDir = QCoreApplication::applicationDirPath();

    qDebug() << "Restarting for theme change:" << exePath << args;
    bool launched = QProcess::startDetached(exePath, args, appDir);

    if (launched) {
#ifdef Q_OS_WIN
        ExitProcess(0);
#else
        _exit(0);
#endif
    }
    // The restart did not happen and the editor keeps running: what stayed
    // unsaved gets its backup again after the usual wait.
    if (_autoSave) _autoSave->noteEdit();
}

void MainWindow::openConfigOnAppearanceTab() {
    SettingsDialog *d = buildSettingsDialog();
    // By type, not by index: the page order lives in SettingsDialog's
    // constructor and the Collaboration page is compiled out in some builds,
    // so a hard-coded 4 is one insertion away from pointing at the wrong page.
    d->setCurrentTabByType<AppearanceSettingsWidget>();
    d->show();
}

void MainWindow::enableMetronome(bool enable) {
    Metronome::setEnabled(enable);
}

void MainWindow::enableThru(bool enable) {
    MidiInput::setThruEnabled(enable);
}

void MainWindow::nullOnDemandToolbarWidgets() {
    // Deleting a toolbar destroys the on-demand widgets parented to it; clear
    // the member pointers so the guarded derefs in setFile()/stop() don't touch
    // freed memory (BUG-CORE-001). Enabled widgets are recreated right after.
    _visualizer = nullptr;
    _timeDisplay = nullptr;
    _lyricVisualizer = nullptr;
    _ffxivVoiceGauge = nullptr;
    _c64ToggleWidget = nullptr;
    _c64ModeSwitch = nullptr;
    _mcpToggleWidget = nullptr;
    _ffxivToggleWidget = nullptr;
}

void MainWindow::rebuildToolbar() {
    if (_toolbarWidget) {
        try {
            // Remove the old toolbar
            QWidget *parent = _toolbarWidget->parentWidget();
            if (!parent) {
                return; // No parent, can't rebuild
            }

            _toolbarWidget->setParent(nullptr);
            delete _toolbarWidget;
            _toolbarWidget = nullptr;
            nullOnDemandToolbarWidgets(); // their toolbars were just destroyed

            // Create new toolbar
            _toolbarWidget = createCustomToolbar(parent);
            if (!_toolbarWidget) {
                return; // Failed to create toolbar
            }

            // Add it back to the layout
            QGridLayout *layout = qobject_cast<QGridLayout *>(parent->layout());
            if (layout) {
                layout->addWidget(_toolbarWidget, 0, 0);
            }
        } catch (...) {
            // If rebuild fails, create a minimal toolbar
            _toolbarWidget = nullptr; // Ensure it's not left dangling
            try {
                // Try to get the parent from the central widget
                QWidget *central = centralWidget();
                if (central) {
                    _toolbarWidget = new QWidget(central);
                    QGridLayout *layout = qobject_cast<QGridLayout *>(central->layout());
                    if (layout) {
                        layout->addWidget(_toolbarWidget, 0, 0);
                    }
                }
            } catch (...) {
                // If even that fails, just leave _toolbarWidget as nullptr
                _toolbarWidget = nullptr;
            }
        }
    }
}

QAction *MainWindow::getActionById(const QString &actionId) {
    return _actionMap.value(actionId, nullptr);
}

QWidget *MainWindow::createCustomToolbar(QWidget *parent) {
    QWidget *buttonBar = new QWidget(parent);
    QGridLayout *btnLayout = new QGridLayout(buttonBar);

    buttonBar->setLayout(btnLayout);
    btnLayout->setSpacing(0);
    buttonBar->setContentsMargins(0, 0, 0, 0);

    // Safety check - if Appearance is not initialized, create a simple toolbar
    bool twoRowMode = false;
    QStringList actionOrder;
    QStringList enabledActions;

    bool customizeEnabled = false;
    try {
        twoRowMode = Appearance::toolbarTwoRowMode();
        customizeEnabled = Appearance::toolbarCustomizeEnabled();
        actionOrder = Appearance::toolbarActionOrder();
        enabledActions = Appearance::toolbarEnabledActions();
    } catch (...) {
        // If there's any issue with settings, use safe defaults
        twoRowMode = false;
        customizeEnabled = false;
        actionOrder.clear();
        enabledActions.clear();
    }

    // If no custom order is set, use default based on row mode
    if (actionOrder.isEmpty()) {
        // These are the old defaults that include essential actions - they cause duplicates
        // We should only use the new defaults that don't include essential actions
        actionOrder.clear(); // Force use of new defaults
    }

    // If no enabled actions are set, enable all by default - but ONLY when
    // customization is off (fresh install / defaults). With customization ON,
    // an empty list is a legitimate user choice ("uncheck everything") and
    // refilling it here would re-enable every action on the next rebuild.
    if (enabledActions.isEmpty() && !customizeEnabled) {
        for (const QString &actionId: actionOrder) {
            if (!actionId.startsWith("separator") && actionId != "row_separator") {
                enabledActions << actionId;
            }
        }
    }

    // Essential actions that can't be disabled (only for single row mode)
    QStringList essentialActions;
    if (!twoRowMode) {
        essentialActions = LayoutSettingsWidget::getEssentialActionIds();
    }

    // Use custom settings only if customization is enabled AND we have valid action order
    // If customization is disabled, always use defaults regardless of stored action order
    // Fresh installs (or first launch after settings reset) also fall through to the
    // default loader so the toolbar isn't empty when customization is on but no order
    // has ever been persisted yet (TOOLBAR-DEFAULT-001 follow-up).
    const bool firstRunNoOrder = actionOrder.isEmpty();
    if (!customizeEnabled || firstRunNoOrder) {
        // Use minimal default toolbar (not comprehensive - that's for customize UI only)
        actionOrder = LayoutSettingsWidget::getDefaultToolbarOrder();

        if (twoRowMode) {
            // Add row separator for double row mode using default toolbar row distribution
            QStringList row1Actions, row2Actions;
            LayoutSettingsWidget::getDefaultToolbarRowDistribution(row1Actions, row2Actions);

            // Rebuild action order with row separator
            actionOrder.clear();
            actionOrder << row1Actions << "row_separator" << row2Actions;
        }

        // Use default toolbar enabled actions (all actions in default toolbar are enabled)
        enabledActions = LayoutSettingsWidget::getDefaultToolbarEnabledActions();
    } else {
        // Migration: add new actions to saved custom settings.
        // Only enable by default when the action is genuinely new (not yet in actionOrder).
        // If it's already in actionOrder but not in enabledActions, the user disabled it.
        if (!actionOrder.contains("toggle_midipilot")) {
            actionOrder << "separator14" << "toggle_midipilot";
            if (!enabledActions.contains("toggle_midipilot"))
                enabledActions << "toggle_midipilot";
        }
        if (!actionOrder.contains("fix_ffxiv_channels")) {
            int sep14Idx = actionOrder.indexOf("separator14");
            if (sep14Idx >= 0)
                actionOrder.insert(sep14Idx, "fix_ffxiv_channels");
            else
                actionOrder << "fix_ffxiv_channels";
            if (!enabledActions.contains("fix_ffxiv_channels"))
                enabledActions << "fix_ffxiv_channels";
        }
        // v2.0: place the FFXIV drum split right after Fix X|V Channels.
        if (!actionOrder.contains("ffxiv_drum_split")) {
            int ffxivIdx = actionOrder.indexOf("fix_ffxiv_channels");
            if (ffxivIdx >= 0)
                actionOrder.insert(ffxivIdx + 1, "ffxiv_drum_split");
            else
                actionOrder << "ffxiv_drum_split";
            if (!enabledActions.contains("ffxiv_drum_split"))
                enabledActions << "ffxiv_drum_split";
        }
        // Phase 46: the playability check joins the FFXIV block, right after
        // the drum split.
        if (!actionOrder.contains("check_ffxiv_playability")) {
            int drumIdx = actionOrder.indexOf("ffxiv_drum_split");
            if (drumIdx < 0)
                drumIdx = actionOrder.indexOf("fix_ffxiv_channels");
            if (drumIdx >= 0)
                actionOrder.insert(drumIdx + 1, "check_ffxiv_playability");
            else
                actionOrder << "check_ffxiv_playability";
            if (!enabledActions.contains("check_ffxiv_playability"))
                enabledActions << "check_ffxiv_playability";
        }
        if (!actionOrder.contains("explode_chords_to_tracks")) {
            int splitIdx = actionOrder.indexOf("split_channels_to_tracks");
            if (splitIdx >= 0)
                actionOrder.insert(splitIdx, "explode_chords_to_tracks");
            else
                actionOrder << "explode_chords_to_tracks";
            if (!enabledActions.contains("explode_chords_to_tracks"))
                enabledActions << "explode_chords_to_tracks";
        }
        if (!actionOrder.contains("split_channels_to_tracks")) {
            int ffxivIdx = actionOrder.indexOf("fix_ffxiv_channels");
            if (ffxivIdx >= 0)
                actionOrder.insert(ffxivIdx, "split_channels_to_tracks");
            else
                actionOrder << "split_channels_to_tracks";
            if (!enabledActions.contains("split_channels_to_tracks"))
                enabledActions << "split_channels_to_tracks";
        }
        if (!actionOrder.contains("midi_visualizer")) {
            int sep14Idx = actionOrder.indexOf("separator14");
            if (sep14Idx >= 0)
                actionOrder.insert(sep14Idx, "midi_visualizer");
            else
                actionOrder << "midi_visualizer";
            if (!enabledActions.contains("midi_visualizer"))
                enabledActions << "midi_visualizer";
        }
        if (!actionOrder.contains("lyric_visualizer")) {
            int visIdx = actionOrder.indexOf("midi_visualizer");
            if (visIdx >= 0)
                actionOrder.insert(visIdx + 1, "lyric_visualizer");
            else
                actionOrder << "lyric_visualizer";
            if (!enabledActions.contains("lyric_visualizer"))
                enabledActions << "lyric_visualizer";
        }
        if (!actionOrder.contains("mcp_toggle")) {
            int lyricIdx = actionOrder.indexOf("lyric_visualizer");
            if (lyricIdx >= 0)
                actionOrder.insert(lyricIdx + 1, "mcp_toggle");
            else
                actionOrder << "mcp_toggle";
            if (!enabledActions.contains("mcp_toggle"))
                enabledActions << "mcp_toggle";
        }
        if (!actionOrder.contains("ffxiv_toggle")) {
            int mcpIdx = actionOrder.indexOf("mcp_toggle");
            if (mcpIdx >= 0)
                actionOrder.insert(mcpIdx + 1, "ffxiv_toggle");
            else
                actionOrder << "ffxiv_toggle";
            if (!enabledActions.contains("ffxiv_toggle"))
                enabledActions << "ffxiv_toggle";
        }
        // Phase 42.2: migrate existing layouts to include the C64 toggle.
        if (!actionOrder.contains("c64_toggle")) {
            int xivToggleIdx = actionOrder.indexOf("ffxiv_toggle");
            if (xivToggleIdx >= 0)
                actionOrder.insert(xivToggleIdx + 1, "c64_toggle");
            else
                actionOrder << "c64_toggle";
            if (!enabledActions.contains("c64_toggle"))
                enabledActions << "c64_toggle";
        }
        if (!actionOrder.contains("c64_mode_switch")) {
            int c64Idx = actionOrder.indexOf("c64_toggle");
            if (c64Idx >= 0)
                actionOrder.insert(c64Idx + 1, "c64_mode_switch");
            else
                actionOrder << "c64_mode_switch";
            if (!enabledActions.contains("c64_mode_switch"))
                enabledActions << "c64_mode_switch";
        }
        if (!actionOrder.contains("ffxiv_voice_gauge")) {
            int xivIdx = actionOrder.indexOf("ffxiv_toggle");
            if (xivIdx >= 0)
                actionOrder.insert(xivIdx + 1, "ffxiv_voice_gauge");
            else
                actionOrder << "ffxiv_voice_gauge";
            if (!enabledActions.contains("ffxiv_voice_gauge"))
                enabledActions << "ffxiv_voice_gauge";
        }
        // Phase 41: migrate existing saved layouts so the cursor-time
        // display appears (and is enabled) without a Reset to Default.
        if (!actionOrder.contains("time_display")) {
            int gaugeIdx = actionOrder.indexOf("ffxiv_voice_gauge");
            if (gaugeIdx >= 0)
                actionOrder.insert(gaugeIdx + 1, "time_display");
            else
                actionOrder << "time_display";
            if (!enabledActions.contains("time_display"))
                enabledActions << "time_display";
        }
    }

    // Only prepend essential actions for single row mode
    if (!twoRowMode) {
        QStringList finalActionOrder = essentialActions;
        finalActionOrder.append(actionOrder);
        actionOrder = finalActionOrder;
    }

    // Always enable essential actions (including their separators)
    for (const QString &actionId: essentialActions) {
        if (!enabledActions.contains(actionId)) {
            enabledActions << actionId;
        }
    }

    int iconSize = Appearance::toolbarIconSize();

    // CRITICAL: Reset all grid layout constraints before setting up new layout
    // This prevents issues when switching between single/double row modes

    for (int col = 0; col < 10; col++) { // Clear up to 10 columns
        btnLayout->setColumnStretch(col, 0);
        btnLayout->setColumnMinimumWidth(col, 0);
    }
    for (int row = 0; row < 5; row++) { // Clear up to 5 rows
        btnLayout->setRowStretch(row, 0);
        btnLayout->setRowMinimumHeight(row, 0);
    }

    if (twoRowMode) {
        // Create three separate toolbars: essential (larger), top row, bottom row
        QToolBar *essentialToolBar = new QToolBar("Essential", buttonBar);
        QToolBar *topToolBar = new QToolBar("Top", buttonBar);
        QToolBar *bottomToolBar = new QToolBar("Bottom", buttonBar);

        // Essential toolbar setup (larger icons)
        int essentialIconSize = iconSize;
        essentialToolBar->setFloatable(false);
        essentialToolBar->setContentsMargins(0, 0, 0, 0);
        essentialToolBar->layout()->setSpacing(3);
        essentialToolBar->setIconSize(QSize(essentialIconSize, essentialIconSize));
        essentialToolBar->setStyleSheet("QToolBar { border: 0px }");
        essentialToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);

        // Top toolbar setup
        topToolBar->setFloatable(false);
        topToolBar->setContentsMargins(0, 0, 0, 0);
        topToolBar->layout()->setSpacing(3);
        topToolBar->setIconSize(QSize(iconSize, iconSize));
        topToolBar->setStyleSheet("QToolBar { border: 0px }");
        topToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
        topToolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        // Bottom toolbar setup
        bottomToolBar->setFloatable(false);
        bottomToolBar->setContentsMargins(0, 0, 0, 0);
        bottomToolBar->layout()->setSpacing(3);
        bottomToolBar->setIconSize(QSize(iconSize, iconSize));
        bottomToolBar->setStyleSheet("QToolBar { border: 0px }");
        bottomToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
        bottomToolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        QToolBar *currentToolBar = topToolBar;

        // First, add essential actions to essential toolbar
        QStringList essentialActions = LayoutSettingsWidget::getEssentialActionIds();

        for (const QString &actionId: essentialActions) {
            if (actionId.startsWith("separator")) {
                essentialToolBar->addSeparator();
                continue;
            }

            QAction *action = getActionById(actionId);
            if (action) {
                // Special handling for open action to add recent files menu
                if (actionId == "open") {
                    QAction *openWithRecentAction = new QAction(action->text(), essentialToolBar);
                    Appearance::setActionIcon(openWithRecentAction, ":/run_environment/graphics/tool/load.png");
                    openWithRecentAction->setShortcut(action->shortcut());
                    openWithRecentAction->setToolTip(action->toolTip());
                    connect(openWithRecentAction, SIGNAL(triggered()), this, SLOT(load()));
                    if (_recentPathsMenu) {
                        openWithRecentAction->setMenu(_recentPathsMenu);
                    }
                    action = openWithRecentAction;
                }

                essentialToolBar->addAction(action);

                // Set text under icon for essential actions
                QWidget *toolButton = essentialToolBar->widgetForAction(action);
                if (QToolButton *button = qobject_cast<QToolButton *>(toolButton)) {
                    button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
                }
            }
        }

        // Add actions to appropriate toolbar
        QStringList essentialIds = LayoutSettingsWidget::getEssentialActionIds();
        for (const QString &actionId: actionOrder) {
            // Essential actions are already handled above, skip them here
            if (essentialIds.contains(actionId)) {
                continue;
            }

            if (actionId == "row_separator") {
                currentToolBar = bottomToolBar;
                continue;
            }

            if (actionId.startsWith("separator")) {
                // Only add separators if they are enabled and there are already actions in the toolbar
                if (enabledActions.contains(actionId) && currentToolBar->actions().count() > 0) {
                    QAction *lastAction = currentToolBar->actions().last();
                    if (!lastAction->isSeparator()) {
                        currentToolBar->addSeparator();
                    }
                }
                continue;
            }

            // Skip disabled actions only if customization is enabled
            if (customizeEnabled && !enabledActions.isEmpty() && !enabledActions.contains(actionId)) {
                continue; // Skip disabled actions
            }

            // Use current toolbar for all non-essential actions

            QAction *action = getActionById(actionId);

            // Special handling for open action to add recent files menu (for non-essential open actions)
            if (actionId == "open" && action) {
                // Create a new action with the recent files menu for the toolbar
                QAction *openWithRecentAction = new QAction(action->text(), currentToolBar);
                Appearance::setActionIcon(openWithRecentAction, ":/run_environment/graphics/tool/load.png");
                openWithRecentAction->setShortcut(action->shortcut());
                openWithRecentAction->setToolTip(action->toolTip());
                connect(openWithRecentAction, SIGNAL(triggered()), this, SLOT(load()));
                if (_recentPathsMenu) {
                    openWithRecentAction->setMenu(_recentPathsMenu);
                }
                action = openWithRecentAction;
            }

            if (!action) {
                // Handle special actions that need custom creation
                if (actionId == "open") {
                    // Create special open action with recent files menu
                    action = new QAction(tr("Open..."), currentToolBar);
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/load.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(load()));
                    if (_recentPathsMenu) {
                        action->setMenu(_recentPathsMenu);
                    }
                } else if (actionId == "paste") {
                    // Create special paste action with options menu
                    action = new QAction(tr("Paste events"), currentToolBar);
                    action->setToolTip(tr("Paste events at cursor position"));
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/paste.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(paste()));
                    if (_pasteOptionsMenu) {
                        action->setMenu(_pasteOptionsMenu);
                    }
                } else {
                    // Create a placeholder action if the real one doesn't exist
                    action = new QAction(actionId, currentToolBar);
                    action->setEnabled(false);
                    //: %1 = the identifier of an unknown toolbar action
                    action->setToolTip(tr("Action not yet implemented: %1").arg(actionId));

                    // Try to find the icon path for this action from our default list
                    try {
                        QList<ToolbarActionInfo> defaultActions = getDefaultActionsForPlaceholder();
                        for (const ToolbarActionInfo &info: defaultActions) {
                            if (info.id == actionId && !info.iconPath.isEmpty()) {
                                Appearance::setActionIcon(action, info.iconPath);
                                break;
                            }
                        }
                    } catch (...) {
                        // If icon setting fails, just continue without icon
                    }
                }
            }

            // Special handling for midi_visualizer: create widget directly
            if (actionId == "midi_visualizer") {
                _visualizer = new MidiVisualizerWidget(currentToolBar);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _visualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _visualizer, SLOT(playbackStopped()));
                currentToolBar->addWidget(_visualizer);
                continue;
            }
            // Phase 41: retro cursor-time display.
            if (actionId == "time_display") {
                _timeDisplay = new TimeDisplayWidget(currentToolBar);
                _timeDisplay->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
                currentToolBar->addWidget(_timeDisplay);
                continue;
            }
            // Special handling for lyric_visualizer: create karaoke widget
            if (actionId == "lyric_visualizer") {
                _lyricVisualizer = new LyricVisualizerWidget(currentToolBar);
                _lyricVisualizer->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
                currentToolBar->addWidget(_lyricVisualizer);
                continue;
            }
            // Special handling for mcp_toggle: create MCP server toggle widget
            if (actionId == "mcp_toggle" && _mcpServer) {
                _mcpToggleWidget = new McpToggleWidget(_mcpServer, currentToolBar);
                currentToolBar->addWidget(_mcpToggleWidget);
                continue;
            }
            // Special handling for ffxiv_toggle: create FFXIV SoundFont Mode toggle widget
            if (actionId == "ffxiv_toggle") {
                _ffxivToggleWidget = new FfxivToggleWidget(currentToolBar);
                currentToolBar->addWidget(_ffxivToggleWidget);
                continue;
            }
            if (actionId == "c64_toggle") {
                _c64ToggleWidget = new C64ToggleWidget(currentToolBar);
                currentToolBar->addWidget(_c64ToggleWidget);
                continue;
            }
            if (actionId == "c64_mode_switch") {
                _c64ModeSwitch = new C64ModeSwitchWidget(currentToolBar);
                _c64ModeSwitch->setToolbarAction(currentToolBar->addWidget(_c64ModeSwitch));
                continue;
            }
            // Special handling for ffxiv_voice_gauge: FFXIV voice-load gauge (Phase 32.1)
            if (actionId == "ffxiv_voice_gauge") {
                _ffxivVoiceGauge = new FfxivVoiceGaugeWidget(currentToolBar);
                _ffxivVoiceGauge->setFile(file);
                currentToolBar->addWidget(_ffxivVoiceGauge);
                continue;
            }

            if (action) {
                try {
                    currentToolBar->addAction(action);
                } catch (...) {
                    // If adding action fails, skip it
                }
            }
        }

        // Remove any trailing separators from content toolbars only (not essential toolbar)
        removeTrailingSeparators(topToolBar);
        removeTrailingSeparators(bottomToolBar);

        // Layout: Essential toolbar on left, content toolbars stacked on right
        btnLayout->setColumnStretch(1, 1);
        btnLayout->setColumnMinimumWidth(1, 800); // Ensure content toolbars have adequate width for double row
        btnLayout->addWidget(essentialToolBar, 0, 0, 1, 1, Qt::AlignTop | Qt::AlignLeft); // Essential bar in the top row of column 0...
        btnLayout->addWidget(buildTabToolsBar(btnLayout->parentWidget(), essentialIconSize), 1, 0, 1, 1, Qt::AlignTop | Qt::AlignLeft); // ...with the Phase 28 tab-tools row (New Tab / Split / Clone) below it
        btnLayout->addWidget(topToolBar, 0, 1, 1, 1);
        btnLayout->addWidget(bottomToolBar, 1, 1, 1, 1);
    } else {
        // Single-row mode
        QToolBar *toolBar = new QToolBar("Main", buttonBar);
        toolBar->setFloatable(false);
        toolBar->setContentsMargins(0, 0, 0, 0);
        toolBar->layout()->setSpacing(3);
        toolBar->setIconSize(QSize(iconSize, iconSize));
        toolBar->setStyleSheet("QToolBar { border: 0px }");

        // Add actions to toolbar based on order and enabled state
        for (const QString &actionId: actionOrder) {
            if (actionId.startsWith("separator") || actionId == "row_separator") {
                if (actionId != "row_separator") {
                    // Only add separator if it's enabled and there are actions in the toolbar and the last action isn't already a separator
                    if (enabledActions.contains(actionId) && toolBar->actions().count() > 0) {
                        QAction *lastAction = toolBar->actions().last();
                        if (!lastAction->isSeparator()) {
                            toolBar->addSeparator();
                        }
                    }
                }
                continue;
            }

            // Skip disabled actions only if customization is enabled
            if (customizeEnabled && !enabledActions.isEmpty() && !enabledActions.contains(actionId)) {
                continue; // Skip disabled actions
            }

            QAction *action = getActionById(actionId);

            // Special handling for open action to add recent files menu
            if (actionId == "open" && action) {
                // Create a new action with the recent files menu for the toolbar
                QAction *openWithRecentAction = new QAction(action->text(), toolBar);
                Appearance::setActionIcon(openWithRecentAction, ":/run_environment/graphics/tool/load.png");
                openWithRecentAction->setShortcut(action->shortcut());
                openWithRecentAction->setToolTip(action->toolTip());
                connect(openWithRecentAction, SIGNAL(triggered()), this, SLOT(load()));
                if (_recentPathsMenu) {
                    openWithRecentAction->setMenu(_recentPathsMenu);
                }
                action = openWithRecentAction;
            }

            if (!action) {
                // Handle special actions that need custom creation
                if (actionId == "open") {
                    // Create special open action with recent files menu
                    action = new QAction(tr("Open..."), toolBar);
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/load.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(load()));
                    if (_recentPathsMenu) {
                        action->setMenu(_recentPathsMenu);
                    }
                } else if (actionId == "paste") {
                    // Create special paste action with options menu
                    action = new QAction(tr("Paste events"), toolBar);
                    action->setToolTip(tr("Paste events at cursor position"));
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/paste.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(paste()));
                    if (_pasteOptionsMenu) {
                        action->setMenu(_pasteOptionsMenu);
                    }
                } else {
                    // Create a placeholder action if the real one doesn't exist
                    action = new QAction(actionId, toolBar);
                    action->setEnabled(false);
                    //: %1 = the identifier of an unknown toolbar action
                    action->setToolTip(tr("Action not yet implemented: %1").arg(actionId));

                    // Try to find the icon path for this action from our default list
                    try {
                        QList<ToolbarActionInfo> defaultActions = getDefaultActionsForPlaceholder();
                        for (const ToolbarActionInfo &info: defaultActions) {
                            if (info.id == actionId && !info.iconPath.isEmpty()) {
                                Appearance::setActionIcon(action, info.iconPath);
                                break;
                            }
                        }
                    } catch (...) {
                        // If icon setting fails, just continue without icon
                    }
                }
            }

            // Special handling for midi_visualizer: create widget directly
            if (actionId == "midi_visualizer") {
                _visualizer = new MidiVisualizerWidget(toolBar);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _visualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _visualizer, SLOT(playbackStopped()));
                toolBar->addWidget(_visualizer);
                continue;
            }
            // Phase 41: retro cursor-time display.
            if (actionId == "time_display") {
                _timeDisplay = new TimeDisplayWidget(toolBar);
                _timeDisplay->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
                toolBar->addWidget(_timeDisplay);
                continue;
            }
            // Special handling for lyric_visualizer: create karaoke widget
            if (actionId == "lyric_visualizer") {
                _lyricVisualizer = new LyricVisualizerWidget(toolBar);
                _lyricVisualizer->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
                toolBar->addWidget(_lyricVisualizer);
                continue;
            }
            // Special handling for mcp_toggle: create MCP server toggle widget
            if (actionId == "mcp_toggle" && _mcpServer) {
                _mcpToggleWidget = new McpToggleWidget(_mcpServer, toolBar);
                toolBar->addWidget(_mcpToggleWidget);
                continue;
            }
            // Special handling for ffxiv_toggle: create FFXIV SoundFont Mode toggle widget
            if (actionId == "ffxiv_toggle") {
                _ffxivToggleWidget = new FfxivToggleWidget(toolBar);
                toolBar->addWidget(_ffxivToggleWidget);
                continue;
            }
            if (actionId == "c64_toggle") {
                _c64ToggleWidget = new C64ToggleWidget(toolBar);
                toolBar->addWidget(_c64ToggleWidget);
                continue;
            }
            if (actionId == "c64_mode_switch") {
                _c64ModeSwitch = new C64ModeSwitchWidget(toolBar);
                _c64ModeSwitch->setToolbarAction(toolBar->addWidget(_c64ModeSwitch));
                continue;
            }
            // Special handling for ffxiv_voice_gauge: FFXIV voice-load gauge (Phase 32.1)
            if (actionId == "ffxiv_voice_gauge") {
                _ffxivVoiceGauge = new FfxivVoiceGaugeWidget(toolBar);
                _ffxivVoiceGauge->setFile(file);
                toolBar->addWidget(_ffxivVoiceGauge);
                continue;
            }
            // Special handling for ffxiv_toggle: create FFXIV SoundFont Mode toggle widget
            if (actionId == "ffxiv_toggle") {
                _ffxivToggleWidget = new FfxivToggleWidget(toolBar);
                toolBar->addWidget(_ffxivToggleWidget);
                continue;
            }
            if (actionId == "c64_toggle") {
                _c64ToggleWidget = new C64ToggleWidget(toolBar);
                toolBar->addWidget(_c64ToggleWidget);
                continue;
            }
            if (actionId == "c64_mode_switch") {
                _c64ModeSwitch = new C64ModeSwitchWidget(toolBar);
                _c64ModeSwitch->setToolbarAction(toolBar->addWidget(_c64ModeSwitch));
                continue;
            }
            // Special handling for ffxiv_voice_gauge: FFXIV voice-load gauge (Phase 32.1)
            if (actionId == "ffxiv_voice_gauge") {
                _ffxivVoiceGauge = new FfxivVoiceGaugeWidget(toolBar);
                _ffxivVoiceGauge->setFile(file);
                toolBar->addWidget(_ffxivVoiceGauge);
                continue;
            }

            if (action) {
                try {
                    toolBar->addAction(action);

                    // In two-row mode, add text labels only for essential actions
                    QStringList essentialIds = LayoutSettingsWidget::getEssentialActionIds();
                    if (twoRowMode && essentialIds.contains(actionId) && !actionId.startsWith("separator")) {
                        // Set the toolbar style for this specific action
                        QWidget *toolButton = toolBar->widgetForAction(action);
                        if (QToolButton *button = qobject_cast<QToolButton *>(toolButton)) {
                            button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
                            // Phase 28: keep essential icons at row size so the
                            // block stays flush with the two-row toolbar.
                            button->setIconSize(QSize(iconSize, iconSize));
                        }
                    }
                } catch (...) {
                    // If adding action fails, skip it
                }
            }
        }

        // Remove any trailing separators
        removeTrailingSeparators(toolBar);

        btnLayout->setColumnStretch(4, 1);
        btnLayout->addWidget(toolBar, 0, 0, 1, 1);
    }

    return buttonBar;
}

void MainWindow::updateToolbarContents(QWidget *toolbarWidget, QGridLayout *btnLayout) {
    // This method updates the contents of an existing toolbar widget without replacing it
    // It uses the same logic as createCustomToolbar but works with an existing widget

    btnLayout->setSpacing(0);
    toolbarWidget->setContentsMargins(0, 0, 0, 0);

    // Get current settings
    bool twoRowMode = false;
    QStringList actionOrder;
    QStringList enabledActions;
    bool customizeEnabled = false;

    try {
        twoRowMode = Appearance::toolbarTwoRowMode();
        customizeEnabled = Appearance::toolbarCustomizeEnabled();
        actionOrder = Appearance::toolbarActionOrder();
        enabledActions = Appearance::toolbarEnabledActions();
    } catch (...) {
        // If there's any issue with settings, use safe defaults
        twoRowMode = false;
        customizeEnabled = false;
        actionOrder.clear();
        enabledActions.clear();
    }

    // Essential actions that can't be disabled (only for single row mode)
    QStringList essentialActions;
    if (!twoRowMode) {
        essentialActions = LayoutSettingsWidget::getEssentialActionIds();
    }

    // Use custom settings only if customization is enabled AND we have valid action order
    // If customization is disabled, always use defaults regardless of stored action order
    // Fresh installs (or first launch after settings reset) also fall through to the
    // default loader so the toolbar isn't empty when customization is on but no order
    // has ever been persisted yet (TOOLBAR-DEFAULT-001 follow-up).
    const bool firstRunNoOrder = actionOrder.isEmpty();
    if (!customizeEnabled || firstRunNoOrder) {
        // Use minimal default toolbar (not comprehensive - that's for customize UI only)
        actionOrder = LayoutSettingsWidget::getDefaultToolbarOrder();

        if (twoRowMode) {
            // Add row separator for double row mode using default toolbar row distribution
            QStringList row1Actions, row2Actions;
            LayoutSettingsWidget::getDefaultToolbarRowDistribution(row1Actions, row2Actions);

            // Rebuild action order with row separator
            actionOrder.clear();
            actionOrder << row1Actions << "row_separator" << row2Actions;
        }

        // Use default toolbar enabled actions (all actions in default toolbar are enabled)
        enabledActions = LayoutSettingsWidget::getDefaultToolbarEnabledActions();
    } else {
        // Migration: add new actions to saved custom settings.
        // Only enable by default when the action is genuinely new (not yet in actionOrder).
        // If it's already in actionOrder but not in enabledActions, the user disabled it.
        if (!actionOrder.contains("toggle_midipilot")) {
            actionOrder << "separator14" << "toggle_midipilot";
            if (!enabledActions.contains("toggle_midipilot"))
                enabledActions << "toggle_midipilot";
        }
        if (!actionOrder.contains("fix_ffxiv_channels")) {
            int sep14Idx = actionOrder.indexOf("separator14");
            if (sep14Idx >= 0)
                actionOrder.insert(sep14Idx, "fix_ffxiv_channels");
            else
                actionOrder << "fix_ffxiv_channels";
            if (!enabledActions.contains("fix_ffxiv_channels"))
                enabledActions << "fix_ffxiv_channels";
        }
        // v2.0: place the FFXIV drum split right after Fix X|V Channels.
        if (!actionOrder.contains("ffxiv_drum_split")) {
            int ffxivIdx = actionOrder.indexOf("fix_ffxiv_channels");
            if (ffxivIdx >= 0)
                actionOrder.insert(ffxivIdx + 1, "ffxiv_drum_split");
            else
                actionOrder << "ffxiv_drum_split";
            if (!enabledActions.contains("ffxiv_drum_split"))
                enabledActions << "ffxiv_drum_split";
        }
        // Phase 46: the playability check joins the FFXIV block, right after
        // the drum split.
        if (!actionOrder.contains("check_ffxiv_playability")) {
            int drumIdx = actionOrder.indexOf("ffxiv_drum_split");
            if (drumIdx < 0)
                drumIdx = actionOrder.indexOf("fix_ffxiv_channels");
            if (drumIdx >= 0)
                actionOrder.insert(drumIdx + 1, "check_ffxiv_playability");
            else
                actionOrder << "check_ffxiv_playability";
            if (!enabledActions.contains("check_ffxiv_playability"))
                enabledActions << "check_ffxiv_playability";
        }
        if (!actionOrder.contains("explode_chords_to_tracks")) {
            int splitIdx = actionOrder.indexOf("split_channels_to_tracks");
            if (splitIdx >= 0)
                actionOrder.insert(splitIdx, "explode_chords_to_tracks");
            else
                actionOrder << "explode_chords_to_tracks";
            if (!enabledActions.contains("explode_chords_to_tracks"))
                enabledActions << "explode_chords_to_tracks";
        }
        if (!actionOrder.contains("split_channels_to_tracks")) {
            int ffxivIdx = actionOrder.indexOf("fix_ffxiv_channels");
            if (ffxivIdx >= 0)
                actionOrder.insert(ffxivIdx, "split_channels_to_tracks");
            else
                actionOrder << "split_channels_to_tracks";
            if (!enabledActions.contains("split_channels_to_tracks"))
                enabledActions << "split_channels_to_tracks";
        }
        if (!actionOrder.contains("midi_visualizer")) {
            int sep14Idx = actionOrder.indexOf("separator14");
            if (sep14Idx >= 0)
                actionOrder.insert(sep14Idx, "midi_visualizer");
            else
                actionOrder << "midi_visualizer";
            if (!enabledActions.contains("midi_visualizer"))
                enabledActions << "midi_visualizer";
        }
        if (!actionOrder.contains("lyric_visualizer")) {
            int visIdx = actionOrder.indexOf("midi_visualizer");
            if (visIdx >= 0)
                actionOrder.insert(visIdx + 1, "lyric_visualizer");
            else
                actionOrder << "lyric_visualizer";
            if (!enabledActions.contains("lyric_visualizer"))
                enabledActions << "lyric_visualizer";
        }
        if (!actionOrder.contains("mcp_toggle")) {
            int lyricIdx = actionOrder.indexOf("lyric_visualizer");
            if (lyricIdx >= 0)
                actionOrder.insert(lyricIdx + 1, "mcp_toggle");
            else
                actionOrder << "mcp_toggle";
            if (!enabledActions.contains("mcp_toggle"))
                enabledActions << "mcp_toggle";
        }
        if (!actionOrder.contains("ffxiv_toggle")) {
            int mcpIdx = actionOrder.indexOf("mcp_toggle");
            if (mcpIdx >= 0)
                actionOrder.insert(mcpIdx + 1, "ffxiv_toggle");
            else
                actionOrder << "ffxiv_toggle";
            if (!enabledActions.contains("ffxiv_toggle"))
                enabledActions << "ffxiv_toggle";
        }
        // Phase 42.2: migrate existing layouts to include the C64 toggle.
        if (!actionOrder.contains("c64_toggle")) {
            int xivToggleIdx = actionOrder.indexOf("ffxiv_toggle");
            if (xivToggleIdx >= 0)
                actionOrder.insert(xivToggleIdx + 1, "c64_toggle");
            else
                actionOrder << "c64_toggle";
            if (!enabledActions.contains("c64_toggle"))
                enabledActions << "c64_toggle";
        }
        if (!actionOrder.contains("c64_mode_switch")) {
            int c64Idx = actionOrder.indexOf("c64_toggle");
            if (c64Idx >= 0)
                actionOrder.insert(c64Idx + 1, "c64_mode_switch");
            else
                actionOrder << "c64_mode_switch";
            if (!enabledActions.contains("c64_mode_switch"))
                enabledActions << "c64_mode_switch";
        }
        if (!actionOrder.contains("ffxiv_voice_gauge")) {
            int xivIdx = actionOrder.indexOf("ffxiv_toggle");
            if (xivIdx >= 0)
                actionOrder.insert(xivIdx + 1, "ffxiv_voice_gauge");
            else
                actionOrder << "ffxiv_voice_gauge";
            if (!enabledActions.contains("ffxiv_voice_gauge"))
                enabledActions << "ffxiv_voice_gauge";
        }
        // Phase 41: migrate existing saved layouts so the cursor-time
        // display appears (and is enabled) without a Reset to Default.
        if (!actionOrder.contains("time_display")) {
            int gaugeIdx = actionOrder.indexOf("ffxiv_voice_gauge");
            if (gaugeIdx >= 0)
                actionOrder.insert(gaugeIdx + 1, "time_display");
            else
                actionOrder << "time_display";
            if (!enabledActions.contains("time_display"))
                enabledActions << "time_display";
        }
    }

    // Only prepend essential actions for single row mode
    if (!twoRowMode) {
        QStringList finalActionOrder = essentialActions;
        finalActionOrder.append(actionOrder);
        actionOrder = finalActionOrder;
    }

    // Always enable essential actions (including their separators)
    for (const QString &actionId: essentialActions) {
        if (!enabledActions.contains(actionId)) {
            enabledActions << actionId;
        }
    }

    int iconSize = Appearance::toolbarIconSize();

    // CRITICAL: Reset all grid layout constraints before setting up new layout
    // This prevents issues when switching between single/double row modes

    for (int col = 0; col < 10; col++) { // Clear up to 10 columns
        btnLayout->setColumnStretch(col, 0);
        btnLayout->setColumnMinimumWidth(col, 0);
    }
    for (int row = 0; row < 5; row++) { // Clear up to 5 rows
        btnLayout->setRowStretch(row, 0);
        btnLayout->setRowMinimumHeight(row, 0);
    }

    if (twoRowMode) {
        // Create three separate toolbars: essential (larger), top row, bottom row
        QToolBar *essentialToolBar = new QToolBar("Essential", toolbarWidget);
        QToolBar *topToolBar = new QToolBar("Top", toolbarWidget);
        QToolBar *bottomToolBar = new QToolBar("Bottom", toolbarWidget);

        // Essential toolbar setup (larger icons)
        int essentialIconSize = iconSize;
        essentialToolBar->setFloatable(false);
        essentialToolBar->setContentsMargins(0, 0, 0, 0);
        essentialToolBar->layout()->setSpacing(3);
        essentialToolBar->setIconSize(QSize(essentialIconSize, essentialIconSize));
        essentialToolBar->setStyleSheet(Appearance::toolbarInlineStyle());
        essentialToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);

        // Top toolbar setup
        topToolBar->setFloatable(false);
        topToolBar->setContentsMargins(0, 0, 0, 0);
        topToolBar->layout()->setSpacing(3);
        topToolBar->setIconSize(QSize(iconSize, iconSize));
        topToolBar->setStyleSheet(Appearance::toolbarInlineStyle());
        topToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
        topToolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        // Bottom toolbar setup
        bottomToolBar->setFloatable(false);
        bottomToolBar->setContentsMargins(0, 0, 0, 0);
        bottomToolBar->layout()->setSpacing(3);
        bottomToolBar->setIconSize(QSize(iconSize, iconSize));
        bottomToolBar->setStyleSheet(Appearance::toolbarInlineStyle());
        bottomToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
        bottomToolBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        QToolBar *currentToolBar = topToolBar;

        // First, add essential actions to essential toolbar
        QStringList essentialActionsList = LayoutSettingsWidget::getEssentialActionIds();

        for (const QString &actionId: essentialActionsList) {
            if (actionId.startsWith("separator")) {
                essentialToolBar->addSeparator();
                continue;
            }

            QAction *action = getActionById(actionId);
            if (action) {
                // Special handling for open action to add recent files menu
                if (actionId == "open") {
                    QAction *openWithRecentAction = new QAction(action->text(), essentialToolBar);
                    Appearance::setActionIcon(openWithRecentAction, ":/run_environment/graphics/tool/load.png");
                    openWithRecentAction->setShortcut(action->shortcut());
                    openWithRecentAction->setToolTip(action->toolTip());
                    connect(openWithRecentAction, SIGNAL(triggered()), this, SLOT(load()));
                    if (_recentPathsMenu) {
                        openWithRecentAction->setMenu(_recentPathsMenu);
                    }
                    action = openWithRecentAction;
                }

                essentialToolBar->addAction(action);

                // Set text under icon for essential actions
                QWidget *toolButton = essentialToolBar->widgetForAction(action);
                if (QToolButton *button = qobject_cast<QToolButton *>(toolButton)) {
                    button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
                }
            }
        }

        // Add actions to appropriate toolbar
        QStringList essentialIds = LayoutSettingsWidget::getEssentialActionIds();
        for (const QString &actionId: actionOrder) {
            // Essential actions are already handled above, skip them here
            if (essentialIds.contains(actionId)) {
                continue;
            }

            if (actionId == "row_separator") {
                currentToolBar = bottomToolBar;
                continue;
            }

            if (actionId.startsWith("separator")) {
                if (enabledActions.contains(actionId) && !currentToolBar->actions().isEmpty()) {
                    QAction *lastAction = currentToolBar->actions().last();
                    // Avoid adding a separator if the last action was already one.
                    if (lastAction && !lastAction->isSeparator()) {
                        currentToolBar->addSeparator();
                    }
                }
                continue;
            }

            // Skip disabled actions only if customization is enabled
            if (customizeEnabled && !enabledActions.isEmpty() && !enabledActions.contains(actionId)) {
                continue; // Skip disabled actions
            }

            // Use current toolbar for all non-essential actions

            QAction *action = getActionById(actionId);

            // Special handling for open action to add recent files menu (for non-essential open actions)
            if (actionId == "open" && action) {
                // Create a new action with the recent files menu for the toolbar
                QAction *openWithRecentAction = new QAction(action->text(), currentToolBar);
                Appearance::setActionIcon(openWithRecentAction, ":/run_environment/graphics/tool/load.png");
                openWithRecentAction->setShortcut(action->shortcut());
                openWithRecentAction->setToolTip(action->toolTip());
                connect(openWithRecentAction, SIGNAL(triggered()), this, SLOT(load()));
                if (_recentPathsMenu) {
                    openWithRecentAction->setMenu(_recentPathsMenu);
                }
                action = openWithRecentAction;
            }

            if (!action) {
                // Handle special actions that need custom creation
                if (actionId == "open") {
                    // Create special open action with recent files menu
                    action = new QAction(tr("Open..."), currentToolBar);
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/load.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(load()));
                    if (_recentPathsMenu) {
                        action->setMenu(_recentPathsMenu);
                    }
                } else if (actionId == "paste") {
                    // Create paste action if not found
                    action = new QAction(tr("Paste"), currentToolBar);
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/paste.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(paste()));
                }
            }

            // Special handling for midi_visualizer: create widget directly
            if (actionId == "midi_visualizer") {
                _visualizer = new MidiVisualizerWidget(currentToolBar);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _visualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _visualizer, SLOT(playbackStopped()));
                currentToolBar->addWidget(_visualizer);
                continue;
            }
            // Phase 41: retro cursor-time display.
            if (actionId == "time_display") {
                _timeDisplay = new TimeDisplayWidget(currentToolBar);
                _timeDisplay->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
                currentToolBar->addWidget(_timeDisplay);
                continue;
            }
            // Special handling for lyric_visualizer: create karaoke widget
            if (actionId == "lyric_visualizer") {
                _lyricVisualizer = new LyricVisualizerWidget(currentToolBar);
                _lyricVisualizer->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
                currentToolBar->addWidget(_lyricVisualizer);
                continue;
            }
            // Special handling for mcp_toggle: create MCP server toggle widget
            if (actionId == "mcp_toggle" && _mcpServer) {
                _mcpToggleWidget = new McpToggleWidget(_mcpServer, currentToolBar);
                currentToolBar->addWidget(_mcpToggleWidget);
                continue;
            }
            // Special handling for ffxiv_toggle: create FFXIV SoundFont Mode toggle widget
            if (actionId == "ffxiv_toggle") {
                _ffxivToggleWidget = new FfxivToggleWidget(currentToolBar);
                currentToolBar->addWidget(_ffxivToggleWidget);
                continue;
            }
            if (actionId == "c64_toggle") {
                _c64ToggleWidget = new C64ToggleWidget(currentToolBar);
                currentToolBar->addWidget(_c64ToggleWidget);
                continue;
            }
            if (actionId == "c64_mode_switch") {
                _c64ModeSwitch = new C64ModeSwitchWidget(currentToolBar);
                _c64ModeSwitch->setToolbarAction(currentToolBar->addWidget(_c64ModeSwitch));
                continue;
            }
            // Special handling for ffxiv_voice_gauge: FFXIV voice-load gauge (Phase 32.1)
            if (actionId == "ffxiv_voice_gauge") {
                _ffxivVoiceGauge = new FfxivVoiceGaugeWidget(currentToolBar);
                _ffxivVoiceGauge->setFile(file);
                currentToolBar->addWidget(_ffxivVoiceGauge);
                continue;
            }

            if (action) {
                try {
                    currentToolBar->addAction(action);
                } catch (...) {
                    // If adding action fails, skip it
                }
            }
        }

        // Remove any trailing separators from content toolbars only (not essential toolbar)
        removeTrailingSeparators(topToolBar);
        removeTrailingSeparators(bottomToolBar);

        // Layout: Essential toolbar on left, content toolbars stacked on right
        btnLayout->setColumnStretch(1, 1);
        btnLayout->setColumnMinimumWidth(1, 800); // Ensure content toolbars have adequate width for double row
        btnLayout->addWidget(essentialToolBar, 0, 0, 1, 1, Qt::AlignTop | Qt::AlignLeft); // Essential bar in the top row of column 0...
        btnLayout->addWidget(buildTabToolsBar(btnLayout->parentWidget(), essentialIconSize), 1, 0, 1, 1, Qt::AlignTop | Qt::AlignLeft); // ...with the Phase 28 tab-tools row (New Tab / Split / Clone) below it
        btnLayout->addWidget(topToolBar, 0, 1, 1, 1);
        btnLayout->addWidget(bottomToolBar, 1, 1, 1, 1);
    } else {
        // Single-row mode: Create one toolbar
        QToolBar *toolBar = new QToolBar("Main", toolbarWidget);
        toolBar->setFloatable(false);
        toolBar->setContentsMargins(0, 0, 0, 0);
        toolBar->layout()->setSpacing(3);
        toolBar->setIconSize(QSize(iconSize, iconSize));
        toolBar->setStyleSheet(Appearance::toolbarInlineStyle());

        // Add actions to toolbar based on order and enabled state
        for (const QString &actionId: actionOrder) {
            if (actionId.startsWith("separator") || actionId == "row_separator") {
                if (actionId != "row_separator") {
                    // Only add separator if it's enabled and there are actions in the toolbar and the last action isn't already a separator
                    if (enabledActions.contains(actionId) && toolBar->actions().count() > 0) {
                        QAction *lastAction = toolBar->actions().last();
                        if (!lastAction->isSeparator()) {
                            toolBar->addSeparator();
                        }
                    }
                }
                continue;
            }

            // Skip disabled actions only if customization is enabled
            if (customizeEnabled && !enabledActions.isEmpty() && !enabledActions.contains(actionId)) {
                continue; // Skip disabled actions
            }

            QAction *action = getActionById(actionId);

            // Special handling for open action to add recent files menu
            if (actionId == "open" && action) {
                // Create a new action with the recent files menu for the toolbar
                QAction *openWithRecentAction = new QAction(action->text(), toolBar);
                Appearance::setActionIcon(openWithRecentAction, ":/run_environment/graphics/tool/load.png");
                openWithRecentAction->setShortcut(action->shortcut());
                openWithRecentAction->setToolTip(action->toolTip());
                connect(openWithRecentAction, SIGNAL(triggered()), this, SLOT(load()));
                if (_recentPathsMenu) {
                    openWithRecentAction->setMenu(_recentPathsMenu);
                }
                action = openWithRecentAction;
            }

            if (!action) {
                // Handle special actions that need custom creation
                if (actionId == "open") {
                    // Create special open action with recent files menu
                    action = new QAction(tr("Open..."), toolBar);
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/load.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(load()));
                    if (_recentPathsMenu) {
                        action->setMenu(_recentPathsMenu);
                    }
                } else if (actionId == "paste") {
                    // Create paste action if not found
                    action = new QAction(tr("Paste"), toolBar);
                    Appearance::setActionIcon(action, ":/run_environment/graphics/tool/paste.png");
                    connect(action, SIGNAL(triggered()), this, SLOT(paste()));
                }
            }

            // Special handling for midi_visualizer: create widget directly
            if (actionId == "midi_visualizer") {
                _visualizer = new MidiVisualizerWidget(toolBar);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _visualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _visualizer, SLOT(playbackStopped()));
                toolBar->addWidget(_visualizer);
                continue;
            }
            // Phase 41: retro cursor-time display.
            if (actionId == "time_display") {
                _timeDisplay = new TimeDisplayWidget(toolBar);
                _timeDisplay->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _timeDisplay, SLOT(onPlaybackPositionChanged(int)));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _timeDisplay, SLOT(onPlaybackStopped()));
                toolBar->addWidget(_timeDisplay);
                continue;
            }
            // Special handling for lyric_visualizer: create karaoke widget
            if (actionId == "lyric_visualizer") {
                _lyricVisualizer = new LyricVisualizerWidget(toolBar);
                _lyricVisualizer->setFile(file);
                connect(MidiPlayer::playerThread(), SIGNAL(playerStarted()), _lyricVisualizer, SLOT(playbackStarted()));
                connect(MidiPlayer::playerThread(), SIGNAL(playerStopped()), _lyricVisualizer, SLOT(playbackStopped()));
                connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)), _lyricVisualizer, SLOT(onPlaybackPositionChanged(int)));
                toolBar->addWidget(_lyricVisualizer);
                continue;
            }
            // Special handling for mcp_toggle: create MCP server toggle widget
            if (actionId == "mcp_toggle" && _mcpServer) {
                _mcpToggleWidget = new McpToggleWidget(_mcpServer, toolBar);
                toolBar->addWidget(_mcpToggleWidget);
                continue;
            }
            // Special handling for ffxiv_toggle: create FFXIV SoundFont Mode toggle widget
            if (actionId == "ffxiv_toggle") {
                _ffxivToggleWidget = new FfxivToggleWidget(toolBar);
                toolBar->addWidget(_ffxivToggleWidget);
                continue;
            }
            if (actionId == "c64_toggle") {
                _c64ToggleWidget = new C64ToggleWidget(toolBar);
                toolBar->addWidget(_c64ToggleWidget);
                continue;
            }
            if (actionId == "c64_mode_switch") {
                _c64ModeSwitch = new C64ModeSwitchWidget(toolBar);
                _c64ModeSwitch->setToolbarAction(toolBar->addWidget(_c64ModeSwitch));
                continue;
            }
            // Special handling for ffxiv_voice_gauge: FFXIV voice-load gauge (Phase 32.1)
            if (actionId == "ffxiv_voice_gauge") {
                _ffxivVoiceGauge = new FfxivVoiceGaugeWidget(toolBar);
                _ffxivVoiceGauge->setFile(file);
                toolBar->addWidget(_ffxivVoiceGauge);
                continue;
            }

            if (action) {
                try {
                    toolBar->addAction(action);
                } catch (...) {
                    // If adding action fails, skip it
                }
            }
        }

        // Remove any trailing separators
        removeTrailingSeparators(toolBar);

        btnLayout->setColumnStretch(4, 1);
        btnLayout->addWidget(toolBar, 0, 0, 1, 1);
    }
}

QList<ToolbarActionInfo> MainWindow::getDefaultActionsForPlaceholder() {
    // This is a simplified version of the default actions list for placeholder icons
    // We include this here to avoid circular dependencies with LayoutSettingsWidget
    QList<ToolbarActionInfo> actions;

    actions << ToolbarActionInfo{"new", "New", ":/run_environment/graphics/tool/new.png", nullptr, true, true, "File"};
    actions << ToolbarActionInfo{"open", "Open", ":/run_environment/graphics/tool/load.png", nullptr, true, true, "File"};
    actions << ToolbarActionInfo{"save", "Save", ":/run_environment/graphics/tool/save.png", nullptr, true, true, "File"};
    actions << ToolbarActionInfo{"undo", "Undo", ":/run_environment/graphics/tool/undo.png", nullptr, true, true, "Edit"};
    actions << ToolbarActionInfo{"redo", "Redo", ":/run_environment/graphics/tool/redo.png", nullptr, true, true, "Edit"};
    actions << ToolbarActionInfo{"standard_tool", "Standard Tool", ":/run_environment/graphics/tool/select.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"select_left", "Select Left", ":/run_environment/graphics/tool/select_left.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"select_right", "Select Right", ":/run_environment/graphics/tool/select_right.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"new_note", "New Note", ":/run_environment/graphics/tool/newnote.png", nullptr, true, false, "Edit"};
    actions << ToolbarActionInfo{"remove_notes", "Remove Notes", ":/run_environment/graphics/tool/eraser.png", nullptr, true, false, "Edit"};
    actions << ToolbarActionInfo{"copy", "Copy", ":/run_environment/graphics/tool/copy.png", nullptr, true, false, "Edit"};
    actions << ToolbarActionInfo{"paste", "Paste", ":/run_environment/graphics/tool/paste.png", nullptr, true, false, "Edit"};
    actions << ToolbarActionInfo{"glue", "Glue Notes (Same Channel)", ":/run_environment/graphics/tool/glue.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"glue_all_channels", "Glue Notes (All Channels)", ":/run_environment/graphics/tool/glue.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"scissors", "Scissors", ":/run_environment/graphics/tool/scissors.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"delete_overlaps", "Delete Overlaps", ":/run_environment/graphics/tool/deleteoverlap.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{ "size_change", "Size Change", ":/run_environment/graphics/tool/change_size.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"back_to_begin", "Back to Begin", ":/run_environment/graphics/tool/back_to_begin.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"back_marker", "Back Marker", ":/run_environment/graphics/tool/back_marker.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"back", "Back", ":/run_environment/graphics/tool/back.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"play", "Play", ":/run_environment/graphics/tool/play.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"pause", "Pause", ":/run_environment/graphics/tool/pause.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"stop", "Stop", ":/run_environment/graphics/tool/stop.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"record", "Record", ":/run_environment/graphics/tool/record.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"forward", "Forward", ":/run_environment/graphics/tool/forward.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"forward_marker", "Forward Marker", ":/run_environment/graphics/tool/forward_marker.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"metronome", "Metronome", ":/run_environment/graphics/tool/metronome.png", nullptr, true, false, "Playback"};
    actions << ToolbarActionInfo{"align_left", "Align Left", ":/run_environment/graphics/tool/align_left.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"equalize", "Equalize", ":/run_environment/graphics/tool/equalize.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"align_right", "Align Right", ":/run_environment/graphics/tool/align_right.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"zoom_hor_in", "Zoom Horizontal In", ":/run_environment/graphics/tool/zoom_hor_in.png", nullptr, true, false, "View"};
    actions << ToolbarActionInfo{"zoom_hor_out", "Zoom Horizontal Out", ":/run_environment/graphics/tool/zoom_hor_out.png", nullptr, true, false, "View"};
    actions << ToolbarActionInfo{"zoom_ver_in", "Zoom Vertical In", ":/run_environment/graphics/tool/zoom_ver_in.png", nullptr, true, false, "View"};
    actions << ToolbarActionInfo{"zoom_ver_out", "Zoom Vertical Out", ":/run_environment/graphics/tool/zoom_ver_out.png", nullptr, true, false, "View"};
    actions << ToolbarActionInfo{"lock", "Lock Screen", ":/run_environment/graphics/tool/screen_unlocked.png", nullptr, true, false, "View"};
    actions << ToolbarActionInfo{"quantize", "Quantize", ":/run_environment/graphics/tool/quantize.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"magnet", "Magnet", ":/run_environment/graphics/tool/magnet.png", nullptr, true, false, "Tools"};
    actions << ToolbarActionInfo{"thru", "MIDI Thru", ":/run_environment/graphics/tool/connection.png", nullptr, true, false, "MIDI"};
    actions << ToolbarActionInfo{"measure", "Measure", ":/run_environment/graphics/tool/measure.png", nullptr, true, false, "View"};
    actions << ToolbarActionInfo{"time_signature", "Time Signature", ":/run_environment/graphics/tool/meter.png", nullptr, true, false, "View"};
    actions << ToolbarActionInfo{"tempo", "Tempo", ":/run_environment/graphics/tool/tempo.png", nullptr, true, false, "View"};

    return actions;
}

void MainWindow::applyStoredShortcuts() {
    if (!_settings) return;
    _settings->beginGroup("shortcuts");
    for (auto it = _actionMap.constBegin(); it != _actionMap.constEnd(); ++it) {
        const QString &id = it.key();
        QAction *action = it.value();
        if (!action) continue;
        QVariant v = _settings->value(id);
        if (!v.isValid()) continue;
        QStringList seqStrings = v.toStringList();
        QList<QKeySequence> seqs;
        for (const QString &s: seqStrings) {
            if (s.trimmed().isEmpty()) continue;
            seqs << QKeySequence::fromString(s.trimmed());
        }
        if (seqs.isEmpty()) {
            // A stored but empty value is a deliberate unbind (the Keybinds page
            // writes it for a cleared shortcut on an action that has a default);
            // skipping it let the compiled-in default come back after a restart.
            action->setShortcuts(QList<QKeySequence>());
        } else if (seqs.size() == 1) {
            action->setShortcut(seqs.first());
        } else {
            action->setShortcuts(seqs);
        }
    }
    _settings->endGroup();
}

void MainWindow::setActionShortcuts(const QString &actionId, const QList<QKeySequence> &seqs) {
    QAction *action = getActionById(actionId);
    if (!action) return;
    if (seqs.size() <= 1) {
        if (seqs.isEmpty()) action->setShortcut(QKeySequence());
        else action->setShortcut(seqs.first());
    } else {
        action->setShortcuts(seqs);
    }
}

void MainWindow::togglePianoEmulation(bool mode) {
    mw_matrixWidget->setPianoEmulation(mode);
}

void MainWindow::quantizationChanged(QAction *action) {
    _quantizationGrid = action->data().toInt();
}

void MainWindow::convertTempoPreserveDuration() {
    if (!file) {
        return;
    }
    TempoConversionScopeHint hint;
    hint.scope = TempoConversionScope::WholeProject;
    TempoConversionDialog dialog(file, hint, this);
    dialog.exec();
}

void MainWindow::convertTempoForSelection() {
    if (!file) {
        return;
    }
    TempoConversionScopeHint hint;
    const QList<MidiEvent *> sel = Selection::instance()->selectedEvents();
    if (sel.isEmpty()) {
        hint.scope = TempoConversionScope::WholeProject;
    } else {
        hint.scope = TempoConversionScope::SelectedEvents;
        for (MidiEvent *ev : sel) {
            if (ev) {
                hint.selectedEventPtrs.insert(reinterpret_cast<quintptr>(ev));
                // TEMPO-OFFEVENT-001: selections never contain OffEvents -
                // carry each note's linked off along, or the conversion
                // rescales note-ons while their ends keep the old ticks.
                if (auto *on = dynamic_cast<OnEvent *>(ev)) {
                    if (on->offEvent()) {
                        hint.selectedEventPtrs.insert(
                            reinterpret_cast<quintptr>(on->offEvent()));
                    }
                }
            }
        }
    }
    TempoConversionDialog dialog(file, hint, this);
    dialog.exec();
}

void MainWindow::convertTempoForTrack(int trackNumber) {
    if (!file) {
        return;
    }
    TempoConversionScopeHint hint;
    hint.scope = TempoConversionScope::SelectedTracks;
    hint.trackIds.insert(trackNumber);
    TempoConversionDialog dialog(file, hint, this);
    dialog.exec();
}

void MainWindow::convertTempoForChannel(int channel) {
    if (!file) {
        return;
    }
    TempoConversionScopeHint hint;
    hint.scope = TempoConversionScope::SelectedChannels;
    hint.channelIds.insert(channel);
    TempoConversionDialog dialog(file, hint, this);
    dialog.exec();
}

namespace {

/**
 * THIN-SELECTION-001: the events TempoMapThinner drops stay in the document's
 * Selection, and EventTool puts every selected event back into its channel the
 * moment one of them is dragged - MidiEvent::setMidiTime() ends in
 * channelEvents()->insert(), unconditionally. A single note drag after a thin
 * would therefore re-insert the whole dropped tempo map. Tempo events really
 * can be selected: MiscWidget's Tempo editor selects them on click.
 *
 * Only the removed events leave the selection - a note selection the user built
 * up before thinning survives untouched.
 */
void dropThinnedTempoEventsFromSelection(MidiFile *thinnedFile,
                                         const QVector<MidiEvent *> &removed) {
    if (!thinnedFile || removed.isEmpty()) {
        return;
    }
    // forFile(), not instance(): the AI/MCP tool may thin a document that is
    // not the active tab, and that document's own selection is the one holding
    // the stale pointers.
    Selection *selection = Selection::forFile(thinnedFile);
    if (!selection) {
        return; // this document never had a selection
    }
    const QList<MidiEvent *> before = selection->selectedEvents();
    if (before.isEmpty()) {
        return;
    }
    QSet<MidiEvent *> gone;
    gone.reserve(removed.size());
    for (MidiEvent *ev : removed) {
        gone.insert(ev);
    }
    QList<MidiEvent *> kept;
    kept.reserve(before.size());
    for (MidiEvent *ev : before) {
        if (!gone.contains(ev)) {
            kept.append(ev);
        }
    }
    if (kept.size() == before.size()) {
        return; // nothing removed was selected
    }
    // The hook runs INSIDE the thinner's protocol action, so this selection
    // change joins the same single undo step: undoing the thin brings the
    // tempo events back AND re-selects them.
    selection->setSelection(kept);
    // EventWidget::selectionChangedByTool() currently has no receivers, so this
    // call is a notification nobody listens to yet. It is kept - and kept behind
    // the active-document check - so that whoever connects it later gets it only
    // for the document the sidebar and the actions actually describe.
    if (Selection::_eventWidget && selection == Selection::instance()) {
        Selection::_eventWidget->reportSelectionChangedByTool();
    }
}

/** Registers the hook above once, before main() runs, so it covers every
 *  caller of TempoMapThinner::thin() - the Tools menu, the ruler context menu,
 *  the FFXIV playability workbench and the AI/MCP thin_tempo_map tool - without
 *  each of them having to remember. TempoMapThinner itself stays GUI-free (its
 *  test target links without Selection), and a headless build that never gets
 *  here simply keeps the old behaviour. */
struct ThinTempoMapSelectionHookInstaller {
    ThinTempoMapSelectionHookInstaller() {
        TempoMapThinner::setRemovedEventsHook(&dropThinnedTempoEventsFromSelection);
    }
};
const ThinTempoMapSelectionHookInstaller g_thinTempoMapSelectionHookInstaller;

} // namespace

void MainWindow::thinTempoMap() {
    if (!file) {
        return;
    }
    const int before = TempoMapThinner::tempoEventCount(file);
    if (before < 2) {
        QMessageBox::information(
            this, tr("Thin Tempo Map"),
            tr("This file's tempo map already holds a single event - there is "
               "nothing to thin."));
        return;
    }

    // Deliberately assembled here instead of in its own dialog file: the
    // decision is one number, and the preview line is what makes it a
    // decision at all ("2 ms costs me 12,871 -> 47 events").
    QDialog dialog(this);
    dialog.setWindowTitle(tr("Thin Tempo Map"));
    auto *layout = new QVBoxLayout(&dialog);

    auto *intro = new QLabel(
        tr("This file's tempo map holds <b>%Ln</b> tempo event(s). Thinning keeps "
           "the events that carry the timing and drops the rest, so the music "
           "stays where it is while the editor and the game have far less to "
           "read. The timing shift is counted from the file as it was opened, "
           "so running this tool a second time cannot move the music twice.", nullptr, int(before)),
        &dialog);
    intro->setWordWrap(true);
    layout->addWidget(intro);

    auto *form = new QFormLayout();
    auto *toleranceBox = new QDoubleSpinBox(&dialog);
    toleranceBox->setRange(0.0, 50.0);
    toleranceBox->setDecimals(1);
    toleranceBox->setSingleStep(0.5);
    toleranceBox->setValue(TempoMapThinner::kDefaultToleranceMs);
    toleranceBox->setSuffix(tr(" ms"));
    toleranceBox->setToolTip(tr("How far any point of the piece may end up "
                                "from where it was when the file was opened. "
                                "Smaller keeps more tempo events, larger keeps "
                                "fewer."));
    form->addRow(tr("Allowed timing shift:"), toleranceBox);
    layout->addLayout(form);

    auto *preview = new QLabel(&dialog);
    preview->setWordWrap(true);
    layout->addWidget(preview);

    MidiFile *targetFile = file;
    auto updatePreview = [preview, targetFile, toleranceBox]() {
        const double tolerance = toleranceBox->value();
        const TempoMapThinner::Result r =
            TempoMapThinner::thin(targetFile, tolerance, true);
        if (!r.ok) {
            preview->setText(r.error.display());
            return;
        }
        QString text;
        if (r.removed == 0) {
            text = MainWindow::tr(
                "Nothing to remove at this setting - every tempo event is "
                "carrying part of the timing.");
        } else {
            text = MainWindow::tr(
                       "Would keep <b>%1</b> of %Ln event(s) (removing %2). "
                       "Largest timing shift anywhere in the piece: %L3 ms, end "
                       "of the file: %L4 ms.", nullptr, r.before)
                       .arg(QLocale().toString(r.kept))
                       .arg(QLocale().toString(r.removed))
                       .arg(r.maxDriftMs, 0, 'f', 2)
                       .arg(r.endDriftMs, 0, 'f', 2);
        }
        // THIN-RERUN-001: the figures are the TOTAL shift from the file as it
        // was opened, not a fresh allowance for this run. Say so whenever the
        // map has already been thinned, and say plainly when the setting can
        // no longer be met.
        if (r.alreadyDriftedMs > 0.005) {
            text += QStringLiteral("<br>")
                + MainWindow::tr(
                      "This tempo map has already been thinned in this "
                      "session and sits %L1 ms away from the file as opened - "
                      "the figures above count from there, not from now.")
                      .arg(r.alreadyDriftedMs, 0, 'f', 2);
        }
        if (r.maxDriftMs > tolerance + 0.005) {
            text += QStringLiteral("<br><b>")
                + MainWindow::tr(
                      "The piece is already further away than %L1 ms and the "
                      "earlier thinning cannot be taken back from here - undo "
                      "it first if the timing has to stay closer than that.")
                      .arg(tolerance, 0, 'f', 1)
                + QStringLiteral("</b>");
        }
        preview->setText(text);
    };
    connect(toleranceBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            &dialog, updatePreview);
    updatePreview();

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Thin", "verb: thin out the tempo map"));
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    // The document may have been swapped underneath a modal dialog by an
    // agent/MCP run; thin the file the dialog was talking about - if it is
    // still open in either editor group.
    if (!isDocumentOpen(targetFile)) {
        return;
    }
    const TempoMapThinner::Result r =
        TempoMapThinner::thin(targetFile, toleranceBox->value(), false);
    if (!r.ok) {
        QMessageBox::warning(this, tr("Thin Tempo Map"), r.error.display());
        return;
    }
    if (r.removed == 0) {
        statusBar()->showMessage(
            tr("Tempo map unchanged - every event carries part of the timing."),
            6000);
        return;
    }
    statusBar()->showMessage(
        tr("Tempo map thinned: %1 -> %Ln event(s), largest timing shift %L2 ms "
           "from the file as opened.", nullptr, r.kept)
            .arg(QLocale().toString(r.before))
            .arg(r.maxDriftMs, 0, 'f', 2),
        8000);
    updateAll();
}

void MainWindow::quantizeSelection() {
    if (!file) {
        return;
    }

    // get list with all quantization ticks
    QList<int> ticks = file->quantization(_quantizationGrid);

    { QImage icon(":/run_environment/graphics/tool/quantize.png"); file->protocol()->startNewAction(UiText::translate("MainWindow", "Quantify events"), &icon); }  // icon copied by ProtocolStep - no heap QImage
    foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
        int onTime = e->midiTime();
        e->setMidiTime(quantize(onTime, ticks));
        OnEvent *on = dynamic_cast<OnEvent *>(e);
        if (on) {
            MidiEvent *off = on->offEvent();
            off->setMidiTime(quantize(off->midiTime(), ticks) - 1);
            if (off->midiTime() <= on->midiTime()) {
                int idx = ticks.indexOf(off->midiTime() + 1);
                if ((idx >= 0) && (ticks.size() > idx + 1)) {
                    off->setMidiTime(ticks.at(idx + 1) - 1);
                }
            }
        }
    }
    file->protocol()->endAction();
}

int MainWindow::quantize(int t, QList<int> ticks) {
    int min = -1;

    for (int j = 0; j < ticks.size(); j++) {
        if (min < 0) {
            min = j;
            continue;
        }

        int i = ticks.at(j);

        int dist = t - i;

        int a = std::abs(dist);
        int b = std::abs(t - ticks.at(min));

        if (a < b) {
            min = j;
        }

        if (dist < 0) {
            return ticks.at(min);
        }
    }
    return ticks.last();
}

void MainWindow::quantizeNtoleDialog() {
    if (!file || Selection::instance()->selectedEvents().isEmpty()) {
        return;
    }

    // WHY stack-allocated: the heap dialog had no WA_DeleteOnClose and was
    // never deleted, so every invocation leaked one hidden dialog until exit.
    NToleQuantizationDialog d(this);
    d.setModal(true);
    if (d.exec()) {
        quantizeNtole();
    }
}

void MainWindow::quantizeNtole() {
    if (!file || Selection::instance()->selectedEvents().isEmpty()) {
        return;
    }

    // get list with all quantization ticks
    QList<int> ticks = file->quantization(_quantizationGrid);

    { QImage icon(":/run_environment/graphics/tool/quantize.png"); file->protocol()->startNewAction(UiText::translate("MainWindow", "Quantify tuplet"), &icon); }  // icon copied by ProtocolStep - no heap QImage
    // find minimum starting time
    int startTick = -1;
    foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
        int onTime = e->midiTime();
        if ((startTick < 0) || (onTime < startTick)) {
            startTick = onTime;
        }
    }

    // quantize start tick
    startTick = quantize(startTick, ticks);

    // compute new quantization grid
    QList<int> ntoleTicks;
    int ticksDuration = (NToleQuantizationDialog::replaceNumNum * file->ticksPerQuarter() * 4) / (qPow(2, NToleQuantizationDialog::replaceDenomNum));
    int fractionSize = ticksDuration / NToleQuantizationDialog::ntoleNNum;

    for (int i = 0; i <= NToleQuantizationDialog::ntoleNNum; i++) {
        ntoleTicks.append(startTick + i * fractionSize);
    }

    // quantize
    foreach(MidiEvent* e, Selection::instance()->selectedEvents()) {
        int onTime = e->midiTime();
        e->setMidiTime(quantize(onTime, ntoleTicks));
        OnEvent *on = dynamic_cast<OnEvent *>(e);
        if (on) {
            MidiEvent *off = on->offEvent();
            off->setMidiTime(quantize(off->midiTime(), ntoleTicks));
            if (off->midiTime() == on->midiTime()) {
                int idx = ntoleTicks.indexOf(off->midiTime());
                if ((idx >= 0) && (ntoleTicks.size() > idx + 1)) {
                    off->setMidiTime(ntoleTicks.at(idx + 1));
                } else if ((ntoleTicks.size() == idx + 1)) {
                    on->setMidiTime(ntoleTicks.at(idx - 1));
                }
            }
        }
    }
    file->protocol()->endAction();
}

void MainWindow::setSpeed(QAction *action) {
    double d = action->data().toDouble();
    MidiPlayer::setSpeedScale(d);
}

void MainWindow::checkEnableActionsForSelection() {
    bool enabled = Selection::instance()->selectedEvents().size() > 0;
    foreach(QAction* action, _activateWithSelections) {
        action->setEnabled(enabled);
    }
    if (_moveSelectedEventsToChannelMenu) {
        _moveSelectedEventsToChannelMenu->setEnabled(enabled);
    }
    if (_moveSelectedEventsToTrackMenu) {
        _moveSelectedEventsToTrackMenu->setEnabled(enabled);
    }
    if (_copySelectedEventsToChannelMenu) {
        _copySelectedEventsToChannelMenu->setEnabled(enabled);
    }
    if (_copySelectedEventsToTrackMenu) {
        _copySelectedEventsToTrackMenu->setEnabled(enabled);
    }
    if (Tool::currentTool() && Tool::currentTool()->button() && !Tool::currentTool()->button()->isEnabled()) {
        stdToolAction->trigger();
    }
    if (file) {
        undoAction->setEnabled(file->protocol()->stepsBack() > 1);
        redoAction->setEnabled(file->protocol()->stepsForward() > 0);
    }
    if (_midiPilotWidget) {
        _midiPilotWidget->refreshContext();
    }
}

void MainWindow::toolChanged() {
    checkEnableActionsForSelection();
    refreshMiscView();
    refreshMatrixView();
}

void MainWindow::updateStatusBar() {
    if (!file) return;

    // Cursor position: measure and tick
    int tick = file->cursorTick();
    int startOfMeasure = 0, endOfMeasure = 0;
    int measureNum = file->measure(tick, &startOfMeasure, &endOfMeasure);
    int tickInMeasure = tick - startOfMeasure;
    // Derive the beat from the actual meter. Dividing the bar into four (the
    // former "tickInMeasure * 4 / ticksInMeasure") is only right in 4/4: it
    // counted 3/4 bars up to 4, 6/8 bars in dotted quarters, and disagreed with
    // the toolbar's bar/beat display. meterAt() reports the denominator as the
    // SMF power-of-two EXPONENT, so the printed denominator is 1 << denPow.
    int num = 4, denPow = 2;
    file->meterAt(tick, &num, &denPow);
    const int den = 1 << qBound(0, denPow, 16);
    const int tpq = file->ticksPerQuarter();
    int ticksPerBeat = (den > 0 && tpq > 0) ? (tpq * 4 / den) : tpq;
    if (ticksPerBeat <= 0) {
        ticksPerBeat = (tpq > 0) ? tpq : 1;
    }
    int beat = tickInMeasure / ticksPerBeat + 1;
    if (num > 0) {
        beat = qBound(1, beat, num);
    }
    _statusCursorLabel->setText(tr("M:%1 B:%2 | T:%3", "status bar: measure, beat, tick").arg(measureNum).arg(beat).arg(tick));

    // Selection info + chord detection
    const QList<MidiEvent *> sel = Selection::instance()->selectedEvents();
    QList<int> notes;
    for (MidiEvent *ev : sel) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
        if (on) notes.append(on->note());
    }
    _statusSelectionLabel->setText(tr("%n event(s)", "status bar: the selected events", int(sel.size())));

    if (!notes.isEmpty()) {
        QString chord = ChordDetector::detectChord(notes);
        _statusChordLabel->setText(chord.isEmpty() ? "" : chord);
    } else {
        _statusChordLabel->setText("");
    }
}

void MainWindow::sampleUndoMemory() {
    // Both editor groups, deduped by MidiFile* - the same document can sit in
    // both groups at once (same guard as promptSaveAllDirtyTabs).
    QList<MidiFile *> all;
    if (_documentManager) {
        for (Document *d : _documentManager->documents()) {
            if (d->file()) all.append(d->file());
        }
    }
    if (_group1Docs) {
        for (Document *d : _group1Docs->documents()) {
            if (d->file() && !all.contains(d->file())) all.append(d->file());
        }
    }
    if (all.isEmpty() && file) all.append(file);

    // Structural bytes per undo-snapshot map node: measured sizeof of one
    // MSVC x64 std::multimap<int, MidiEvent*> node. Committed heap runs
    // ~a third higher (48 B lands in the 64 B LFH bucket) - hence the "~"
    // in the label and the PrivateUsage column in the measurement log.
    const qint64 kNodeBytes = 48;

    qint64 totalNodes = 0;
    qint64 totalSnaps = 0;
    const bool logging = memLog().isInfoEnabled();
    QStringList perDoc;
    for (MidiFile *f : all) {
        qint64 nodes = 0, snaps = 0;
        for (int ch = 0; ch < 19; ++ch) {
            MidiChannel *c = f->channel(ch);
            if (!c) continue;
            nodes += c->snapshotNodeSum();
            snaps += c->snapshotCount();
        }
        totalNodes += nodes;
        totalSnaps += snaps;
        if (logging) {
            Protocol *p = f->protocol();
            perDoc << QStringLiteral("%1%2: back=%3 fwd=%4 snaps=%5 nodes=%6")
                          .arg(f == file ? QStringLiteral("*") : QString(),
                               QFileInfo(f->path()).fileName())
                          .arg(p ? p->stepsBack() : -1)
                          .arg(p ? p->stepsForward() : -1)
                          .arg(snaps)
                          .arg(nodes);
        }
    }

    const double structMb = totalNodes * kNodeBytes / (1024.0 * 1024.0);
    if (_statusUndoLabel) {
        Protocol *p = file ? file->protocol() : nullptr;
        if (!p) {
            _statusUndoLabel->clear();
        } else {
            // Depth is the ACTIVE document's; the MB figure is the whole
            // session (all tabs, both groups) - closed tabs keep their
            // memory (~MidiFile deliberately leaks the protocol), so the
            // session figure is what actually tracks the process.
            _statusUndoLabel->setText(tr("Undo %1 | ~%2 MB")
                                          .arg(p->stepsBack())
                                          .arg(structMb, 0, 'f', 1));
        }
    }

    if (logging) {
        qint64 privBytes = 0;
        qint64 wsBytes = 0;
#ifdef Q_OS_WIN
        PROCESS_MEMORY_COUNTERS_EX pmc;
        pmc.cb = sizeof(pmc);
        if (GetProcessMemoryInfo(GetCurrentProcess(),
                                 reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&pmc),
                                 sizeof(pmc))) {
            privBytes = static_cast<qint64>(pmc.PrivateUsage);
            wsBytes = static_cast<qint64>(pmc.WorkingSetSize);
        }
#endif
        qCInfo(memLog).noquote()
            << QStringLiteral("sample priv=%1 ws=%2 docs=%3 snaps=%4 structMB=%5 | %6")
                   .arg(privBytes)
                   .arg(wsBytes)
                   .arg(all.size())
                   .arg(totalSnaps)
                   .arg(structMb, 0, 'f', 1)
                   .arg(perDoc.join(QStringLiteral(" | ")));
    }
}

void MainWindow::noteDurationSelected(QAction *action) {
    if (!action) return;

    int divisor = action->data().toInt();
    NewNoteTool::setDurationDivisor(divisor);

    if (divisor > 0) {
        if (_actionMap.contains("new_note")) {
            _actionMap["new_note"]->trigger();
        }
    }
}

void MainWindow::copiedEventsChanged() {
    // If shared clipboard is available, always enable paste
    // The paste operation itself will handle whether there's data or not
    SharedClipboard *clipboard = SharedClipboard::instance();
    bool sharedClipboardAvailable = clipboard->initialize();

    bool enable = EventTool::copiedEvents->size() > 0 || sharedClipboardAvailable;

    if (_pasteAction) {
        _pasteAction->setEnabled(enable);
    }
}

void MainWindow::updateAll() {
    // Update cached rendering settings when settings change
    // This ensures MatrixWidget uses the latest performance settings without
    // expensive QSettings I/O operations during paint events
    if (mw_matrixWidget) mw_matrixWidget->updateRenderingSettings();
    // Second editor group: same cache refresh, otherwise it keeps the old
    // colours/render hints until something else repaints it.
    if (_compareMatrixWidget) _compareMatrixWidget->updateRenderingSettings();

    // Auto-save switched off on the Performance page: drop a pending backup
    // period right away (the scheduler would refuse at fire time as well).
    if (_autoSave && !AutoSaveScheduler::enabledIn(_settings)) {
        _autoSave->stop();
    }

    // Update all widgets. The piano roll needs an explicit repaint of the
    // CONTAINER: updateRenderingSettings() ends in update() on the inner widget,
    // which is hidden (and therefore ignored) under hardware acceleration, so
    // without this the roll kept the previous frame while every other widget
    // adopted the new settings.
    channelWidget->update();
    _trackWidget->update();
    refreshMatrixView();
    refreshMiscView();

    // Refresh channel names in context menus (Move to channel, Delete channel, etc.)
    updateChannelMenu();

    // Reload MCP Server settings (start/stop as needed)
    if (_mcpServer) {
        bool wantEnabled = _settings->value("MCP/enabled", false).toBool();
        quint16 wantPort = _settings->value("MCP/port", 9420).toInt();
        QString wantToken = _settings->value("MCP/auth_token").toString();

        _mcpServer->setAuthToken(wantToken.isEmpty() ? QString() : wantToken);

        if (wantEnabled) {
            // Restart if port changed or not running
            if (!_mcpServer->isRunning() || _mcpServer->port() != wantPort) {
                _mcpServer->stop();
                _mcpServer->start(wantPort);
            }
        } else if (_mcpServer->isRunning()) {
            _mcpServer->stop();
        }
    }
}

void MainWindow::updateRenderingMode() {
    // A rendering option changed on the Performance page. Anti-aliasing and
    // smooth pixmap transforms are cached per MatrixWidget (refreshed here),
    // hardware smooth transforms are read per GL frame - so a repaint of the
    // CONTAINERS is all that is missing (hidden-inner-widget rule, see
    // updateAll()). Doing it on the signal is what makes the change visible at
    // once and independent of how the dialog is closed afterwards: Esc and the
    // window's X never emit settingsChanged() (SP-03, external review
    // 2026-09-06). GPU acceleration and MSAA are startup decisions
    // (QSurfaceFormat, widget construction) and stay restart-only; the page
    // labels both "Changes apply on restart".
    if (mw_matrixWidget) mw_matrixWidget->updateRenderingSettings();
    if (_compareMatrixWidget) _compareMatrixWidget->updateRenderingSettings();
    refreshMatrixView();
    refreshMiscView();
}

void MainWindow::rebuildToolbarFromSettings() {
    // Dedicated method for rebuilding toolbar when settings change
    // Reentrancy guard only - no time-based debounce, because
    // refreshColors() needs this to run synchronously on every theme switch.
    static bool isRebuilding = false;

    if (isRebuilding) {
        return;
    }

    isRebuilding = true;

    if (_toolbarWidget) {
        try {
            // Clear existing toolbar contents while keeping the widget in place
            QGridLayout *toolbarLayout = qobject_cast<QGridLayout *>(_toolbarWidget->layout());
            if (toolbarLayout) {
                bool twoRowMode = Appearance::toolbarTwoRowMode();

                // Find and immediately delete all child toolbars
                QList<QToolBar *> childToolbars = _toolbarWidget->findChildren<QToolBar *>();

                // These widgets are children of the toolbars about to be
                // deleted; null every on-demand pointer (not just _visualizer)
                // so later guarded derefs don't hit freed memory (BUG-CORE-001).
                nullOnDemandToolbarWidgets();

                for (QToolBar *toolbar: childToolbars) {
                    toolbar->setParent(nullptr); // Remove from parent immediately
                    delete toolbar; // Delete immediately instead of deleteLater()
                }

                // Remove all layout items
                while (toolbarLayout->count() > 0) {
                    QLayoutItem *item = toolbarLayout->takeAt(0);
                    if (item) {
                        delete item;
                    }
                }

                // Reset toolbar size constraints to allow proper recalculation
                _toolbarWidget->setMinimumSize(0, 0);
                _toolbarWidget->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);

                // Force-refresh all registered action icons BEFORE rebuilding toolbar
                // so that dynamically created actions (like "Open with recent")
                // inherit the correct updated icon.
                Appearance::refreshAllIcons();

                // Now rebuild the toolbar contents directly in the existing widget
                updateToolbarContents(_toolbarWidget, toolbarLayout);

                // Update geometry without forcing window resize
                _toolbarWidget->updateGeometry();

                // Let the layout system recalculate naturally
                QTimer::singleShot(0, [this]() {
                    if (_toolbarWidget && _toolbarWidget->layout()) {
                        _toolbarWidget->layout()->invalidate();
                        _toolbarWidget->layout()->activate();
                    }
                });

                refreshToolbarIcons();
            } else {
                // If no layout found, fall back to complete rebuild
                rebuildToolbar();
                Appearance::refreshAllIcons();
                refreshToolbarIcons();
            }
        } catch (...) {
            // If update fails, fall back to complete rebuild
            rebuildToolbar();
            Appearance::refreshAllIcons();
            refreshToolbarIcons();
        }
    }

    // Reset the rebuilding guard
    isRebuilding = false;
}

void MainWindow::refreshToolbarIcons() {
    // The individual actions will be refreshed by Appearance::refreshAllIcons()
    // We just need to make sure our toolbar is up to date
    if (_toolbarWidget) {
        try {
            _toolbarWidget->update();

            // Also refresh any child toolbars
            QList<QToolBar *> toolbars = _toolbarWidget->findChildren<QToolBar *>();
            for (QToolBar *toolbar: toolbars) {
                if (toolbar) {
                    toolbar->update();
                }
            }
        } catch (...) {
            // Error refreshing toolbar icons
        }
    }
}

void MainWindow::tweakTime() {
    delete currentTweakTarget;
    currentTweakTarget = new TimeTweakTarget(this);
}

void MainWindow::tweakStartTime() {
    delete currentTweakTarget;
    currentTweakTarget = new StartTimeTweakTarget(this);
}

void MainWindow::tweakEndTime() {
    delete currentTweakTarget;
    currentTweakTarget = new EndTimeTweakTarget(this);
}

void MainWindow::tweakNote() {
    delete currentTweakTarget;
    currentTweakTarget = new NoteTweakTarget(this);
}

void MainWindow::tweakValue() {
    delete currentTweakTarget;
    currentTweakTarget = new ValueTweakTarget(this);
}

void MainWindow::tweakSmallDecrease() {
    currentTweakTarget->smallDecrease();
}

void MainWindow::tweakSmallIncrease() {
    currentTweakTarget->smallIncrease();
}

void MainWindow::tweakMediumDecrease() {
    currentTweakTarget->mediumDecrease();
}

void MainWindow::tweakMediumIncrease() {
    currentTweakTarget->mediumIncrease();
}

void MainWindow::tweakLargeDecrease() {
    currentTweakTarget->largeDecrease();
}

void MainWindow::tweakLargeIncrease() {
    currentTweakTarget->largeIncrease();
}

void MainWindow::navigateSelectionUp() {
    selectionNavigator->up();
}

void MainWindow::navigateSelectionDown() {
    selectionNavigator->down();
}

void MainWindow::navigateSelectionLeft() {
    selectionNavigator->left();
}

void MainWindow::navigateSelectionRight() {
    selectionNavigator->right();
}

void MainWindow::transposeSelectedNotesOctaveUp() {
    if (!file) {
        return;
    }

    QList<MidiEvent *> selectedEvents = Selection::instance()->selectedEvents();
    if (selectedEvents.isEmpty()) {
        return;
    }

    file->protocol()->startNewAction(UiText::translate("MainWindow", "Transpose octave up"));

    foreach(MidiEvent* event, selectedEvents) {
        NoteOnEvent *noteOnEvent = dynamic_cast<NoteOnEvent *>(event);
        if (noteOnEvent) {
            int newNote = noteOnEvent->note() + 12; // Move up one octave (12 semitones)
            if (newNote <= 127) { // MIDI note range is 0-127
                noteOnEvent->setNote(newNote);
            }
        }
    }

    file->protocol()->endAction();
    updateAll();
}

void MainWindow::transposeSelectedNotesOctaveDown() {
    if (!file) {
        return;
    }

    QList<MidiEvent *> selectedEvents = Selection::instance()->selectedEvents();
    if (selectedEvents.isEmpty()) {
        return;
    }

    file->protocol()->startNewAction(UiText::translate("MainWindow", "Transpose octave down"));

    foreach(MidiEvent* event, selectedEvents) {
        NoteOnEvent *noteOnEvent = dynamic_cast<NoteOnEvent *>(event);
        if (noteOnEvent) {
            int newNote = noteOnEvent->note() - 12; // Move down one octave (12 semitones)
            if (newNote >= 0) { // MIDI note range is 0-127
                noteOnEvent->setNote(newNote);
            }
        }
    }

    file->protocol()->endAction();
    updateAll();
}

void MainWindow::removeTrailingSeparators(QToolBar *toolbar) {
    if (!toolbar) return;

    QList<QAction *> actions = toolbar->actions();

    // Remove trailing separators from the end
    while (!actions.isEmpty() && actions.last()->isSeparator()) {
        QAction *lastAction = actions.takeLast();
        toolbar->removeAction(lastAction);
    }
}

void MainWindow::applyWidgetSizeConstraints() {
    // Check if widget size unlocking is enabled (requires restart)
    bool unlockSizes = _settings->value("unlock_widget_sizes", false).toBool();

    if (unlockSizes) {
        // Remove minimum size constraints to allow full resizing
        if (upperTabWidget) {
            upperTabWidget->setMinimumSize(0, 0);
            upperTabWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        }
        if (lowerTabWidget) {
            lowerTabWidget->setMinimumSize(0, 0);
            lowerTabWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        }
        if (chooserWidget) {
            chooserWidget->setMinimumWidth(0); // Allow width to resize/clip
            // Fix the height to prevent stretching when there are gaps
            chooserWidget->setMaximumHeight(chooserWidget->sizeHint().height());
            chooserWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        }
        if (tracksWidget) {
            tracksWidget->setMinimumSize(0, 0);
            tracksWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        }
        if (channelsWidget) {
            channelsWidget->setMinimumSize(0, 0);
            channelsWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        }
        if (rightSplitter) {
            rightSplitter->setChildrenCollapsible(true);
            // Allow all widgets in the splitter to collapse to very small sizes
            for (int i = 0; i < rightSplitter->count(); ++i) {
                rightSplitter->setCollapsible(i, true);
            }
            // Allow the rightSplitter itself to resize smaller and clip content
            rightSplitter->setMinimumSize(0, 0);
            rightSplitter->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        }
        if (mainSplitter) {
            mainSplitter->setChildrenCollapsible(true);
            // Allow the right side (index 1) to be collapsible but don't change stretch factors
            mainSplitter->setCollapsible(1, true);
        }
    }
    else
    {
        if (chooserWidget)
        {
            chooserWidget->setMaximumHeight(chooserWidget->sizeHint().height());
            chooserWidget->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        }

        // Ensure the splitter can still collapse chooserWidget
        if (rightSplitter)
        {
            rightSplitter->setChildrenCollapsible(true);

            // Find chooserWidget's index in the splitter
            int chooserIndex = rightSplitter->indexOf(chooserWidget);
            if (chooserIndex != -1)
            {
                rightSplitter->setCollapsible(chooserIndex, true);
            }
        }
    }
}

// ============================================================================
// Lyrics
// ============================================================================

void MainWindow::importLyricsSrt() {
    if (!file) {
        QMessageBox::warning(this, tr("Import Lyrics"), tr("No file loaded."));
        return;
    }

    // The document may be swapped underneath the modal dialog by an agent/MCP
    // run; import into the file the user invoked the action on.
    MidiFile *targetFile = file;

    QString path = QFileDialog::getOpenFileName(this, tr("Import SRT Lyrics"),
        startDirectory, tr("SRT Subtitle Files (*.srt);;All Files (*)"));
    if (path.isEmpty())
        return;
    if (!isDocumentOpen(targetFile))
        return; // target document was closed while the dialog was open

    LyricManager *mgr = targetFile->lyricManager();
    if (!mgr)
        return;

    mgr->importFromSrt(path);

    // Show lyric timeline
    _lyricArea->setVisible(true);
    if (_toggleLyricTimeline)
        _toggleLyricTimeline->setChecked(true);
    _lyricTimeline->update();
    updateAll();

    QMessageBox::information(this, tr("Import Lyrics"),
        tr("Imported %n lyric block(s) from SRT file.", nullptr, mgr->count()));
}

void MainWindow::importLyricsText() {
    if (!file) {
        QMessageBox::warning(this, tr("Import Lyrics"), tr("No file loaded."));
        return;
    }

    // WHY targetFile: the modal dialog below spins a nested event loop and an
    // agent/MCP run may switch the active tab meanwhile. Every tick computation
    // and the import itself must describe the SAME document, so bind it once.
    MidiFile *targetFile = file;
    LyricManager *mgr = targetFile->lyricManager();
    if (!mgr)
        return;

    int fileDurationMs = targetFile->msOfTick(targetFile->endTick());
    LyricImportDialog dialog(fileDurationMs, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    if (!isDocumentOpen(targetFile))
        return; // target document was closed while the dialog was open

    QStringList phrases = dialog.parsedPhrases();
    if (phrases.isEmpty())
        return;

    int startOffsetMs = static_cast<int>(dialog.startOffsetSec() * 1000.0);
    int startTick = targetFile->tick(startOffsetMs);

    if (dialog.importMode() == LyricImportDialog::EvenSpacing) {
        // Distribute evenly across file duration
        int defaultDurationMs = static_cast<int>(dialog.phraseDurationSec() * 1000.0);
        int defaultDurationTicks = targetFile->tick(startOffsetMs + defaultDurationMs) - startTick;
        if (defaultDurationTicks < 1) defaultDurationTicks = 480;

        // Calculate total available ticks
        int endTick = targetFile->endTick();
        int availableTicks = endTick - startTick;
        int spacing = (phrases.size() > 1) ? (availableTicks / phrases.size()) : availableTicks;

        // Use the smaller of even spacing or default duration
        int phraseTicks = qMin(spacing, defaultDurationTicks);
        if (phraseTicks < 1) phraseTicks = 480;

        // Build text with one phrase per line, import via LyricManager
        QString text = phrases.join('\n');
        mgr->importFromPlainText(text, startTick, phraseTicks, true);
    } else {
        // Sync Later: placeholder timings with default duration
        int defaultDurationMs = static_cast<int>(dialog.phraseDurationSec() * 1000.0);
        int defaultDurationTicks = targetFile->tick(startOffsetMs + defaultDurationMs) - startTick;
        if (defaultDurationTicks < 1) defaultDurationTicks = 480;

        QString text = phrases.join('\n');
        mgr->importFromPlainText(text, startTick, defaultDurationTicks, true);
    }

    // Show lyric timeline
    _lyricArea->setVisible(true);
    if (_toggleLyricTimeline)
        _toggleLyricTimeline->setChecked(true);
    _lyricTimeline->update();
    updateAll();

    QMessageBox::information(this, tr("Import Lyrics"),
        tr("Imported %n lyric phrase(s).", nullptr, mgr->count()));

    // If user chose "Import & Sync Now", launch the sync dialog immediately
    if (dialog.importMode() == LyricImportDialog::SyncNow) {
        // syncLyrics() works on the active document; re-assert the import
        // target if the tab was switched while the dialog was open.
        if (targetFile != file)
            setActiveDocument(targetFile);
        syncLyrics();
    }
}

void MainWindow::syncLyrics() {
    if (!file) {
        QMessageBox::warning(this, tr("Sync Lyrics"), tr("No file loaded."));
        return;
    }

    LyricManager *mgr = file->lyricManager();
    if (!mgr || !mgr->hasLyrics()) {
        QMessageBox::warning(this, tr("Sync Lyrics"),
            tr("No lyrics to sync. Import lyrics first using Import Lyrics (SRT) or Import Lyrics (Text)."));
        return;
    }

    // Stop any current playback
    if (MidiPlayer::isPlaying()) {
        stop();
    }

    // Reset cursor to beginning
    file->setCursorTick(0);
    file->setPauseTick(-1);

    // Bind the document the dialog is editing; the active tab may be switched
    // underneath the modal dialog by an agent/MCP run.
    MidiFile *targetFile = file;
    LyricSyncDialog dialog(targetFile, this);
    if (dialog.exec() == QDialog::Accepted) {
        _lyricTimeline->update();
        updateAll();
        markEditedFor(targetFile);
    }

    // Reset file state after sync (only if the document is still open)
    if (isDocumentOpen(targetFile))
        targetFile->setPauseTick(-1);
}

void MainWindow::exportLyricsSrt() {
    if (!file) {
        QMessageBox::warning(this, tr("Export Lyrics"), tr("No file loaded."));
        return;
    }

    LyricManager *mgr = file->lyricManager();
    if (!mgr || !mgr->hasLyrics()) {
        QMessageBox::warning(this, tr("Export Lyrics"), tr("No lyrics to export."));
        return;
    }

    QString path = QFileDialog::getSaveFileName(this, tr("Export SRT Lyrics"),
        startDirectory, tr("SRT Subtitle Files (*.srt)"));
    if (path.isEmpty())
        return;

    if (mgr->exportToSrt(path)) {
        QMessageBox::information(this, tr("Export Lyrics"),
            tr("Exported %n lyric block(s) to SRT file.", nullptr, mgr->count()));
    } else {
        QMessageBox::warning(this, tr("Export Lyrics"),
            tr("Failed to export lyrics to SRT file."));
    }
}

void MainWindow::importLyricsLrc() {
    if (!file) {
        QMessageBox::warning(this, tr("Import Lyrics"), tr("No file loaded."));
        return;
    }

    QString path = QFileDialog::getOpenFileName(this, tr("Import LRC Lyrics"),
        startDirectory, tr("LRC Lyric Files (*.lrc)"));
    if (path.isEmpty())
        return;

    LyricMetadata importedMeta;
    QList<LyricBlock> blocks = LrcExporter::importLrc(path, file, &importedMeta);
    if (blocks.isEmpty()) {
        QMessageBox::warning(this, tr("Import Lyrics"),
            tr("No lyrics found in the LRC file."));
        return;
    }

    LyricManager *mgr = file->lyricManager();

    // Wrap entire import in a single Protocol action (P3-002)
    // Use direct insertion instead of addBlock() which creates nested actions
    file->protocol()->startNewAction(UiText::translate("MainWindow", "Import Lyrics (LRC)"));
    // Header tags ([ar:], [ti:], ...) are written INSIDE this action: with its
    // own action they became a second undo step and one Ctrl+Z left the
    // header events behind (review R231-09).
    if (!importedMeta.isEmpty()) {
        mgr->setMetadata(importedMeta, /*ownAction=*/false);
    }
    MidiTrack *defaultTrack = (file->numTracks() > 0) ? file->track(0) : nullptr;
    for (const LyricBlock &block : blocks) {
        LyricBlock b = block;
        if (defaultTrack) {
            MidiTrack *track = defaultTrack;
            if (b.trackIndex >= 0 && b.trackIndex < file->numTracks())
                track = file->track(b.trackIndex);
            TextEvent *te = new TextEvent(16, track);
            te->setText(b.text);
            te->setType(TextEvent::LYRIK);
            file->channel(16)->insertEvent(te, b.startTick);
            b.sourceEvent = te;
        }
        mgr->insertSorted(b);
    }
    file->protocol()->endAction();
    emit mgr->lyricsChanged();

    // Show lyric timeline
    _lyricArea->setVisible(true);
    if (_toggleLyricTimeline)
        _toggleLyricTimeline->setChecked(true);
    _lyricTimeline->update();
    updateAll();
    markEdited();

    QMessageBox::information(this, tr("Import Lyrics"),
        tr("Imported %n lyric block(s) from LRC file.", nullptr, int(blocks.size())));
}

void MainWindow::exportLyricsLrc() {
    if (!file) {
        QMessageBox::warning(this, tr("Export Lyrics"), tr("No file loaded."));
        return;
    }

    LyricManager *mgr = file->lyricManager();
    if (!mgr || !mgr->hasLyrics()) {
        QMessageBox::warning(this, tr("Export Lyrics"), tr("No lyrics to export."));
        return;
    }

    QString path = QFileDialog::getSaveFileName(this, tr("Export LRC Lyrics"),
        startDirectory, tr("LRC Lyric Files (*.lrc)"));
    if (path.isEmpty())
        return;

    LyricMetadata metadata = mgr->metadata();
    // If no title set in metadata, fall back to filename
    if (metadata.title.isEmpty())
        metadata.title = QFileInfo(file->path()).fileName();

    if (LrcExporter::exportLrc(path, mgr->allBlocks(), file, metadata)) {
        QMessageBox::information(this, tr("Export Lyrics"),
            tr("Exported %n lyric block(s) to LRC file.", nullptr, mgr->count()));
    } else {
        QMessageBox::warning(this, tr("Export Lyrics"),
            tr("Failed to export lyrics to LRC file."));
    }
}

void MainWindow::exportMusicXml() {
    if (!file) {
        QMessageBox::warning(this, tr("Export MusicXML"), tr("No file loaded."));
        return;
    }

    // Build the score first so we can refuse an empty export before prompting
    // for a path — a note-less file would otherwise yield invalid MusicXML
    // (empty <part-list>, no <part>) (BUG-XML-001).
    score::Score s = score::build(file);
    if (s.parts.isEmpty()) {
        QMessageBox::information(this, tr("Export MusicXML"),
            tr("Nothing to export — this file has no notes."));
        return;
    }
    if (!file->path().isEmpty())
        s.title = QFileInfo(file->path()).completeBaseName();

    QString suggested = startDirectory;
    if (!file->path().isEmpty()) {
        QFileInfo fi(file->path());
        suggested = fi.absolutePath() + "/" + fi.completeBaseName() + ".musicxml";
    }
    QString path = QFileDialog::getSaveFileName(this, tr("Export MusicXML"),
        suggested, tr("MusicXML (*.musicxml)"));
    if (path.isEmpty())
        return;
    if (!path.endsWith(".musicxml", Qt::CaseInsensitive) &&
        !path.endsWith(".xml", Qt::CaseInsensitive))
        path += ".musicxml";

    const QByteArray xml = MusicXmlWriter::write(s);

    QFile out(path);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::warning(this, tr("Export MusicXML"),
            tr("Could not write to:\n%1").arg(path));
        return;
    }
    // WHY: QFile buffers, so a short write (disk full, network share gone)
    // only shows in the write/flush result; do not report success over a
    // truncated file.
    const qint64 written = out.write(xml);
    const bool flushed = out.flush();
    out.close();
    if (written != xml.size() || !flushed || out.error() != QFileDevice::NoError) {
        QFile::remove(path);
        QMessageBox::warning(this, tr("Export MusicXML"),
            tr("Could not write to:\n%1").arg(path));
        return;
    }

    statusBar()->showMessage(
        tr("Exported %n part(s) to MusicXML: %1", nullptr, int(s.parts.size())).arg(QFileInfo(path).fileName()),
        5000);
}

void MainWindow::embedLyricsInMidi() {
    if (!file) {
        QMessageBox::warning(this, tr("Embed Lyrics"), tr("No file loaded."));
        return;
    }

    LyricManager *mgr = file->lyricManager();
    if (!mgr || !mgr->hasLyrics()) {
        QMessageBox::warning(this, tr("Embed Lyrics"), tr("No lyrics to embed."));
        return;
    }

    mgr->exportToTextEvents();
    markEdited();
    updateAll();

    QMessageBox::information(this, tr("Embed Lyrics"),
        tr("Embedded %n lyric event(s) into the MIDI file.", nullptr, mgr->count()));
}

void MainWindow::clearAllLyrics() {
    if (!file) {
        QMessageBox::warning(this, tr("Clear Lyrics"), tr("No file loaded."));
        return;
    }

    LyricManager *mgr = file->lyricManager();
    if (!mgr || !mgr->hasLyrics()) {
        QMessageBox::warning(this, tr("Clear Lyrics"), tr("No lyrics to clear."));
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this,
        tr("Clear All Lyrics"),
        tr("Are you sure you want to remove all %n lyric block(s)?\nThis action can be undone with Ctrl+Z.", nullptr, mgr->count()),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (reply != QMessageBox::Yes)
        return;

    mgr->clearAllBlocks();
    _lyricTimeline->update();
    updateAll();
}

// ============================================================================
// Audio Export
// ============================================================================

#ifdef FLUIDSYNTH_SUPPORT

void MainWindow::exportAudio() {
    if (!file) return;

    ExportDialog dlg(file, this);
    if (dlg.exec() != QDialog::Accepted) return;

    ExportOptions opts = dlg.exportOptions();

    // Authentic-SID export: render the ORIGINAL .sid through libsidplayfp (no
    // MIDI / FluidSynth / SoundFont involved), bypassing the whole MIDI render
    // path below. Only offered when a .sid is loaded.
    if (dlg.exportOriginalSid()) {
        const int fromMs = (opts.startTick >= 0) ? file->msOfTick(opts.startTick) : 0;
        const int toMs   = (opts.endTick > 0)   ? file->msOfTick(opts.endTick)
                                                 : static_cast<int>(file->maxTime());
        startSidExport(opts.outputFilePath, opts.fileType, fromMs, toMs,
                       static_cast<int>(opts.encodingQuality * 100.0 + 0.5), opts.mp3Bitrate);
        return;
    }

    // Mirror live-playback mute behaviour (MidiFile::channelMuted handles
    // both per-channel mute and solo): build a bitmask of channels the
    // export should drop. Without this, exporting with some channels
    // muted still produces all instruments in the rendered file.
    quint32 mutedMask = 0;
    for (int ch = 0; ch < 16; ++ch) {
        if (file->channelMuted(ch)) mutedMask |= (1u << ch);
    }
    opts.mutedChannelsMask = mutedMask;

    // If any *track* is muted we must rewrite a temp MIDI file with
    // those track events stripped, because the offline FluidSynth
    // player loses track identity once it's flat events on channels.
    bool anyTrackMuted = false;
    if (file->tracks()) {
        for (MidiTrack *t : *file->tracks()) {
            if (t && t->muted()) { anyTrackMuted = true; break; }
        }
    }

    // Build a drum-track-name → FFXIV percussion program map. When
    // FFXIV mode is on, MidiFile::save() injects a CH9 PC before each
    // NoteOn from a track in this map so the offline render hits the
    // correct percussion preset (mirrors the live MidiOutput per-note
    // PC injection). Fixes "Snare Drum exports as Bongo" when snare
    // hits don't sit on the GM standard keys.
    QHash<QString, int> drumProgramMap;
#ifdef FLUIDSYNTH_SUPPORT
    const bool ffxivOn = FluidSynthEngine::instance() &&
                         FluidSynthEngine::instance()->ffxivSoundFontMode();
    if (ffxivOn && file->tracks()) {
        for (MidiTrack *t : *file->tracks()) {
            if (!t) continue;
            int prog = FluidSynthEngine::instance()->drumProgramForTrackName(t->name());
            if (prog >= 0) drumProgramMap.insert(t->name(), prog);
        }
    }
#else
    const bool ffxivOn = false;
#endif
    // WHY !file->saved(): the on-disk .mid is stale once the document has
    // unsaved edits; render the in-memory state (via the temp file) instead of
    // silently exporting the last saved version.
    const bool needTempFile = anyTrackMuted || !drumProgramMap.isEmpty() || !file->saved();

    // FluidSynth needs a standard MIDI file. If the loaded file is a Guitar Pro
    // or other non-MIDI format, save the in-memory data to a temp .mid first.
    QString filePath = file->path();
    QString ext = QFileInfo(filePath).suffix().toLower();
    if ((ext == "mid" || ext == "midi") && !needTempFile) {
        opts.midiFilePath = filePath;
    } else {
        QString tempMidi = QDir::tempPath() + "/midieditor_export_temp.mid";
        // markSaved=false: a temp render file must not clear the dirty flag.
        if (!file->save(tempMidi, /*skipMutedTrackEvents=*/anyTrackMuted, drumProgramMap,
                        /*markSaved=*/false)) {
            QMessageBox::critical(this, tr("Export Failed"),
                                  tr("Could not prepare MIDI data for export."));
            return;
        }
        opts.midiFilePath = tempMidi;
        opts.deleteMidiFileAfterExport = true;
    }
    startExport(opts);
}

void MainWindow::exportAudioSelection() {
    if (!file) return;

    QList<MidiEvent *> sel = Selection::instance()->selectedEvents();
    if (sel.isEmpty()) return;

    int minTick = INT_MAX, maxTick = 0;
    for (MidiEvent *ev : sel) {
        if (ev->midiTime() < minTick) minTick = ev->midiTime();
        int end = ev->midiTime();
        if (NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev)) {
            if (on->offEvent()) end = on->offEvent()->midiTime();
        }
        if (end > maxTick) maxTick = end;
    }

    ExportDialog dlg(file, this);
    dlg.setSelectionRange(minTick, maxTick);
    if (dlg.exec() != QDialog::Accepted) return;

    ExportOptions opts = dlg.exportOptions();

    // Authentic-SID export (see exportAudio): render the original .sid directly.
    if (dlg.exportOriginalSid()) {
        const int fromMs = (opts.startTick >= 0) ? file->msOfTick(opts.startTick) : 0;
        const int toMs   = (opts.endTick > 0)   ? file->msOfTick(opts.endTick)
                                                 : static_cast<int>(file->maxTime());
        startSidExport(opts.outputFilePath, opts.fileType, fromMs, toMs,
                       static_cast<int>(opts.encodingQuality * 100.0 + 0.5), opts.mp3Bitrate);
        return;
    }

    // Mirror live-playback mute behaviour: drop muted (or solo'd-out)
    // channels from the rendered audio.
    quint32 mutedMask = 0;
    for (int ch = 0; ch < 16; ++ch) {
        if (file->channelMuted(ch)) mutedMask |= (1u << ch);
    }
    opts.mutedChannelsMask = mutedMask;

    bool anyTrackMuted = false;
    if (file->tracks()) {
        for (MidiTrack *t : *file->tracks()) {
            if (t && t->muted()) { anyTrackMuted = true; break; }
        }
    }

    QHash<QString, int> drumProgramMap;
#ifdef FLUIDSYNTH_SUPPORT
    const bool ffxivOn = FluidSynthEngine::instance() &&
                         FluidSynthEngine::instance()->ffxivSoundFontMode();
    if (ffxivOn && file->tracks()) {
        for (MidiTrack *t : *file->tracks()) {
            if (!t) continue;
            int prog = FluidSynthEngine::instance()->drumProgramForTrackName(t->name());
            if (prog >= 0) drumProgramMap.insert(t->name(), prog);
        }
    }
#else
    const bool ffxivOn = false;
#endif
    // WHY !file->saved(): the selection range comes from the in-memory events,
    // so the render must come from the in-memory state too (see exportAudio).
    const bool needTempFile = anyTrackMuted || !drumProgramMap.isEmpty() || !file->saved();

    QString filePath = file->path();
    QString ext = QFileInfo(filePath).suffix().toLower();
    if ((ext == "mid" || ext == "midi") && !needTempFile) {
        opts.midiFilePath = filePath;
    } else {
        QString tempMidi = QDir::tempPath() + "/midieditor_export_temp.mid";
        // markSaved=false: a temp render file must not clear the dirty flag.
        if (!file->save(tempMidi, /*skipMutedTrackEvents=*/anyTrackMuted, drumProgramMap,
                        /*markSaved=*/false)) {
            QMessageBox::critical(this, tr("Export Failed"),
                                  tr("Could not prepare MIDI data for export."));
            return;
        }
        opts.midiFilePath = tempMidi;
        opts.deleteMidiFileAfterExport = true;
    }
    startExport(opts);
}

void MainWindow::startExport(const ExportOptions &opts) {
    FluidSynthEngine *engine = FluidSynthEngine::instance();

    // Track temp MIDI file for cleanup
    _exportTempMidiPath = opts.deleteMidiFileAfterExport ? opts.midiFilePath : QString();

    // Create progress dialog
    _exportProgressDialog = new QProgressDialog(tr("Exporting audio..."), tr("Cancel"), 0, 100, this);
    _exportProgressDialog->setWindowModality(Qt::WindowModal);
    _exportProgressDialog->setMinimumDuration(0);
    _exportProgressDialog->setValue(0);

    connect(engine, &FluidSynthEngine::exportProgress, this, [this](int pct) {
        if (_exportProgressDialog) {
            // For MP3: WAV render is 0-70%, LAME encode is 70-100%
            // For others: 0-100% directly
            _exportProgressDialog->setValue(pct);
        }
    });
    connect(engine, &FluidSynthEngine::exportFinished, this, &MainWindow::onExportFinished);
    connect(engine, &FluidSynthEngine::exportCancelled, this, &MainWindow::onExportCancelled);
    connect(_exportProgressDialog, &QProgressDialog::canceled, engine, &FluidSynthEngine::cancelExport);

#ifdef LAME_SUPPORT
    bool isMp3 = (opts.fileType == "mp3");
#else
    bool isMp3 = false;
#endif

    if (isMp3) {
#ifdef LAME_SUPPORT
        // MP3 pipeline: render WAV to temp → encode MP3 → delete temp
        ExportOptions wavOpts = opts;
        wavOpts.fileType = "wav";
        wavOpts.sampleFormat = "s16"; // LAME needs 16-bit PCM
        wavOpts.outputFilePath = QDir::tempPath() + "/midieditor_export_temp.wav";

        QString finalMp3Path = opts.outputFilePath;
        int mp3Bitrate = opts.mp3Bitrate;

        // Override progress to scale WAV phase to 0-70%
        disconnect(engine, &FluidSynthEngine::exportProgress, nullptr, nullptr);
        connect(engine, &FluidSynthEngine::exportProgress, this, [this](int pct) {
            if (_exportProgressDialog) {
                _exportProgressDialog->setValue(pct * 70 / 100);
            }
        });

        // Override finish to chain LAME encoding
        disconnect(engine, &FluidSynthEngine::exportFinished, nullptr, nullptr);
        connect(engine, &FluidSynthEngine::exportFinished, this,
                [this, wavOpts, finalMp3Path, mp3Bitrate](bool success, const QString &) {
            if (!success) {
                QFile::remove(wavOpts.outputFilePath);
                onExportFinished(false, finalMp3Path);
                return;
            }

            // Phase 2: encode WAV → MP3 in background
            if (_exportProgressDialog) {
                _exportProgressDialog->setLabelText(tr("Encoding MP3..."));
                _exportProgressDialog->setValue(70);
            }

            QString tempWav = wavOpts.outputFilePath;
            QThreadPool::globalInstance()->start([this, tempWav, finalMp3Path, mp3Bitrate]() {
                bool ok = LameEncoder::encode(tempWav, finalMp3Path, mp3Bitrate,
                    [this](int pct) {
                        // Scale LAME progress 0-100 to dialog 70-100
                        int scaled = 70 + pct * 30 / 100;
                        QMetaObject::invokeMethod(this, [this, scaled]() {
                            if (_exportProgressDialog) {
                                _exportProgressDialog->setValue(scaled);
                            }
                        }, Qt::QueuedConnection);
                    },
                    FluidSynthEngine::instance()->cancelExportFlag());

                // Clean up temp WAV
                QFile::remove(tempWav);

                QMetaObject::invokeMethod(this, [this, ok, finalMp3Path]() {
                    if (!ok && FluidSynthEngine::instance()->cancelExportFlag()->load()) {
                        onExportCancelled();
                    } else {
                        onExportFinished(ok, finalMp3Path);
                    }
                }, Qt::QueuedConnection);
            });
        });

        // Run WAV render in background thread
        QThreadPool::globalInstance()->start([engine, wavOpts]() {
            engine->exportAudio(wavOpts);
        });
#endif // LAME_SUPPORT
    } else {
        // Standard pipeline: direct render
        ExportOptions optsCopy = opts;
        QThreadPool::globalInstance()->start([engine, optsCopy]() {
            engine->exportAudio(optsCopy);
        });
    }
}

void MainWindow::startSidExport(const QString &outputPath, const QString &fileType,
                                int fromMs, int toMs, int oggQuality, int mp3Bitrate) {
    SidAudioPlayer *sid = SidAudioPlayer::instance();
    if (!sid->hasSource()) {
        onExportFinished(false, outputPath);
        return;
    }

    // This path renders no temp MIDI; clear so the shared finish handlers'
    // temp-MIDI cleanup is a no-op. _sidExportCancel is the dialog's Cancel flag.
    _exportTempMidiPath.clear();
    _sidExportCancel.store(false);

    _exportProgressDialog = new QProgressDialog(tr("Exporting SID audio..."), tr("Cancel"), 0, 100, this);
    _exportProgressDialog->setWindowModality(Qt::WindowModal);
    _exportProgressDialog->setMinimumDuration(0);
    _exportProgressDialog->setValue(0);
    connect(_exportProgressDialog, &QProgressDialog::canceled, this, [this]() {
        _sidExportCancel.store(true);
    });

    // Push progress from the worker thread to the dialog on the GUI thread.
    auto pushProgress = [this](int pct) {
        QMetaObject::invokeMethod(this, [this, pct]() {
            if (_exportProgressDialog) _exportProgressDialog->setValue(pct);
        }, Qt::QueuedConnection);
    };

#ifdef LAME_SUPPORT
    const bool isMp3 = (fileType.compare(QStringLiteral("mp3"), Qt::CaseInsensitive) == 0);
#else
    const bool isMp3 = false;
#endif

    if (isMp3) {
#ifdef LAME_SUPPORT
        // MP3: SID -> temp WAV (0-70%) -> LAME encode (70-100%).
        const QString tempWav = QDir::tempPath() + QStringLiteral("/midieditor_sid_export_temp.wav");
        const QString finalMp3 = outputPath;
        QThreadPool::globalInstance()->start(
            [this, sid, tempWav, finalMp3, fromMs, toMs, mp3Bitrate, pushProgress]() {
                bool wavOk = sid->exportToFile(tempWav, QStringLiteral("wav"), fromMs, toMs, 60,
                    [pushProgress](int pct) { pushProgress(pct * 70 / 100); },
                    &_sidExportCancel);
                if (!wavOk) {
                    QFile::remove(tempWav);
                    QMetaObject::invokeMethod(this, [this, finalMp3]() {
                        if (_sidExportCancel.load()) onExportCancelled();
                        else onExportFinished(false, finalMp3);
                    }, Qt::QueuedConnection);
                    return;
                }
                QMetaObject::invokeMethod(this, [this]() {
                    if (_exportProgressDialog) {
                        _exportProgressDialog->setLabelText(tr("Encoding MP3..."));
                        _exportProgressDialog->setValue(70);
                    }
                }, Qt::QueuedConnection);
                bool ok = LameEncoder::encode(tempWav, finalMp3, mp3Bitrate,
                    [pushProgress](int pct) { pushProgress(70 + pct * 30 / 100); },
                    &_sidExportCancel);
                QFile::remove(tempWav);
                QMetaObject::invokeMethod(this, [this, ok, finalMp3]() {
                    if (!ok && _sidExportCancel.load()) onExportCancelled();
                    else onExportFinished(ok, finalMp3);
                }, Qt::QueuedConnection);
            });
#endif // LAME_SUPPORT
    } else {
        // WAV / OGG / FLAC: rendered directly by libsndfile.
        QThreadPool::globalInstance()->start(
            [this, sid, outputPath, fileType, fromMs, toMs, oggQuality, pushProgress]() {
                bool ok = sid->exportToFile(outputPath, fileType, fromMs, toMs, oggQuality,
                                            pushProgress, &_sidExportCancel);
                QMetaObject::invokeMethod(this, [this, ok, outputPath]() {
                    if (!ok && _sidExportCancel.load()) onExportCancelled();
                    else onExportFinished(ok, outputPath);
                }, Qt::QueuedConnection);
            });
    }
}

void MainWindow::onExportFinished(bool success, const QString &message) {
    FluidSynthEngine *engine = FluidSynthEngine::instance();
    disconnect(engine, &FluidSynthEngine::exportProgress, nullptr, nullptr);
    disconnect(engine, &FluidSynthEngine::exportFinished, nullptr, nullptr);
    disconnect(engine, &FluidSynthEngine::exportCancelled, nullptr, nullptr);

    if (_exportProgressDialog) {
        _exportProgressDialog->close();
        _exportProgressDialog->deleteLater();
        _exportProgressDialog = nullptr;
    }

    // Clean up temp MIDI file (for Guitar Pro etc.)
    if (!_exportTempMidiPath.isEmpty()) {
        QFile::remove(_exportTempMidiPath);
        _exportTempMidiPath.clear();
    }

    if (success) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle(tr("Export Complete"));
        msgBox.setText(tr("Audio exported successfully to:\n%1").arg(message));
        msgBox.setIcon(QMessageBox::Information);
        QPushButton *openBtn = msgBox.addButton(tr("Open"), QMessageBox::ActionRole);
        QPushButton *openFolderBtn = msgBox.addButton(tr("Open Folder"), QMessageBox::ActionRole);
        msgBox.addButton(tr("Close"), QMessageBox::RejectRole);
        msgBox.exec();
        if (msgBox.clickedButton() == openBtn) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(message));
        } else if (msgBox.clickedButton() == openFolderBtn) {
            QString folder = QFileInfo(message).absolutePath();
            QDesktopServices::openUrl(QUrl::fromLocalFile(folder));
        }
    } else {
        QMessageBox::critical(this, tr("Export Failed"),
                              tr("Failed to export audio to:\n%1\n\n"
                                 "Check that SoundFonts are loaded and the output path is writable.").arg(message));
    }
}

void MainWindow::onExportCancelled() {
    FluidSynthEngine *engine = FluidSynthEngine::instance();
    disconnect(engine, &FluidSynthEngine::exportProgress, nullptr, nullptr);
    disconnect(engine, &FluidSynthEngine::exportFinished, nullptr, nullptr);
    disconnect(engine, &FluidSynthEngine::exportCancelled, nullptr, nullptr);

    if (_exportProgressDialog) {
        _exportProgressDialog->close();
        _exportProgressDialog->deleteLater();
        _exportProgressDialog = nullptr;
    }

    // Clean up temp MIDI file (for Guitar Pro etc.)
    if (!_exportTempMidiPath.isEmpty()) {
        QFile::remove(_exportTempMidiPath);
        _exportTempMidiPath.clear();
    }
}

#endif // FLUIDSYNTH_SUPPORT
