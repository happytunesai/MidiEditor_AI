cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

# Propagate CMake's IPO/LTO policy to FetchContent-fetched subprojects
# (libdatachannel, usrsctp, libjuice). Without this, those projects'
# older `cmake_minimum_required` leaves CMP0069 at OLD, so any
# `set_target_properties(... INTERPROCEDURAL_OPTIMIZATION ON)` they do
# is silently ignored AND CMake emits a "policy CMP0069 is not set"
# warning per affected target. Setting the default to NEW honours their
# IPO request and silences the warnings.
set(CMAKE_POLICY_DEFAULT_CMP0069 NEW)

set(MIDIEDITOR_RELEASE_VERSION_STRING "3.0.0")
project(MidiEditorAI VERSION ${MIDIEDITOR_RELEASE_VERSION_STRING} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Performance optimizations
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# Enable interprocedural optimization (LTO) for release builds
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported OUTPUT ipo_error)

if(CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    message(STATUS "Building optimized ${CMAKE_BUILD_TYPE} version")

    # Aggressive optimization flags (MIDI-safe: no -ffast-math due to timing precision requirements)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -fomit-frame-pointer -funroll-loops -fprefetch-loop-arrays")
        set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O3 -g -DNDEBUG -fomit-frame-pointer")

        # CPU-specific optimizations (x86-64-v3 for modern CPUs with AVX2)
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -march=x86-64-v3 -mtune=generic")
        set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELWITHDEBINFO} -march=x86-64-v3 -mtune=generic")

        # Advanced optimization flags
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -fvectorize -fslp-vectorize")
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -ffunction-sections -fdata-sections")
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -falign-functions=32 -falign-loops=32")
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -fmerge-all-constants")
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -fmodulo-sched -fmodulo-sched-allow-regmoves")

        # Safe floating-point optimizations (no -ffast-math)
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -fno-math-errno -ffinite-math-only")
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -fno-signed-zeros -fno-trapping-math")
        set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELWITHDEBINFO} -fno-math-errno -ffinite-math-only")

        # Link-time optimizations with advanced flags
        set(CMAKE_EXE_LINKER_FLAGS_RELEASE "-Wl,-O3 -Wl,--as-needed -Wl,--gc-sections -Wl,--icf=all -s")

    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        set(CMAKE_CXX_FLAGS_RELEASE "/Ox /Ob2 /Oi /Ot /GL /DNDEBUG /arch:AVX2")
        set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "/Ox /Ob2 /Oi /Ot /GL /Zi /DNDEBUG /arch:AVX2")
        # Advanced MSVC optimizations (optimal for both Intel and AMD)
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Gy /Gw /GA")
        set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELWITHDEBINFO} /Gy /Gw /GA")
        set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/LTCG /OPT:REF /OPT:ICF")
        set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "/LTCG /OPT:REF /OPT:ICF /DEBUG")
    endif()

    # Enable LTO if supported
    if(ipo_supported)
        message(STATUS "IPO/LTO enabled")
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    else()
        message(STATUS "IPO/LTO not supported: ${ipo_error}")
    endif()
else()
    message(STATUS "Building debug version with optimizations disabled")
endif()

# Platform detection
if(WIN32)
    set(PLAT_WINDOWS TRUE)
elseif(UNIX AND NOT APPLE)
    set(PLAT_LINUX TRUE)
elseif(APPLE)
    set(PLAT_MACOSX TRUE)
endif()

# Options
option(GENERATE_REPOSITORY "generate repository to update online repositories" OFF)

# Collaboration features (Phase 9.1+, async PR-style editing).
# Default ON because the runtime is fully gated by an opt-in toggle (Settings ->
# Collaboration -> Enable collaboration features) and the on-disk footprint is
# zero until the user explicitly initialises a file. Builders who want a slim
# build can disable this option to exclude src/collab and src/gui/collab from
# the source list entirely.
option(MIDIEDITOR_ENABLE_COLLAB "Enable collaboration features (PR-style async editing)" ON)

# MidiCreator, Song Plan and Transcribe (issue #16): MIDI-generation and
# transcription models as tabs inside the MidiPilot dock. Sources live in
# src/generator and are compiled only with this option.
# The default is ON and stays ON, on main as well: these are released features,
# and a build without them is not a release build. CI passes the option
# explicitly, so a changed default cannot drop them from a release unnoticed.
# OFF is only for a slim build from source. The option's name is historical.
option(MIDIEDITOR_EXPERIMENTAL_GENERATOR "MidiCreator, Song Plan, Transcribe (MIDI-generation and transcription models)" ON)
# ONNX Runtime's DLLs next to the exe (a developer's build). OFF for a release: the editor
# then starts without them and the model manager downloads the runtime when it is wanted.
# CI and scripts/release.bat pass OFF themselves; the default serves the developer's build.
option(MIDIEDITOR_BUNDLE_ONNXRUNTIME "Copy the ONNX Runtime DLLs next to the editor" ON)
if(PLAT_LINUX)
    execute_process(COMMAND lsb_release -si OUTPUT_VARIABLE LINUX_DISTRO OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(LINUX_DISTRO STREQUAL "Ubuntu")
        option(LIBRARIES_FROM_APT "use libraries from apt rather than package manager" OFF)
    endif()
endif()

# Qt6 detection with fallbacks
set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} $ENV{QT_ROOT_DIR} $ENV{Qt6_DIR})

# Add common Qt installation paths
if(WIN32)
    # Common Qt installation paths on Windows
    # Prioritize MinGW builds if using GCC compiler
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        file(GLOB QT_MINGW "C:/Qt/6.*/mingw*")
        if(QT_MINGW)
            list(GET QT_MINGW -1 QT_MINGW_LATEST)
            set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} "${QT_MINGW_LATEST}")
            message(STATUS "Found Qt MinGW installation: ${QT_MINGW_LATEST}")
        endif()
    endif()

    # Fallback to MSVC builds
    file(GLOB QT_VERSIONS "C:/Qt/6.*")
    if(QT_VERSIONS)
        list(GET QT_VERSIONS -1 QT_LATEST_VERSION)  # Get the latest version
        set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} "${QT_LATEST_VERSION}/msvc2022_64")
        message(STATUS "Found Qt installation: ${QT_LATEST_VERSION}/msvc2022_64")
    endif()

    # Also try other common compiler versions
    file(GLOB QT_MSVC2019 "C:/Qt/6.*/msvc2019_64")
    if(QT_MSVC2019)
        list(GET QT_MSVC2019 -1 QT_MSVC2019_LATEST)
        set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} "${QT_MSVC2019_LATEST}")
        message(STATUS "Found Qt MSVC2019 installation: ${QT_MSVC2019_LATEST}")
    endif()
endif()

# Try to find Qt6 with different approaches
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui Network OpenGL OpenGLWidgets Multimedia)

if(NOT Qt6_FOUND)
    # Try with Qt6_DIR environment variable
    if(DEFINED ENV{Qt6_DIR})
        set(Qt6_DIR $ENV{Qt6_DIR})
        find_package(Qt6 QUIET COMPONENTS Core Widgets Gui Network OpenGL OpenGLWidgets Multimedia)
    endif()
endif()

if(NOT Qt6_FOUND)
    # Try with QT_ROOT_DIR environment variable
    if(DEFINED ENV{QT_ROOT_DIR})
        set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} $ENV{QT_ROOT_DIR})
        find_package(Qt6 QUIET COMPONENTS Core Widgets Gui Network OpenGL OpenGLWidgets Multimedia)
    endif()
endif()

if(NOT Qt6_FOUND)
    message(FATAL_ERROR "Qt6 not found. Please set Qt6_DIR or QT_ROOT_DIR environment variable to your Qt installation directory, or install Qt6 to C:/Qt/")
endif()

# Debug Qt6 information
message(STATUS "Qt6 found: ${Qt6_FOUND}")
message(STATUS "Qt6 version: ${Qt6_VERSION}")
message(STATUS "Qt6 directory: ${Qt6_DIR}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
get_target_property(QT6_CORE_LOCATION Qt6::Core LOCATION)
message(STATUS "Qt6::Core location: ${QT6_CORE_LOCATION}")

# Check for compiler/Qt compatibility
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(WARNING "Using MinGW compiler with Qt6. Make sure Qt6 was compiled with MinGW, not MSVC.")
    message(STATUS "If you encounter linking errors, try using Qt6 compiled for MinGW or switch to MSVC compiler.")
endif()

# Enable Qt6 MOC, UIC, and RCC processing
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Ensure proper Qt6 setup
if(Qt6_FOUND)
    qt6_standard_project_setup()
endif()

# Vendored libsidplayfp (SID emulation engine for accurate RSID import +
# authentic playback). Builds the 'sidplayfp' static lib target.
#
# The source is committed ONCE as third_party/libsidplayfp-vendored.zip (a single
# blob instead of ~140 loose third-party files); the extracted tree is gitignored.
# On a fresh checkout / CI the tree is absent, so unpack it here before use -
# file(ARCHIVE_EXTRACT) runs at configure time (libarchive, same as the zip was
# made with), so the directory exists by the time add_subdirectory() runs below.
# Locally the tree already exists, so this is a no-op. Re-zip if the lib is patched.
if(NOT EXISTS "${CMAKE_SOURCE_DIR}/third_party/libsidplayfp/CMakeLists.txt")
    if(NOT EXISTS "${CMAKE_SOURCE_DIR}/third_party/libsidplayfp-vendored.zip")
        message(FATAL_ERROR
            "libsidplayfp is missing: neither third_party/libsidplayfp/ nor "
            "third_party/libsidplayfp-vendored.zip is present.")
    endif()
    message(STATUS "Unpacking vendored libsidplayfp from libsidplayfp-vendored.zip")
    file(ARCHIVE_EXTRACT
        INPUT "${CMAKE_SOURCE_DIR}/third_party/libsidplayfp-vendored.zip"
        DESTINATION "${CMAKE_SOURCE_DIR}/third_party")
endif()
add_subdirectory(third_party/libsidplayfp)

# Main target
add_executable(MidiEditorAI)

# Apply performance optimizations to target
if(CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    if(ipo_supported)
        set_property(TARGET MidiEditorAI PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    endif()
endif()

target_link_libraries(MidiEditorAI PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::OpenGL
        Qt6::OpenGLWidgets
        Qt6::Multimedia   # QAudioSink for authentic SID (libsidplayfp) playback
        sidplayfp   # vendored libsidplayfp (SID->MIDI capture; RSID accuracy)
)

# Link system OpenGL library for cross-platform compatibility
find_package(OpenGL REQUIRED)
target_link_libraries(MidiEditorAI PRIVATE ${OPENGL_LIBRARIES})

# Optional FluidSynth support for built-in synthesizer
# Accept pre-built install dir via -DFLUIDSYNTH_DIR=... or FLUIDSYNTH_DIR env var
if(NOT FLUIDSYNTH_DIR)
    set(FLUIDSYNTH_DIR "$ENV{FLUIDSYNTH_DIR}")
endif()

if(FLUIDSYNTH_DIR)
    # Pre-built path provided — search there first
    find_library(FLUIDSYNTH_LIBRARY
        NAMES fluidsynth libfluidsynth libfluidsynth-3
        PATHS "${FLUIDSYNTH_DIR}/lib"
        NO_DEFAULT_PATH
    )
    find_path(FLUIDSYNTH_INCLUDE_DIR
        NAMES fluidsynth.h
        PATHS "${FLUIDSYNTH_DIR}/include"
        NO_DEFAULT_PATH
    )
    if(FLUIDSYNTH_LIBRARY AND FLUIDSYNTH_INCLUDE_DIR)
        set(FLUIDSYNTH_FOUND TRUE)
    else()
        message(WARNING "FLUIDSYNTH_DIR set to '${FLUIDSYNTH_DIR}' but fluidsynth not found there")
    endif()
endif()

if(NOT FLUIDSYNTH_FOUND)
    # Fallback: pkg-config (Linux/macOS system install)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        # Homebrew's fluidsynth.pc (2.6 and later) names readline, which Homebrew keeps
        # out of the default search path (keg-only): without readline.pc pkg-config
        # "finds" FluidSynth but returns no libraries, and the link fails.
        if(APPLE)
            foreach(_readline_pc /opt/homebrew/opt/readline/lib/pkgconfig /usr/local/opt/readline/lib/pkgconfig)
                if(EXISTS "${_readline_pc}")
                    set(ENV{PKG_CONFIG_PATH} "${_readline_pc}:$ENV{PKG_CONFIG_PATH}")
                endif()
            endforeach()
        endif()
        pkg_check_modules(FLUIDSYNTH IMPORTED_TARGET fluidsynth)
        # Found by name, but its libraries could not be resolved (the .pc file of a
        # dependency is missing): not usable - the search below links the library itself.
        if(FLUIDSYNTH_FOUND AND NOT FLUIDSYNTH_LINK_LIBRARIES)
            message(STATUS "pkg-config found fluidsynth but not its libraries - searching for the library itself")
            set(FLUIDSYNTH_FOUND FALSE)
            set(FLUIDSYNTH_PKGCONFIG_UNUSABLE TRUE)
        endif()
    endif()
endif()

if(NOT FLUIDSYNTH_FOUND)
    # Last resort: generic system search
    find_library(FLUIDSYNTH_LIBRARY NAMES fluidsynth libfluidsynth libfluidsynth-3)
    find_path(FLUIDSYNTH_INCLUDE_DIR NAMES fluidsynth.h)
    if(FLUIDSYNTH_LIBRARY AND FLUIDSYNTH_INCLUDE_DIR)
        set(FLUIDSYNTH_FOUND TRUE)
    endif()
endif()

if(FLUIDSYNTH_FOUND)
    message(STATUS "FluidSynth found - enabling built-in synthesizer support")
    target_compile_definitions(MidiEditorAI PRIVATE FLUIDSYNTH_SUPPORT)
    # Pass define to MOC so it processes headers inside #ifdef FLUIDSYNTH_SUPPORT
    set_property(TARGET MidiEditorAI APPEND PROPERTY AUTOMOC_MOC_OPTIONS "-DFLUIDSYNTH_SUPPORT")
    if(TARGET PkgConfig::FLUIDSYNTH AND NOT FLUIDSYNTH_PKGCONFIG_UNUSABLE)
        target_link_libraries(MidiEditorAI PRIVATE PkgConfig::FLUIDSYNTH)
    elseif(FLUIDSYNTH_LIBRARY)
        target_include_directories(MidiEditorAI PRIVATE ${FLUIDSYNTH_INCLUDE_DIR})
        target_link_libraries(MidiEditorAI PRIVATE ${FLUIDSYNTH_LIBRARY})
    elseif(FLUIDSYNTH_LIBRARIES)
        # pkg_check_modules may set vars without creating an IMPORTED target.
        target_include_directories(MidiEditorAI PRIVATE ${FLUIDSYNTH_INCLUDE_DIRS})
        target_link_directories(MidiEditorAI PRIVATE ${FLUIDSYNTH_LIBRARY_DIRS})
        target_link_libraries(MidiEditorAI PRIVATE ${FLUIDSYNTH_LIBRARIES})
    else()
        message(FATAL_ERROR "FluidSynth was detected but no link target/library was resolved")
    endif()
else()
    message(STATUS "FluidSynth not found - built-in synthesizer disabled")
endif()

# Built-in LAME MP3 encoder (compiled from source, always available when FluidSynth is)
if(FLUIDSYNTH_FOUND)
    set(LAME_SRC_DIR "${CMAKE_SOURCE_DIR}/lame/lame-3.100")
    if(EXISTS "${LAME_SRC_DIR}/libmp3lame/lame.c")
        message(STATUS "LAME source found - building built-in MP3 encoder")
        
        # Collect LAME libmp3lame source files
        file(GLOB LAME_SOURCES "${LAME_SRC_DIR}/libmp3lame/*.c")
        
        # Add SSE optimizations on x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            file(GLOB LAME_VECTOR_SOURCES "${LAME_SRC_DIR}/libmp3lame/vector/*.c")
            list(APPEND LAME_SOURCES ${LAME_VECTOR_SOURCES})
        endif()

        # Build as static library (C language)
        add_library(mp3lame STATIC ${LAME_SOURCES})
        set_target_properties(mp3lame PROPERTIES LINKER_LANGUAGE C)
        target_include_directories(mp3lame PRIVATE
            "${CMAKE_SOURCE_DIR}/lame"
            "${LAME_SRC_DIR}/include"
            "${LAME_SRC_DIR}/libmp3lame"
        )
        target_compile_definitions(mp3lame PRIVATE
            HAVE_CONFIG_H
            LAME_LIBRARY_BUILD
            _CRT_SECURE_NO_WARNINGS
        )
        # Suppress LAME warnings (it's third-party code)
        if(MSVC)
            target_compile_options(mp3lame PRIVATE /W0)
        else()
            target_compile_options(mp3lame PRIVATE -w)
        endif()

        # Link LAME into MidiEditorAI
        target_link_libraries(MidiEditorAI PRIVATE mp3lame)
        target_include_directories(MidiEditorAI PRIVATE "${LAME_SRC_DIR}/include")
        target_compile_definitions(MidiEditorAI PRIVATE LAME_SUPPORT)
        set_property(TARGET MidiEditorAI APPEND PROPERTY AUTOMOC_MOC_OPTIONS "-DLAME_SUPPORT")
        set(LAME_FOUND TRUE)
    else()
        message(STATUS "LAME source not found at ${LAME_SRC_DIR} - MP3 export disabled")
    endif()
endif()

# Additional linking for MinGW compatibility
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(MidiEditorAI PRIVATE -Wl,--allow-multiple-definition)
endif()

# Include directories
target_include_directories(MidiEditorAI PRIVATE
    src
    src/gui
    src/midi
    src/MidiEvent
    src/protocol
    src/tool
    src/ai
    src/converter
    src/converter/GuitarPro
    src/converter/MML
    src/converter/MusicXml
    src/converter/Sid
    src/converter/Score
)
message(STATUS "Added project include directories")

# Collaboration sources (gated by option). When enabled, both the headless
# service code (src/collab) and the GUI surface (src/gui/collab) are added.
# When disabled, the MIDIEDITOR_COLLAB_ENABLED preprocessor define is absent
# so SettingsDialog.cpp and any future call sites compile without referencing
# any Collab* symbols.
if(MIDIEDITOR_ENABLE_COLLAB)
    target_include_directories(MidiEditorAI PRIVATE src/collab)
    target_compile_definitions(MidiEditorAI PRIVATE MIDIEDITOR_COLLAB_ENABLED=1)
    message(STATUS "Collaboration features: ENABLED (Phase 9.1)")
else()
    message(STATUS "Collaboration features: DISABLED")
endif()

# MidiCreator sources (gated by option, see above).
# One answer for the editor and the tests to "is there an ONNX Runtime SDK to
# build against": set below, read by tests/CMakeLists.txt.
set(MIDIEDITOR_HAVE_ORT OFF)
if(MIDIEDITOR_EXPERIMENTAL_GENERATOR)
    target_compile_definitions(MidiEditorAI PRIVATE MIDIEDITOR_GENERATOR_ENABLED=1)
    if(WIN32)
        # resource monitor for local models: GPU counters, adapters, ports, processes
        target_link_libraries(MidiEditorAI PRIVATE pdh dxgi iphlpapi psapi)

        # Native generator: midi-composer inside the editor on ONNX Runtime
        # (CPU). The SDK is the NuGet package Microsoft.ML.OnnxRuntime unpacked
        # to onnxruntime/ort-cpu-<version> (gitignored), or -DONNXRUNTIME_ROOT.
        if(NOT ONNXRUNTIME_ROOT)
            file(GLOB _ort_candidates "${CMAKE_SOURCE_DIR}/onnxruntime/ort-cpu-*")
            if(_ort_candidates)
                # the newest by version, not by text: 1.24.x comes after 1.9.x
                list(SORT _ort_candidates COMPARE NATURAL)
                list(GET _ort_candidates -1 ONNXRUNTIME_ROOT)
            endif()
        endif()
        # A root typed with backslashes (C:\Users\...) ends up in C++ string
        # literals of the tests, where \U and its like are escapes.
        if(ONNXRUNTIME_ROOT)
            file(TO_CMAKE_PATH "${ONNXRUNTIME_ROOT}" ONNXRUNTIME_ROOT)
        endif()
        # The graphics card: the GPU package of the SAME version
        # (Microsoft.ML.OnnxRuntime.Gpu.Windows unpacked to onnxruntime/ort-gpu-<version>,
        # gitignored). Its onnxruntime.dll is the GPU build - it runs on the
        # processor as well - and brings the CUDA provider, which needs CUDA 12
        # and cuDNN 9 from NVIDIA at run time (NativeDevice checks for them).
        # Headers come from the CPU package (the GPU one has none).
        set(ONNXRUNTIME_BIN "${ONNXRUNTIME_ROOT}/runtimes/win-x64/native")
        set(ONNXRUNTIME_CUDA OFF)
        if(ONNXRUNTIME_ROOT)
            get_filename_component(_ort_dir_name "${ONNXRUNTIME_ROOT}" NAME)
            string(REPLACE "ort-cpu-" "ort-gpu-" _ort_gpu_name "${_ort_dir_name}")
            set(_ort_gpu_native "${CMAKE_SOURCE_DIR}/onnxruntime/${_ort_gpu_name}/runtimes/win-x64/native")
            if(NOT _ort_gpu_name STREQUAL _ort_dir_name AND EXISTS "${_ort_gpu_native}/onnxruntime.lib"
               AND EXISTS "${_ort_gpu_native}/onnxruntime_providers_cuda.dll")
                set(ONNXRUNTIME_BIN "${_ort_gpu_native}")
                set(ONNXRUNTIME_CUDA ON)
            endif()
        endif()
        if(ONNXRUNTIME_ROOT AND EXISTS "${ONNXRUNTIME_ROOT}/build/native/include/onnxruntime_cxx_api.h"
           AND EXISTS "${ONNXRUNTIME_BIN}/onnxruntime.lib")
            set(MIDIEDITOR_HAVE_ORT ON)
        endif()
        if(MIDIEDITOR_HAVE_ORT)
            # The version decides which runtime the editor looks for and which one the
            # model manager offers to download (NativeRuntime): the package's own
            # .nuspec, else -DONNXRUNTIME_VERSION, else its folder name (ort-cpu-1.24.4).
            set(_ort_nuspec_version "")
            file(GLOB _ort_nuspecs "${ONNXRUNTIME_ROOT}/*.nuspec")
            foreach(_ort_nuspec IN LISTS _ort_nuspecs)
                file(STRINGS "${_ort_nuspec}" _ort_nuspec_line LIMIT_COUNT 1
                     REGEX "<version>[0-9]+\\.[0-9]+\\.[0-9]+</version>")
                if("${_ort_nuspec_line}" MATCHES "<version>([0-9]+\\.[0-9]+\\.[0-9]+)</version>")
                    set(_ort_nuspec_version "${CMAKE_MATCH_1}")
                    break()
                endif()
            endforeach()
            if(NOT "${_ort_nuspec_version}" STREQUAL "")
                # A -D value stays in the cache: left over from an older package it would
                # make the editor download that older runtime for an exe linked against
                # this one.
                if(ONNXRUNTIME_VERSION AND NOT "${ONNXRUNTIME_VERSION}" STREQUAL "${_ort_nuspec_version}")
                    message(FATAL_ERROR
                        "ONNX Runtime at ${ONNXRUNTIME_ROOT} is version ${_ort_nuspec_version} "
                        "(its .nuspec), but ONNXRUNTIME_VERSION is set to ${ONNXRUNTIME_VERSION}. "
                        "Leave the option out (-UONNXRUNTIME_VERSION) or point ONNXRUNTIME_ROOT "
                        "at the package of that version.")
                endif()
                set(ONNXRUNTIME_VERSION "${_ort_nuspec_version}")
            endif()
            if(NOT ONNXRUNTIME_VERSION)
                get_filename_component(_ort_root_name "${ONNXRUNTIME_ROOT}" NAME)
                string(REGEX MATCH "[0-9]+\\.[0-9]+\\.[0-9]+" ONNXRUNTIME_VERSION "${_ort_root_name}")
            endif()
            # Without a version the editor would be built to run models and could never
            # find or fetch a runtime for them - and would not say why.
            if(NOT "${ONNXRUNTIME_VERSION}" MATCHES "^[0-9]+\\.[0-9]+\\.[0-9]+$")
                message(FATAL_ERROR
                    "ONNX Runtime at ${ONNXRUNTIME_ROOT}: its version is not known "
                    "(found: '${ONNXRUNTIME_VERSION}'). It is read from the package's .nuspec or "
                    "from a folder name like ort-cpu-1.24.4 - or pass -DONNXRUNTIME_VERSION=<x.y.z>.")
            endif()
            # The runtime's files are hosted per version, with their SHA-256 in
            # NativeRuntime.cpp (kHosted). Built against a version that is not listed
            # there, the model manager has nothing to download: no way to a runtime
            # for a build that does not bring the DLLs along (a release), so that
            # configuration stops here; a build with the DLLs next to the exe goes on
            # with a warning.
            string(REPLACE "." "\\." _ort_version_regex "${ONNXRUNTIME_VERSION}")
            file(STRINGS "${CMAKE_SOURCE_DIR}/src/generator/NativeRuntime.cpp" _ort_hosted
                 REGEX "\"${_ort_version_regex}\", Kind::Cpu, ")
            if("${_ort_hosted}" STREQUAL "")
                string(CONCAT _ort_not_hosted
                    "ONNX Runtime ${ONNXRUNTIME_VERSION} (${ONNXRUNTIME_ROOT}) is not in the hosted "
                    "file list of src/generator/NativeRuntime.cpp (kHosted): the model manager could "
                    "not download a runtime for this build. Add the version's files with their "
                    "SHA-256 there, upload them to the Hugging Face repo happytunesai/onnxruntime-windows "
                    "(folder ${ONNXRUNTIME_VERSION}) and put the commit in kHostedCommits, or "
                    "build against a hosted version.")
                if(MIDIEDITOR_BUNDLE_ONNXRUNTIME)
                    message(WARNING "${_ort_not_hosted}")
                else()
                    message(FATAL_ERROR "${_ort_not_hosted}")
                endif()
            endif()
            target_compile_definitions(MidiEditorAI PRIVATE MIDIEDITOR_NATIVE_GENERATOR=1
                                                            MIDIEDITOR_ORT_VERSION="${ONNXRUNTIME_VERSION}")
            target_include_directories(MidiEditorAI PRIVATE "${ONNXRUNTIME_ROOT}/build/native/include")
            target_link_libraries(MidiEditorAI PRIVATE "${ONNXRUNTIME_BIN}/onnxruntime.lib")
            # Delay-loaded: the editor starts without onnxruntime.dll. NativeRuntime brings
            # it into the process - from next to the exe or from the downloaded runtime -
            # before the first use.
            if(MSVC)
                target_link_options(MidiEditorAI PRIVATE "/DELAYLOAD:onnxruntime.dll")
                target_link_libraries(MidiEditorAI PRIVATE delayimp)
            endif()
            set(ONNXRUNTIME_DLLS "${ONNXRUNTIME_BIN}/onnxruntime.dll" "${ONNXRUNTIME_BIN}/onnxruntime_providers_shared.dll")
            if(ONNXRUNTIME_CUDA)
                list(APPEND ONNXRUNTIME_DLLS "${ONNXRUNTIME_BIN}/onnxruntime_providers_cuda.dll")
            endif()
            if(MIDIEDITOR_BUNDLE_ONNXRUNTIME)
                add_custom_command(TARGET MidiEditorAI POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ONNXRUNTIME_DLLS} $<TARGET_FILE_DIR:MidiEditorAI>/
                    COMMENT "Copying ONNX Runtime (native generator)")
            endif()
            if(ONNXRUNTIME_CUDA)
                message(STATUS "Native generator: ONNX Runtime at ${ONNXRUNTIME_ROOT}, GPU build (CUDA) from ${ONNXRUNTIME_BIN}")
            else()
                message(STATUS "Native generator: ONNX Runtime at ${ONNXRUNTIME_ROOT} (processor only)")
            endif()
        elseif(ONNXRUNTIME_ROOT)
            # a folder was found or named, but it is not the SDK (the GPU package alone has no headers)
            message(WARNING "Native generator: DISABLED - ${ONNXRUNTIME_ROOT} has no "
                            "build/native/include/onnxruntime_cxx_api.h or no runtimes/win-x64/native/onnxruntime.lib")
        else()
            message(STATUS "Native generator: DISABLED (no ONNX Runtime in onnxruntime/ort-cpu-*)")
        endif()
    endif()
    message(STATUS "MidiCreator: ENABLED")
else()
    message(STATUS "Experimental MidiCreator: DISABLED")
endif()

# Optional zlib for Guitar Pro 6/7/8 support (ZIP-based formats)
set(GP678_ENABLED OFF)
find_package(ZLIB QUIET)
if(ZLIB_FOUND)
    message(STATUS "zlib found (system) - enabling GP6/7/8 Guitar Pro import")
    target_compile_definitions(MidiEditorAI PRIVATE GP678_SUPPORT)
    target_link_libraries(MidiEditorAI PRIVATE ZLIB::ZLIB)
    set(GP678_ENABLED ON)
else()
    # Fallback: use Qt6's bundled zlib (shipped with Qt6::Core)
    find_package(Qt6 COMPONENTS ZlibPrivate QUIET)
    if(TARGET Qt6::ZlibPrivate)
        message(STATUS "Using Qt6 bundled zlib - enabling GP6/7/8 Guitar Pro import")
        target_compile_definitions(MidiEditorAI PRIVATE GP678_SUPPORT)
        target_link_libraries(MidiEditorAI PRIVATE Qt6::ZlibPrivate)
        set(GP678_ENABLED ON)
    else()
        message(STATUS "zlib not found - GP6/7/8 disabled, GP3/4/5 still available")
    endif()
endif()

# ----------------------------------------------------------------------
# WebRTC support via libdatachannel (Phase 9.6, Plan §11.10)
#
# Pulls libdatachannel via FetchContent and links it as a static lib.
# We disable everything we don't need (audio/video media, websocket,
# examples, tests) to keep the binary footprint small — typical add
# is ~6-8 MB statically linked. Source: github.com/paullouisageneau,
# MPL-2.0; not affiliated with Google. We separately use Google's
# free STUN server pool as a runtime config — that's just URLs in
# Settings, no Google code in the binary.
#
# Crypto: we use MbedTLS for DTLS rather than OpenSSL because it's
# much smaller (~1-2 MB vs ~5-8 MB), builds cleanly under CMake on
# MSVC without external installation, and is a vetted open-source
# implementation. libdatachannel calls find_package(MbedTLS 3
# REQUIRED); OVERRIDE_FIND_PACKAGE (CMake 3.24+) routes that through
# our FetchContent-built copy so no system install is needed.
# ----------------------------------------------------------------------
option(MIDIEDITOR_ENABLE_WEBRTC "Enable WebRTC live-mode transport via libdatachannel" ON)
if(MIDIEDITOR_ENABLE_WEBRTC)
    include(FetchContent)

    # OpenSSL pre-build + install via janbar/openssl-cmake (a CMake
    # wrapper around the upstream OpenSSL source tree). libdatachannel
    # calls find_package(OpenSSL REQUIRED), which respects
    # CMAKE_PREFIX_PATH — so we install OpenSSL to a build-local
    # prefix and prepend it before libdatachannel's find_package fires.
    #
    # Why OpenSSL instead of MbedTLS: MbedTLS 3.6.2's PSA-crypto
    # headers have known C++ inclusion bugs on MSVC (struct return
    # types break under C linkage), which would block libdatachannel's
    # build. OpenSSL is the more battle-tested path for MSVC C++
    # consumers — adds ~5 MB to the final binary (vs ~1-2 MB for
    # MbedTLS), worth the reliability.
    FetchContent_Declare(
        openssl_src
        GIT_REPOSITORY https://github.com/janbar/openssl-cmake.git
        GIT_TAG        1.1.1w-20231130
        GIT_SHALLOW    TRUE
    )
    FetchContent_GetProperties(openssl_src)
    if(NOT openssl_src_POPULATED)
        message(STATUS "Fetching OpenSSL source (CMake wrapper)...")
        FetchContent_Populate(openssl_src)
    endif()
    set(OPENSSL_INSTALL_DIR "${CMAKE_BINARY_DIR}/_deps/openssl-install")
    if(NOT EXISTS "${OPENSSL_INSTALL_DIR}/include/openssl/ssl.h")
        message(STATUS "Building OpenSSL (one-time, takes a few minutes)...")
        execute_process(
            COMMAND ${CMAKE_COMMAND}
                -S "${openssl_src_SOURCE_DIR}"
                -B "${openssl_src_BINARY_DIR}"
                -G "${CMAKE_GENERATOR}"
                # janbar/openssl-cmake 1.1.1w-20231130 declares
                # cmake_minimum_required(VERSION 3.0) which CMake 4.x
                # refuses outright (compat with < 3.5 was dropped). Pin
                # the policy floor to 3.5 just for the OpenSSL sub-build
                # so its old policy semantics (POLICY CMP0xxx defaults)
                # stay intact without us editing the upstream tree.
                -DCMAKE_POLICY_VERSION_MINIMUM=3.5
                -DCMAKE_BUILD_TYPE=Release
                -DCMAKE_INSTALL_PREFIX=${OPENSSL_INSTALL_DIR}
                -DBUILD_SHARED_LIBS=OFF
                -DWITH_APPS=OFF
            RESULT_VARIABLE _ossl_cfg
            OUTPUT_QUIET
        )
        if(NOT _ossl_cfg EQUAL 0)
            message(FATAL_ERROR "OpenSSL configure failed (rc=${_ossl_cfg})")
        endif()
        execute_process(
            COMMAND ${CMAKE_COMMAND}
                --build "${openssl_src_BINARY_DIR}"
                --target install
                --config Release
            RESULT_VARIABLE _ossl_build
            OUTPUT_QUIET
        )
        if(NOT _ossl_build EQUAL 0)
            message(FATAL_ERROR "OpenSSL build/install failed (rc=${_ossl_build})")
        endif()
        message(STATUS "OpenSSL installed to ${OPENSSL_INSTALL_DIR}")
    endif()
    set(OPENSSL_ROOT_DIR "${OPENSSL_INSTALL_DIR}" CACHE PATH "" FORCE)
    set(OPENSSL_USE_STATIC_LIBS ON CACHE BOOL "" FORCE)
    # janbar/openssl-cmake names libs with platform/version suffixes
    # (e.g. libcrypto-1_1-x64.lib). FindOpenSSL.cmake's default name
    # search doesn't pick those up, AND it overrides any cache pinning
    # we attempt before calling it. Workaround: copy the produced libs
    # to the standard names FindOpenSSL expects (libcrypto.lib,
    # libssl.lib). This is a one-time per-build-dir setup; subsequent
    # configures hit the if(NOT EXISTS) guard.
    if(WIN32 AND NOT EXISTS "${OPENSSL_INSTALL_DIR}/lib/libcrypto.lib")
        file(GLOB _ossl_crypto "${OPENSSL_INSTALL_DIR}/lib/libcrypto*.lib")
        file(GLOB _ossl_ssl    "${OPENSSL_INSTALL_DIR}/lib/libssl*.lib")
        list(GET _ossl_crypto 0 _crypto_src)
        list(GET _ossl_ssl    0 _ssl_src)
        configure_file("${_crypto_src}" "${OPENSSL_INSTALL_DIR}/lib/libcrypto.lib" COPYONLY)
        configure_file("${_ssl_src}"    "${OPENSSL_INSTALL_DIR}/lib/libssl.lib"    COPYONLY)
        message(STATUS "Aliased OpenSSL libs to libcrypto.lib / libssl.lib")
    endif()
    list(APPEND CMAKE_PREFIX_PATH "${OPENSSL_INSTALL_DIR}")

    # libdatachannel — now its find_package(OpenSSL REQUIRED) succeeds
    # via OPENSSL_ROOT_DIR + the prefix path above.
    set(NO_MEDIA      ON CACHE BOOL "" FORCE)
    set(NO_WEBSOCKET  ON CACHE BOOL "" FORCE)
    set(NO_EXAMPLES   ON CACHE BOOL "" FORCE)
    set(NO_TESTS      ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        libdatachannel
        GIT_REPOSITORY https://github.com/paullouisageneau/libdatachannel.git
        GIT_TAG        v0.21.2
        GIT_SHALLOW    TRUE
    )
    # libdatachannel's transitive deps (deps/plog/CMakeLists.txt:1 declares
    # cmake_minimum_required(VERSION 3.0)) trip CMake 4.x's hard cutoff at
    # 3.5. Pin the policy floor as a non-cached directory-scope variable
    # right before FetchContent_MakeAvailable so the add_subdirectory()
    # chain inherits it without us having to patch the upstream tree.
    # `unset(... PARENT_SCOPE)` doesn't apply here because we ARE in the
    # top-level scope; instead we manually unset() right after the
    # MakeAvailable to keep any downstream add_subdirectory (like tests/
    # at the bottom of this file) from inheriting the loosened policy
    # floor. Cache state is unaffected throughout (BUG-COLLAB-039).
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
    FetchContent_MakeAvailable(libdatachannel)
    unset(CMAKE_POLICY_VERSION_MINIMUM)
    # Use the static target (datachannel-static) so we don't depend on
    # datachannel.dll at runtime — keeps the deployment a single .exe
    # plus Qt/FluidSynth DLLs we already ship. The shared lib is still
    # built but unused; we just don't ship it.
    target_link_libraries(MidiEditorAI PRIVATE LibDataChannel::LibDataChannelStatic)
    target_compile_definitions(MidiEditorAI PRIVATE MIDIEDITOR_WEBRTC_ENABLED RTC_STATIC)
    message(STATUS "libdatachannel + OpenSSL WebRTC enabled (Phase 9.6, static link)")
else()
    message(STATUS "WebRTC disabled — set MIDIEDITOR_ENABLE_WEBRTC=ON to enable")
endif()

# Source files - be more specific to avoid test/doc/example files
file(GLOB SOURCES_MAIN "src/*.cpp")
file(GLOB SOURCES_MIDIEVENT "src/MidiEvent/*.cpp")
file(GLOB SOURCES_GUI "src/gui/*.cpp")
file(GLOB SOURCES_PROTOCOL "src/protocol/*.cpp")
file(GLOB SOURCES_TOOL "src/tool/*.cpp")
file(GLOB SOURCES_AI "src/ai/*.cpp")
if(MIDIEDITOR_ENABLE_COLLAB)
    # CONFIGURE_DEPENDS: re-glob at build time when new files appear in
    # src/collab/ or src/gui/collab/ so multi-config generators (Visual
    # Studio) don't need a manual `cmake configure` after each new file.
    # Supported since CMake 3.12 (Ninja/Make) and 3.20 (VS) — we already
    # require 3.20 at the top of this file.
    file(GLOB SOURCES_COLLAB CONFIGURE_DEPENDS "src/collab/*.cpp")
    file(GLOB SOURCES_GUI_COLLAB CONFIGURE_DEPENDS "src/gui/collab/*.cpp")
endif()
if(MIDIEDITOR_EXPERIMENTAL_GENERATOR)
    file(GLOB SOURCES_GENERATOR CONFIGURE_DEPENDS "src/generator/*.cpp")
endif()
file(GLOB SOURCES_CONVERTER_BASE "src/converter/*.cpp")
file(GLOB SOURCES_CONVERTER "src/converter/GuitarPro/*.cpp")
file(GLOB SOURCES_CONVERTER_MML "src/converter/MML/*.cpp")
file(GLOB SOURCES_CONVERTER_MUSICXML "src/converter/MusicXml/*.cpp")
file(GLOB SOURCES_CONVERTER_SID "src/converter/Sid/*.cpp")
file(GLOB SOURCES_CONVERTER_SCORE "src/converter/Score/*.cpp")

# If GP678_SUPPORT is not available, exclude GP6/7/8 parser files that need zlib
if(NOT GP678_ENABLED)
    list(FILTER SOURCES_CONVERTER EXCLUDE REGEX "Gp678Parser\\.cpp")
    list(FILTER SOURCES_CONVERTER EXCLUDE REGEX "GpUnzip\\.cpp")
endif()

# For midi directory, be selective to avoid test files
file(GLOB SOURCES_MIDI "src/midi/*.cpp")

# Combine all sources
set(SOURCES
    ${SOURCES_MAIN}
    ${SOURCES_MIDIEVENT}
    ${SOURCES_GUI}
    ${SOURCES_MIDI}
    ${SOURCES_PROTOCOL}
    ${SOURCES_TOOL}
    ${SOURCES_AI}
    ${SOURCES_COLLAB}
    ${SOURCES_GUI_COLLAB}
    ${SOURCES_GENERATOR}
    ${SOURCES_CONVERTER_BASE}
    ${SOURCES_CONVERTER}
    ${SOURCES_CONVERTER_MML}
    ${SOURCES_CONVERTER_MUSICXML}
    ${SOURCES_CONVERTER_SID}
    ${SOURCES_CONVERTER_SCORE}
)

# Add only main rtmidi files if they exist (not tests/docs/examples)
if(EXISTS "${CMAKE_SOURCE_DIR}/src/midi/rtmidi/RtMidi.cpp")
    list(APPEND SOURCES "src/midi/rtmidi/RtMidi.cpp")
    # Add rtmidi include directory so RtMidi.h can be found
    target_include_directories(MidiEditorAI PRIVATE "src/midi/rtmidi")
    message(STATUS "Added RtMidi.cpp and include directory")
else()
    message(WARNING "RtMidi.cpp not found at src/midi/rtmidi/RtMidi.cpp")
endif()

# Remove any test, example, or doc files that might have been included
list(FILTER SOURCES EXCLUDE REGEX ".*/tests/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/test/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/examples/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/example/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/doc/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/docs/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/android/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/samples/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/old/.*")

# Headers - be more specific to avoid test/doc/example files
file(GLOB HEADERS_MAIN "src/*.h")
file(GLOB HEADERS_MIDIEVENT "src/MidiEvent/*.h")
file(GLOB HEADERS_GUI "src/gui/*.h")
file(GLOB HEADERS_PROTOCOL "src/protocol/*.h")
file(GLOB HEADERS_TOOL "src/tool/*.h")
file(GLOB HEADERS_AI "src/ai/*.h")
if(MIDIEDITOR_ENABLE_COLLAB)
    file(GLOB HEADERS_COLLAB CONFIGURE_DEPENDS "src/collab/*.h")
    file(GLOB HEADERS_GUI_COLLAB CONFIGURE_DEPENDS "src/gui/collab/*.h")
endif()
if(MIDIEDITOR_EXPERIMENTAL_GENERATOR)
    file(GLOB HEADERS_GENERATOR CONFIGURE_DEPENDS "src/generator/*.h")
endif()
file(GLOB HEADERS_CONVERTER "src/converter/GuitarPro/*.h")
file(GLOB HEADERS_CONVERTER_MML "src/converter/MML/*.h")
file(GLOB HEADERS_CONVERTER_MUSICXML "src/converter/MusicXml/*.h")

# For midi directory, be selective to avoid test files
file(GLOB HEADERS_MIDI "src/midi/*.h")

# Combine all headers
set(HEADERS
    ${HEADERS_MAIN}
    ${HEADERS_MIDIEVENT}
    ${HEADERS_GUI}
    ${HEADERS_MIDI}
    ${HEADERS_PROTOCOL}
    ${HEADERS_TOOL}
    ${HEADERS_AI}
    ${HEADERS_COLLAB}
    ${HEADERS_GUI_COLLAB}
    ${HEADERS_GENERATOR}
    ${HEADERS_CONVERTER}
    ${HEADERS_CONVERTER_MML}
    ${HEADERS_CONVERTER_MUSICXML}
)

if(EXISTS "${CMAKE_SOURCE_DIR}/src/midi/rtmidi/RtMidi.h")
    list(APPEND HEADERS "src/midi/rtmidi/RtMidi.h")
    message(STATUS "Added RtMidi.h")
else()
    message(WARNING "RtMidi.h not found at src/midi/rtmidi/RtMidi.h")
endif()

# Remove any test, example, or doc files that might have been included
list(FILTER HEADERS EXCLUDE REGEX ".*/tests/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/test/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/examples/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/example/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/doc/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/docs/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/android/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/samples/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/old/.*")

# Check if we have any source files
list(LENGTH SOURCES SOURCE_COUNT)
if(SOURCE_COUNT EQUAL 0)
    message(FATAL_ERROR "No source files found! Please check that the src directory exists and contains .cpp files.")
endif()

message(STATUS "Found ${SOURCE_COUNT} source files")

target_sources(MidiEditorAI PRIVATE ${SOURCES} ${HEADERS})

# Qt resources
if(EXISTS "${CMAKE_SOURCE_DIR}/resources.qrc")
    target_sources(MidiEditorAI PRIVATE resources.qrc)
    message(STATUS "Added Qt resources from resources.qrc")
else()
    message(WARNING "resources.qrc not found - some resources may be missing")
endif()

# Architecture defines
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    target_compile_definitions(MidiEditorAI PRIVATE __ARCH64__)
endif()

# Version defines
string(TIMESTAMP CURRENT_DATE "%x")
target_compile_definitions(MidiEditorAI PRIVATE
        MIDIEDITOR_RELEASE_VERSION_ID_DEF=0
        MIDIEDITOR_RELEASE_DATE_DEF="${CURRENT_DATE}"
        MIDIEDITOR_RELEASE_VERSION_STRING_DEF="${MIDIEDITOR_RELEASE_VERSION_STRING}"
)

# Platform-specific settings
if(PLAT_LINUX)
    target_compile_definitions(MidiEditorAI PRIVATE
            __LINUX_ALSASEQ__
            __LINUX_ALSA__
    )
    target_link_libraries(MidiEditorAI PRIVATE asound)
elseif(PLAT_WINDOWS)
    target_compile_definitions(MidiEditorAI PRIVATE __WINDOWS_MM__)
    target_link_libraries(MidiEditorAI PRIVATE winmm dwmapi)
    # ChatGPT sign-in: RS256 ID-token verification (CNG) and the DPAPI session store.
    target_link_libraries(MidiEditorAI PRIVATE bcrypt crypt32)

    # Add Windows resource file if it exists
    if(EXISTS "${CMAKE_SOURCE_DIR}/midieditor.rc")
        target_sources(MidiEditorAI PRIVATE midieditor.rc)
        message(STATUS "Added Windows resource file: midieditor.rc")
    else()
        message(WARNING "midieditor.rc not found - Windows resources may be missing")
    endif()

    set_target_properties(MidiEditorAI PROPERTIES
            WIN32_EXECUTABLE TRUE
    )
elseif(PLAT_MACOSX)
    target_compile_definitions(MidiEditorAI PRIVATE __MACOSX_CORE__)
    target_link_libraries(MidiEditorAI PRIVATE
            "-framework CoreMidi"
            "-framework CoreAudio"
            "-framework CoreFoundation"
    )
    # ChatGPT sign-in: RS256 ID-token verification (SecKeyVerifySignature).
    target_link_libraries(MidiEditorAI PRIVATE "-framework Security")
    
    set(MACOSX_ICON "${CMAKE_SOURCE_DIR}/MidiEditorAI.icns")
    set_source_files_properties(${MACOSX_ICON} PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_sources(MidiEditorAI PRIVATE ${MACOSX_ICON})

    set_target_properties(MidiEditorAI PROPERTIES
            MACOSX_BUNDLE TRUE
            MACOSX_BUNDLE_GUI_IDENTIFIER "com.happytunes.midieditorai"
            MACOSX_BUNDLE_BUNDLE_NAME "MidiEditor AI"
            MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
            MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
            MACOSX_BUNDLE_ICON_FILE "MidiEditorAI.icns"
            MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/macos/Info.plist.in"
    )
endif()

# Output directory
set_target_properties(MidiEditorAI PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Qt deployment for development builds (Windows only)
if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS ${Qt6_DIR}/../../../bin)
    if(WINDEPLOYQT_EXECUTABLE)
        # Deploy Qt libraries to build directory for debugging
        add_custom_command(TARGET MidiEditorAI POST_BUILD
            COMMAND ${WINDEPLOYQT_EXECUTABLE}
                --release
                --compiler-runtime
                --force
                --no-translations
                --no-system-d3d-compiler
                --no-opengl-sw
                --plugindir $<TARGET_FILE_DIR:MidiEditorAI>/plugins
                $<TARGET_FILE:MidiEditorAI>
            COMMENT "Deploying Qt libraries for release"
        )

        # Ensure platforms plugin is deployed
        add_custom_command(TARGET MidiEditorAI POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
                $<TARGET_FILE_DIR:MidiEditorAI>/plugins/platforms
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${Qt6_DIR}/../../../plugins/platforms/qwindows$<$<CONFIG:Debug>:d>.dll
                $<TARGET_FILE_DIR:MidiEditorAI>/plugins/platforms/
            COMMENT "Ensuring Qt platform plugins are available"
        )

        # Copy FluidSynth DLLs to build directory if found
        if(FLUIDSYNTH_FOUND AND FLUIDSYNTH_DIR)
            file(GLOB FLUIDSYNTH_DLLS "${FLUIDSYNTH_DIR}/bin/*.dll")
            if(FLUIDSYNTH_DLLS)
                add_custom_command(TARGET MidiEditorAI POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        ${FLUIDSYNTH_DLLS}
                        $<TARGET_FILE_DIR:MidiEditorAI>/
                    COMMENT "Copying FluidSynth DLLs to build directory"
                )
            endif()
        endif()

        # Copy bundled SoundFont files to build directory so clean builds
        # don't lose them (user-downloaded fonts will still need re-download)
        file(GLOB BUNDLED_SOUNDFONTS "${CMAKE_SOURCE_DIR}/soundfont/*.sf2")
        if(BUNDLED_SOUNDFONTS)
            add_custom_command(TARGET MidiEditorAI POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory
                    $<TARGET_FILE_DIR:MidiEditorAI>/soundfonts
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${BUNDLED_SOUNDFONTS}
                    $<TARGET_FILE_DIR:MidiEditorAI>/soundfonts/
                COMMENT "Copying bundled SoundFont files to build directory"
            )
        endif()
    else()
        message(WARNING "windeployqt not found - attempting manual Qt deployment")

        # Manual deployment of essential Qt DLLs
        set(QT_BIN_DIR ${Qt6_DIR}/../../../bin)
        set(QT_PLUGINS_DIR ${Qt6_DIR}/../../../plugins)

        # Copy essential Qt DLLs
        add_custom_command(TARGET MidiEditorAI POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${QT_BIN_DIR}/Qt6Core$<$<CONFIG:Debug>:d>.dll
                ${QT_BIN_DIR}/Qt6Gui$<$<CONFIG:Debug>:d>.dll
                ${QT_BIN_DIR}/Qt6Widgets$<$<CONFIG:Debug>:d>.dll
                ${QT_BIN_DIR}/Qt6Network$<$<CONFIG:Debug>:d>.dll
                $<TARGET_FILE_DIR:MidiEditorAI>/
            COMMENT "Manually copying Qt DLLs"
        )

        # Copy platform plugins
        add_custom_command(TARGET MidiEditorAI POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
                $<TARGET_FILE_DIR:MidiEditorAI>/plugins/platforms
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${QT_PLUGINS_DIR}/platforms/qwindows$<$<CONFIG:Debug>:d>.dll
                $<TARGET_FILE_DIR:MidiEditorAI>/plugins/platforms/
            COMMENT "Manually copying Qt platform plugins"
        )
    endif()

    # Copy updater.bat to build directory
    if(EXISTS "${CMAKE_SOURCE_DIR}/run_environment/updater.bat")
        add_custom_command(TARGET MidiEditorAI POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${CMAKE_SOURCE_DIR}/run_environment/updater.bat
                $<TARGET_FILE_DIR:MidiEditorAI>/
            COMMENT "Copying updater.bat"
        )
    endif()
endif()

# ---------------------------------------------------------------------------
# Interface languages (Phase 54)
# ---------------------------------------------------------------------------
# English is built in; every other language is optional for a user: the
# release package carries no language file, the editor downloads one from the
# release's assets (scripts/build_language_assets.py makes them in CI) or a
# user puts it into <data dir>/languages by hand.
#
# For developers, translations/midieditor_<locale>.ts are compiled with
# lrelease into build/bin/languages/midieditor_<locale>.qm - the folder the
# editor reads on Windows (AppPaths::dataDir() is the exe folder there) - next
# to Qt's own texts for that language, always under the locale's name as the
# release assets have them: qtbase_<locale>.qm, taken from Qt's qtbase_<locale>
# or, when Qt has none, qtbase_<language>. On macOS and Linux the editor reads
# the languages folder in its application data folder: copy the files there.
# The source catalog midieditor_en.ts is the reference of what exists and is
# never compiled. With no language file present nothing happens here - the
# build does not even need Qt's Linguist tools then. build/bin/translations
# (the folder of an earlier layout) is no longer written or read.
# The locale pattern is the same as in src/AppLanguage.cpp and in
# scripts/check_translations.py.
#
# English plural forms: a source text with a count ("%n note(s)") needs its
# English singular and plural ("1 note", "2 notes"). They live in
# translations/english_plurals.ts (only the texts with %n, kept in step with
# the source catalog by scripts/update_translations.py and checked by
# scripts/check_translations.py). It is always compiled and embedded into the
# executable as the Qt resource :/i18n/english_plurals.qm (the object library
# MidiEditorEnglishPlurals, which the tests link as well): installed below a
# chosen language, so a text a language does not have falls back to correct
# English, and read directly by UiText::english() whatever language is in use.
set(MIDIEDITOR_ENGLISH_PLURALS_TS "${CMAKE_SOURCE_DIR}/translations/english_plurals.ts")
set(MIDIEDITOR_ENGLISH_PLURALS_DIR "${CMAKE_BINARY_DIR}/i18n")
find_package(Qt6 QUIET COMPONENTS LinguistTools)
if(TARGET Qt6::lrelease AND TARGET Qt6::rcc AND EXISTS "${MIDIEDITOR_ENGLISH_PLURALS_TS}")
    set(_plurals_qm "${MIDIEDITOR_ENGLISH_PLURALS_DIR}/english_plurals.qm")
    set(_plurals_qrc "${MIDIEDITOR_ENGLISH_PLURALS_DIR}/english_plurals.qrc")
    set(_plurals_cpp "${MIDIEDITOR_ENGLISH_PLURALS_DIR}/qrc_english_plurals.cpp")
    file(MAKE_DIRECTORY "${MIDIEDITOR_ENGLISH_PLURALS_DIR}")
    file(WRITE "${_plurals_qrc}.in"
        "<!DOCTYPE RCC><RCC version=\"1.0\">\n<qresource prefix=\"/i18n\">\n"
        "<file>english_plurals.qm</file>\n</qresource>\n</RCC>\n")
    configure_file("${_plurals_qrc}.in" "${_plurals_qrc}" COPYONLY)
    add_custom_command(OUTPUT "${_plurals_qm}"
        COMMAND Qt6::lrelease -silent "${MIDIEDITOR_ENGLISH_PLURALS_TS}" -qm "${_plurals_qm}"
        DEPENDS "${MIDIEDITOR_ENGLISH_PLURALS_TS}"
        COMMENT "Compiling translations/english_plurals.ts"
        VERBATIM)
    add_custom_command(OUTPUT "${_plurals_cpp}"
        COMMAND Qt6::rcc --name english_plurals --output "${_plurals_cpp}" "${_plurals_qrc}"
        DEPENDS "${_plurals_qm}" "${_plurals_qrc}"
        WORKING_DIRECTORY "${MIDIEDITOR_ENGLISH_PLURALS_DIR}"
        COMMENT "Embedding the English plural forms"
        VERBATIM)
    add_library(MidiEditorEnglishPlurals OBJECT "${_plurals_cpp}")
else()
    # Without Qt's Linguist tools the texts with %n read as their source
    # ("2 note(s)") in English - the build still works.
    message(WARNING "Qt's lrelease/rcc not found - English plural forms are not built in "
                    "(texts with a count show their source form, e.g. \"2 note(s)\")")
    file(MAKE_DIRECTORY "${MIDIEDITOR_ENGLISH_PLURALS_DIR}")
    file(WRITE "${MIDIEDITOR_ENGLISH_PLURALS_DIR}/english_plurals_missing.cpp"
        "// The English plural forms are not built in (no lrelease/rcc).\n")
    add_library(MidiEditorEnglishPlurals OBJECT
        "${MIDIEDITOR_ENGLISH_PLURALS_DIR}/english_plurals_missing.cpp")
endif()
set_target_properties(MidiEditorEnglishPlurals PROPERTIES AUTOMOC OFF AUTORCC OFF AUTOUIC OFF)
target_link_libraries(MidiEditorEnglishPlurals PUBLIC Qt6::Core)
target_link_libraries(MidiEditorAI PRIVATE MidiEditorEnglishPlurals)

file(GLOB MIDIEDITOR_TS_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/translations/midieditor_*.ts")
list(FILTER MIDIEDITOR_TS_FILES EXCLUDE REGEX "/midieditor_en\\.ts$")
if(MIDIEDITOR_TS_FILES)
    find_package(Qt6 QUIET COMPONENTS LinguistTools)
    if(TARGET Qt6::lrelease)
        set(MIDIEDITOR_QM_DIR "${CMAKE_BINARY_DIR}/bin/languages")

        # Where Qt keeps its own .qm files
        get_target_property(_lrelease_loc Qt6::lrelease LOCATION)
        get_filename_component(_qt_tool_bin "${_lrelease_loc}" DIRECTORY)
        set(_qt_tr_candidates
            "${MIDIEDITOR_QT_TRANSLATIONS_DIR}"
            "${_qt_tool_bin}/../translations"
            "${_qt_tool_bin}/../share/qt/translations"
            "${_qt_tool_bin}/../share/qt6/translations")
        if(QT6_INSTALL_PREFIX AND QT6_INSTALL_TRANSLATIONS)
            list(PREPEND _qt_tr_candidates "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_TRANSLATIONS}")
        endif()
        set(_qt_tr_dir "")
        foreach(_cand IN LISTS _qt_tr_candidates)
            if(_cand AND EXISTS "${_cand}/qtbase_de.qm")
                get_filename_component(_qt_tr_dir "${_cand}" ABSOLUTE)
                break()
            endif()
        endforeach()
        if(NOT _qt_tr_dir)
            message(WARNING "Qt's own translations (qtbase_*.qm) not found - Qt's dialogs stay in English. "
                            "Set MIDIEDITOR_QT_TRANSLATIONS_DIR to the folder that holds them.")
        endif()

        set(_qm_outputs "")
        foreach(_ts IN LISTS MIDIEDITOR_TS_FILES)
            get_filename_component(_name "${_ts}" NAME_WE)
            string(REGEX REPLACE "^midieditor_" "" _loc "${_name}")
            if(NOT _loc MATCHES "^[a-z][a-z][a-z]?(_[A-Z][a-z][a-z][a-z])?(_([A-Z][A-Z]|[0-9][0-9][0-9]))?$")
                message(WARNING "translations/${_name}.ts skipped: the name is not midieditor_<locale>.ts")
                continue()
            endif()
            set(_qm "${MIDIEDITOR_QM_DIR}/${_name}.qm")
            add_custom_command(OUTPUT "${_qm}"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${MIDIEDITOR_QM_DIR}"
                COMMAND Qt6::lrelease -silent "${_ts}" -qm "${_qm}"
                DEPENDS "${_ts}"
                COMMENT "Compiling translations/${_name}.ts"
                VERBATIM)
            list(APPEND _qm_outputs "${_qm}")

            # Qt's own texts, as qtbase_<locale>.qm: Qt's file for the exact
            # locale first, then the one for the language alone (the same rule
            # as scripts/build_language_assets.py)
            if(_qt_tr_dir)
                string(REGEX MATCH "^[a-z]+" _lang "${_loc}")
                set(_qt_qm "")
                if(EXISTS "${_qt_tr_dir}/qtbase_${_loc}.qm")
                    set(_qt_qm "qtbase_${_loc}.qm")
                elseif(EXISTS "${_qt_tr_dir}/qtbase_${_lang}.qm")
                    set(_qt_qm "qtbase_${_lang}.qm")
                endif()
                if(_qt_qm)
                    add_custom_command(OUTPUT "${MIDIEDITOR_QM_DIR}/qtbase_${_loc}.qm"
                        COMMAND ${CMAKE_COMMAND} -E make_directory "${MIDIEDITOR_QM_DIR}"
                        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                            "${_qt_tr_dir}/${_qt_qm}" "${MIDIEDITOR_QM_DIR}/qtbase_${_loc}.qm"
                        DEPENDS "${_qt_tr_dir}/${_qt_qm}"
                        COMMENT "Copying Qt's ${_qt_qm} as qtbase_${_loc}.qm"
                        VERBATIM)
                    list(APPEND _qm_outputs "${MIDIEDITOR_QM_DIR}/qtbase_${_loc}.qm")
                else()
                    message(STATUS "No Qt translation for ${_loc} - Qt's own dialogs stay in English there")
                endif()
            endif()
        endforeach()
        if(_qm_outputs)
            add_custom_target(MidiEditorAI_translations ALL DEPENDS ${_qm_outputs})
            add_dependencies(MidiEditorAI MidiEditorAI_translations)
            list(LENGTH _qm_outputs _qm_count)
            message(STATUS "Interface languages: ${_qm_count} .qm file(s) into ${MIDIEDITOR_QM_DIR}")
        endif()
    else()
        message(WARNING "Qt's Linguist tools (lrelease) not found - the interface languages are not built")
    endif()
else()
    message(STATUS "Interface languages: no translations/midieditor_<locale>.ts - English only")
endif()

# ---------------------------------------------------------------------------
# Optional unit tests (Qt Test based) — opt-in via -DBUILD_TESTING=ON
# ---------------------------------------------------------------------------
option(BUILD_TESTING "Build MidiEditorAI unit tests" OFF)
if(BUILD_TESTING)
    include(CTest)  # calls enable_testing() and generates DartConfiguration.tcl
    add_subdirectory(tests)
endif()

# Deployment / packaging
# The application is deployed by the windeployqt POST_BUILD step above and packaged
# into a portable ZIP by CI (.github/workflows/ci.yml). The legacy Qt Installer
# Framework "installer" target and the packaging/ component layout (plus the old
# qmake/xmake build files) were removed in 1.9.2 - the release ships as a ZIP.
