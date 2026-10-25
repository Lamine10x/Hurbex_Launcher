# Hurbex — installation des outils de développement (Windows 10/11 64 bits).
# Lancer UNE fois dans PowerShell :  powershell -ExecutionPolicy Bypass -File scripts\setup.ps1
# Ce script n'installe rien sans winget (fourni avec Windows) et ne touche pas au projet.

$ErrorActionPreference = "Stop"
function Step($msg) { Write-Host "`n==> $msg" -ForegroundColor Cyan }

Step "Outils de base (Git, CMake, Ninja, VS Code)"
$tools = @("Git.Git", "Kitware.CMake", "Ninja-build.Ninja", "Microsoft.VisualStudioCode")
foreach ($t in $tools) {
    winget install --id $t --exact --silent --accept-package-agreements --accept-source-agreements
}

Step "Compilateur MSVC : Build Tools for Visual Studio 2026 (charge 'Développement Desktop en C++')"
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vc = $null
if (Test-Path $vswhere) {
    $vc = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
}
if ($vc) {
    Write-Host "Déjà installé : $vc (rien à faire)."
} else {
    winget install --id Microsoft.VisualStudio.BuildTools --exact --silent --accept-package-agreements `
        --override "--quiet --wait --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
    Write-Host "Si l'installation échoue (code 0x80070070 = disque plein), libère 8 Go sur C: et relance."
}

Step "Extensions VS Code"
$code = "$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd"
if (Test-Path $code) {
    & $code --install-extension ms-vscode.cpptools
    & $code --install-extension ms-vscode.cmake-tools
    & $code --install-extension llvm-vs-code-extensions.vscode-clangd
}

Step "vcpkg (gestionnaire de bibliothèques C++)"
$vcpkg = if ($env:VCPKG_ROOT) { $env:VCPKG_ROOT } else { "C:\dev\vcpkg" }
if (-not (Test-Path "$vcpkg\vcpkg.exe")) {
    # Dossier présent mais incomplet (clonage interrompu) : on le refait proprement.
    if ((Test-Path $vcpkg) -and -not (Test-Path "$vcpkg\scripts\bootstrap.ps1")) {
        Write-Host "Dossier $vcpkg incomplet : suppression puis nouveau clonage."
        Remove-Item -Recurse -Force $vcpkg
    }
    if (-not (Test-Path $vcpkg)) {
        git clone https://github.com/microsoft/vcpkg.git $vcpkg
        if ($LASTEXITCODE -ne 0) { throw "Le clonage de vcpkg a échoué (connexion ?). Relance le script." }
    }
    & "$vcpkg\bootstrap-vcpkg.bat" -disableMetrics
    if ($LASTEXITCODE -ne 0) { throw "bootstrap-vcpkg a échoué." }
}
[Environment]::SetEnvironmentVariable("VCPKG_ROOT", $vcpkg, "User")
$env:VCPKG_ROOT = $vcpkg

Step "Fini"
Write-Host @"
1. Ferme puis rouvre ton terminal (pour VCPKG_ROOT).
2. Ouvre 'Developer PowerShell for VS 2026' (menu Démarrer), va dans le dossier hurbex, puis :
       code .
3. Première compilation (vcpkg télécharge et compile RmlUi, SQLite... : 10 à 30 min la première fois) :
       cmake --preset debug
       cmake --build --preset debug
       ctest --preset debug
4. Optionnel : Claude Code -> https://docs.claude.com/en/docs/claude-code/overview
"@
