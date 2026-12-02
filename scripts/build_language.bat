@echo off
REM ============================================================
REM  MidiEditor AI - turn one language file into a usable one
REM
REM    scripts\build_language.bat translations\midieditor_<locale>.ts [target folder] [lrelease]
REM
REM  1. checks the file (scripts\check_translations.py) and stops on a problem
REM  2. finds Qt's lrelease: the third argument (lrelease.exe or its folder), the
REM     QT_DIR environment variable (QT_DIR\bin), the CMake cache of build\, PATH -
REM     the same order as scripts\update_translations.py
REM  3. compiles the file into midieditor_<locale>.qm
REM  4. puts it into the target folder (default build\bin\languages, the folder a
REM     developer build reads) with Qt's own texts for the language from the same
REM     Qt installation as qtbase_<locale>.qm, when Qt has them
REM
REM  Then choose the language in Settings > Appearance > Language and restart.
REM  Needs Python 3 and Qt's lrelease (part of Qt's Linguist tools). Without Qt,
REM  send the .ts file as a pull request instead: CI builds it.
REM  Pauses at the end only when it runs in a console window of its own input
REM  (not with "< nul").
REM ============================================================

setlocal

if "%~1"=="" (
    echo Usage: scripts\build_language.bat translations\midieditor_^<locale^>.ts [target folder] [lrelease]
    set RESULT=2
    goto :end
)
REM Paths as given, against the folder the script was started from
set "TS_FILE=%~f1"
set "TS_NAME=%~n1"
set "TARGET=%~f2"
set "LRELEASE_ARG=%~3"
if not exist "%TS_FILE%" (
    echo ERROR: %~1 not found.
    set RESULT=2
    goto :end
)
if /i not "%~x1"==".ts" (
    echo ERROR: %~1 is not a .ts file.
    set RESULT=2
    goto :end
)

pushd "%~dp0.."
if "%TARGET%"=="" set "TARGET=%CD%\build\bin\languages"

REM --- 1. The check ---
set "PYTHON="
where python >nul 2>&1 && set "PYTHON=python"
if not defined PYTHON (
    where py >nul 2>&1 && set "PYTHON=py -3"
)
if not defined PYTHON (
    echo ERROR: Python 3 not found - install it from https://www.python.org/ and run this again.
    set RESULT=1
    goto :end_popd
)
echo [1/3] Checking %TS_NAME%.ts...
%PYTHON% scripts\check_translations.py "%TS_FILE%"
if errorlevel 1 (
    echo ERROR: The file has problems - fix every line above and run this again.
    set RESULT=1
    goto :end_popd
)
REM The check passed, so the name is midieditor_<locale>.ts with a valid locale
set "LOCALE=%TS_NAME:midieditor_=%"
for /f "tokens=1 delims=_" %%a in ("%LOCALE%") do set "LANGUAGE=%%a"

REM --- 2. lrelease ---
set "LRELEASE="
if not "%LRELEASE_ARG%"=="" (
    if exist "%LRELEASE_ARG%\lrelease.exe" (
        set "LRELEASE=%LRELEASE_ARG%\lrelease.exe"
    ) else if exist "%LRELEASE_ARG%" (
        set "LRELEASE=%LRELEASE_ARG%"
    ) else (
        echo ERROR: lrelease not found at %LRELEASE_ARG%.
        set RESULT=1
        goto :end_popd
    )
)
if not defined LRELEASE if defined QT_DIR if exist "%QT_DIR%\bin\lrelease.exe" set "LRELEASE=%QT_DIR%\bin\lrelease.exe"
if not defined LRELEASE if exist "build\CMakeCache.txt" (
    REM Qt6_DIR is <Qt>/lib/cmake/Qt6 - lrelease lies in <Qt>/bin
    for /f "tokens=2 delims==" %%d in ('findstr /B /C:"Qt6_DIR:PATH=" "build\CMakeCache.txt"') do (
        for %%p in ("%%d\..\..\..") do if exist "%%~fp\bin\lrelease.exe" set "LRELEASE=%%~fp\bin\lrelease.exe"
    )
)
if not defined LRELEASE (
    for /f "delims=" %%l in ('where lrelease 2^>nul') do if not defined LRELEASE set "LRELEASE=%%l"
)
if not defined LRELEASE (
    echo ERROR: Qt's lrelease was not found. It comes with Qt ^(the Linguist tools, part of every Qt
    echo        installation, e.g. C:\Qt\6.5.3\msvc2019_64\bin\lrelease.exe^). Pass its path as the third
    echo        argument, set QT_DIR to the Qt folder, or configure build\ with CMake first.
    echo        Without Qt: send the .ts file as a pull request - CI checks and builds it.
    set RESULT=1
    goto :end_popd
)
for %%l in ("%LRELEASE%") do set "QT_TRANSLATIONS=%%~dpl..\translations"

REM --- 3. Compile ---
echo [2/3] Compiling with %LRELEASE%...
if not exist "%TARGET%" mkdir "%TARGET%"
"%LRELEASE%" -silent "%TS_FILE%" -qm "%TARGET%\midieditor_%LOCALE%.qm"
if errorlevel 1 (
    echo ERROR: lrelease failed.
    set RESULT=1
    goto :end_popd
)

REM --- 4. Qt's own texts, under the locale's name (as the release assets have them) ---
echo [3/3] Qt's own texts...
set "QT_QM="
if exist "%QT_TRANSLATIONS%\qtbase_%LOCALE%.qm" (
    set "QT_QM=%QT_TRANSLATIONS%\qtbase_%LOCALE%.qm"
) else if exist "%QT_TRANSLATIONS%\qtbase_%LANGUAGE%.qm" (
    set "QT_QM=%QT_TRANSLATIONS%\qtbase_%LANGUAGE%.qm"
)
if defined QT_QM (
    copy /y "%QT_QM%" "%TARGET%\qtbase_%LOCALE%.qm" >nul
    if errorlevel 1 (
        echo ERROR: Copying Qt's texts failed.
        set RESULT=1
        goto :end_popd
    )
    echo        qtbase_%LOCALE%.qm from Qt's installation
) else (
    echo        Qt has no texts for %LOCALE% - its standard buttons and dialogs stay in English
)

echo.
echo Done: %TARGET%\midieditor_%LOCALE%.qm
echo Choose the language in Settings ^> Appearance ^> Language and restart the editor.
set RESULT=0

:end_popd
popd
:end
REM Pause only for a console of its own: "timeout" fails when the input is redirected
timeout /t 0 >nul 2>&1
if not errorlevel 1 pause
exit /b %RESULT%
