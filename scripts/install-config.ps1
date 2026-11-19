# Copie config\vscode -> .vscode et config\github -> .github (à lancer une fois depuis le dossier hurbex).
# Copies the CONTENT of the folders: copying the folder itself into an existing .github
# made a nested .github\github (and .vscode\vscode) instead of updating the files.
$root = Split-Path -Parent $PSScriptRoot
foreach ($pair in @(@("config\vscode", ".vscode"), @("config\github", ".github"))) {
    $target = Join-Path $root $pair[1]
    New-Item -ItemType Directory -Force $target | Out-Null
    Copy-Item -Recurse -Force (Join-Path $root "$($pair[0])\*") $target
}
Write-Host "OK : .vscode et .github sont en place."
