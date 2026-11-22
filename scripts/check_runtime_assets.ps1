# Checks that every hosted ONNX Runtime file of the version the build in build\
# is linked against answers at its download address (HEAD, 200 after redirects).
# The model manager fetches the runtime from there; a missing or renamed asset
# would otherwise only show up as a failed download on a user's PC.
# Called by release.bat after the build. Exit code 0 = all present, 1 = not.
param([string]$Root = (Join-Path $PSScriptRoot '..'))
$ErrorActionPreference = 'Stop'

$flags = Join-Path $Root 'build\CMakeFiles\MidiEditorAI.dir\flags.make'
$source = Join-Path $Root 'src\generator\NativeRuntime.cpp'

# The version the exe was compiled with (MIDIEDITOR_ORT_VERSION), not the newest row of the table.
$version = ''
if (Test-Path $flags) {
    $m = Select-String -Path $flags -Pattern 'MIDIEDITOR_ORT_VERSION=\\?"([0-9]+\.[0-9]+\.[0-9]+)' | Select-Object -First 1
    if ($m) { $version = $m.Matches[0].Groups[1].Value }
}
if (-not $version) {
    Write-Host 'This build has no ONNX Runtime - there are no hosted runtime files to check.'
    exit 0
}

$text = Get-Content -Raw $source
# baseUrl(): "https://huggingface.co/<repo>/resolve/%1/%2/" with %1 = the commit of
# kHostedCommits and %2 = the version
$base = [regex]::Match($text, '"(https://[^"%]*/resolve/)%1/%2/"')
if (-not $base.Success) {
    Write-Host "ERROR: the runtime download address (baseUrl) was not found in $source"
    exit 1
}
$commit = [regex]::Match($text, '\{\s*"' + [regex]::Escape($version) + '",\s*"([0-9a-f]{40})"\s*\}')
if (-not $commit.Success) {
    Write-Host "ERROR: ONNX Runtime $version has no commit in kHostedCommits ($source)"
    exit 1
}
# Rows of kHosted look like {"1.24.4", Kind::Cpu, "cpu-onnxruntime.dll", ...
$rowPattern = '\{\s*"' + [regex]::Escape($version) + '",\s*Kind::\w+,\s*"([^"]+)"'
$assets = @([regex]::Matches($text, $rowPattern) | ForEach-Object { $_.Groups[1].Value })
if ($assets.Count -eq 0) {
    Write-Host "ERROR: ONNX Runtime $version has no rows in kHosted ($source)"
    exit 1
}

$failed = 0
foreach ($asset in $assets) {
    $url = $base.Groups[1].Value + $commit.Groups[1].Value + '/' + $version + '/' + $asset
    & curl.exe -fsIL -o NUL --max-time 60 $url
    if ($LASTEXITCODE -ne 0) {
        Write-Host "ERROR: $url does not answer with 200 (curl exit code $LASTEXITCODE)"
        $failed++
    } else {
        Write-Host "OK  $url"
    }
}
if ($failed -gt 0) { exit 1 }
exit 0
