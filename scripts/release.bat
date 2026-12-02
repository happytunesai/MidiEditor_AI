@echo off
REM ============================================================
REM  MidiEditor AI — Release Build & Package Script
REM  Builds Release binary, deploys Qt, copies assets, creates zip
REM  Requires: VS 2019 Build Tools + Qt 6.5.3 (MSVC 2019 x64)
REM
REM  Lives under scripts/ — pushd into project root so all relative
REM  paths (CMakeLists.txt, build/, run_environment/, ...) resolve
REM  exactly as they did when this lived next to the sources.
REM ============================================================

setlocal enabledelayedexpansion
pushd "%~dp0.."

REM --- Configuration ---
set QT_DIR=C:\Qt\6.5.3\msvc2019_64
set CMAKE_EXE="C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
set VCVARS="C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
set FLUIDSYNTH_DIR=%CD%\fluidsynth\fluidsynth-v2.5.2-win10-x64-cpp11

REM --- Read version from CMakeLists.txt ---
for /f "tokens=2 delims=()" %%v in ('findstr /C:"MIDIEDITOR_RELEASE_VERSION_STRING" CMakeLists.txt ^| findstr /C:"set"') do (
    for /f "tokens=2 delims= " %%a in ("%%v") do set RAW=%%a
)
set VERSION=%RAW:"=%
if "%VERSION%"=="" set VERSION=1.0.0
set RELEASE_DIR=MidiEditorAI-v%VERSION%-win64
set RELEASE_ZIP=%RELEASE_DIR%.zip

echo.
echo ============================================
echo   MidiEditor AI — Release Build v%VERSION%
echo ============================================
echo.

REM --- Setup MSVC environment ---
echo [1/6] Setting up MSVC 2019 x64 environment...
call %VCVARS% >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: Failed to initialize MSVC environment!
    popd
    pause
    exit /b 1
)

REM --- CMake Configure ---
REM A release carries no ONNX Runtime next to the exe (MIDIEDITOR_BUNDLE_ONNXRUNTIME=OFF):
REM the editor loads a runtime from its own folder as it is, without the checksum
REM test a downloaded one gets, and the graphics card build alone is about 290 MB.
REM With OFF the configure step also stops when the ONNX Runtime version the editor
REM is built against has no hosted download.
REM MidiCreator, Song Plan and Transcribe belong to every release
REM (MIDIEDITOR_EXPERIMENTAL_GENERATOR=ON): an existing build\ keeps the value it
REM was configured with, so the option is passed and not left to the cache.
REM build\ is the developer's build folder too, and there the runtime next to the
REM exe is wanted: both settings are remembered here and put back after the build.
set ORT_BUNDLE_BEFORE=ON
set GENERATOR_BEFORE=ON
if exist "build\CMakeCache.txt" for /f "tokens=2 delims==" %%b in ('findstr /B /C:"MIDIEDITOR_BUNDLE_ONNXRUNTIME:BOOL=" "build\CMakeCache.txt"') do set ORT_BUNDLE_BEFORE=%%b
if exist "build\CMakeCache.txt" for /f "tokens=2 delims==" %%b in ('findstr /B /C:"MIDIEDITOR_EXPERIMENTAL_GENERATOR:BOOL=" "build\CMakeCache.txt"') do set GENERATOR_BEFORE=%%b
echo [2/6] CMake Configure...
%CMAKE_EXE% -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=%QT_DIR% -DFLUIDSYNTH_DIR=%FLUIDSYNTH_DIR% -DMIDIEDITOR_EXPERIMENTAL_GENERATOR=ON -DMIDIEDITOR_BUNDLE_ONNXRUNTIME=OFF
if %ERRORLEVEL% neq 0 (
    echo ERROR: CMake configuration failed!
    call :restore_build_settings
    popd
    pause
    exit /b 1
)

REM --- CMake Build ---
echo [3/6] Building Release...
%CMAKE_EXE% --build build --config Release
set BUILD_RESULT=%ERRORLEVEL%
if %BUILD_RESULT% neq 0 (
    echo ERROR: Build failed!
    call :restore_build_settings
    popd
    pause
    exit /b 1
)

REM --- Check the hosted runtime downloads ---
REM A release brings no ONNX Runtime: the model manager downloads the version the
REM exe is built against from the project's releases. Every file of that version
REM in kHosted (src\generator\NativeRuntime.cpp) has to answer there, or the
REM download would only fail on a user's PC. Uses curl.exe (Windows 10 and later).
REM The check reads the ONNX Runtime version from build\'s compile flags, so it runs
REM before build\ gets its previous settings back: putting back a configuration
REM without the generator rewrites those flags without the version, and the check
REM would then pass without looking at anything.
echo Checking the hosted ONNX Runtime downloads...
powershell -NoProfile -ExecutionPolicy Bypass -File "scripts\check_runtime_assets.ps1"
set CHECK_RESULT=%ERRORLEVEL%
call :restore_build_settings
if %CHECK_RESULT% neq 0 (
    echo ERROR: Not every hosted ONNX Runtime file answers - publish all files of kHosted for this version first.
    popd
    pause
    exit /b 1
)

REM --- Deploy Qt ---
echo [4/6] Deploying Qt libraries...
%QT_DIR%\bin\windeployqt.exe build\bin\MidiEditorAI.exe --release --compiler-runtime --no-translations --no-system-d3d-compiler --no-opengl-sw
if %ERRORLEVEL% neq 0 (
    echo WARNING: windeployqt had issues, continuing...
)

REM --- Prepare release directory ---
echo [5/6] Preparing release directory...
if exist "%RELEASE_DIR%" rmdir /s /q "%RELEASE_DIR%"
mkdir "%RELEASE_DIR%"

REM Copy build output. The editor keeps its data next to the exe, so a build folder
REM that was used holds more than the build: the ONNX Runtime DLLs a developer's
REM build copies there (they stay after a configure with OFF), what the model
REM manager downloaded (models\, runtime\), the SoundFonts (soundfonts\, downloaded
REM ones included, some of them not free to pass on), the logs (the MidiPilot log
REM holds prompts and answers), the user's own system prompts and, after a start in
REM portable mode, the settings with the API keys (config\, portable.txt) and the
REM ChatGPT sign-in (chatgpt_session.bin). None of it belongs into a release - the
REM editor fetches runtime, models and SoundFonts on demand.
robocopy "build\bin" "%RELEASE_DIR%" /E /XF "onnxruntime*.dll" "*.log" "*.log.*" "*.log_*" "system_prompts.json" "portable.txt" "chatgpt_session.bin" /XD "%CD%\build\bin\models" "%CD%\build\bin\runtime" "%CD%\build\bin\soundfonts" "%CD%\build\bin\config" "%CD%\build\bin\translations" /NFL /NDL /NJH /NJS /NP >nul
REM robocopy: 0-7 are its ways of saying it worked, 8 and above are failures
if %ERRORLEVEL% geq 8 (
    echo ERROR: Copying the build output failed.
    popd
    pause
    exit /b 1
)
REM Interface languages: the .qm files the build compiled from translations\*.ts and
REM Qt's qtbase_<locale>.qm for them - nothing else from build\bin\translations (a
REM windeployqt run without --no-translations leaves all of Qt's qt_*.qm there).
if exist "build\bin\translations" (
    robocopy "build\bin\translations" "%RELEASE_DIR%\translations" "midieditor_*.qm" "qtbase_*.qm" /NFL /NDL /NJH /NJS /NP >nul
    if errorlevel 8 (
        echo ERROR: Copying the interface languages failed.
        popd
        pause
        exit /b 1
    )
)
for %%T in (translations\midieditor_*.ts) do (
    if /i not "%%~nT"=="midieditor_en" if not exist "%RELEASE_DIR%\translations\%%~nT.qm" (
        echo ERROR: The interface language %%~nT is missing - build the editor first.
        popd
        pause
        exit /b 1
    )
)
if exist "%RELEASE_DIR%\onnxruntime*.dll" (
    echo ERROR: ONNX Runtime DLLs in the release folder - a release must not bundle them.
    popd
    pause
    exit /b 1
)
if exist "%RELEASE_DIR%\config" (
    echo ERROR: Portable settings in the release folder - a release must not carry them.
    popd
    pause
    exit /b 1
)
if exist "%RELEASE_DIR%\chatgpt_session.bin" (
    echo ERROR: A ChatGPT sign-in in the release folder - a release must not carry it.
    popd
    pause
    exit /b 1
)

REM Copy runtime assets
if exist "run_environment\metronome" xcopy /s /e /y "run_environment\metronome" "%RELEASE_DIR%\metronome\" >nul
if exist "run_environment\graphics" xcopy /s /e /y "run_environment\graphics" "%RELEASE_DIR%\graphics\" >nul
if exist "run_environment\midieditor.ico" copy /y "run_environment\midieditor.ico" "%RELEASE_DIR%\" >nul
if exist "run_environment\mozart_turkish_march.mid" copy /y "run_environment\mozart_turkish_march.mid" "%RELEASE_DIR%\" >nul
if exist "run_environment\updater.bat" copy /y "run_environment\updater.bat" "%RELEASE_DIR%\" >nul

REM Copy top-level docs + license. The copy above already brought the FluidSynth
REM DLLs (libfluidsynth-3.dll / SDL3.dll / sndfile.dll) from build\bin\ via
REM CMake's POST_BUILD copy hook, so they land in the ZIP automatically.
REM LICENSE is mandatory for GPL-3 redistribution.
if exist "LICENSE"      copy /y "LICENSE"      "%RELEASE_DIR%\" >nul
if exist "README.md"    copy /y "README.md"    "%RELEASE_DIR%\" >nul
if exist "CHANGELOG.md" copy /y "CHANGELOG.md" "%RELEASE_DIR%\" >nul

REM --- Create zip ---
echo [6/6] Creating %RELEASE_ZIP%...
if exist "%RELEASE_ZIP%" del "%RELEASE_ZIP%"
powershell -Command "Compress-Archive -Path '%RELEASE_DIR%\*' -DestinationPath '%RELEASE_ZIP%'"
if %ERRORLEVEL% neq 0 (
    echo ERROR: Failed to create zip!
    popd
    pause
    exit /b 1
)

echo.
echo ============================================
echo   BUILD COMPLETE!
echo   Zip: %RELEASE_ZIP%
echo   Dir: %RELEASE_DIR%\MidiEditorAI.exe
echo ============================================
echo.
popd
pause
exit /b 0

REM Puts build\ back to the settings it had before this script, so the next
REM developer build keeps refreshing the runtime next to the exe and a build
REM folder configured without the generator stays one. Changes the configuration
REM only - nothing is rebuilt or copied here.
:restore_build_settings
if /i "%ORT_BUNDLE_BEFORE%"=="OFF" if /i "%GENERATOR_BEFORE%"=="ON" exit /b 0
%CMAKE_EXE% -S . -B build -DMIDIEDITOR_BUNDLE_ONNXRUNTIME=%ORT_BUNDLE_BEFORE% -DMIDIEDITOR_EXPERIMENTAL_GENERATOR=%GENERATOR_BEFORE% >nul 2>&1
if %ERRORLEVEL% neq 0 echo WARNING: build\ keeps the release settings - configure it once with -DMIDIEDITOR_BUNDLE_ONNXRUNTIME=%ORT_BUNDLE_BEFORE% -DMIDIEDITOR_EXPERIMENTAL_GENERATOR=%GENERATOR_BEFORE%.
exit /b 0
