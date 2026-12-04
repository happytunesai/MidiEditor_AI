# MidiEditorAI unit tests
#
# Each test is a small self-contained Qt Test executable so the test binary
# can be kept narrow (no need to link the entire MidiEditorAI codebase just
# to exercise one module).

find_package(Qt6 REQUIRED COMPONENTS Core Gui Test Widgets)

# Compile-define so the Tier-2 corpus-test pattern documented in
# tests/data/README.md actually works. No test currently uses this (all 41
# tests are programmatic per the README's "prefer programmatic fixtures"
# recommendation), but if a corpus test gets added, this is the default
# directory it falls back to when the MIDIEDITOR_FIXTURES env var is unset.
add_compile_definitions(
    MIDIEDITOR_TESTS_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
)

# -----------------------------------------------------------------------------
# test_midi_diff
# -----------------------------------------------------------------------------
# Validates the MidiDiff algorithm in src/collab/MidiDiff. MidiDiff is pure
# JSON-in/JSON-out and depends only on Qt's JSON / container types, so the
# test executable links only the single .cpp.
add_executable(test_midi_diff
    test_midi_diff.cpp
    ../src/collab/MidiDiff.cpp
)
target_include_directories(test_midi_diff PRIVATE
    ../src/collab
)
target_link_libraries(test_midi_diff PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME MidiDiff COMMAND test_midi_diff)

# -----------------------------------------------------------------------------
# test_pr_bundle
# -----------------------------------------------------------------------------
# Validates the PrBundle codec (smart-paste token + JSON bundle file) in
# src/collab/PrBundle. Pure QString / QJson / QByteArray; no MidiFile dep.
add_executable(test_pr_bundle
    test_pr_bundle.cpp
    ../src/collab/PrBundle.cpp
)
target_include_directories(test_pr_bundle PRIVATE
    ../src/collab
)
target_link_libraries(test_pr_bundle PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME PrBundle COMMAND test_pr_bundle)

# -----------------------------------------------------------------------------
# test_midi_hash
# -----------------------------------------------------------------------------
# Validates MidiHash::sha256OfFile in src/collab/MidiHash. Pure
# QCryptographicHash + QFile - no MidiFile dep. Test compiles only the
# single .cpp.
add_executable(test_midi_hash
    test_midi_hash.cpp
    ../src/collab/MidiHash.cpp
)
target_include_directories(test_midi_hash PRIVATE
    ../src/collab
)
target_link_libraries(test_midi_hash PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME MidiHash COMMAND test_midi_hash)

# -----------------------------------------------------------------------------
# test_collab_identity
# -----------------------------------------------------------------------------
# Validates CollabIdentity (display name + machine UUID) in
# src/collab/CollabIdentity. Sandboxed via the AppPaths settings seam
# (setSettingsScopeForTests) so the developer's real Collab/identity/*
# keys are never touched - QStandardPaths test mode does NOT cover the
# Windows registry. Pure Qt - no MidiFile, no network deps.
add_executable(test_collab_identity
    test_collab_identity.cpp
    ../src/collab/CollabIdentity.cpp
    ../src/AppPaths.cpp # v2.2 review: CollabIdentity routes through the seam
)
target_include_directories(test_collab_identity PRIVATE
    ../src/collab
)
target_link_libraries(test_collab_identity PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME CollabIdentity COMMAND test_collab_identity)

# -----------------------------------------------------------------------------
# test_history_reconciliation
# -----------------------------------------------------------------------------
# Validates the pure logic helpers in src/collab/HistoryReconciliation:
# findMergeBase, tailHashes, commitsSinceFork, synthesizeBundle, classify.
# synthesizeBundle returns a PrBundle by value, so PrBundle.cpp is linked
# in (same .cpp the test_pr_bundle harness already pulls in). No MidiFile
# dep, no network, no QSettings.
add_executable(test_history_reconciliation
    test_history_reconciliation.cpp
    ../src/collab/HistoryReconciliation.cpp
    ../src/collab/PrBundle.cpp
)
target_include_directories(test_history_reconciliation PRIVATE
    ../src/collab
)
target_link_libraries(test_history_reconciliation PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME HistoryReconciliation COMMAND test_history_reconciliation)

# -----------------------------------------------------------------------------
# test_ice_config
# -----------------------------------------------------------------------------
# Validates IceConfig (STUN/TURN URI list I/O via QSettings) in
# src/collab/IceConfig. The IceConfig header gates its declarations on
# MIDIEDITOR_WEBRTC_ENABLED, so the test target defines it. No
# libdatachannel symbols are referenced from IceConfig.cpp. Sandboxed via
# the AppPaths settings seam (QStandardPaths test mode does NOT cover the
# Windows registry).
add_executable(test_ice_config
    test_ice_config.cpp
    ../src/collab/IceConfig.cpp
    ../src/AppPaths.cpp # v2.2 review: IceConfig routes through the seam
)
target_include_directories(test_ice_config PRIVATE
    ../src/collab
)
target_compile_definitions(test_ice_config PRIVATE
    MIDIEDITOR_WEBRTC_ENABLED
)
target_link_libraries(test_ice_config PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME IceConfig COMMAND test_ice_config)

# -----------------------------------------------------------------------------
# test_rtc_signaling_token
# -----------------------------------------------------------------------------
# Validates RtcSignalingToken (base64 + zlib codec for WebRTC offer/answer
# tokens, Plan §11.10) in src/collab/RtcSignalingToken. The header is
# gated on MIDIEDITOR_WEBRTC_ENABLED so the test target defines it.
# qCompress/qUncompress + QByteArray::toBase64 are the only deps; no
# libdatachannel linkage. Symmetric to test_pr_bundle.
add_executable(test_rtc_signaling_token
    test_rtc_signaling_token.cpp
    ../src/collab/RtcSignalingToken.cpp
)
target_include_directories(test_rtc_signaling_token PRIVATE
    ../src/collab
)
target_compile_definitions(test_rtc_signaling_token PRIVATE
    MIDIEDITOR_WEBRTC_ENABLED
)
target_link_libraries(test_rtc_signaling_token PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME RtcSignalingToken COMMAND test_rtc_signaling_token)

# -----------------------------------------------------------------------------
# test_session_mode
# -----------------------------------------------------------------------------
# Validates the LiveSession::Mode wire helpers in src/collab/SessionMode.h
# (Phase 9.9 §15.2 - Show Mode). SessionMode.h is header-only so this test
# links only Qt6::Core/Test - no SessionMode.cpp, no LanLiveSession
# dependency tree. Covers enum <-> wire-string round-trip, case-
# insensitive parsing, unknown-value forward-compatibility fallback, and
# the sessionWelcome JSON shape used on the wire.
add_executable(test_session_mode
    test_session_mode.cpp
)
target_include_directories(test_session_mode PRIVATE
    ../src/collab
)
target_link_libraries(test_session_mode PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SessionMode COMMAND test_session_mode)

# -----------------------------------------------------------------------------
# test_time_display_format
# -----------------------------------------------------------------------------
# Validates the pure format/mode helpers in src/gui/TimeDisplayFormat.h
# (Phase 41 - Cursor Time Display): adaptive MM:SS / H:MM:SS clock, remaining
# countdown, bar.beat shape, and the click-cycle mode helpers. Header-only,
# so this links only Qt6::Core/Test - no TimeDisplayWidget, no MidiFile.
add_executable(test_time_display_format
    test_time_display_format.cpp
)
target_link_libraries(test_time_display_format PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME TimeDisplayFormat COMMAND test_time_display_format)

# -----------------------------------------------------------------------------
# test_import_only_formats
# -----------------------------------------------------------------------------
# Validates the import-only format classifier in src/gui/ImportOnlyFormats.h:
# Guitar Pro / MML / 3MLE / MusicXML / MuseScore / SID are recognised (so
# MainWindow::save() redirects them to Save As .mid instead of overwriting the
# original on disk), while real MIDI containers are not. Regression guard for
# the 1.8.0 data-loss fix (a saved .sid used to clobber the original). Header-
# only -> links only Qt Core/Test.
add_executable(test_import_only_formats
    test_import_only_formats.cpp
)
target_link_libraries(test_import_only_formats PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ImportOnlyFormats COMMAND test_import_only_formats)

# -----------------------------------------------------------------------------
# test_sid_file
# -----------------------------------------------------------------------------
# Validates the PSID/RSID parser (Phase 42, C64 mode) - header fields +
# program-image resolution (load address in header vs embedded in data) +
# rejection of malformed input. The SID core is plain C++, so this compiles
# SidFile.cpp directly and links only Qt6::Core/Test.
add_executable(test_sid_file
    test_sid_file.cpp
    ../src/converter/Sid/SidFile.cpp
)
target_include_directories(test_sid_file PRIVATE
    ../src/converter/Sid
)
target_link_libraries(test_sid_file PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SidFile COMMAND test_sid_file)

# -----------------------------------------------------------------------------
# test_sid_cpu
# -----------------------------------------------------------------------------
# Validates the MOS 6502 emulator (Phase 42) with hand-assembled programs:
# indexed store loop, ADC carry/zero flags, JSR/RTS nesting, runaway guard.
add_executable(test_sid_cpu
    test_sid_cpu.cpp
    ../src/converter/Sid/Mos6502.cpp
)
target_include_directories(test_sid_cpu PRIVATE
    ../src/converter/Sid
)
target_link_libraries(test_sid_cpu PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SidCpu COMMAND test_sid_cpu)

# -----------------------------------------------------------------------------
# test_sid_capture
# -----------------------------------------------------------------------------
# End-to-end (Phase 42): parser -> 6502 emulator -> register capture. A
# synthetic PSID with an embedded player drives the SID registers; the test
# checks the captured per-frame register progression + PAL/NTSC timing.
add_executable(test_sid_capture
    test_sid_capture.cpp
    ../src/converter/Sid/SidCapture.cpp
    ../src/converter/Sid/SidFile.cpp
    ../src/converter/Sid/Mos6502.cpp
)
target_include_directories(test_sid_capture PRIVATE
    ../src/converter/Sid
)
target_link_libraries(test_sid_capture PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SidCapture COMMAND test_sid_capture)

# -----------------------------------------------------------------------------
# test_sid_reconstruct
# -----------------------------------------------------------------------------
# Validates note reconstruction (Phase 42.1b): SID frequency -> MIDI pitch,
# gate-run -> note duration, mid-gate pitch change -> arpeggio split, and
# vibrato staying a single note. Structs are header-only, so this only needs
# SidReconstruct.cpp.
add_executable(test_sid_reconstruct
    test_sid_reconstruct.cpp
    ../src/converter/Sid/SidReconstruct.cpp
)
target_include_directories(test_sid_reconstruct PRIVATE
    ../src/converter/Sid
)
target_link_libraries(test_sid_reconstruct PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SidReconstruct COMMAND test_sid_reconstruct)

# -----------------------------------------------------------------------------
# test_sid_midiwriter
# -----------------------------------------------------------------------------
# Validates the SID -> SMF writer (Phase 42.1) emits a well-formed format-1
# MIDI file (MThd header + 4 chunk-consistent MTrk tracks).
add_executable(test_sid_midiwriter
    test_sid_midiwriter.cpp
    ../src/converter/Sid/SidMidiWriter.cpp
)
target_include_directories(test_sid_midiwriter PRIVATE
    ../src/converter/Sid
)
target_link_libraries(test_sid_midiwriter PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SidMidiWriter COMMAND test_sid_midiwriter)

# -----------------------------------------------------------------------------
# test_xml_score_to_midi
# -----------------------------------------------------------------------------
# Validates the shared SMF (Standard MIDI File) byte writer used by both the
# MusicXML and MuseScore importers. Compiles XmlScoreToMidi.cpp directly so
# no other project sources are pulled in.
add_executable(test_xml_score_to_midi
    test_xml_score_to_midi.cpp
    ../src/converter/MusicXml/XmlScoreToMidi.cpp
)
target_include_directories(test_xml_score_to_midi PRIVATE
    ../src/converter/MusicXml
)
target_link_libraries(test_xml_score_to_midi PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME XmlScoreToMidi COMMAND test_xml_score_to_midi)

# -----------------------------------------------------------------------------
# test_musicxml_export
# -----------------------------------------------------------------------------
# Validates the MusicXML export pipeline (Phase 43, 1.8.0): the MIDI->notation
# engraver (score::buildScore in MidiToScore.cpp) - note-value mapping, rest
# filling, ties across barlines, chords, enharmonic spelling - and the
# MusicXmlWriter serialiser. buildScore takes a plain ScoreInput, so this links
# only the two pure .cpp files (not MidiToScoreExtract.cpp, which pulls in the
# MidiFile tree) + Qt6::Core/Test.
add_executable(test_musicxml_export
    test_musicxml_export.cpp
    ../src/converter/Score/MidiToScore.cpp
    ../src/converter/MusicXml/MusicXmlWriter.cpp
)
target_include_directories(test_musicxml_export PRIVATE
    ../src/converter/Score
    ../src/converter/MusicXml
)
target_link_libraries(test_musicxml_export PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME MusicXmlExport COMMAND test_musicxml_export)

# -----------------------------------------------------------------------------
# test_chord_detector
# -----------------------------------------------------------------------------
# Validates the pure pitch-class chord identifier in src/midi/ChordDetector.
# ChordDetector has no dependencies on MidiFile or any other project source,
# so the test executable links only the single .cpp.
add_executable(test_chord_detector
    test_chord_detector.cpp
    ../src/midi/ChordDetector.cpp
)
target_include_directories(test_chord_detector PRIVATE
    ../src/midi
)
target_link_libraries(test_chord_detector PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ChordDetector COMMAND test_chord_detector)

# -----------------------------------------------------------------------------
# test_srt_parser
# -----------------------------------------------------------------------------
# Validates the SRT subtitle import/export in src/converter/SrtParser.
# SrtParser depends on MidiFile only for tick<->ms conversion (two non-virtual
# methods). To avoid linking the entire MidiFile dep tree, the test provides
# an ODR shim: it defines its own minimal MidiFile class with the same two
# member symbols. SrtParser.cpp is compiled here against the real MidiFile.h
# but never constructs MidiFile, so no vtable / Q_OBJECT machinery is needed.
add_executable(test_srt_parser
    test_srt_parser.cpp
    ../src/converter/SrtParser.cpp
)
target_include_directories(test_srt_parser PRIVATE
    ../src/converter
    ../src/midi
)
target_link_libraries(test_srt_parser PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SrtParser COMMAND test_srt_parser)

# -----------------------------------------------------------------------------
# test_lrc_exporter
# -----------------------------------------------------------------------------
# Validates the LRC (lyric) import/export converter. LrcExporter, like
# SrtParser, depends on MidiFile only for tick<->ms conversion. Same ODR
# shim trick: the test defines its own minimal MidiFile with the two
# required member symbols. LrcExporter.cpp compiles against the real
# MidiFile.h but never constructs MidiFile.
add_executable(test_lrc_exporter
    test_lrc_exporter.cpp
    ../src/converter/LrcExporter.cpp
)
target_include_directories(test_lrc_exporter PRIVATE
    ../src/converter
    ../src/midi
)
target_link_libraries(test_lrc_exporter PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME LrcExporter COMMAND test_lrc_exporter)

# -----------------------------------------------------------------------------
# test_protocol
# -----------------------------------------------------------------------------
# Validates the undo/redo stack semantics in src/protocol/Protocol.
# Protocol.cpp / ProtocolItem.cpp / ProtocolEntry.cpp / ProtocolStep.cpp
# reference MidiFile (setSaved, protocol) and MidiTrack (typeinfo for a
# dynamic_cast). The test TU provides ODR shims for both — minimal stand-in
# classes whose only job is to satisfy the linker. See the file header for
# details. No real MidiFile / MidiTrack symbols are pulled in.
add_executable(test_protocol
    test_protocol.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolEntry.cpp
)
target_include_directories(test_protocol PRIVATE
    ../src/protocol
    ../src/midi
)
target_link_libraries(test_protocol PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Test
)
add_test(NAME Protocol COMMAND test_protocol)

# -----------------------------------------------------------------------------
# test_gp_unzip
# -----------------------------------------------------------------------------
# Validates the tiny in-tree ZIP reader used by the GP7/GP8 importers.
# Builds archives in memory (STORE + DEFLATE) using zlib and verifies
# round-trip extraction plus error paths. zlib resolves via the system
# package or, failing that, via Qt6's bundled ZlibPrivate (matches the
# main project's strategy in the top-level CMakeLists).
find_package(ZLIB QUIET)
set(_gpunzip_zlib_target "")
if(ZLIB_FOUND)
    set(_gpunzip_zlib_target ZLIB::ZLIB)
else()
    find_package(Qt6 COMPONENTS ZlibPrivate QUIET)
    if(TARGET Qt6::ZlibPrivate)
        set(_gpunzip_zlib_target Qt6::ZlibPrivate)
    endif()
endif()
if(_gpunzip_zlib_target STREQUAL "")
    message(STATUS "test_gp_unzip skipped: no zlib available")
else()
    add_executable(test_gp_unzip
        test_gp_unzip.cpp
        ../src/converter/GuitarPro/GpUnzip.cpp
    )
    target_include_directories(test_gp_unzip PRIVATE
        ../src/converter/GuitarPro
    )
    target_link_libraries(test_gp_unzip PRIVATE
        Qt6::Core
        Qt6::Test
        ${_gpunzip_zlib_target}
    )
    add_test(NAME GpUnzip COMMAND test_gp_unzip)
endif()

# -----------------------------------------------------------------------------
# test_ffxiv_voice_analyzer
# -----------------------------------------------------------------------------
# Validates the pure voice-load + note-rate logic in
# src/ai/FfxivVoiceLoadCore (Phase 32.4). The core has no MidiFile,
# MidiChannel, or Qt GUI dependencies, so the test compiles only that
# single .cpp.
add_executable(test_ffxiv_voice_analyzer
    test_ffxiv_voice_analyzer.cpp
    ../src/ai/FfxivVoiceLoadCore.cpp
)
target_include_directories(test_ffxiv_voice_analyzer PRIVATE
    ../src/ai
)
target_link_libraries(test_ffxiv_voice_analyzer PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME FfxivVoiceAnalyzer COMMAND test_ffxiv_voice_analyzer)

# -----------------------------------------------------------------------------
# test_ffxiv_equalizer_service
# -----------------------------------------------------------------------------
# Validates the per-instrument volume mixer service used by the FFXIV
# SoundFont Equalizer (Phase 39). The service is intentionally Qt-only
# (no FluidSynth, no MidiFile), so the test compiles a single .cpp.
add_executable(test_ffxiv_equalizer_service
    test_ffxiv_equalizer_service.cpp
    ../src/midi/FfxivEqualizerService.cpp
    ../src/AppPaths.cpp # Phase 45: central settings scope + test seam
)
target_include_directories(test_ffxiv_equalizer_service PRIVATE
    ../src/midi
)
target_link_libraries(test_ffxiv_equalizer_service PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME FfxivEqualizerService COMMAND test_ffxiv_equalizer_service)

# -----------------------------------------------------------------------------
# test_ffxiv_drum_kit_store
# -----------------------------------------------------------------------------
# Persistence + validation for the user drum kits behind the v2.1.0 kit editor.
# QSettings-only (plus the plain DrumKitPreset data types), no GUI: compiles
# the store and the preset factory, nothing else.
add_executable(test_ffxiv_drum_kit_store
    test_ffxiv_drum_kit_store.cpp
    ../src/gui/FfxivDrumKitStore.cpp
    ../src/gui/DrumKitPreset.cpp
    ../src/AppPaths.cpp # Phase 45: central settings scope + test seam
)
target_include_directories(test_ffxiv_drum_kit_store PRIVATE
    ../src/gui
)
target_link_libraries(test_ffxiv_drum_kit_store PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME FfxivDrumKitStore COMMAND test_ffxiv_drum_kit_store)
if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(FfxivDrumKitStore PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_selection
# -----------------------------------------------------------------------------
# Validates the global Selection singleton in src/tool/Selection.
# Selection.cpp depends only on ProtocolEntry (light) and EventWidget
# (heavy QWidget header but only setEvents/reload are called, and only
# when the static _eventWidget pointer is non-null). The test TU provides
# ODR shims for both dependencies — it links neither ProtocolEntry.cpp nor
# any GUI .cpp.
add_executable(test_selection
    test_selection.cpp
    ../src/tool/Selection.cpp
)
target_include_directories(test_selection PRIVATE
    ../src/tool
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_selection PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME Selection COMMAND test_selection)

# -----------------------------------------------------------------------------
# test_meta_events
# -----------------------------------------------------------------------------
# Validates SMF byte encoding and BPM<->us-per-quarter conversion for the
# three meta events: KeySignatureEvent, TimeSignatureEvent, TempoChangeEvent.
# Compiles only those three .cpp files; ODR-shims MidiEvent base class,
# GraphicObject, ProtocolEntry, EventWidget, and the two MidiFile methods
# (ticksPerQuarter / calcMaxTime) referenced from the .cpp bodies. No real
# MidiFile / MidiChannel / MidiTrack tree is linked.
add_executable(test_meta_events
    test_meta_events.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
)
target_include_directories(test_meta_events PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_meta_events PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME MetaEvents COMMAND test_meta_events)

# -----------------------------------------------------------------------------
# test_conversation_store
# -----------------------------------------------------------------------------
# Validates the JSON-backed conversation persistence in src/ai/ConversationStore.
# The store is pure Qt (no AiClient / EditorContext / MidiFile deps), so the
# test compiles ConversationStore.cpp directly and links nothing else from the
# project. Storage is redirected via QStandardPaths::setTestModeEnabled(true)
# so tests never touch the developer's real MidiPilotHistory folder.
add_executable(test_conversation_store
    test_conversation_store.cpp
    ../src/ai/ConversationStore.cpp
)
target_include_directories(test_conversation_store PRIVATE
    ../src/ai
)
target_link_libraries(test_conversation_store PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ConversationStore COMMAND test_conversation_store)

# -----------------------------------------------------------------------------
# test_midi_event_serializer  -- DEFERRED
# -----------------------------------------------------------------------------
# An attempt to test the pure helpers (noteName, validateEventJson) by
# compiling MidiEventSerializer.cpp into a narrow test was made and rolled
# back. The TU references the entire MIDI event hierarchy + MidiFile/Channel
# /Track from inside serialize() / deserialize(); /OPT:REF (Release default)
# does not strip those references in this project's link config, leaving 20+
# unresolved externals. Restoring would require either:
#   (a) extracting the validator + noteName into a stand-alone TU, or
#   (b) the broader MidiFile-as-static-lib refactor (Planning/06 §3.1).
# Tracked in Planning/06_TEST_CASES.md §2.6.

# -----------------------------------------------------------------------------
# test_midi_track
# -----------------------------------------------------------------------------
# Validates the narrow accessor / undo-snapshot surface of src/midi/MidiTrack
# (number, name fallback, hidden, muted, assignedChannel, copy/reloadState).
# MidiTrack.cpp references MidiFile / Appearance / TextEvent inside setName /
# color / copyToFile only — those branches are unreachable from this test, so
# /OPT:REF strips them at link time. We still link the protocol/ TUs (same
# pattern as test_protocol) because setNumber / setHidden / setMuted route
# through ProtocolEntry::protocol → new ProtocolItem(...). An ODR-shimmed
# MidiFile returns a null Protocol* so no real Protocol object is needed at
# runtime.
add_executable(test_midi_track
    test_midi_track.cpp
    ../src/midi/MidiTrack.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
)
target_include_directories(test_midi_track PRIVATE
    ../src/midi
    ../src/protocol
)
target_link_libraries(test_midi_track PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME MidiTrack COMMAND test_midi_track)

# -----------------------------------------------------------------------------
# test_tool_definitions
# -----------------------------------------------------------------------------
# Schema-validity tests for src/ai/ToolDefinitions::toolSchemas(). Only the
# JSON-construction surface is exercised; executeTool / exec* paths reference
# MidiFile / MidiPilotWidget / MidiEventSerializer and friends, but they are
# unreferenced from toolSchemas() so /Gy + /OPT:REF (Release default in
# build_tests.bat) strips them at link time. No project source other than
# ToolDefinitions.cpp is linked.
add_executable(test_tool_definitions
    test_tool_definitions.cpp
    ../src/ai/ToolDefinitions.cpp
    # Phase 44: ToolDefinitions references HelpDatabase unconditionally
    # (pure QtCore, no shims needed).
    ../src/ai/HelpDatabase.cpp
    # Phase 45: ... and AppPaths for the central settings scope.
    ../src/AppPaths.cpp
    # Phase 54: the tools' undo step names are UiText.
    ../src/UiText.cpp
)
target_include_directories(test_tool_definitions PRIVATE
    ../src/ai
)
target_compile_definitions(test_tool_definitions PRIVATE
    TOOLDEFINITIONS_TEST_STUB_FFXIV
)
target_link_libraries(test_tool_definitions PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME ToolDefinitions COMMAND test_tool_definitions)

# -----------------------------------------------------------------------------
# test_agent_tool_policy
# -----------------------------------------------------------------------------
# Pure unit test for the Phase 31 model-isolation policy table in
# src/ai/AgentToolPolicy. AgentToolPolicy.cpp depends only on Qt Core, so
# this executable is fully self-contained.
add_executable(test_agent_tool_policy
    test_agent_tool_policy.cpp
    ../src/ai/AgentToolPolicy.cpp
)
target_include_directories(test_agent_tool_policy PRIVATE
    ../src/ai
)
target_link_libraries(test_agent_tool_policy PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME AgentToolPolicy COMMAND test_agent_tool_policy)

# -----------------------------------------------------------------------------
# test_model_favorites
# -----------------------------------------------------------------------------
# Pure unit test for the ModelFavorites helper: chat-model heuristic, QSettings
# round-trip, visibleModels() filter behaviour. No network, no GUI.
add_executable(test_model_favorites
    test_model_favorites.cpp
    ../src/ai/ModelFavorites.cpp
    ../src/AppPaths.cpp # v2.2 review: ModelFavorites routes through the seam
)
target_include_directories(test_model_favorites PRIVATE ../src/ai)
target_link_libraries(test_model_favorites PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ModelFavorites COMMAND test_model_favorites)

# -----------------------------------------------------------------------------
# test_model_list_fetcher
# -----------------------------------------------------------------------------
# Pure unit test for ModelListFetcher::normaliseOllama() — the /api/tags ->
# cache-schema transform (capabilities, embedding filter, size badge, id
# fallback, large-size overflow). No network: the method is static. Needs
# Qt6::Network because ModelListFetcher.cpp uses QNetworkAccessManager.
add_executable(test_model_list_fetcher
    test_model_list_fetcher.cpp
    ../src/ai/ModelListFetcher.cpp
    ../src/UiText.cpp # the sign-in's TokenResult::error
)
target_include_directories(test_model_list_fetcher PRIVATE ../src/ai)
target_link_libraries(test_model_list_fetcher PRIVATE
    Qt6::Core
    Qt6::Network
    Qt6::Test
)
add_test(NAME ModelListFetcher COMMAND test_model_list_fetcher)
# Needs Qt6Network.dll on PATH at run time (links ModelListFetcher.cpp, which
# uses QNetworkAccessManager). Ship the Qt bin dir like PromptProfiles does, so
# ctest finds it even under a minimal-env runner.
if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(ModelListFetcher PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_snap_math
# -----------------------------------------------------------------------------
# Pure unit test for SnapMath::snapToDiv() — the Modern (hard grid) vs Legacy
# (magnetic ±px) snap math used by the Magnet tool. Header-only, no sources to
# link beyond Qt6::Core.
add_executable(test_snap_math
    test_snap_math.cpp
)
target_include_directories(test_snap_math PRIVATE ../src/tool)
target_link_libraries(test_snap_math PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME SnapMath COMMAND test_snap_math)
# Ship the Qt bin dir on PATH so ctest finds Qt6Core/Qt6Test DLLs even under a
# minimal-env runner (same guard as PromptProfiles / ModelListFetcher).
if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(SnapMath PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_tempo_curve
# -----------------------------------------------------------------------------
# Pure unit test for TempoCurve::build() - the step/tick math behind the Edit
# Tempo dialog's Smooth Transition (curve shapes, endpoint contract, event
# count). Header-only, no widget and no MidiFile: Qt6::Core/Test suffice.
add_executable(test_tempo_curve
    test_tempo_curve.cpp
)
target_link_libraries(test_tempo_curve PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME TempoCurve COMMAND test_tempo_curve)
if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(TempoCurve PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_prompt_profiles
# -----------------------------------------------------------------------------
# Pure unit test for PromptProfileStore: glob match, resolution layering,
# QSettings round-trip, and the read-only "GPT-5.5 Decisive" built-in.
# No GUI, no network. Sandboxed via the AppPaths settings seam - QStandardPaths
# test mode does NOT cover the Windows registry (TESTWIPE #8: the old wipe helper
# deleted the developer's real prompt profiles on every ctest run).
add_executable(test_prompt_profiles
    test_prompt_profiles.cpp
    ../src/ai/PromptProfileStore.cpp
    ../src/ai/TaskInstructions.cpp # Phase 56: prompt composition + what MCP clients get
    ../src/AppPaths.cpp # v2.2 review: PromptProfileStore routes through the seam
)
target_include_directories(test_prompt_profiles PRIVATE ../src/ai)
target_link_libraries(test_prompt_profiles PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME PromptProfiles COMMAND test_prompt_profiles)
# Make sure ctest finds Qt6Cored.dll / Qt6Testd.dll even when invoked from
# a shell that doesn't have Qt's bin on PATH (VS Code's CMake Tools spawns
# ctest with a minimal env). Other tests rely on the developer's outer
# PATH; this one ships its own.
if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(PromptProfiles PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_agent_runner_state
# -----------------------------------------------------------------------------
# Pure unit tests for the lightweight AgentRunner conductor helpers: task
# classification, compact working-state updates, pitch-bend rejection steering,
# and request-local state injection. The exercised helpers do not touch network
# or editor state, so no AiClient / MidiPilotWidget source is linked.
add_executable(test_agent_runner_state
    test_agent_runner_state.cpp
    ../src/ai/AiClient.h
    ../src/ai/AgentRunner.cpp
    ../src/ai/AgentToolPolicy.cpp
    ../src/AppPaths.cpp # Phase 45: AgentRunner's API-log path
    ../src/UiText.cpp # errors carry their kind (AiError)
)
target_include_directories(test_agent_runner_state PRIVATE ../src/ai)
target_link_libraries(test_agent_runner_state PRIVATE
    Qt6::Core
    Qt6::Network
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME AgentRunnerState COMMAND test_agent_runner_state)

# -----------------------------------------------------------------------------
# test_provider_matrix
# -----------------------------------------------------------------------------
# Live-API smoke test that exercises the four AiClient code paths
# (non-stream / stream  ×  no tools / +tools) for OpenAI, OpenRouter,
# Gemini and Claude. Each provider is SKIPPED unless the matching env var is set:
#   MIDIPILOT_TEST_OPENAI_KEY / MIDIPILOT_TEST_OPENROUTER_KEY /
#   MIDIPILOT_TEST_GEMINI_KEY / MIDIPILOT_TEST_ANTHROPIC_KEY
# Uses MidiPilot's QSettings store but snapshots+restores the touched keys.
# Not added to add_test() by default to avoid slow/network-dependent CI runs;
# configure with -DMIDIPILOT_ENABLE_LIVE_API_TESTS=ON, then run manually:
#   ctest -R ProviderMatrix --output-on-failure
option(MIDIPILOT_ENABLE_LIVE_API_TESTS "Register live provider API smoke tests" OFF)
add_executable(test_provider_matrix
    test_provider_matrix.cpp
    ../src/ai/AiClient.cpp
    ../src/ai/ChatGptResponses.cpp # ChatGPT plan wire format (AiClient routes "chatgpt" through it)
    ../src/ai/AnthropicMessages.cpp # v2.5.4: Claude's Messages API
    ../src/ai/ChatAttachments.cpp # Phase 52: attachment parts per transport
    ../src/ai/ModelListCache.cpp
    ../src/AppPaths.cpp # Phase 45: AiClient's API-log path
    ../src/UiText.cpp # the AI client's errors carry their kind (AiError)
)
target_include_directories(test_provider_matrix PRIVATE ../src/ai)
target_link_libraries(test_provider_matrix PRIVATE
    Qt6::Core
    Qt6::Network
    Qt6::Test
)
if(MIDIPILOT_ENABLE_LIVE_API_TESTS)
    add_test(NAME ProviderMatrix COMMAND test_provider_matrix)
    set_tests_properties(ProviderMatrix PROPERTIES
        LABELS "live-api;slow"
        TIMEOUT 600
    )
endif()

# -----------------------------------------------------------------------------
# test_streaming_fallback
# -----------------------------------------------------------------------------
# Unit-tests the per-(provider,model) streaming blocklist that backs the
# auto-fallback to the non-streaming AiClient path (PHASE-27.7). Pure
# QSettings + AiClient public API — no network, no live keys required.
# Sandboxes its own provider/model names with a per-PID suffix and restores
# AI/api_key + AI/provider + AI/model around the run, so the user's
# MidiPilot config is never touched.
add_executable(test_streaming_fallback
    test_streaming_fallback.cpp
    ../src/ai/AiClient.cpp
    ../src/ai/ChatGptResponses.cpp # ChatGPT plan wire format (AiClient routes "chatgpt" through it)
    ../src/ai/AnthropicMessages.cpp # v2.5.4: Claude's Messages API
    ../src/ai/ChatAttachments.cpp # Phase 52: attachment parts per transport
    ../src/ai/ModelListCache.cpp
    ../src/AppPaths.cpp # Phase 45: AiClient's API-log path
    ../src/UiText.cpp # the AI client's errors carry their kind (AiError)
)
target_include_directories(test_streaming_fallback PRIVATE ../src/ai)
target_link_libraries(test_streaming_fallback PRIVATE
    Qt6::Core
    Qt6::Network
    Qt6::Test
)
add_test(NAME StreamingFallback COMMAND test_streaming_fallback)

# -----------------------------------------------------------------------------
# test_channel_visibility_manager
# -----------------------------------------------------------------------------
# Validates the in-memory ChannelVisibilityManager singleton (defaults, the
# channel-16 inheritance for indices > 16, bounds clamping, and reset). The
# manager has no QSettings persistence in the current source; the original
# roadmap entry was updated to reflect that. No other project source linked.
add_executable(test_channel_visibility_manager
    test_channel_visibility_manager.cpp
    ../src/gui/ChannelVisibilityManager.cpp
)
target_include_directories(test_channel_visibility_manager PRIVATE
    ../src/gui
)
target_link_libraries(test_channel_visibility_manager PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ChannelVisibilityManager COMMAND test_channel_visibility_manager)

# -----------------------------------------------------------------------------
# test_note_pairing
# -----------------------------------------------------------------------------
# Validates the static OffEvent::onEvents pairing map: NoteOnEvent ctor
# registers, dtor (V131-P2-03) drains, OffEvent ctor pairs by line + channel.
# Compiles only NoteOnEvent.cpp + OffEvent.cpp + OnEvent.cpp; the MidiEvent
# base, ProtocolEntry, GraphicObject, EventWidget and MidiFile are ODR-shimmed
# in the test TU (same pattern as test_meta_events). No real MidiFile /
# MidiChannel / MidiTrack tree is linked.
add_executable(test_note_pairing
    test_note_pairing.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
)
target_include_directories(test_note_pairing PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_note_pairing PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME NotePairing COMMAND test_note_pairing)

# -----------------------------------------------------------------------------
# test_midi_channel
# -----------------------------------------------------------------------------
# Validates src/midi/MidiChannel: insertion / iteration ordering by tick,
# removeEvent semantics inside vs. outside an active Protocol action, the
# channel-17 / channel-18 single-anchor-at-tick-0 guard, OnEvent/OffEvent
# cascading delete, progAtTick walking, deleteAllEvents, number() clamping,
# visible() delegation. Same ODR-shim approach as test_meta_events / test_protocol:
# the four event .cpps + MidiChannel.cpp + ChannelVisibilityManager.cpp + the
# protocol/* TUs are linked, while MidiFile / MidiTrack / Appearance / the
# MidiEvent base are out-of-line shims defined in the test TU itself.
add_executable(test_midi_channel
    test_midi_channel.cpp
    ../src/midi/MidiChannel.cpp
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolEntry.cpp
)
target_include_directories(test_midi_channel PRIVATE
    ../src/midi
    ../src/MidiEvent
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_midi_channel PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME MidiChannel COMMAND test_midi_channel)

# -----------------------------------------------------------------------------
# test_event_perf
# -----------------------------------------------------------------------------
# Performance / memory smoke-harness: builds up to 100k NoteOn/Off pairs in
# real MidiChannels and reports build time, select-all/scan time and (on
# Windows, via PSAPI) the working-set delta -> measured bytes-per-note for
# the Phase 28 multi-document memory budget. Same ODR-shim linkage as
# test_midi_channel. Asserts are loose anti-hang guards; the numbers come
# out via qInfo (run: ctest -R EventPerf -V).
add_executable(test_event_perf
    test_event_perf.cpp
    ../src/midi/MidiChannel.cpp
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolEntry.cpp
)
target_include_directories(test_event_perf PRIVATE
    ../src/midi
    ../src/MidiEvent
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_event_perf PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
if(WIN32)
    target_link_libraries(test_event_perf PRIVATE psapi)
endif()
add_test(NAME EventPerf COMMAND test_event_perf)
# Qt DLLs must be on PATH for the ctest runner (same fix as ModelListFetcher).
get_target_property(_qt_core_loc Qt6::Core LOCATION)
get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
set_tests_properties(EventPerf PROPERTIES
    ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")

# -----------------------------------------------------------------------------
# test_document_manager
# -----------------------------------------------------------------------------
# Phase 28: pure list/active-index bookkeeping for multi-document tabs.
# DocumentManager never dereferences the MidiFile, so the test links only the
# single .cpp and uses sentinel pointers.
add_executable(test_document_manager
    test_document_manager.cpp
    ../src/gui/DocumentManager.cpp
)
target_include_directories(test_document_manager PRIVATE
    ../src/gui
)
target_link_libraries(test_document_manager PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME DocumentManager COMMAND test_document_manager)
get_target_property(_qt_core_loc Qt6::Core LOCATION)
get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
set_tests_properties(DocumentManager PROPERTIES
    ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")

# -----------------------------------------------------------------------------
# test_tempo_conversion_service
# -----------------------------------------------------------------------------
# Validates src/converter/TempoConversionService — Phase 33's
# "Convert Tempo, Preserve Duration" headless engine. Same ODR-shim
# strategy as test_midi_channel: real MidiChannel + the four event types
# we construct (NoteOnEvent, OffEvent, OnEvent, TempoChangeEvent +
# ProgChangeEvent for the OnEvent dependency) + the protocol/* TUs +
# the real ChannelVisibilityManager (header-only deps). MidiFile,
# MidiTrack, MidiEvent base, GraphicObject, EventWidget, Appearance are
# defined out-of-line in the test TU. The MidiEvent::setMidiTime shim
# is smarter than other tests' — it actually re-keys events in their
# channel's QMultiMap so the service's tick-scaling pass produces the
# expected map state.
add_executable(test_tempo_conversion_service
    test_tempo_conversion_service.cpp
    ../src/converter/TempoConversionService.cpp
    ../src/midi/MidiChannel.cpp
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolEntry.cpp
)
target_include_directories(test_tempo_conversion_service PRIVATE
    ../src/converter
    ../src/midi
    ../src/MidiEvent
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_tempo_conversion_service PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME TempoConversionService COMMAND test_tempo_conversion_service)

# -----------------------------------------------------------------------------
# test_auto_fit_voice_load
# -----------------------------------------------------------------------------
# Validates src/converter/AutoFitVoiceLoadService — the v2.1.0 "Auto-fit
# voice load" headless thinning engine (duplicate / chord-limit /
# voice-ceiling passes on RAW concurrency + per-track note-rate
# desaturation, one protocol step on live runs). Same ODR-shim strategy as
# test_tempo_conversion_service: real MidiChannel +
# NoteOnEvent/OffEvent/OnEvent/ProgChangeEvent + protocol/* +
# ChannelVisibilityManager. MidiFile (linear 1:1 tick<->ms model),
# MidiTrack, MidiEvent base, GraphicObject, EventWidget, Appearance are
# defined out-of-line in the test TU. The remodeled service no longer uses
# FfxivVoiceLoadCore, so that TU is not linked.
add_executable(test_auto_fit_voice_load
    test_auto_fit_voice_load.cpp
    ../src/converter/AutoFitVoiceLoadService.cpp
    ../src/midi/MidiChannel.cpp
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolEntry.cpp
)
target_include_directories(test_auto_fit_voice_load PRIVATE
    ../src/converter
    ../src/midi
    ../src/MidiEvent
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_auto_fit_voice_load PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME AutoFitVoiceLoadService COMMAND test_auto_fit_voice_load)

# -----------------------------------------------------------------------------
# test_auto_fit_dialog
# -----------------------------------------------------------------------------
# GUI-logic coverage of AutoFitVoiceLoadDialog (v2.1.0 / Phase 35): the
# ALL/SUBSET/NONE track-filter mapping, the selection-scope pre-check, the
# per-track intensity percents, the modeless structure guard (track
# add/remove/reorder closes the dialog), the advanced-option mapping and the
# live-preview signal. Three of the eight bugs found in the pre-push review
# lived in exactly that logic layer.
#
# Harness: same ODR-shim strategy as test_auto_fit_voice_load, but the dialog
# needs a WORKING MidiFile, so the shim carries a real mutable track list
# (tracks()) on top of the linear 1:1 tick<->ms model. The real dialog +
# service + FfxivVoiceAnalyzer (the dialog asks the singleton whether the
# FFXIV limiter is on) + MidiChannel + the four event types + the protocol/*
# TUs are linked; MidiFile, MidiTrack, the MidiEvent base, GraphicObject,
# EventWidget and Appearance are shimmed in the test TU.
add_executable(test_auto_fit_dialog
    test_auto_fit_dialog.cpp
    ../src/gui/AutoFitVoiceLoadDialog.cpp
    ../src/converter/AutoFitVoiceLoadService.cpp
    ../src/ai/FfxivVoiceAnalyzer.cpp
    ../src/ai/FfxivVoiceLoadCore.cpp
    ../src/midi/MidiChannel.cpp
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolEntry.cpp
)
target_include_directories(test_auto_fit_dialog PRIVATE
    ../src/ai
    ../src/converter
    ../src/gui
    ../src/midi
    ../src/MidiEvent
    ../src/protocol
)
target_link_libraries(test_auto_fit_dialog PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME AutoFitDialog COMMAND test_auto_fit_dialog)
# Real widgets get shown (the structure guard asserts the dialog CLOSES), so
# the target needs a QPA platform that works without a desktop session and
# without flashing windows at the developer -> offscreen. Qt DLLs go on PATH
# like every other Windows test target.
# -----------------------------------------------------------------------------
# test_opengl_paint_guard
# -----------------------------------------------------------------------------
# GLBLANK-001 (hotfix 2.1.1): the hardware-acceleration path had no test cover
# at all, and had already broken twice - a context-menu stack overflow in
# 1.8.1.1 and a permanently blank editor area in 2.1.1. Covers the paint guard
# in OpenGLPaintWidget three ways: the pure decision rule, a source guard so
# the rule cannot be dropped from paintGL() again, and an end-to-end paint of
# a real OpenGLPaintWidget subclass rendering a hidden child (skipped where no
# OpenGL context exists, e.g. a headless CI runner).
#
# OpenGLPaintWidget.cpp only INCLUDES Appearance.h without calling into it, so
# the target links that single TU - no shims needed.
find_package(Qt6 QUIET COMPONENTS OpenGL OpenGLWidgets)
if(Qt6OpenGLWidgets_FOUND)
    add_executable(test_opengl_paint_guard
        test_opengl_paint_guard.cpp
        ../src/gui/OpenGLPaintWidget.cpp
    )
    target_compile_definitions(test_opengl_paint_guard PRIVATE
        GLGUARD_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/.."
    )
    target_link_libraries(test_opengl_paint_guard PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::OpenGL
        Qt6::OpenGLWidgets
        Qt6::Test
    )
    add_test(NAME OpenGlPaintGuard COMMAND test_opengl_paint_guard)
    if(WIN32)
        get_target_property(_qt_core_loc Qt6::Core LOCATION)
        get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
        set_tests_properties(OpenGlPaintGuard PROPERTIES
            ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
    endif()
else()
    message(STATUS "Qt6 OpenGLWidgets not found - skipping test_opengl_paint_guard")
endif()

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(AutoFitDialog PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${_qt_bin_dir};$ENV{PATH}")
else()
    set_tests_properties(AutoFitDialog PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# -----------------------------------------------------------------------------
# test_paste_special_dialog
# -----------------------------------------------------------------------------
# Phase 34 GUI-only coverage of PasteSpecialDialog: default radio
# selection per PasteAssignment, chosenAssignment() follows toggling,
# the "Make this the new default" checkbox cascade, and a smoke check
# that the summary label surfaces event count + source track names.
# Compiles only PasteSpecialDialog.cpp; no MidiFile / MidiEvent / EventTool
# linkage so the test stays headless and self-contained.
add_executable(test_paste_special_dialog
    test_paste_special_dialog.cpp
    ../src/gui/PasteSpecialDialog.cpp
)
target_include_directories(test_paste_special_dialog PRIVATE
    ../src/gui
)
target_link_libraries(test_paste_special_dialog PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME PasteSpecialDialog COMMAND test_paste_special_dialog)

# -----------------------------------------------------------------------------
# test_text_event
# -----------------------------------------------------------------------------
# Validates SMF byte encoding (FF <type> <varlen> <utf8>) and accessors for
# TextEvent. Compiles only TextEvent.cpp; ODR-shims MidiEvent base + GraphicObject
# + ProtocolEntry + EventWidget + MidiTrack + the single MidiFile helper
# writeVariableLengthValue (which TextEvent::save calls). No real MidiFile /
# MidiChannel / MidiTrack tree is linked.
add_executable(test_text_event
    test_text_event.cpp
    ../src/MidiEvent/TextEvent.cpp
)
target_include_directories(test_text_event PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_text_event PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME TextEvent COMMAND test_text_event)

# -----------------------------------------------------------------------------
# test_sysex_event
# -----------------------------------------------------------------------------
# Validates the SMF framing of SysExEvent::save (F0 <varlen> <data> F7, length
# counting the F7), the empty-payload guard, accessors and the setData round
# trip. Same ODR-shim approach as test_text_event; save() derives its length
# through MidiFile::writeVariableLengthValue, which the test shims itself.
add_executable(test_sysex_event
    test_sysex_event.cpp
    ../src/MidiEvent/SysExEvent.cpp
)
target_include_directories(test_sysex_event PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_sysex_event PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME SysExEvent COMMAND test_sysex_event)

# -----------------------------------------------------------------------------
# test_midi_event
# -----------------------------------------------------------------------------
# Validates the MidiEvent base class in src/MidiEvent/MidiEvent.cpp: ctor
# field init, copy ctor, channel() clamping to 0..18, track/file/widget
# accessors, knownMetaTypes() content, the piano-roll line-enum constants
# (TEMPO_CHANGE_EVENT_LINE = 128 ... UNKNOWN_LINE), and the temporaryRecordID
# round-trip. Links the real MidiEvent.cpp; ODR-shims the MidiFile /
# MidiChannel / Appearance / EventWidget / GraphicObject / ProtocolEntry
# symbols that the live MidiEvent vtable references (never called at
# runtime). loadMidiEvent's references to every event subclass ctor are
# stripped by /Gy + /OPT:REF (Release default in build_tests.bat).
add_executable(test_midi_event
    test_midi_event.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
    ../src/gui/GraphicObject.cpp
)
target_include_directories(test_midi_event PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_midi_event PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME MidiEventBase COMMAND test_midi_event)

# -----------------------------------------------------------------------------
# test_channel_events
# -----------------------------------------------------------------------------
# Single happy-path encode-and-verify per channel-voice event class
# (ControlChangeEvent, PitchBendEvent, ProgChangeEvent, ChannelPressureEvent,
# KeyPressureEvent) plus a few high-value edge cases (PitchBend 14-bit split
# at centre/min/max; ControlChange channel-nibble mask). Same ODR-shim
# approach as test_text_event / test_sysex_event.
add_executable(test_channel_events
    test_channel_events.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
)
target_include_directories(test_channel_events PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
)
target_link_libraries(test_channel_events PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME ChannelEvents COMMAND test_channel_events)

# -----------------------------------------------------------------------------
# test_mml_converter
# -----------------------------------------------------------------------------
# Validates the MML (Music Macro Language) parser pipeline:
# MmlConverter::convert -> MmlLexer::tokenize -> MmlParser::parse -> MmlSong.
# All three .cpp files are pure value transforms with no MidiFile / Qt GUI
# deps, so the test links nothing else from the project.
add_executable(test_mml_converter
    test_mml_converter.cpp
    ../src/converter/MML/MmlConverter.cpp
    ../src/converter/MML/MmlLexer.cpp
    ../src/converter/MML/MmlParser.cpp
)
target_include_directories(test_mml_converter PRIVATE
    ../src/converter/MML
)
target_link_libraries(test_mml_converter PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME MmlConverter COMMAND test_mml_converter)

# -----------------------------------------------------------------------------
# test_gp_binary_reader
# -----------------------------------------------------------------------------
# Validates the byte-stream extractor used by every Guitar Pro 3/4/5 binary
# parser (src/converter/GuitarPro/GpBinaryReader). The class is pure STL —
# no Qt, no MidiFile, no project deps — so the test compiles only the single
# .cpp and links nothing else from the project.
add_executable(test_gp_binary_reader
    test_gp_binary_reader.cpp
    ../src/converter/GuitarPro/GpBinaryReader.cpp
)
target_include_directories(test_gp_binary_reader PRIVATE
    ../src/converter/GuitarPro
)
target_link_libraries(test_gp_binary_reader PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME GpBinaryReader COMMAND test_gp_binary_reader)

# -----------------------------------------------------------------------------
# test_gp_to_native
# -----------------------------------------------------------------------------
# Regression tests for the GP -> MIDI conversion math (GpToNative), driven via
# the public NativeTrack::getMidi(). Guards the GP-01 fade-loop termination fix
# (a faded note of 1-19 ticks used to hang the import in an infinite loop).
# GpToNative.cpp + GpMidiExport.cpp are STL-only - no Qt/project deps.
add_executable(test_gp_to_native
    test_gp_to_native.cpp
    ../src/converter/GuitarPro/GpToNative.cpp
    ../src/converter/GuitarPro/GpMidiExport.cpp
)
target_include_directories(test_gp_to_native PRIVATE
    ../src/converter/GuitarPro
)
target_link_libraries(test_gp_to_native PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME GpToNative COMMAND test_gp_to_native)

# -----------------------------------------------------------------------------
# test_mml_midi_writer
# -----------------------------------------------------------------------------
# Validates the SMF byte serializer that turns an MmlSong into a Standard
# MIDI File byte stream. MmlMidiWriter has zero MidiFile / GUI deps; it walks
# the header-only POD structs in MmlModels.h and emits raw bytes via
# QByteArray. The test compiles only that single .cpp.
add_executable(test_mml_midi_writer
    test_mml_midi_writer.cpp
    ../src/converter/MML/MmlMidiWriter.cpp
)
target_include_directories(test_mml_midi_writer PRIVATE
    ../src/converter/MML
)
target_link_libraries(test_mml_midi_writer PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME MmlMidiWriter COMMAND test_mml_midi_writer)

# -----------------------------------------------------------------------------
# test_three_mle_parser
# -----------------------------------------------------------------------------
# Validates the 3MLE INI-format parser that converts FFXIV bard scores
# (multi-channel MML in [Settings] / [ChannelN] sections) into an MmlSong.
# ThreeMleParser delegates per-channel MML parsing to MmlLexer + MmlParser
# (already covered by test_mml_converter); the harness pulls all three .cpps
# in so the lexer/parser symbols resolve at link time.
add_executable(test_three_mle_parser
    test_three_mle_parser.cpp
    ../src/converter/MML/ThreeMleParser.cpp
    ../src/converter/MML/MmlLexer.cpp
    ../src/converter/MML/MmlParser.cpp
)
target_include_directories(test_three_mle_parser PRIVATE
    ../src/converter/MML
)
target_link_libraries(test_three_mle_parser PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ThreeMleParser COMMAND test_three_mle_parser)

# -----------------------------------------------------------------------------
# test_collab_history_file
# -----------------------------------------------------------------------------
# Validates the sidecar-JSON I/O of src/collab/CollabHistoryFile (Phase 9.1b):
# sidecarPathFor() path translation, tolerant field parsing in loadFromJson,
# QSaveFile-based atomic save/load round-trip, appendCommit / ensureSessionId,
# and compactHistory(N) hunk-stripping while preserving audit metadata.
# Since the full review (F106) the same binary also hosts TestCollabServicePerFile:
# CollabService keeps per-document collab state, so the test drives real
# MidiFile objects and needs the midi core + ODR shims (same list as
# test_tempo_map_thinner). QSettings are sandboxed via
# AppPaths::setSettingsScopeForTests; QTemporaryDir scopes all on-disk fixtures.
add_executable(test_collab_history_file
    test_collab_history_file.cpp
    ../src/collab/CollabHistoryFile.cpp
    ../src/collab/CollabService.cpp
    ../src/collab/CollabIdentity.cpp
    ../src/collab/MidiDiff.cpp
    ../src/collab/MidiHash.cpp
    ../src/collab/MidiSnapshot.cpp
    ../src/ai/MidiEventSerializer.cpp
    ../src/AppPaths.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_collab_history_file PRIVATE
    ../src
    ../src/collab
    ../src/ai
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_collab_history_file PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME CollabHistoryFile COMMAND test_collab_history_file)

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(CollabHistoryFile PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_live_sync
# -----------------------------------------------------------------------------
# Live-sync engine (src/collab/LanLiveSession) at the seams below it: the
# baseline across an incoming frame (MidiDiff::advanceBaseline with two real
# documents), PrApply skipPresent for a returning peer's merge result,
# MidiFile::toSmf for the joiner's copy, and the end-tick rules
# (LiveSyncRules.h, header-only). Same midi core + ODR shims as
# test_collab_history_file plus PrApply.cpp; the test defines the lanLog
# category itself (LanDiscovery.cpp is not built here).
add_executable(test_live_sync
    test_live_sync.cpp
    ../src/collab/PrApply.cpp
    ../src/collab/CollabHistoryFile.cpp
    ../src/collab/CollabService.cpp
    ../src/collab/CollabIdentity.cpp
    ../src/collab/MidiDiff.cpp
    ../src/collab/MidiHash.cpp
    ../src/collab/MidiSnapshot.cpp
    ../src/ai/MidiEventSerializer.cpp
    ../src/AppPaths.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_live_sync PRIVATE
    ../src
    ../src/collab
    ../src/ai
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_live_sync PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME LiveSync COMMAND test_live_sync)

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(LiveSync PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_logging_config
# -----------------------------------------------------------------------------
# Validates src/LoggingConfig (Phase 9.6f): coarse log-level mapping to Qt
# filter-rules, per-category override layering + ordering, the collab-verbose
# flag, and the loadLevel / loadPerCategory / applyAndPersist persistence
# round-trip. Sandboxes QSettings via QStandardPaths::setTestModeEnabled(true)
# so Logging/* and Collab/verboseLogging keys never touch the dev config.
# Pure Qt — no MidiFile, no network deps.
add_executable(test_logging_config
    test_logging_config.cpp
    ../src/LoggingConfig.cpp
    ../src/AppPaths.cpp # Phase 45: central settings scope
)
target_include_directories(test_logging_config PRIVATE
    ../src
)
target_link_libraries(test_logging_config PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME LoggingConfig COMMAND test_logging_config)

# -----------------------------------------------------------------------------
# test_drum_kit_preset
# -----------------------------------------------------------------------------
# Validates the DrumKitPreset static factory (GM / Rock / Jazz percussion
# groupings used by the drum-roll lane mapper). Pure data factory — no Qt
# parent / signal deps — the test compiles only that one .cpp.
add_executable(test_drum_kit_preset
    test_drum_kit_preset.cpp
    ../src/gui/DrumKitPreset.cpp
)
target_include_directories(test_drum_kit_preset PRIVATE
    ../src/gui
)
target_link_libraries(test_drum_kit_preset PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME DrumKitPreset COMMAND test_drum_kit_preset)

# -----------------------------------------------------------------------------
# test_ffxiv_fixer_resync
# -----------------------------------------------------------------------------
# Hard-gate tests for the v2.0 Tier-3 opt-in non-guitar instrument re-sync
# (FFXIVChannelFixer). Compiles the REAL fixer + MidiFile/MidiChannel/
# MidiTrack/Protocol/MidiEvent stack; only the GUI periphery (Appearance
# colors, EventWidget) is ODR-shimmed in the test TU - same approach as
# test_midi_event, extended to the full midi core. InstrumentChooser is linked
# for its dialog-free applyProgram() (2.5.0 fixer review CF-03), and the
# MusicXML part extraction for the instrument of a fixer-processed file.
add_executable(test_ffxiv_fixer_resync
    test_ffxiv_fixer_resync.cpp
    ../src/ai/FFXIVChannelFixer.cpp
    ../src/converter/Score/MidiToScoreExtract.cpp
    ../src/converter/Score/MidiToScore.cpp
    ../src/gui/InstrumentChooser.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_ffxiv_fixer_resync PRIVATE
    ../src/ai
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_ffxiv_fixer_resync PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME FfxivFixerResync COMMAND test_ffxiv_fixer_resync)

# -----------------------------------------------------------------------------
# test_track_order
# -----------------------------------------------------------------------------
# Track order and the song-wide events (tempo, meter, key, markers): moving or
# removing the first track hands them to the next first track, saving writes
# them into the first chunk, loading gathers them there without doubled
# defaults, and a drag lands at the drop indicator (track-order review, 2.5.0).
# Same harness as test_ffxiv_fixer_resync, without the fixer.
add_executable(test_track_order
    test_track_order.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_track_order PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_track_order PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME TrackOrder COMMAND test_track_order)

# -----------------------------------------------------------------------------
# test_midi_measure
# -----------------------------------------------------------------------------
# Pins the 1-BASED bar-numbering contract of MidiFile::measure() and
# startTickOfMeasure(). The header used to claim "0-based", so callers added 1
# and reported bars one too high (the AI context shipped that way). Same
# harness as test_ffxiv_fixer_resync, minus the fixer.
add_executable(test_midi_measure
    test_midi_measure.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_midi_measure PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_midi_measure PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME MidiMeasure COMMAND test_midi_measure)

# -----------------------------------------------------------------------------
# test_ffxiv_playability
# -----------------------------------------------------------------------------
# Phase 46: hard-gate tests for FfxivPlayabilityValidator - the headless
# FFXIV playability check shared by the validate_ffxiv AI tool and the GUI
# dialog. Same harness as test_ffxiv_fixer_resync (real midi core, GUI
# periphery shimmed), plus the validator and the fixer it classifies with.
add_executable(test_ffxiv_playability
    test_ffxiv_playability.cpp
    ../src/ai/FfxivPlayabilityValidator.cpp
    ../src/ai/FFXIVChannelFixer.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_ffxiv_playability PRIVATE
    ../src/ai
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_ffxiv_playability PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME FfxivPlayability COMMAND test_ffxiv_playability)

# -----------------------------------------------------------------------------
# test_help_database
# -----------------------------------------------------------------------------
# Phase 44 ("Manual Bot"): pins the generated help_db.json against manual/
# (no drift) and the retrieval quality of HelpDatabase (known questions land
# on the right page). Pure QtCore - no shims.
add_executable(test_help_database
    test_help_database.cpp
    ../src/ai/HelpDatabase.cpp
)
target_include_directories(test_help_database PRIVATE
    ../src/ai
)
target_compile_definitions(test_help_database PRIVATE
    HELPDB_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/.."
)
target_link_libraries(test_help_database PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME HelpDatabase COMMAND test_help_database)

# -----------------------------------------------------------------------------
# test_app_paths
# -----------------------------------------------------------------------------
# Phase 45 (issue #13): pins the Windows portable promise (dataDir == exe
# dir, byte-identical to history) and the routing guard (no .cpp outside
# the whitelist uses applicationDirPath - new data paths must go through
# AppPaths or the macOS build regresses).
add_executable(test_app_paths
    test_app_paths.cpp
    ../src/AppPaths.cpp
)
target_include_directories(test_app_paths PRIVATE
    ../src
)
target_compile_definitions(test_app_paths PRIVATE
    APPPATHS_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/.."
)
target_link_libraries(test_app_paths PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME AppPaths COMMAND test_app_paths)

# -----------------------------------------------------------------------------
# test_shutdown_guards / test_auto_save_scheduler / test_dpi_env_overrides
# -----------------------------------------------------------------------------
# External system/performance review (2026-09-06, SP-01/04/05): the shutdown
# order and guards behind the close-while-MCP-switches crash (source-level -
# MainWindow cannot be instantiated headless, same approach as
# test_opengl_paint_guard), the auto-save debounce that re-reads its setting
# at fire time, and the environment-override bookkeeping that keeps a
# switched-off DPI option off across an in-app restart and brings external
# values back.
add_executable(test_shutdown_guards
    test_shutdown_guards.cpp
)
target_compile_definitions(test_shutdown_guards PRIVATE
    SHUTDOWN_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/.."
)
target_link_libraries(test_shutdown_guards PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ShutdownGuards COMMAND test_shutdown_guards)

add_executable(test_auto_save_scheduler
    test_auto_save_scheduler.cpp
    ../src/gui/AutoSaveScheduler.cpp
)
target_link_libraries(test_auto_save_scheduler PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME AutoSaveScheduler COMMAND test_auto_save_scheduler)

add_executable(test_dpi_env_overrides
    test_dpi_env_overrides.cpp
    ../src/DpiEnvOverrides.cpp
)
target_link_libraries(test_dpi_env_overrides PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME DpiEnvOverrides COMMAND test_dpi_env_overrides)

# SP-06: the MCP session table with REAL Qt TCP sockets - the disconnected
# handler locks the table from inside close(); the table never closes a
# socket itself, so the shutdown / remove / expire / re-attach sequences must
# return. A watchdog thread in the test (and the ctest timeout) turn a
# regression into a failure instead of a hang.
add_executable(test_mcp_session_table
    test_mcp_session_table.cpp
    ../src/ai/McpSessionTable.cpp
)
target_link_libraries(test_mcp_session_table PRIVATE
    Qt6::Core
    Qt6::Network
    Qt6::Test
)
add_test(NAME McpSessionTable COMMAND test_mcp_session_table)
set_tests_properties(McpSessionTable PROPERTIES TIMEOUT 60)

# -----------------------------------------------------------------------------
# test_agent_step_limit
# -----------------------------------------------------------------------------
# The Agent's step limit setting: off unless ticked, the number bounded to 1-999.
add_executable(test_agent_step_limit
    test_agent_step_limit.cpp
)
target_link_libraries(test_agent_step_limit PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME AgentStepLimit COMMAND test_agent_step_limit)
set_tests_properties(AgentStepLimit PROPERTIES TIMEOUT 30)

# -----------------------------------------------------------------------------
# test_mcp_async_jobs
# -----------------------------------------------------------------------------
# Long tool calls over MCP: a transcription or a song build outlasts a client's
# time limit for one call, so the call answers "running" after a while and
# get_job_status reports on. The bookkeeping behind it (jobs, progress, results,
# what a caller is told) - pure Qt Core, times passed in.
add_executable(test_mcp_async_jobs
    test_mcp_async_jobs.cpp
    ../src/ai/McpAsyncJobs.cpp
)
target_link_libraries(test_mcp_async_jobs PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME McpAsyncJobs COMMAND test_mcp_async_jobs)
set_tests_properties(McpAsyncJobs PROPERTIES TIMEOUT 60)

# -----------------------------------------------------------------------------
# test_ai_file_naming
# -----------------------------------------------------------------------------
# Phase 51 (v2.5.0): the "AI gate" for documents MidiPilot and MCP clients
# save - marked copies (<name>.midipilot.mid / <name>.mcp.mid), marks never
# stack, always .mid, a taken name gets a counter, an existing file is never
# written over except the caller's own marked working copy. Pure Qt Core;
# planSave() runs against a temporary folder.
add_executable(test_ai_file_naming
    test_ai_file_naming.cpp
    ../src/ai/AiFileNaming.cpp
)
target_link_libraries(test_ai_file_naming PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME AiFileNaming COMMAND test_ai_file_naming)

# -----------------------------------------------------------------------------
# test_chat_attachments
# -----------------------------------------------------------------------------
# Phase 52 (v2.5.0): MidiPilot attachments as content parts - one part per
# file kind (image data URL, PDF/other file part, text inlined), the
# Responses API and native Gemini translations, limits, the token estimate,
# and the storage round trip (files next to the conversation, references in
# the JSON, a missing file reloads as a text line). Pure Qt Core.
add_executable(test_chat_attachments
    test_chat_attachments.cpp
    ../src/ai/ChatAttachments.cpp
)
target_link_libraries(test_chat_attachments PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ChatAttachments COMMAND test_chat_attachments)

# -----------------------------------------------------------------------------
# test_anthropic_messages
# -----------------------------------------------------------------------------
# v2.5.4: Claude's Messages API for MidiPilot - model traits and effort
# levels, the Chat-Completions -> Messages conversion (tool_use/tool_result,
# notes added mid-run, attachments, replayed thinking blocks), the request body
# (cache breakpoints, thinking per toggle, eager tool streaming, refusal
# fallback, beta header), the answer from a full message and from SSE events,
# and an agent loop whose requests stay append-only. Pure Qt Core, no network.
add_executable(test_anthropic_messages
    test_anthropic_messages.cpp
    ../src/ai/AnthropicMessages.cpp
    ../src/ai/ChatAttachments.cpp
    ../src/UiText.cpp
)
target_link_libraries(test_anthropic_messages PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME AnthropicMessages COMMAND test_anthropic_messages)

# -----------------------------------------------------------------------------
# test_chatgpt_responses
# -----------------------------------------------------------------------------
# The "ChatGPT plan" wire format (src/ai/ChatGptResponses): request shaping
# (instructions from the leading system messages, stream/store, no forbidden
# fields, tools inside a namespace, echoed function calls, attachments), the
# SSE stream accumulator (text, reasoning, namespaced calls, completed with
# usage, incomplete, failed mid-stream, truncated), the error table for every
# subscription_sharing_* code plus 401/429/503/5xx, and the drop-and-resend
# field set. Pure Qt Core, no network.
add_executable(test_chatgpt_responses
    test_chatgpt_responses.cpp
    ../src/ai/ChatGptResponses.cpp
    ../src/ai/ChatAttachments.cpp
    ../src/UiText.cpp
)
target_include_directories(test_chatgpt_responses PRIVATE ../src/ai)
target_link_libraries(test_chatgpt_responses PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ChatGptResponses COMMAND test_chatgpt_responses)
if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(ChatGptResponses PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# The ChatGPT sign-in core (OAuth helpers, loopback server, JWT verify, token
# store, usage counter) keeps its test targets in their own file.
include(${CMAKE_CURRENT_SOURCE_DIR}/chatgpt_auth_tests.cmake OPTIONAL)

# The pure rules of the MidiPilot panel for the OpenAI auth switch (header-only helpers).
add_executable(test_midipilot_auth_helpers
    test_midipilot_auth_helpers.cpp
    ../src/UiText.cpp # the indicator and banner texts are UiText
)
target_include_directories(test_midipilot_auth_helpers PRIVATE ../src ../src/gui ../src/ai)
target_link_libraries(test_midipilot_auth_helpers PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME MidiPilotAuthHelpers COMMAND test_midipilot_auth_helpers)

# The Settings page's provider id for the OpenAI entry and the stored auth mode.
add_executable(test_openai_auth_mode
    test_openai_auth_mode.cpp
)
target_include_directories(test_openai_auth_mode PRIVATE ../src ../src/gui ../src/ai)
target_link_libraries(test_openai_auth_mode PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME OpenAiAuthMode COMMAND test_openai_auth_mode)

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(MidiPilotAuthHelpers OpenAiAuthMode ChatGptResponses PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# Make Qt DLLs visible to the tests at runtime on Windows.
if(WIN32)
    get_target_property(_qmake_exe Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qmake_exe}" DIRECTORY)
    set_tests_properties(
        XmlScoreToMidi
        MusicXmlExport
        ChordDetector
        SrtParser
        LrcExporter
        Protocol
        Selection
        MetaEvents
        ConversationStore
        MidiTrack
        ToolDefinitions
        ChannelVisibilityManager
        NotePairing
        MidiChannel
        TextEvent
        SysExEvent
        ChannelEvents
        MidiEventBase
        MmlConverter
        ModelFavorites
        AgentRunnerState
        AgentToolPolicy
        StreamingFallback
        FfxivVoiceAnalyzer
        FfxivEqualizerService
        TempoConversionService
        AutoFitVoiceLoadService
        PromptProfiles
        PasteSpecialDialog
        GpBinaryReader
        MmlMidiWriter
        ThreeMleParser
        DrumKitPreset
        FfxivFixerResync
        TrackOrder
        MidiMeasure
        FfxivPlayability
        HelpDatabase
        AppPaths
        GpToNative
        MidiDiff
        PrBundle
        MidiHash
        CollabIdentity
        HistoryReconciliation
        CollabHistoryFile
        LoggingConfig
        IceConfig
        RtcSignalingToken
        SessionMode
        TimeDisplayFormat
        ImportOnlyFormats
        SidFile
        SidCpu
        SidCapture
        SidReconstruct
        SidMidiWriter
        ShutdownGuards
        AutoSaveScheduler
        DpiEnvOverrides
        McpSessionTable
        AgentStepLimit
        McpAsyncJobs
        AiFileNaming
        ChatAttachments
        AnthropicMessages
        PROPERTIES
            ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}"
    )
    if(MIDIPILOT_ENABLE_LIVE_API_TESTS)
        set_tests_properties(ProviderMatrix PROPERTIES
            ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
    endif()
    if(TARGET test_gp_unzip)
        set_tests_properties(GpUnzip PROPERTIES
            ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
    endif()
endif()

# --- v2.3 Phase 49: TempoMapThinner (skeleton target, filled by the sprint) ---
add_executable(test_tempo_map_thinner
    test_tempo_map_thinner.cpp
    ../src/midi/TempoMapThinner.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_tempo_map_thinner PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_tempo_map_thinner PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME TempoMapThinner COMMAND test_tempo_map_thinner)

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(TempoMapThinner PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# --- v2.5 Phase 51 / 51.2: new-document resolution, exact tempo round trip,
# a failed write is not a save (MidiFile side of the document tools) ---
add_executable(test_document_timing
    test_document_timing.cpp
    ../src/midi/TempoMapThinner.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_document_timing PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_document_timing PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME DocumentTiming COMMAND test_document_timing)

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(DocumentTiming PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# --- v2.3 Phase 50: ProviderProfileStore (skeleton target, filled by the sprint) ---
add_executable(test_provider_profile_store
    test_provider_profile_store.cpp
    ../src/ai/ProviderProfileStore.cpp
    ../src/AppPaths.cpp # v2.2 review: PromptProfileStore routes through the seam
    # v2.3 review (F13/F16): removing a profile also clears its endpoint scope,
    # so the store now calls into the favourites and the model-list cache.
    ../src/ai/ModelFavorites.cpp
    ../src/ai/ModelListCache.cpp
)
target_include_directories(test_provider_profile_store PRIVATE ../src/ai)
target_link_libraries(test_provider_profile_store PRIVATE
    Qt6::Core
    Qt6::Test
)
add_test(NAME ProviderProfileStore COMMAND test_provider_profile_store)

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(ProviderProfileStore PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_shared_clipboard_lock (full review F222)
# -----------------------------------------------------------------------------
# Bounded cross-process clipboard lock: a busy lock makes copy/paste report
# false within lockTimeoutMs() instead of blocking, and a lock left behind by
# a killed holder process is recovered. Same harness as test_midi_measure; the
# binary doubles as its own lock-holding helper ("--hold-lock <path>").
add_executable(test_shared_clipboard_lock
    test_shared_clipboard_lock.cpp
    ../src/tool/SharedClipboard.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_shared_clipboard_lock PRIVATE
    ../src/tool
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_shared_clipboard_lock PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME SharedClipboardLock COMMAND test_shared_clipboard_lock)

if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(SharedClipboardLock PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_track_import
# -----------------------------------------------------------------------------
# The shared track import engine (src/midi/TrackImport, the apply half of
# import_tracks_from_document): new tracks named/assigned as given, tick and
# channel mapping, re-paired note-offs, ONE undo step. Real MidiFile stack,
# GUI periphery ODR-shimmed like test_track_order.
add_executable(test_track_import
    test_track_import.cpp
    ../src/midi/TrackImport.cpp
    ../src/midi/MidiFile.cpp
    ../src/midi/GmNames.cpp # Phase 54: the GM name tables
    ../src/midi/MidiChannel.cpp
    ../src/midi/MidiTrack.cpp
    ../src/midi/LyricManager.cpp
    ../src/midi/InstrumentDefinitions.cpp
    ../src/converter/SrtParser.cpp
    ../src/protocol/Protocol.cpp
    ../src/protocol/ProtocolEntry.cpp
    ../src/protocol/ProtocolItem.cpp
    ../src/protocol/ProtocolStep.cpp
    ../src/UiText.cpp # Phase 54: undo step names are UiText
    ../src/gui/ChannelVisibilityManager.cpp
    ../src/gui/GraphicObject.cpp
    ../src/MidiEvent/MidiEvent.cpp
    ../src/MidiEvent/NoteOnEvent.cpp
    ../src/MidiEvent/OffEvent.cpp
    ../src/MidiEvent/OnEvent.cpp
    ../src/MidiEvent/ControlChangeEvent.cpp
    ../src/MidiEvent/ProgChangeEvent.cpp
    ../src/MidiEvent/PitchBendEvent.cpp
    ../src/MidiEvent/ChannelPressureEvent.cpp
    ../src/MidiEvent/KeyPressureEvent.cpp
    ../src/MidiEvent/TempoChangeEvent.cpp
    ../src/MidiEvent/TimeSignatureEvent.cpp
    ../src/MidiEvent/KeySignatureEvent.cpp
    ../src/MidiEvent/TextEvent.cpp
    ../src/MidiEvent/SysExEvent.cpp
    ../src/MidiEvent/UnknownEvent.cpp
)
target_include_directories(test_track_import PRIVATE
    ../src/MidiEvent
    ../src/midi
    ../src/protocol
    ../src/gui
    ../src/converter
)
target_link_libraries(test_track_import PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)
add_test(NAME TrackImport COMMAND test_track_import)
if(WIN32)
    get_target_property(_qt_core_loc Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
    set_tests_properties(TrackImport PROPERTIES
        ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# Experimental MidiCreator (issue #16, playground) - only with the option
# -----------------------------------------------------------------------------
if(MIDIEDITOR_EXPERIMENTAL_GENERATOR)
    # Pure parts of the Gradio client and the midi-composer backend (SSE
    # splitting, queue messages, /config schema check, run data). No network.
    add_executable(test_gradio_client
        test_gradio_client.cpp
        ../src/generator/GradioClient.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/UiText.cpp # Phase 54: the client's errors are UiText
    )
    target_include_directories(test_gradio_client PRIVATE ../src/generator)
    target_link_libraries(test_gradio_client PRIVATE
        Qt6::Core
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME GradioClient COMMAND test_gradio_client)

    # The Gradio client against a small HTTP server on 127.0.0.1 (config,
    # the queue's event stream in chunks, upload, download, cancel, token).
    add_executable(test_gradio_server
        test_gradio_server.cpp
        ../src/generator/GradioClient.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/UiText.cpp # Phase 54: the client's errors are UiText
    )
    target_include_directories(test_gradio_server PRIVATE ../src/generator)
    target_link_libraries(test_gradio_server PRIVATE
        Qt6::Core
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME GradioServer COMMAND test_gradio_server)

    # Prompt export (MidiSnippet) and the splice of a generated continuation
    # (GeneratedSplice + TrackImport). Real MidiFile stack.
    add_executable(test_midi_snippet
        test_midi_snippet.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/GeneratedSplice.cpp
        ../src/midi/TrackImport.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/UiText.cpp # Phase 54: undo step names are UiText
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_midi_snippet PRIVATE
        ../src/generator
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
    )
    target_link_libraries(test_midi_snippet PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Test
    )
    add_test(NAME MidiSnippet COMMAND test_midi_snippet)

    # Phase 54, the display bridge: document content and mechanics stay English
    # with a translation installed - new documents, the untitled fallback,
    # copied/split/pasted/generated track names (src/midi/TrackNames.h,
    # GeneratedSplice), GM names for matching (ComposeFrame), key names, the
    # text event's type key and the Space's quota flag (GradioClient). Real
    # MidiFile stack, the GUI periphery ODR-shimmed as in test_midi_snippet.
    add_executable(test_document_names
        test_document_names.cpp
        ../src/generator/ComposeFrame.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/generator/GradioClient.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/GeneratedSplice.cpp
        ../src/midi/TrackImport.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/UiText.cpp # Phase 54: undo step names are UiText
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_document_names PRIVATE
        ../src/generator
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
    )
    target_link_libraries(test_document_names PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME DocumentNames COMMAND test_document_names)

    # The tool layer for MidiPilot / MCP (argument mapping, strict schemas,
    # summaries, insert as one undo step) on the real MidiFile stack. Two
    # MainWindow methods are ODR-shimmed in the test.
    add_executable(test_generator_tools
        test_generator_tools.cpp
        ../src/generator/GeneratorTools.cpp
        ../src/generator/TranscribeTools.cpp
        ../src/generator/TranscribeService.cpp
        ../src/generator/TranscribeCheck.cpp
        ../src/generator/TranscribeCompare.cpp
        ../src/generator/TranscribeMidi.cpp
        ../src/generator/BeatGrid.cpp
        ../src/generator/BeatTracker.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/generator/MuScriptorGenerator.cpp
        ../src/generator/MuScriptorTokens.cpp
        ../src/generator/AudioResample.cpp
        ../src/generator/GeneratorService.cpp
        ../src/generator/ComposeFrame.cpp # the built-in compose frame (GM names -> programs)
        ../src/generator/ModelChoice.cpp # which model a run uses
        ../src/generator/GeneratorAccount.cpp
        ../src/generator/OrpheusBackend.cpp
        ../src/generator/OrpheusConvert.cpp
        ../src/generator/OrpheusTokenizer.cpp
        ../src/generator/OrpheusGenerator.cpp
        ../src/generator/NativeBackend.cpp
        ../src/generator/NativeGenerator.cpp
        ../src/generator/NativeModels.cpp
        ../src/generator/NativeDevice.cpp
        ../src/generator/MidiTokenizer.cpp
        ../src/generator/SongBuilder.cpp
        ../src/generator/SongAssembly.cpp
        ../src/generator/TentativePlacement.cpp # the builder's variant placed for listening
        ../src/generator/SongPlan.cpp
        ../src/ai/AiClient.cpp
        ../src/ai/ChatGptResponses.cpp # ChatGPT plan wire format (AiClient routes "chatgpt" through it)
        ../src/ai/AnthropicMessages.cpp # v2.5.4: Claude's Messages API
        ../src/ai/ChatAttachments.cpp
        ../src/UiText.cpp # the AI client's errors carry their kind (AiError)
        ../src/ai/ModelListCache.cpp
        ../src/ai/ModelFavorites.cpp
        ../src/ai/ProviderProfileStore.cpp
        ../src/generator/GeneratedSplice.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/generator/GradioClient.cpp
        ../src/midi/TrackImport.cpp
        ../src/tool/Selection.cpp
        ../src/AppPaths.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_generator_tools PRIVATE
        ../src/generator
        ../src/ai
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
        ../src/tool
    )
    target_compile_definitions(test_generator_tools PRIVATE MIDIEDITOR_GENERATOR_ENABLED=1)
    # the transcriber's job service decodes audio through Qt Multimedia
    find_package(Qt6 QUIET COMPONENTS Multimedia)
    target_link_libraries(test_generator_tools PRIVATE Qt6::Multimedia)
    target_link_libraries(test_generator_tools PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME GeneratorTools COMMAND test_generator_tools)

    # The generator's multi-step flows with a scripted run in place of a
    # server or a model (GeneratorService::setRunOverrideForTests): the Song
    # Builder's picks, fills, Stop/Resume and reservation, and MidiPilot's
    # Creator (pick, Keep None, a failed Generate Again). The same sources as
    # test_generator_tools plus CreatorSession; the pick window and the
    # preview player are shimmed in the test (their headers only for moc).
    add_executable(test_generator_flows
        test_generator_flows.cpp
        ../src/generator/CreatorSession.cpp
        ../src/generator/VariantPickDialog.h
        ../src/generator/VariantPreview.h
        ../src/generator/GeneratorTools.cpp
        ../src/generator/TranscribeTools.cpp
        ../src/generator/TranscribeService.cpp
        ../src/generator/TranscribeCheck.cpp
        ../src/generator/TranscribeCompare.cpp
        ../src/generator/TranscribeMidi.cpp
        ../src/generator/BeatGrid.cpp
        ../src/generator/BeatTracker.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/generator/MuScriptorGenerator.cpp
        ../src/generator/MuScriptorTokens.cpp
        ../src/generator/AudioResample.cpp
        ../src/generator/GeneratorService.cpp
        ../src/generator/ComposeFrame.cpp # the built-in compose frame (GM names -> programs)
        ../src/generator/ModelChoice.cpp # which model a run uses
        ../src/generator/GeneratorAccount.cpp
        ../src/generator/OrpheusBackend.cpp
        ../src/generator/OrpheusConvert.cpp
        ../src/generator/OrpheusTokenizer.cpp
        ../src/generator/OrpheusGenerator.cpp
        ../src/generator/NativeBackend.cpp
        ../src/generator/NativeGenerator.cpp
        ../src/generator/NativeModels.cpp
        ../src/generator/NativeDevice.cpp
        ../src/generator/MidiTokenizer.cpp
        ../src/generator/SongBuilder.cpp
        ../src/generator/SongAssembly.cpp
        ../src/generator/TentativePlacement.cpp # the builder's variant placed for listening
        ../src/generator/SongPlan.cpp
        ../src/ai/AiClient.cpp
        ../src/ai/ChatGptResponses.cpp # ChatGPT plan wire format (AiClient routes "chatgpt" through it)
        ../src/ai/AnthropicMessages.cpp # v2.5.4: Claude's Messages API
        ../src/ai/ChatAttachments.cpp
        ../src/UiText.cpp # the AI client's errors carry their kind (AiError)
        ../src/ai/ModelListCache.cpp
        ../src/ai/ModelFavorites.cpp
        ../src/ai/ProviderProfileStore.cpp
        ../src/generator/GeneratedSplice.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/generator/GradioClient.cpp
        ../src/midi/TrackImport.cpp
        ../src/tool/Selection.cpp
        ../src/AppPaths.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_generator_flows PRIVATE
        ../src/generator
        ../src/ai
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
        ../src/tool
    )
    target_compile_definitions(test_generator_flows PRIVATE MIDIEDITOR_GENERATOR_ENABLED=1)
    target_link_libraries(test_generator_flows PRIVATE Qt6::Multimedia)
    target_link_libraries(test_generator_flows PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Test
    )
    if(WIN32)
        target_link_libraries(test_generator_flows PRIVATE dxgi)
    endif()
    add_test(NAME GeneratorFlows COMMAND test_generator_flows)

    # Song Builder (pure parts): the plan parser, keys, budgets, the variant
    # score and the assembly on real MidiFiles (empty song, compose placed by
    # program, continuation into the band tracks, repeat with transposition,
    # markers - each one undo step), and the variant a pick window places for
    # listening (TentativePlacement: one undo step, taken back by identity).
    add_executable(test_song_builder
        test_song_builder.cpp
        ../src/generator/SongPlan.cpp
        ../src/generator/SongAssembly.cpp
        ../src/generator/TentativePlacement.cpp
        ../src/tool/Selection.cpp # taken-back notes leave the selection
        ../src/generator/GeneratedSplice.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/generator/GradioClient.cpp
        ../src/midi/TrackImport.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/UiText.cpp # Phase 54: undo step names are UiText
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_song_builder PRIVATE
        ../src/generator
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
        ../src/tool
    )
    target_link_libraries(test_song_builder PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME SongBuilder COMMAND test_song_builder)

    # The Orpheus Music Transformer backend without network: ms <-> ticks,
    # aligning the output with the prompt's end, the result on the prompt's
    # grid (GeneratedSplice takes it like a midi-composer variant), join
    # notes, the compose seed, the Space schema and inputs.
    add_executable(test_orpheus
        test_orpheus.cpp
        ../src/generator/OrpheusConvert.cpp
        ../src/generator/OrpheusBackend.cpp
        ../src/generator/OrpheusTokenizer.cpp
        ../src/generator/OrpheusGenerator.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/generator/NativeModels.cpp
        ../src/generator/NativeDevice.cpp
        ../src/AppPaths.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/generator/GradioClient.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/GeneratedSplice.cpp
        ../src/midi/TrackImport.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/UiText.cpp # Phase 54: undo step names are UiText
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_orpheus PRIVATE
        ../src/generator
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
    )
    target_link_libraries(test_orpheus PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME Orpheus COMMAND test_orpheus)

    # The OrpheusBackend's native path end to end on a REAL model (continue,
    # compose, re-pitch). Every test SKIPs unless ORPHEUS_MODEL_DIR is set;
    # settings go to a throwaway scope:
    #   set ORPHEUS_MODEL_DIR=<folder with orpheus.onnx> & ctest --test-dir build -R OrpheusLive -V
    add_executable(test_orpheus_live
        test_orpheus_live.cpp
        ../src/generator/OrpheusConvert.cpp
        ../src/generator/OrpheusBackend.cpp
        ../src/generator/OrpheusTokenizer.cpp
        ../src/generator/OrpheusGenerator.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/generator/NativeModels.cpp
        ../src/generator/NativeDevice.cpp
        ../src/AppPaths.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/generator/GradioClient.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/GeneratedSplice.cpp
        ../src/midi/TrackImport.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/UiText.cpp # Phase 54: undo step names are UiText
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_orpheus_live PRIVATE
        ../src/generator
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
    )
    target_link_libraries(test_orpheus_live PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Test
    )
    target_compile_definitions(test_orpheus_live PRIVATE
        MIDITOKENIZER_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden/midi_tokenizer")
    if(MIDIEDITOR_HAVE_ORT)
        target_compile_definitions(test_orpheus_live PRIVATE MIDIEDITOR_NATIVE_GENERATOR=1)
        target_include_directories(test_orpheus_live PRIVATE "${ONNXRUNTIME_ROOT}/build/native/include")
        target_link_libraries(test_orpheus_live PRIVATE "${ONNXRUNTIME_BIN}/onnxruntime.lib")
        add_custom_command(TARGET test_orpheus_live POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ONNXRUNTIME_DLLS} "$<TARGET_FILE_DIR:test_orpheus_live>")
    endif()
    add_test(NAME OrpheusLive COMMAND test_orpheus_live)
    set_tests_properties(OrpheusLive PROPERTIES LABELS "slow" TIMEOUT 1800)


    # The resource monitor for local models, its pure part: the Windows GPU
    # counters' instance names, the Task Manager's GPU utilisation, local
    # server ports, Ollama's loaded models.
    add_executable(test_resource_stats
        test_resource_stats.cpp
        ../src/generator/ResourceStats.cpp
    )
    target_include_directories(test_resource_stats PRIVATE ../src/generator)
    target_link_libraries(test_resource_stats PRIVATE
        Qt6::Core
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME ResourceStats COMMAND test_resource_stats)

    # midi-composer's v2 tokenizer in C++ for the native generator, against
    # golden files from the Python original (tests/golden/midi_tokenizer -
    # tracked, unlike tests/data: the repo's examples and generated songs).
    # The scripts that make every golden file are in tests/golden/tools: each
    # runs against the Python original it checks (its docstring says which).
    add_executable(test_midi_tokenizer
        test_midi_tokenizer.cpp
        ../src/generator/MidiTokenizer.cpp
    )
    target_include_directories(test_midi_tokenizer PRIVATE ../src/generator)
    target_compile_definitions(test_midi_tokenizer PRIVATE
        MIDITOKENIZER_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden/midi_tokenizer")
    target_link_libraries(test_midi_tokenizer PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME MidiTokenizer COMMAND test_midi_tokenizer)

    # The Orpheus Music Transformer's tokens in C++ (TMIDIX's load_midi /
    # save_midi / sanitize_tokens) against golden files from the Python code,
    # next to midi-composer's (*.orpheus.* in tests/golden/midi_tokenizer).
    add_executable(test_orpheus_tokenizer
        test_orpheus_tokenizer.cpp
        ../src/generator/OrpheusTokenizer.cpp
        ../src/generator/OrpheusGenerator.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_orpheus_tokenizer PRIVATE ../src/generator)
    target_compile_definitions(test_orpheus_tokenizer PRIVATE
        MIDITOKENIZER_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden/midi_tokenizer")
    target_link_libraries(test_orpheus_tokenizer PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME OrpheusTokenizer COMMAND test_orpheus_tokenizer)

    # The native Orpheus generator on a REAL model against references from the
    # same model in Python. Every test SKIPs unless ORPHEUS_MODEL_DIR is set:
    #   set ORPHEUS_MODEL_DIR=<folder with orpheus.onnx> & ctest --test-dir build -R OrpheusNative -V
    add_executable(test_orpheus_native
        test_orpheus_native.cpp
        ../src/generator/OrpheusGenerator.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/AppPaths.cpp
        ../src/generator/OrpheusTokenizer.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_orpheus_native PRIVATE ../src/generator)
    target_link_libraries(test_orpheus_native PRIVATE Qt6::Core Qt6::Test)
    if(MIDIEDITOR_HAVE_ORT)
        target_compile_definitions(test_orpheus_native PRIVATE MIDIEDITOR_NATIVE_GENERATOR=1)
        target_include_directories(test_orpheus_native PRIVATE "${ONNXRUNTIME_ROOT}/build/native/include")
        target_link_libraries(test_orpheus_native PRIVATE "${ONNXRUNTIME_BIN}/onnxruntime.lib")
        # next to the exe: Windows has its own, older onnxruntime.dll in System32
        add_custom_command(TARGET test_orpheus_native POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ONNXRUNTIME_DLLS} "$<TARGET_FILE_DIR:test_orpheus_native>")
    endif()
    add_test(NAME OrpheusNative COMMAND test_orpheus_native)
    set_tests_properties(OrpheusNative PROPERTIES LABELS "slow" TIMEOUT 900)

    # midi-composer on this PC: the fast loop (prompt read once, cache kept on the
    # card) must write what the plain loop writes. Needs a model folder:
    #   set MIDICOMPOSER_MODEL_DIR=<folder with model_base.onnx> & ctest --test-dir build -R NativeGenerator -V
    add_executable(test_native_generator
        test_native_generator.cpp
        ../src/generator/NativeGenerator.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/AppPaths.cpp
        ../src/generator/MidiTokenizer.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_native_generator PRIVATE ../src/generator)
    target_link_libraries(test_native_generator PRIVATE Qt6::Core Qt6::Test)
    if(MIDIEDITOR_HAVE_ORT)
        target_compile_definitions(test_native_generator PRIVATE MIDIEDITOR_NATIVE_GENERATOR=1)
        target_include_directories(test_native_generator PRIVATE "${ONNXRUNTIME_ROOT}/build/native/include")
        target_link_libraries(test_native_generator PRIVATE "${ONNXRUNTIME_BIN}/onnxruntime.lib")
        add_custom_command(TARGET test_native_generator POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ONNXRUNTIME_DLLS} "$<TARGET_FILE_DIR:test_native_generator>")
    endif()
    add_test(NAME NativeGenerator COMMAND test_native_generator)
    set_tests_properties(NativeGenerator PROPERTIES LABELS "slow" TIMEOUT 900)

    # The native generator's model list: folder checks, the Hugging Face Hub
    # API answers, search results, names - no network.
    add_executable(test_native_models
        test_native_models.cpp
        ../src/generator/NativeModels.cpp
        ../src/generator/NativeDevice.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/AppPaths.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_native_models PRIVATE ../src/generator ../src)
    # the runtime's version as the editor is built with it (NativeRuntime's download list)
    target_compile_definitions(test_native_models PRIVATE MIDIEDITOR_ORT_VERSION="${ONNXRUNTIME_VERSION}")
    # the packages the editor is built with, when they are there: the files a download must equal
    if(ONNXRUNTIME_ROOT AND EXISTS "${ONNXRUNTIME_ROOT}/runtimes/win-x64/native/onnxruntime.dll")
        target_compile_definitions(test_native_models PRIVATE
            MIDIEDITOR_ORT_CPU_DIR="${ONNXRUNTIME_ROOT}/runtimes/win-x64/native")
        get_filename_component(_ort_test_name "${ONNXRUNTIME_ROOT}" NAME)
        string(REPLACE "ort-cpu-" "ort-gpu-" _ort_test_gpu "${_ort_test_name}")
        if(EXISTS "${CMAKE_SOURCE_DIR}/onnxruntime/${_ort_test_gpu}/runtimes/win-x64/native/onnxruntime_providers_cuda.dll")
            target_compile_definitions(test_native_models PRIVATE
                MIDIEDITOR_ORT_GPU_DIR="${CMAKE_SOURCE_DIR}/onnxruntime/${_ort_test_gpu}/runtimes/win-x64/native")
        endif()
    endif()
    target_link_libraries(test_native_models PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME NativeModels COMMAND test_native_models)

    # The runtime for models on this PC, what ties a build to the files hosted
    # for it: the version the editor is built against is hosted (a failure, not
    # a skip, when it is not), each package carries Microsoft's license texts,
    # and a runtime without them still counts.
    add_executable(test_native_runtime
        test_native_runtime.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/AppPaths.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_native_runtime PRIVATE ../src/generator ../src)
    target_compile_definitions(test_native_runtime PRIVATE MIDIEDITOR_ORT_VERSION="${ONNXRUNTIME_VERSION}")
    # the unpacked packages the editor is built with, when they are there: the texts a download must equal
    if(ONNXRUNTIME_ROOT AND EXISTS "${ONNXRUNTIME_ROOT}/LICENSE" AND EXISTS "${ONNXRUNTIME_ROOT}/ThirdPartyNotices.txt")
        target_compile_definitions(test_native_runtime PRIVATE MIDIEDITOR_ORT_CPU_PACKAGE="${ONNXRUNTIME_ROOT}")
        get_filename_component(_ort_notice_name "${ONNXRUNTIME_ROOT}" NAME)
        string(REPLACE "ort-cpu-" "ort-gpu-" _ort_notice_gpu "${_ort_notice_name}")
        set(_ort_notice_gpu_dir "${CMAKE_SOURCE_DIR}/onnxruntime/${_ort_notice_gpu}")
        if(NOT _ort_notice_gpu STREQUAL _ort_notice_name AND EXISTS "${_ort_notice_gpu_dir}/LICENSE"
           AND EXISTS "${_ort_notice_gpu_dir}/ThirdPartyNotices.txt")
            target_compile_definitions(test_native_runtime PRIVATE MIDIEDITOR_ORT_GPU_PACKAGE="${_ort_notice_gpu_dir}")
        endif()
    endif()
    target_link_libraries(test_native_runtime PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME NativeRuntime COMMAND test_native_runtime)

    # NativeDevice's pure part: the load order of the CUDA DLLs, which folders
    # count as a source of them, how PATH is extended.
    add_executable(test_native_device
        test_native_device.cpp
        ../src/generator/NativeModels.cpp
        ../src/generator/NativeDevice.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/AppPaths.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_native_device PRIVATE ../src/generator ../src)
    target_compile_definitions(test_native_device PRIVATE MIDIEDITOR_ORT_VERSION="${ONNXRUNTIME_VERSION}")
    target_link_libraries(test_native_device PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME NativeDevice COMMAND test_native_device)

    # What the models on this PC share (OrtShared): a backend's worker lane - a run
    # that follows a cancelled one without the caller waiting, the winding-down
    # state, the bounded wait at the end - and a job's stop request. No ONNX Runtime.
    add_executable(test_ort_shared
        test_ort_shared.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_ort_shared PRIVATE ../src/generator)
    target_link_libraries(test_ort_shared PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME OrtShared COMMAND test_ort_shared)

    # Audio transcription: MuScriptor's token side (vocabulary, instrument
    # groups, tokens -> notes, the forced chunk start) and the audio resampler
    # in C++ against golden files from the Python original
    # (tests/golden/muscriptor, made by tests/golden/tools/make_muscriptor_golden.py).
    add_executable(test_muscriptor_tokens
        test_muscriptor_tokens.cpp
        ../src/generator/MuScriptorTokens.cpp
        ../src/generator/MuScriptorGenerator.cpp
        ../src/generator/TranscribeCompare.cpp
        ../src/generator/TranscribeMidi.cpp
        ../src/generator/BeatGrid.cpp
        ../src/generator/AudioResample.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_muscriptor_tokens PRIVATE ../src/generator)
    target_compile_definitions(test_muscriptor_tokens PRIVATE
        MUSCRIPTOR_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden/muscriptor")
    target_link_libraries(test_muscriptor_tokens PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME MuScriptorTokens COMMAND test_muscriptor_tokens)

    # Tempo and bars of a transcription: the port of MuScriptor's beats.py /
    # midi.py and of beat-this' chunking and peak picking against a golden file
    # from the Python originals (tests/golden/muscriptor/beats.json, made by
    # tests/golden/tools/make_beat_golden.py).
    add_executable(test_beat_grid
        test_beat_grid.cpp
        ../src/generator/BeatGrid.cpp
        ../src/generator/BeatTracker.cpp
        ../src/generator/TranscribeMidi.cpp
        ../src/generator/MuScriptorTokens.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_beat_grid PRIVATE ../src/generator)
    target_compile_definitions(test_beat_grid PRIVATE
        MUSCRIPTOR_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden/muscriptor")
    target_link_libraries(test_beat_grid PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME BeatGrid COMMAND test_beat_grid)

    # The native transcriber on a REAL model against the Python reference of the
    # same model. Every test SKIPs unless MUSCRIPTOR_MODEL_DIR and
    # MUSCRIPTOR_REF_AUDIO are set (see the test's header).
    add_executable(test_muscriptor_native
        test_muscriptor_native.cpp
        ../src/generator/BeatTracker.cpp
        ../src/generator/NativeRuntime.cpp
        ../src/AppPaths.cpp
        ../src/generator/AudioResample.cpp
        ../src/generator/MuScriptorTokens.cpp
        ../src/generator/MuScriptorGenerator.cpp
        ../src/generator/TranscribeMidi.cpp
        ../src/generator/BeatGrid.cpp
        ../src/UiText.cpp # Phase 54: the native models' errors and notes are UiText
    )
    target_include_directories(test_muscriptor_native PRIVATE ../src/generator)
    target_compile_definitions(test_muscriptor_native PRIVATE
        MUSCRIPTOR_GOLDEN_DIR="${CMAKE_CURRENT_SOURCE_DIR}/golden/muscriptor")
    target_link_libraries(test_muscriptor_native PRIVATE Qt6::Core Qt6::Test)
    if(MIDIEDITOR_HAVE_ORT)
        target_compile_definitions(test_muscriptor_native PRIVATE MIDIEDITOR_NATIVE_GENERATOR=1)
        target_include_directories(test_muscriptor_native PRIVATE "${ONNXRUNTIME_ROOT}/build/native/include")
        target_link_libraries(test_muscriptor_native PRIVATE "${ONNXRUNTIME_BIN}/onnxruntime.lib")
        add_custom_command(TARGET test_muscriptor_native POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ONNXRUNTIME_DLLS} "$<TARGET_FILE_DIR:test_muscriptor_native>")
    endif()
    add_test(NAME MuScriptorNative COMMAND test_muscriptor_native)
    set_tests_properties(MuScriptorNative PROPERTIES LABELS "slow" TIMEOUT 900)

    # The transcription job service: sample conversion, refusals - and, only
    # with MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_AUDIO_FILE set, a real recording
    # through Qt Multimedia's decoder, the resampler, the model and the writer.
    find_package(Qt6 QUIET COMPONENTS Multimedia)
    if(TARGET Qt6::Multimedia)
        add_executable(test_transcribe_service
            test_transcribe_service.cpp
            ../src/generator/TranscribeService.cpp
            ../src/generator/BeatTracker.cpp
            ../src/generator/NativeRuntime.cpp
            ../src/generator/TranscribeMidi.cpp
        ../src/generator/BeatGrid.cpp
            ../src/generator/MuScriptorTokens.cpp
            ../src/generator/MuScriptorGenerator.cpp
            ../src/generator/AudioResample.cpp
            ../src/generator/NativeModels.cpp
            ../src/generator/NativeDevice.cpp
            ../src/AppPaths.cpp
            ../src/UiText.cpp # Phase 54: the transcriber's status and errors are UiText
        )
        target_include_directories(test_transcribe_service PRIVATE ../src/generator ../src)
        target_link_libraries(test_transcribe_service PRIVATE Qt6::Core Qt6::Gui Qt6::Multimedia Qt6::Test)
        if(WIN32)
            target_link_libraries(test_transcribe_service PRIVATE dxgi)
        endif()
        if(MIDIEDITOR_HAVE_ORT)
            target_compile_definitions(test_transcribe_service PRIVATE MIDIEDITOR_NATIVE_GENERATOR=1)
            target_include_directories(test_transcribe_service PRIVATE "${ONNXRUNTIME_ROOT}/build/native/include")
            target_link_libraries(test_transcribe_service PRIVATE "${ONNXRUNTIME_BIN}/onnxruntime.lib")
            add_custom_command(TARGET test_transcribe_service POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ONNXRUNTIME_DLLS} "$<TARGET_FILE_DIR:test_transcribe_service>")
        endif()
        add_test(NAME TranscribeService COMMAND test_transcribe_service)
        set_tests_properties(TranscribeService PROPERTIES LABELS "slow" TIMEOUT 2400)
        if(WIN32)
            get_target_property(_qt_core_loc_ts Qt6::Core LOCATION)
            get_filename_component(_qt_bin_dir_ts "${_qt_core_loc_ts}" DIRECTORY)
            string(REPLACE ";" "\\;" _path_escaped_ts "${_qt_bin_dir_ts};$ENV{PATH}")
            set_tests_properties(TranscribeService PROPERTIES ENVIRONMENT "PATH=${_path_escaped_ts}")
        endif()
    endif()

    # test_generator_tools carries an opt-in run with a real model (a transcription
    # checked against its own readings: TranscribeService, the MIDI writer, the
    # MidiFile loader and TranscribeCheck in one piece) - that needs the runtime
    if(MIDIEDITOR_HAVE_ORT)
        target_compile_definitions(test_generator_tools PRIVATE MIDIEDITOR_NATIVE_GENERATOR=1)
        target_include_directories(test_generator_tools PRIVATE "${ONNXRUNTIME_ROOT}/build/native/include")
        target_link_libraries(test_generator_tools PRIVATE "${ONNXRUNTIME_BIN}/onnxruntime.lib")
        add_custom_command(TARGET test_generator_tools POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ONNXRUNTIME_DLLS} "$<TARGET_FILE_DIR:test_generator_tools>")
    endif()

    # NativeDevice (the CUDA check) asks DXGI for the NVIDIA card
    if(WIN32)
        foreach(_t test_generator_tools test_orpheus test_orpheus_live test_native_models test_native_device)
            target_link_libraries(${_t} PRIVATE dxgi)
        endforeach()
    endif()

    # The whole pipeline against the REAL Space (uses its GPU quota). Built
    # and registered with the option, but every test function SKIPs unless
    # MIDICREATOR_LIVE=1 is set - plain ctest runs never touch the network:
    #   set MIDICREATOR_LIVE=1 & ctest --test-dir build -R MidiCreatorLive -V
    add_executable(test_midicreator_live
        test_midicreator_live.cpp
        ../src/generator/GradioClient.cpp
        ../src/generator/MidiComposerBackend.cpp
        ../src/generator/MidiSnippet.cpp
        ../src/generator/GeneratedSplice.cpp
        ../src/midi/TrackImport.cpp
        ../src/midi/MidiFile.cpp
        ../src/midi/GmNames.cpp # Phase 54: the GM name tables
        ../src/midi/MidiChannel.cpp
        ../src/midi/MidiTrack.cpp
        ../src/midi/LyricManager.cpp
        ../src/midi/InstrumentDefinitions.cpp
        ../src/converter/SrtParser.cpp
        ../src/protocol/Protocol.cpp
        ../src/protocol/ProtocolEntry.cpp
        ../src/protocol/ProtocolItem.cpp
        ../src/protocol/ProtocolStep.cpp
        ../src/UiText.cpp # Phase 54: undo step names are UiText
        ../src/gui/ChannelVisibilityManager.cpp
        ../src/gui/GraphicObject.cpp
        ../src/MidiEvent/MidiEvent.cpp
        ../src/MidiEvent/NoteOnEvent.cpp
        ../src/MidiEvent/OffEvent.cpp
        ../src/MidiEvent/OnEvent.cpp
        ../src/MidiEvent/ControlChangeEvent.cpp
        ../src/MidiEvent/ProgChangeEvent.cpp
        ../src/MidiEvent/PitchBendEvent.cpp
        ../src/MidiEvent/ChannelPressureEvent.cpp
        ../src/MidiEvent/KeyPressureEvent.cpp
        ../src/MidiEvent/TempoChangeEvent.cpp
        ../src/MidiEvent/TimeSignatureEvent.cpp
        ../src/MidiEvent/KeySignatureEvent.cpp
        ../src/MidiEvent/TextEvent.cpp
        ../src/MidiEvent/SysExEvent.cpp
        ../src/MidiEvent/UnknownEvent.cpp
    )
    target_include_directories(test_midicreator_live PRIVATE
        ../src/generator
        ../src/MidiEvent
        ../src/midi
        ../src/protocol
        ../src/gui
        ../src/converter
    )
    target_link_libraries(test_midicreator_live PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Test
    )
    add_test(NAME MidiCreatorLive COMMAND test_midicreator_live)
    set_tests_properties(MidiCreatorLive PROPERTIES LABELS "live-api;slow" TIMEOUT 900)

    if(WIN32)
        get_target_property(_qt_core_loc Qt6::Core LOCATION)
        get_filename_component(_qt_bin_dir "${_qt_core_loc}" DIRECTORY)
        set_tests_properties(GradioClient GradioServer GeneratorFlows MidiSnippet DocumentNames MidiCreatorLive GeneratorTools SongBuilder Orpheus OrpheusLive ResourceStats MidiTokenizer OrpheusTokenizer OrpheusNative NativeGenerator NativeModels NativeRuntime NativeDevice OrtShared MuScriptorTokens MuScriptorNative BeatGrid PROPERTIES
            ENVIRONMENT "PATH=${_qt_bin_dir};$ENV{PATH}")
        # The tests on a real model may use the graphics card: they need the
        # WHOLE PATH (the CUDA folders). ENVIRONMENT is a ;-list, so the line
        # above keeps only the Qt folder - here the semicolons are escaped.
        string(REPLACE ";" "\\;" _path_escaped "${_qt_bin_dir};$ENV{PATH}")
        set_tests_properties(OrpheusNative NativeGenerator OrpheusLive MuScriptorNative PROPERTIES ENVIRONMENT "PATH=${_path_escaped}")
    endif()
endif()

# -----------------------------------------------------------------------------
# test_app_language
# -----------------------------------------------------------------------------
# The interface language loader (src/AppLanguage, Phase 54): which files are
# listed, what install() loads, the fallback to English and the refusal of
# names outside midieditor_<locale>.qm. The .qm files are compiled at test time
# with Qt's lrelease, so the test needs the Linguist tools.
find_package(Qt6 QUIET COMPONENTS LinguistTools)
if(TARGET Qt6::lrelease)
    add_executable(test_app_language
        test_app_language.cpp
        ../src/AppLanguage.cpp
        ../src/AppPaths.cpp
        ../src/UiText.cpp # the English plural forms are installed with a language
    )
    target_compile_definitions(test_app_language PRIVATE
        MIDIEDITOR_LRELEASE_PATH="$<TARGET_FILE:Qt6::lrelease>")
    target_link_libraries(test_app_language PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME AppLanguage COMMAND test_app_language)
    if(WIN32)
        get_target_property(_qt_core_loc_lang Qt6::Core LOCATION)
        get_filename_component(_qt_bin_dir_lang "${_qt_core_loc_lang}" DIRECTORY)
        set_tests_properties(AppLanguage PROPERTIES ENVIRONMENT "PATH=${_qt_bin_dir_lang};$ENV{PATH}")
    endif()
else()
    message(STATUS "test_app_language skipped: Qt's Linguist tools (lrelease) not found")
endif()

# -----------------------------------------------------------------------------
# test_language_manifest
# -----------------------------------------------------------------------------
# The languages a release offers for download (src/LanguageManifest, Phase 54):
# URLs and redirects, the strict file names, every way a manifest can be wrong,
# the SHA-256 check, the state of a language (installed, update available,
# installed by hand) and what Remove deletes. No network, no GUI.
add_executable(test_language_manifest
    test_language_manifest.cpp
    ../src/LanguageManifest.cpp
    ../src/AppLanguage.cpp
    ../src/AppPaths.cpp
    ../src/UiText.cpp # the English plural forms are installed with a language
)
target_link_libraries(test_language_manifest PRIVATE Qt6::Core Qt6::Test)
add_test(NAME LanguageManifest COMMAND test_language_manifest)
if(WIN32)
    get_target_property(_qt_core_loc_manifest Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir_manifest "${_qt_core_loc_manifest}" DIRECTORY)
    set_tests_properties(LanguageManifest PROPERTIES ENVIRONMENT "PATH=${_qt_bin_dir_manifest};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# The language file check (scripts/check_translations.py, Phase 54)
# -----------------------------------------------------------------------------
# CheckTranslations: the checker's own unit tests (a good file, one bad file
# per rule). CheckTranslationFiles: the checker over the repository's
# translations/ - the same run CI does before the build. Plain Python 3, no
# Qt: the checker must run where no Qt is installed.
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_test(NAME CheckTranslations
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/test_check_translations.py")
    add_test(NAME CheckTranslationFiles
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/scripts/check_translations.py")
    # The release's language assets (scripts/build_language_assets.py): the
    # manifest, Qt's file per locale, and a whole run with Qt's lrelease.
    add_test(NAME BuildLanguageAssets
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/test_build_language_assets.py")
    if(TARGET Qt6::lrelease)
        get_target_property(_lrelease_for_assets Qt6::lrelease LOCATION)
        set_tests_properties(BuildLanguageAssets PROPERTIES
            ENVIRONMENT "MIDIEDITOR_LRELEASE=${_lrelease_for_assets}")
    endif()
else()
    message(STATUS "CheckTranslations skipped: no Python 3 interpreter found")
endif()

# The rotary knob (src/gui/KnobWidget): value grid, drag, wheel, keys, typing.
# KNOB_PREVIEW_DIR set: renders a panel of knobs there as PNGs.
add_executable(test_knob_widget
    test_knob_widget.cpp
    ../src/gui/KnobWidget.cpp
)
target_link_libraries(test_knob_widget PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test)
add_test(NAME KnobWidget COMMAND test_knob_widget)
if(WIN32)
    get_target_property(_qt_core_loc_knob Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir_knob "${_qt_core_loc_knob}" DIRECTORY)
    set_tests_properties(KnobWidget PROPERTIES ENVIRONMENT "PATH=${_qt_bin_dir_knob};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_ui_text
# -----------------------------------------------------------------------------
# The message type of the display bridge (src/UiText, Phase 54): english() vs
# display() under a translator of the test, values inserted in one pass,
# nested messages, plural forms, verbatim texts, kinds and equality, the
# metatype in a queued signal, display() on a worker thread. Qt Core only.
add_executable(test_ui_text
    test_ui_text.cpp
    ../src/UiText.cpp
)
target_link_libraries(test_ui_text PRIVATE Qt6::Core Qt6::Test)
add_test(NAME UiText COMMAND test_ui_text)

# -----------------------------------------------------------------------------
# test_display_bridge
# -----------------------------------------------------------------------------
# The first users of the display bridge (Phase 54): the WAN connection test's
# failure stage and kinds (src/collab/WanTestFailure), the GM name tables
# (src/midi/GmNames), the export format setting and the track list that keep
# their identity in item data (header-only helpers in src/gui). A QComboBox is
# created but never shown: offscreen platform.
add_executable(test_display_bridge
    test_display_bridge.cpp
    ../src/UiText.cpp
    ../src/collab/WanTestFailure.cpp
    ../src/midi/GmNames.cpp
)
target_link_libraries(test_display_bridge PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test)
add_test(NAME DisplayBridge COMMAND test_display_bridge)
if(WIN32)
    get_target_property(_qt_core_loc_bridge Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir_bridge "${_qt_core_loc_bridge}" DIRECTORY)
    set_tests_properties(UiText DisplayBridge PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${_qt_bin_dir_bridge};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_ai_error_kinds
# -----------------------------------------------------------------------------
# Decision D2 of the display bridge (Phase 54, src/ai/AiError.h): the AI
# client's failures are classed by their kind, not by their wording. Every
# failure family, built as its producer builds it, gets the retry, replay,
# content-refusal and plan-error decisions the old word matching made on the
# English sentence - also while a translator changes every word. Pure Qt Core.
add_executable(test_ai_error_kinds
    test_ai_error_kinds.cpp
    ../src/UiText.cpp
    ../src/ai/ChatGptResponses.cpp
    ../src/ai/AnthropicMessages.cpp
    ../src/ai/ChatAttachments.cpp
)
target_include_directories(test_ai_error_kinds PRIVATE ../src/ai)
target_link_libraries(test_ai_error_kinds PRIVATE Qt6::Core Qt6::Test)
add_test(NAME AiErrorKinds COMMAND test_ai_error_kinds)
if(WIN32)
    set_tests_properties(AiErrorKinds PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${_qt_bin_dir_bridge};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# test_collab_texts
# -----------------------------------------------------------------------------
# Decision D7 of the display bridge (Phase 54): texts that cross the live-
# session wire. Reject reasons travel as a code plus the English sentence
# (src/collab/LiveRejection, "reasonCode" in SessionMode.h), the presenter's
# tool as its identifier plus the English name (src/tool/ToolNames,
# "activeToolId"); the receiver words both in its own language and falls back
# to the received text for an older or newer peer. Pure Qt Core.
add_executable(test_collab_texts
    test_collab_texts.cpp
    ../src/UiText.cpp
    ../src/collab/LiveRejection.cpp
    ../src/tool/ToolNames.cpp
)
target_include_directories(test_collab_texts PRIVATE ../src/collab)
target_link_libraries(test_collab_texts PRIVATE Qt6::Core Qt6::Test)
add_test(NAME CollabTexts COMMAND test_collab_texts)
if(WIN32)
    set_tests_properties(CollabTexts PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${_qt_bin_dir_bridge};$ENV{PATH}")
endif()

# -----------------------------------------------------------------------------
# The pseudo-language guard (Phase 54, the display bridge) - KEEP THIS LAST
# -----------------------------------------------------------------------------
# Every test_* executable above gets tests/support/PseudoLanguage.cpp and the
# English plural forms (MidiEditorEnglishPlurals, installed always). With
# MIDIEDITOR_TEST_PSEUDO_LANGUAGE=1 in the environment it installs a translator
# that alters every translatable text, so logic that depends on a shown text
# fails a test (tests/support/PseudoLanguage.h). Without the variable it does
# nothing. Executables that never make an application object get
# MIDIEDITOR_TEST_NO_APP: the helper then makes a QCoreApplication in that mode,
# because Qt translates nothing without one. Exemptions with their reasons:
# tests/pseudo_language_exclusions.txt. Run the suite in that mode:
#   set MIDIEDITOR_TEST_PSEUDO_LANGUAGE=1&& ctest --test-dir build -j4 --output-on-failure
get_property(_pseudo_targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
foreach(_pseudo_target IN LISTS _pseudo_targets)
    get_target_property(_pseudo_type ${_pseudo_target} TYPE)
    if(NOT _pseudo_type STREQUAL "EXECUTABLE" OR NOT _pseudo_target MATCHES "^test_")
        continue()
    endif()
    target_sources(${_pseudo_target} PRIVATE support/PseudoLanguage.cpp)
    target_include_directories(${_pseudo_target} PRIVATE support)
    # The English plural forms (translations/english_plurals.ts) as in the
    # editor: UiText::english() reads them, and PseudoLanguage.cpp installs
    # them into every test application below any other translator.
    target_link_libraries(${_pseudo_target} PRIVATE MidiEditorEnglishPlurals)
    target_compile_definitions(${_pseudo_target} PRIVATE
        MIDIEDITOR_PSEUDO_EXCLUSIONS="${CMAKE_CURRENT_SOURCE_DIR}/pseudo_language_exclusions.txt")
    get_target_property(_pseudo_sources ${_pseudo_target} SOURCES)
    set(_pseudo_has_app FALSE)
    foreach(_pseudo_source IN LISTS _pseudo_sources)
        if(_pseudo_source MATCHES "^test_[A-Za-z0-9_]+\\.cpp$"
           AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${_pseudo_source}")
            file(READ "${CMAKE_CURRENT_SOURCE_DIR}/${_pseudo_source}" _pseudo_text)
            if(_pseudo_text MATCHES "QTEST_MAIN|QTEST_GUILESS_MAIN|Application app")
                set(_pseudo_has_app TRUE)
            endif()
        endif()
    endforeach()
    if(NOT _pseudo_has_app)
        target_compile_definitions(${_pseudo_target} PRIVATE MIDIEDITOR_TEST_NO_APP)
    endif()
endforeach()
