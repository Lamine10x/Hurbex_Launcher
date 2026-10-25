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
winget install --id Microsoft.VisualStudio.BuildTools --exact --silent --accept-package-agreements `
    --override "--quiet --wait --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
Write-Host "Si winget ne trouve pas la version 2026, installe-la depuis https://visualstudio.microsoft.com/downloads/ (Outils pour Visual Studio)."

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
    git clone https://github.com/microsoft/vcpkg.git $vcpkg
    & "$vcpkg\bootstrap-vcpkg.bat" -disableMetrics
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
