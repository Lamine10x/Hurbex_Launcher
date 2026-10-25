# Configuration à installer

Ces dossiers vont normalement dans `.vscode/` et `.github/` à la racine du projet.
Ils sont rangés ici parce que l'outil qui a créé le projet n'a pas le droit d'écrire
dans ces dossiers protégés. Une seule commande les met en place :

```powershell
powershell -ExecutionPolicy Bypass -File scripts\install-config.ps1
```

| Dossier | Destination | Contenu |
|---|---|---|
| `vscode/` | `.vscode/` | réglages VS Code, extensions conseillées, tâches (compiler, tester), débogueur |
| `github/` | `.github/` | intégration continue : compile + tests + AddressSanitizer + clang-tidy sur Windows |
