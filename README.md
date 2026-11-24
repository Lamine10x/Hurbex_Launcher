# Hurbex

Launcher de jeux pour Windows 10/11, **gratuit, open source (MIT), léger**.
Tous tes jeux installés au même endroit, lancés sans ouvrir leurs launchers,
et les launchers gourmands refermés quand ils ne servent pas.

> « Hurbex » est un nom provisoire. Projet en cours : v1 prévue le 20 décembre 2026.

## Ce que fait Hurbex
- Trouve tout seul les jeux **installés** (Steam, Epic, GOG, Ubisoft Connect, EA app, Battle.net, Xbox, Riot, HoYoPlay, Rockstar, dossier local)
- Les lance en un double-clic, sans afficher leur launcher, et referme ce launcher après la partie
- Suit le temps de jeu, les FPS (sans injection) et copie tes sauvegardes
- Fonctionne hors ligne ; la partie en ligne (amis, chat, wishlist) arrive en v1.1

Hurbex n'injecte rien dans les jeux, ne contourne aucun anti-triche, ne demande
jamais tes mots de passe de plateforme et ne pointe vers aucun site de piratage.

## Compiler
Prérequis : Windows 10/11 64 bits. Tout s'installe avec :
```powershell
powershell -ExecutionPolicy Bypass -File scripts\setup.ps1
powershell -ExecutionPolicy Bypass -File scripts\install-config.ps1   # .vscode et .github
```
Puis, dans « Developer PowerShell for VS 2026 » :
```powershell
cmake --preset debug          # la 1re fois, vcpkg télécharge et compile les bibliothèques
cmake --build --preset debug
ctest --preset debug
build\debug\src\app\hurbex.exe
```

## Installateur
Avec [Inno Setup](https://jrsoftware.org/isinfo.php) 6.3 ou plus récent (gratuit) :
```powershell
powershell -ExecutionPolicy Bypass -File scripts\make_installer.ps1
```
Il compile la version optimisée et crée `build\installer\Hurbex-<version>-setup.exe` (environ 5 Mo).
Hurbex s'installe pour l'utilisateur seul, sans droits administrateur, dans
`%LOCALAPPDATA%\Programs\Hurbex`. La désinstallation garde les données du joueur
(`%LOCALAPPDATA%\Hurbex` : bibliothèque, temps de jeu, copies des sauvegardes).
Tant que l'installateur n'est pas signé, Windows SmartScreen affiche un avertissement
(« Informations complémentaires » puis « Exécuter quand même »).

## Documentation
- [docs/RECAP.md](docs/RECAP.md) — tout le projet de A à Z : dossiers, fichiers, dépendances, liens
- [AGENTS.md](AGENTS.md) — règles du projet (pour les humains et les IA)
- [docs/cahier-des-charges.md](docs/cahier-des-charges.md) · [docs/plan-de-travail.md](docs/plan-de-travail.md) · [docs/stack-technique.md](docs/stack-technique.md) · [docs/plan-de-projet.md](docs/plan-de-projet.md) · [docs/decisions.md](docs/decisions.md)
- [design/](design/) — maquette de chaque écran

## Licence
MIT — voir [LICENSE](LICENSE). Polices : SIL Open Font License (assets/fonts). Backend RmlUi : MIT (third_party).
