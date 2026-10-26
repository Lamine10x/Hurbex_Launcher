# Copie config\vscode -> .vscode et config\github -> .github (à lancer une fois depuis le dossier hurbex).
$root = Split-Path -Parent $PSScriptRoot
Copy-Item -Recurse -Force "$root\config\vscode" "$root\.vscode"
Copy-Item -Recurse -Force "$root\config\github" "$root\.github"
Write-Host "OK : .vscode et .github sont en place."
