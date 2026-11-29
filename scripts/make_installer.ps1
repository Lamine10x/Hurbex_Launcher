# Builds the Hurbex installer: build\installer\Hurbex-<version>-setup.exe
#   powershell -ExecutionPolicy Bypass -File scripts/make_installer.ps1
# Needs Inno Setup 6.3 or later (free: https://jrsoftware.org/isinfo.php), installed once on
# the developer's PC only. Run from "Developer PowerShell for VS": it compiles the release
# build first, then packs it with installer\hurbex.iss.
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot

# 1. The version, from project(Hurbex VERSION x.y.z) in CMakeLists.txt.
$cmake = Get-Content (Join-Path $root "CMakeLists.txt") -Raw
if ($cmake -notmatch 'project\(Hurbex VERSION (\d+\.\d+\.\d+)') { throw "Version not found in CMakeLists.txt" }
$version = $Matches[1]

# 2. The Inno Setup compiler (ISCC.exe), wherever it was installed.
$iscc = @(
    "$env:ProgramFiles\Inno Setup 7\ISCC.exe",
    "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe",
    "$env:ProgramFiles\Inno Setup 6\ISCC.exe",
    "$env:LOCALAPPDATA\Programs\Inno Setup 7\ISCC.exe",
    "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe"
) | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $iscc) { throw "Inno Setup not found: install it from https://jrsoftware.org/isinfo.php" }

# 3. Files not committed would go into the installer too (work in progress, a debug switch…).
#    The installers given to players are made by .github/workflows/release.yml, from the tag only.
$changes = git -C $root status --porcelain --untracked-files=no -- src ui assets installer CMakeLists.txt vcpkg.json
if ($changes) {
    Write-Warning "Changes not committed will be in this installer (fine for a local test, never for a release):"
    $changes | ForEach-Object { Write-Warning "  $_" }
}

# 4. The release build, then the installer.
Push-Location $root
try {
    cmake --preset release
    if ($LASTEXITCODE -ne 0) { throw "cmake --preset release failed" }
    cmake --build --preset release
    if ($LASTEXITCODE -ne 0) { throw "The release build failed" }
    $source = Join-Path $root "build\release\src\app"
    & $iscc "/DAppVersion=$version" "/DSourceDir=$source" (Join-Path $root "installer\hurbex.iss")
    if ($LASTEXITCODE -ne 0) { throw "Inno Setup failed" }
} finally {
    Pop-Location
}
$setup = Join-Path $root "build\installer\Hurbex-$version-setup.exe"
Write-Output ("Installer: {0} ({1:N1} MB)" -f $setup, ((Get-Item $setup).Length / 1MB))
