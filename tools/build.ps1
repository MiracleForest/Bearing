# Builds Bearing for the server (BDS), the client, or both.
#
#   pwsh tools/build.ps1                    # both platforms, release
#   pwsh tools/build.ps1 -Target server     # one platform
#   pwsh tools/build.ps1 -Tests             # also build and run the unit tests (br-tests)
#
# Each platform and LeviLamina line has its own build dir; the selected build lands in
#   bin/<target>/Bearing/  (dll, pdb, manifest.json, lang/, behavior_packs/, resource_packs/)
# Copy that folder to `mods/` (except `plugins/` on a 26.51 server).
param(
    [ValidateSet('server', 'client', 'all')][string]$Target = 'all',
    [ValidateSet('release', 'debug')][string]$Mode = 'release',
    [ValidateSet('26.60.14', '26.51.7')][string]$LeviLamina = '26.60.14',
    [switch]$Tests
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/..").Path
Push-Location $root
try {
    # Fresh shells may not have the tools on PATH yet. Append (never prepend) the registry PATH so
    # the caller's PATH wins: on CI, setup-llvm puts LLVM 22 on PATH, and the runner's preinstalled
    # C:\Program Files\LLVM (listed in the machine PATH) must not shadow it.
    $env:Path = $env:Path + ';' + [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
    if ($env:LLVM_PATH -and (Test-Path (Join-Path $env:LLVM_PATH 'bin\clang-cl.exe'))) {
        $env:Path = (Join-Path $env:LLVM_PATH 'bin') + ";$env:Path"
    }
    if (-not (Get-Command clang-cl -ErrorAction SilentlyContinue)) {
        foreach ($dir in "$env:ProgramFiles\LLVM\bin", "${env:ProgramFiles(x86)}\LLVM\bin") {
            if (Test-Path (Join-Path $dir 'clang-cl.exe')) { $env:Path = "$dir;$env:Path"; break }
        }
    }
    if (-not (Get-Command xmake -ErrorAction SilentlyContinue)) { throw 'xmake not found on PATH' }
    $clang = Get-Command clang-cl -ErrorAction SilentlyContinue
    if ($clang) { Write-Host "==> using $($clang.Source) ($((& $clang.Source --version | Select-Object -First 1)))" }
    git config --global core.longpaths true | Out-Null

    # `-P $root` everywhere: a worktree nested in another checkout (.claude/worktrees/...) would
    # otherwise make xmake pick the outer project.

    # xmake needs to be told about Visual Studio 18 (2026) explicitly.
    $vsArgs = @()
    foreach ($pf in $env:ProgramFiles, ${env:ProgramFiles(x86)}) {
        if ($pf -and (Test-Path (Join-Path $pf 'Microsoft Visual Studio\18'))) { $vsArgs = @('--vs=2026'); break }
    }

    $variant = $LeviLamina.Substring(0, 5).Replace('.', '_')
    Copy-Item "locks/$variant.lock" xmake-requires.lock -Force
    $targets = if ($Target -eq 'all') { @('server', 'client') } else { @($Target) }
    foreach ($t in $targets) {
        # Keep the object paths short for levibuildscript's prelink command line.
        $dir = "build/$($t[0])$variant"
        Write-Host "==> configuring $t ($Mode, LeviLamina $LeviLamina)"
        xmake f -P $root -a x64 -m $Mode -p windows --target_type=$t --levilamina=$LeviLamina -o $dir @vsArgs -y
        if ($LASTEXITCODE) { throw "xmake config failed for $t" }
        Write-Host "==> building $t"
        xmake build -P $root -y Bearing
        if ($LASTEXITCODE) { throw "build failed for $t" }
        $out = Join-Path $root "bin/$t/Bearing"
        if (-not (Test-Path (Join-Path $out 'Bearing.dll'))) { throw "missing output $out" }
        Write-Host "==> $t ready: $out"
    }
    if ($Tests) {
        Write-Host '==> unit tests'
        xmake build -P $root -y br-tests
        if ($LASTEXITCODE) { throw 'br-tests build failed' }
        xmake run -P $root br-tests
        if ($LASTEXITCODE) { throw 'unit tests failed' }
    }
} finally {
    Pop-Location
}
