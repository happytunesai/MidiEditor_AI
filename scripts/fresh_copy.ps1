# A fresh copy of the editor for testing what a new user sees: no ONNX Runtime,
# no models, no SoundFonts, no settings. It is build\bin as a release zip holds
# it, copied to build\fresh and switched to portable mode, so it keeps its
# settings and downloads in its own folder - the developer's build\bin, its
# models and the settings in the registry are not touched.
#
#   powershell -NoProfile -ExecutionPolicy Bypass -File scripts\fresh_copy.ps1
#
#   -Keep     keep what the copy downloaded and set before (only the program
#             files are refreshed from build\bin)
#   -NoStart  prepare the copy, do not start it
#
# What to test there: any "Models..." button > "Download runtime" ends with
# "ONNX Runtime is installed."; a model's download; a first run with it.
param([switch]$Keep, [switch]$NoStart)
$ErrorActionPreference = 'Stop'

$repo = Split-Path -Parent $PSScriptRoot
$source = Join-Path $repo 'build\bin'
$fresh = Join-Path $repo 'build\fresh'
$exe = Join-Path $fresh 'MidiEditorAI.exe'

if (-not (Test-Path (Join-Path $source 'MidiEditorAI.exe'))) {
    Write-Error "No build found in $source - build the editor first (scripts\build.bat)."
}
$running = Get-Process MidiEditorAI -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe }
if ($running) {
    Write-Error "The fresh copy is still running (process $($running.Id)) - close it first."
}

if (-not $Keep -and (Test-Path $fresh)) {
    Remove-Item $fresh -Recurse -Force -Confirm:$false
}
New-Item -ItemType Directory -Force $fresh | Out-Null

# The same files a release holds (scripts\release.bat): nothing a used build
# folder has collected.
$skipFiles = @('onnxruntime*.dll', '*.log', '*.log.*', '*.log_*', 'system_prompts.json', 'portable.txt',
               'chatgpt_session.bin')
$skipDirs = @('models', 'runtime', 'soundfonts', 'config', 'translations') | ForEach-Object { Join-Path $source $_ }
& robocopy $source $fresh /E /XF $skipFiles /XD $skipDirs /NFL /NDL /NJH /NJS /NP | Out-Null
if ($LASTEXITCODE -ge 8) {
    Write-Error "Copying the build output failed (robocopy $LASTEXITCODE)."
}
# Interface languages as release.bat takes them: the editor's .qm files and Qt's
# qtbase_<locale>.qm, not other Qt .qm files an older deploy left in build\bin.
$sourceTranslations = Join-Path $source 'translations'
if (Test-Path $sourceTranslations) {
    & robocopy $sourceTranslations (Join-Path $fresh 'translations') 'midieditor_*.qm' 'qtbase_*.qm' /NFL /NDL /NJH /NJS /NP | Out-Null
    if ($LASTEXITCODE -ge 8) {
        Write-Error "Copying the interface languages failed (robocopy $LASTEXITCODE)."
    }
}

# Portable mode: settings and data next to this exe. A settings file that is
# not empty keeps the editor from carrying the registry's settings over on the
# first start - the copy starts like a new installation.
Set-Content -Path (Join-Path $fresh 'portable.txt') -Value 'fresh copy for tests (scripts\fresh_copy.ps1)' -Encoding ascii
$ini = Join-Path $fresh 'config\MidiEditor\NONE.ini'
if (-not (Test-Path $ini)) {
    New-Item -ItemType Directory -Force (Split-Path -Parent $ini) | Out-Null
    Set-Content -Path $ini -Value "[General]`r`nfresh_copy=true" -Encoding ascii
}

$left = Get-ChildItem $fresh -Filter 'onnxruntime*.dll' -ErrorAction SilentlyContinue
if ($left -and -not $Keep) {
    Write-Error "ONNX Runtime DLLs ended up in the fresh copy."
}
"Fresh copy ready: $fresh"
if (-not $NoStart) {
    $p = Start-Process -FilePath $exe -PassThru
    "Started (process $($p.Id)). Its settings, models and runtime stay in that folder."
}
