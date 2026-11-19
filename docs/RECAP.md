# Hurbex — récapitulatif complet du dépôt (A à Z)

État au 25 octobre 2026 : **l'architecture complète est en place, pas encore le launcher.**
Les modules existent, compilent ensemble, et les parties « métier » de base sont écrites
et testées (22 tests). Le reste est marqué `TODO (semaine N)` selon le plan de travail.

---

## 0. Update — 19 November 2026 (autonomous session, written in English)

State: **the home screen prototype (week 2) is finished, the week 3 and week 4 foundations are
written and tested with fake data**. No real game was available: every platform is "not verified
on a real PC". 77 automatic tests, all green (also under AddressSanitizer). Details, numbers and
open questions: `docs/autonome.md`; benchmark: `bench/README.md`.

- Home screen: per-game colour and ambient background, glass reflection, keyboard (arrows, Enter,
  V, Home/End, letters), sorting (My layout / A-Z / playtime / last played), search "/",
  "animations" setting (full / reduced / none), render on demand (no frame while idle).
- Benchmark `--bench`: idle = 0 frame and 0 % CPU. After replacing a full-screen gradient and a
  blurred shadow by two small images: 58.6 fps and 68 MiB on the reference PC (Intel UHD 600):
  the decisive gate of week 2 passes (bench/README.md).
- SQLite schema versioned (v2: notes, collections, dates). Local folders + folder watcher.
  Process tracking of games started by a store. Sleep while a game runs (≈ 5 MiB).
- All 11 stores detect and launch their installed games, each with an "open the launcher" fallback;
  Steam update badge extended; store launchers at Windows start-up (read, change on request only).
- CI: debug + debug-asan jobs.

---

## 1. Ce qui a été fait

1. **Squelette complet du projet** : 230 fichiers, organisés en couches « ports et adaptateurs » + MVVM, comme décidé dans le cahier des charges §9.1.
2. **Compilation** : CMake + Ninja + vcpkg (mode manifeste), 3 profils (`debug`, `debug-asan`, `release`), avertissements traités comme des erreurs.
3. **Code de base fonctionnel et testé** :
   - cœur : types (Jeu, Session, Copie de sauvegarde), événements, bus d'événements, registre des plateformes ;
   - bibliothèque, lancement + fin de partie, sessions et temps de jeu, sauvegardes avec copie de sécurité ;
   - Steam (lecture des fichiers .vdf / .acf, lancement direct, badge mise à jour, fermeture propre) ;
   - Epic (lecture des manifestes, lancement silencieux) ;
   - dossier local (un sous-dossier = un jeu) ;
   - base SQLite (schéma, migrations, WAL).
4. **Squelettes avec TODO** : les 8 autres plateformes, réseau WinHTTP, images WIC, FPS PresentMon, statut Discord, icône de la barre des tâches, module social.
5. **Interface** : point d'entrée Windows (fenêtre RmlUi + Direct3D 11, boucle qui dort quand rien ne bouge), premier écran `home.rml` branché sur son modèle de vue, traductions FR/EN.
6. **Supabase** : schéma SQL des tables en ligne avec sécurité par ligne (RLS) partout, fonction serveur `metadata` (IGDB) et `deals` (GG.deals, v1.1).
7. **Fichiers pour l'IA** : `AGENTS.md` (en anglais, toutes les règles) et `CLAUDE.md` (en anglais, renvoie à AGENTS.md).
8. **Documents** : cahier des charges, plan de travail, stack, plan de projet, décisions dans `docs/`.
9. **Maquette** : les 16 écrans en image PNG + leurs sources dans `design/`.
10. **Polices** : Anybody (étirée 125 %), Rubik, Oxanium en fichiers fixes + licences OFL.
11. **Outils** : script d'installation, réglages VS Code et intégration continue GitHub Actions (rangés dans `config/`, à mettre en place avec `scripts/install-config.ps1` : ces dossiers protégés ne pouvaient pas être écrits directement sur ton PC).

**Vérifications faites** :
- le code portable (cœur, services, plateformes, SQLite, tests) a été compilé avec g++ en `-Wall -Wextra -Wpedantic -Werror` + AddressSanitizer : **22/22 tests passent** ;
- le code propre à Windows (adaptateurs, interface, `main.cpp`) a été vérifié en syntaxe avec un compilateur Windows (MinGW) ;
- la vraie compilation MSVC se fera chez toi à la semaine 1 (rien ne peut être installé sur ton PC depuis ici).

---

## 2. Les deux bases de données

| | SQLite | Supabase |
|---|---|---|
| Où | sur le PC : `%LOCALAPPDATA%\Hurbex\hurbex.db` | en ligne (Postgres), offre gratuite, région UE |
| Quand | dès la v1 | fonctions serveur dès la v1 (clés API) ; comptes et social en v1.1 |
| Contenu | jeux, choix du joueur (favori, masqué, ordre), sessions, temps de jeu, FPS, copies de sauvegarde, notes, collections, réglages, cache des fiches | profils (@pseudo, bio, photo), amitiés, présence (« en jeu »), messages, invitations, parties prévues, wishlist |
| Code | `src/adapters/sqlite/SqliteStorage.*` (implémente `IStorage`) | `supabase/migrations/*.sql`, `supabase/functions/*`, `src/services/social` |
| Sécurité | fichier local, mode WAL | RLS sur chaque table : un joueur ne lit que ses données et ce que ses amis partagent |
| Hors ligne | tout marche | le social se rétablit seul au retour du réseau |

Règle : les clés secrètes (IGDB/Twitch, SteamGridDB, GG.deals) sont des **secrets Supabase**, jamais dans le dépôt ni dans l'application. Seule la clé publique « anon » de Supabase peut être dans l'application.

---

## 3. Dépendances

### 3.1 Bibliothèques C++ (installées automatiquement par vcpkg à la 1re compilation)
Versions figées par `builtin-baseline` (`817892b0…`) dans `vcpkg.json`, triplet `x64-windows-static` (tout dans un seul .exe).

| Bibliothèque | Version | Rôle | Licence | Documentation |
|---|---|---|---|---|
| RmlUi (+ FreeType) | 6.3 | interface HTML/CSS native, animations, liaison de données | MIT | https://mikke89.github.io/RmlUiDoc/ |
| FreeType | 2.14.3 | rendu du texte (via RmlUi) | FTL / GPLv2 | https://freetype.org/freetype2/docs/ |
| SQLite | 3.54.1 | base locale | domaine public | https://sqlite.org/docs.html |
| yyjson | 0.13.0 | lecture JSON (manifestes Epic, traductions, réponses API) | MIT | https://ibireme.github.io/yyjson/doc/doxygen/html/ |
| miniaudio | 0.11.25 | sons d'interface | domaine public / MIT-0 | https://miniaud.io/docs/ |
| stb (stb_image) | 2026-08-02 | chargement d'images du backend RmlUi (en attendant WIC) | domaine public / MIT | https://github.com/nothings/stb |
| Catch2 | 3.16.1 | tests automatiques | BSL-1.0 | https://github.com/catchorg/Catch2/tree/devel/docs |

### 3.2 Fournies par Windows (rien à installer)
| Composant | Rôle | Documentation |
|---|---|---|
| Win32 (user32, shell32, advapi32, ole32) | fenêtre, lancement, registre, processus, barre des tâches | https://learn.microsoft.com/windows/win32/ |
| Direct3D 11 / DXGI / d3dcompiler | rendu de l'interface | https://learn.microsoft.com/windows/win32/direct3d11/atoc-dx-graphics-direct3d-11 |
| WinHTTP | réseau HTTPS | https://learn.microsoft.com/windows/win32/winhttp/winhttp-start-page |
| WIC | décodage des jaquettes | https://learn.microsoft.com/windows/win32/wic/-wic-lh |
| ETW | mesure des FPS (via PresentMon) | https://learn.microsoft.com/windows/win32/etw/event-tracing-portal |

### 3.3 À ajouter plus tard (prévu, pas encore dans vcpkg.json)
| Composant | Quand | Licence | Documentation |
|---|---|---|---|
| PresentMon | semaine 6 | MIT | https://github.com/GameTechDev/PresentMon |
| WinSparkle (mises à jour d'Hurbex) | semaine 8 | MIT | https://winsparkle.org |
| Tracy (profilage) | semaine 2 | BSD-3 | https://github.com/wolfpld/tracy |

### 3.4 Outils de développement (installés par `scripts/setup.ps1`)
| Outil | Rôle | Documentation |
|---|---|---|
| Build Tools for Visual Studio 2026 (MSVC) | compilateur | https://code.visualstudio.com/docs/cpp/config-msvc |
| VS Code + extensions C/C++, CMake Tools, clangd | éditeur | https://code.visualstudio.com/docs/cpp/introvideos-cpp |
| CMake | description de la compilation | https://cmake.org/cmake/help/latest/ |
| Ninja | compilation rapide | https://ninja-build.org/manual.html |
| vcpkg | gestionnaire de bibliothèques | https://learn.microsoft.com/vcpkg/ |
| Git + GitHub | historique, CI | https://docs.github.com/actions |
| Supabase CLI (v1.1) | base en ligne, fonctions serveur | https://supabase.com/docs/guides/local-development/cli/getting-started |
| Claude Code | coder avec l'IA | https://docs.claude.com/en/docs/claude-code/overview |
| RenderDoc / DB Browser for SQLite | débogage rendu / base | https://renderdoc.org · https://sqlitebrowser.org |

### 3.5 Services et API (données, aucune extraction de site)
| Service | Usage | Quand | Documentation |
|---|---|---|---|
| Supabase | comptes, amis, chat, wishlist, fonctions serveur qui gardent les clés | v1 (fonctions), v1.1 | https://supabase.com/docs |
| IGDB (compte développeur Twitch) | fiches des jeux | semaine 5 | https://api-docs.igdb.com/ |
| SteamGridDB | jaquettes, logos | semaine 5 | https://www.steamgriddb.com/api/v2 |
| GG.deals | meilleure offre légale (à citer avec lien) | v1.1 | https://gg.deals/api/ |
| Ludusavi (manifeste) | emplacements des sauvegardes | semaine 6 | https://github.com/mtkennerly/ludusavi-manifest |
| Steam Web API / OpenID | comptes liés, amis Steam | v1.1 | https://partner.steamgames.com/doc/webapi_overview |
| Battle.net OAuth | BattleTag | v1.1 | https://develop.battle.net/documentation |
| Epic Account Services | compte Epic | v1.1 | https://dev.epicgames.com/docs/epic-account-services |
| Discord (IPC local) | statut « Joue à X · via Hurbex » | semaine 7 | https://discord.com/developers/docs/topics/rpc |

### 3.6 Ressources
| Ressource | Licence | Source |
|---|---|---|
| Polices Anybody, Rubik, Oxanium | SIL OFL 1.1 | https://fonts.google.com (dépôt https://github.com/google/fonts) |
| Sons (à choisir) | CC0 de préférence, noter chaque son | https://kenney.nl/assets/category:Audio · https://freesound.org |

---

## 4. Architecture en une image

```
                 ┌──────────────── src/app (assemble tout) ───────────────┐
                 │                                                        │
   ui/ (RML/RCSS) ── src/ui (modèles de vue, MVVM)                         │
                          │                                               │
                    src/services (library, launch, sessions, saves, metadata, social)
                          │                                               │
                     src/core  ◄── implémenté par ──  src/platforms/*  et  src/adapters/*
       (types, événements, bus, interfaces IPlatform / IStorage / INetwork / ISystem)
```
- Les flèches de dépendance descendent seulement. `core` ne connaît ni Windows, ni RmlUi, ni SQLite, ni Supabase.
- Chaque module est une bibliothèque CMake avec ses en-têtes dans `include/hurbex/…` : un `#include` interdit **ne compile pas**.
- Les modules se parlent par événements : `JeuDetecte`, `JeuRetire`, `MiseAJourRequise`, `PartieCommencee`, `PartieTerminee`, `SauvegardeCopiee`, `LauncherFerme`, `ConnexionChangee`.

---

## 5. Chaque dossier et chaque fichier

### Racine
| Fichier | Rôle |
|---|---|
| `AGENTS.md` | Règles du projet en anglais (stack, budgets, architecture, où mettre quoi, règles de code, commandes). L'IA le lit à chaque session. |
| `CLAUDE.md` | En anglais ; importe `AGENTS.md` pour Claude Code. |
| `README.md` | Présentation du projet, comment compiler. |
| `JOURNAL.md` | Une ligne par session : fait · appris · prochain pas. |
| `LICENSE` | Licence MIT. |
| `CMakeLists.txt` | Compilation principale : options, dépendances, modules. |
| `CMakePresets.json` | Profils `debug`, `debug-asan`, `release` (Ninja, vcpkg, exe statique). |
| `vcpkg.json` | Liste des bibliothèques et leur version figée. |
| `.gitignore` / `.gitattributes` | Fichiers exclus de Git (dont tous les secrets) ; fins de ligne. |
| `.editorconfig` / `.clang-format` | Style d'écriture du code, appliqué à l'enregistrement. |
| `.clang-tidy` | Analyse statique (erreurs courantes du C++), lancée dans la CI. |

### `cmake/`
| Fichier | Rôle |
|---|---|
| `HurbexWarnings.cmake` | `/W4 /WX /permissive- /utf-8`, AddressSanitizer, définitions Unicode. |
| `HurbexModule.cmake` | `hurbex_module()` : crée un module (bibliothèque + dossier d'en-têtes publics). |

### `src/core/` — the core (depends on nothing) — updated 2026-11-19
| File | Role |
|---|---|
| `Types.h/.cpp` | `GameId`, `PlatformId` (11 stores + Demo), `toKey`, `makeGameId`. |
| `Game.h` | An installed game (+ favourite, hidden, "My layout" order, update needed). |
| `Session.h` | One game session: start, end, average FPS, 1 % low, RAM freed. |
| `SaveCopy.h` | A copy of a game's saves. |
| `Collection.h` | A collection made by the player (name, order). |
| `Utf8Path.h` | `pathFromUtf8` / `pathToUtf8`: paths with accents read from the registry or JSON. |
| `Events.h` | Every event between modules. |
| `EventBus.h` | Publish / subscribe, thread-safe. |
| `PlatformRegistry.h/.cpp` | Registry of the stores. |
| `ports/IPlatform.h` | `detect`, `launch` (with `openPlatformLauncher` fallback, `openedLauncher` result), `needsUpdate`, `launcherProcess`, `closeLauncher`. |
| `ports/ISystem.h` | What the stores need from Windows: URIs, processes (`runningProcesses`), registry (values and sub-keys). |
| `ports/IStorage.h` | The local database (games, sessions, saves, settings, notes, collections). |
| `ports/IFolderWatcher.h` | Tells when the local games folders change. |
| `ports/IStartupEntries.h` | Programs started with Windows (read, turn off/on). |
| `ports/INetwork.h` | Asynchronous HTTP. |

### `src/services/` — the logic — updated 2026-11-19
| Folder | Content | State |
|---|---|---|
| `library/` | `LibraryService` (merge of all stores, player's choices kept, one scan at a time) + `LibraryQuery` (sorts, letter jump, search without case/accents). | done + tested |
| `launch/` | `LaunchService` (launch, automatic "open the launcher" fallback, real start/end times, never closes a launcher during a game of the same store) + `GameProcessTracker` (finds a game started by its store in its install folder, follows launcher -> game relaunches). | done + tested |
| `sessions/` | `SessionService`: records each session, total playtime, last session. | done + tested |
| `saves/` | `SaveService`: copy, restore with mandatory safety copy, keep 5/10/20 copies. | done + tested (Ludusavi manifest: week 6) |
| `startup/` | `LauncherStartupService`: store launchers started with Windows, turned off/on only on request, remembers what Hurbex changed. | done + tested (screen: week 7) |
| `metadata/` | `MetadataService`: game info/cover through the Supabase function, local cache. | skeleton (week 5) |
| `social/` | `SocialService` (option `HURBEX_WITH_SOCIAL`): Discord login, friends… | skeleton (v1.1) |

### `src/platforms/` — one store per folder — updated 2026-11-19
All detect only INSTALLED games and are tested with fixtures; none verified on a real PC yet.
| Folder | Detection | Launch (fallback "open the launcher") |
|---|---|---|
| `common/` | `UninstallRegistry` (Apps & features list) | `ExecutablePlatform`: starts an .exe, closes the launcher politely |
| `steam/` | `libraryfolders.vdf` + `appmanifest_*.acf`; update badge from StateFlags and bytes left | `steam://rungameid/…` (game page) |
| `epic/` | `*.item` manifests (ProgramData) | `com.epicgames.launcher://…?action=launch&silent=true` (`?action=show`) |
| `gog/` | registry `GOG.com\Games\<id>` (DLC skipped) | game .exe with launchParam (`goggalaxy://openGameView/<id>`) |
| `ubisoft/` | registry `Ubisoft\Launcher\Installs\<id>` | `uplay://launch/<id>/0` (`uplay://`) |
| `ea/` | Apps & features (Electronic Arts) + `__Installer\installerdata.xml` | game .exe (`origin2://library/open`) |
| `battlenet/` | Apps & features (Blizzard) + `--uid=` -> product code | `Battle.net.exe --exec="launch <code>"` (`battlenet://<code>`) |
| `riot/` | `ProgramData\Riot Games` json + yaml | `RiotClientServices.exe --launch-product=… --launch-patchline=live` (client alone) |
| `hoyoplay/` | registry `HKCU\Software\Cognosphere\HYP\1_0` (to confirm) | game .exe (HoYoPlay `launcher.exe`) |
| `rockstar/` | registry `Rockstar Games\<title>\InstallFolder` | `Play*.exe` or biggest .exe (Rockstar `Launcher.exe`) |
| `xbox/` | `.GamingRoot` + `MicrosoftGame.config` + installed packages | `shell:AppsFolder\<AUMID>` (`xbox://`) |
| `local/` | sub-folders of the folders of setting `local.folders`, biggest .exe | the .exe |
| `demo/` | 50 fake games (`--demo`) | nothing |

### `src/adapters/` — technical access — updated 2026-11-19
| Folder | Content | State |
|---|---|---|
| `sqlite/` | `SqliteStorage`: versioned schema (`schema_version`, migrations v1 -> v2), WAL, notes and collections | done + tested |
| `windows/` | `WindowsSystem` (ISystem, process list, registry sub-keys), `AppPaths` (+ fixed drives), `SingleInstance`, `ProcessWatcher`, `FolderWatcher` (ReadDirectoryChangesW thread), `StartupEntries` (Run keys, Task Manager style), `ProcessStats` (RAM/CPU for the benchmark), `TrayIcon` | done; tray menu: week 6 |
| `http/` | `WinHttpNetwork` (INetwork) | skeleton (week 5) |
| `images/` | `WicImageDecoder` | skeleton (week 5) |
| `audio/` | `SoundPlayer` (miniaudio, preloaded sounds) | done |
| `presentmon/` | `FpsMonitor` | skeleton (week 6) |
| `discord/` | `DiscordPresence` | skeleton (week 7) |

### `src/ui/` — view-models (MVVM) — updated 2026-11-19
| File | Role |
|---|---|
| `Translator` | Loads `ui/i18n/<language>.json`. |
| `TranslatingSystemInterface` | Translates every text of the RML screens. |
| `HomeViewModel` | Data and actions of the home screen: cards, selection, keyboard, sort, search, animations setting. |
| `HomeView` | The few element operations of the home screen: ambient colour animation, grid scrolling, search focus. |
| `logic/` (`hurbex_ui_logic`, no RmlUi, tested) | `GameColor` (stable colour per game), `AnimationLevel` (full/reduced/none), `GameSleep` (sleep during a game). |

### `src/app/` — the application — updated 2026-11-19
| File | Role |
|---|---|
| `main.cpp` | Opens the window, loads fonts and translations, render-on-demand loop. Debug keys: F8 reload styles, F9 frame counter, F11 animations setting. `--demo`, `--bench`. |
| `Composition.h/.cpp` | Creates every module, registers the 11 stores + local + demo, local folders watcher, process tracker thread. |
| `UiDispatcher.h/.cpp` | Brings the results of other threads back to the UI thread. |
| `FrameScheduler.h/.cpp` | Decides when a frame is needed (hook on our own thread's messages). |
| `Bench.h/.cpp` | Benchmark mode (`--demo --bench`), writes a CSV. |
| `WindowSleep.h/.cpp` | Minimise and free memory while a game runs, come back at the end. |
| `hurbex.manifest` | High DPI, UTF-8, never administrator rights. |

### `ui/` — la Vue
| Fichier | Rôle |
|---|---|
| `screens/home.rml` | Écran d'accueil (carrousel, grille, jeu choisi). Premier jet à rapprocher de la maquette. |
| `styles/base.rcss` | Couleurs, polices, boutons, pastilles. |
| `styles/home.rcss` | Mise en page de l'accueil, carrousel 3D. |
| `i18n/fr.json`, `i18n/en.json` | Tous les textes. |

### `assets/`
| Dossier | Contenu |
|---|---|
| `fonts/` | 7 polices fixes (Anybody 125 % ExtraBold/SemiBold, Rubik 400/500/600, Oxanium 500/700) + 3 licences OFL. |
| `icons/` | (à venir) icône Hurbex, icônes d'action. |
| `sfx/ui`, `sfx/launch`, `sfx/notify` + `LICENCES.md` | Sons d'interface ; chaque son doit être noté avec sa licence. |

### `supabase/` — base en ligne
| Fichier | Rôle |
|---|---|
| `README.md` | Rôle des deux bases, commandes. |
| `config.toml` | Connexion avec Discord (fournisseur Supabase Auth). |
| `migrations/20261025000000_init.sql` | Tables `profiles`, `friendships`, `presence`, `messages`, `invites`, `plans`, `wishlist` + RLS. |
| `functions/metadata/index.ts` | Fiche IGDB, clé gardée côté serveur. |
| `functions/deals/index.ts` | Meilleure offre légale GG.deals (v1.1). |
| `.env.example` | Noms des secrets (le vrai `.env` n'est jamais commité). |

### `third_party/`
| Fichier | Rôle |
|---|---|
| `rmlui_backends/` | Backend officiel RmlUi 6.3 Win32 + DX11 (7 fichiers, MIT) + sa compilation. Ne pas modifier. |
| `README.md` | Origine et licence du code copié. |

### `tests/` — updated 2026-11-19
77 test cases (`ctest --preset debug`), all green, also under `debug-asan`.
| Files | What is checked |
|---|---|
| `test_event_bus`, `test_platform_registry` | events, registry of the stores |
| `test_vdf`, `test_steam`, `test_epic`, `test_gog`, `test_ubisoft`, `test_ea`, `test_battlenet`, `test_riot`, `test_hoyoplay`, `test_rockstar`, `test_xbox`, `test_local`, `test_demo` | detection and launch of each store with fixtures |
| `test_launch_fallback` | automatic "open the launcher" fallback, every store's fallback command |
| `test_library`, `test_library_query` | merge, favourites, hidden, layout, sorts, letter jump, search |
| `test_launch_sessions`, `test_process_tracker` | playtime, launcher closed only if Hurbex opened it, process tracking |
| `test_saves` | restore with safety copy |
| `test_sqlite`, `test_sqlite_schema` | round-trips, migrations from an empty and from a v1 database |
| `test_game_color` | game colours, animations setting, sleep policy |
| `test_startup`, `test_startup_windows` | launchers at Windows start-up (fake list; real list read only) |
| `test_folder_watcher` | real folder watcher on a temporary folder |
| `fakes/` | fake system, fake database, fake store, fake start-up list, temporary folder |

### Autres dossiers
| Dossier | Contenu |
|---|---|
| `docs/` | cahier des charges, plan de travail, stack, plan de projet, décisions, ce récapitulatif |
| `design/` | `captures/` (16 PNG), `ecrans/` (16 sources), `canvas.json`, README |
| `bench/` | banc de mesure des budgets (semaine 2) |
| `scripts/setup.ps1` | installe Git, CMake, Ninja, VS Code, Build Tools, extensions, vcpkg |
| `scripts/install-config.ps1` | copie `config/vscode` → `.vscode` et `config/github` → `.github` |
| `config/vscode/` | réglages VS Code, extensions conseillées, tâches (compiler, tester), lancement avec débogueur |
| `config/github/workflows/build.yml` | compile + tests + AddressSanitizer + clang-tidy sur Windows à chaque envoi |

---

## 6. Premiers pas (semaine 1)
1. `powershell -ExecutionPolicy Bypass -File scripts\setup.ps1` puis `powershell -ExecutionPolicy Bypass -File scripts\install-config.ps1` (met en place `.vscode` et `.github`)
2. Rouvrir le terminal, ouvrir « Developer PowerShell for VS 2026 », aller dans `hurbex`, taper `code .`
3. `cmake --preset debug` (1re fois : 10 à 30 min, vcpkg compile les bibliothèques)
4. `cmake --build --preset debug` puis `ctest --preset debug`
5. Lancer `build\debug\src\app\hurbex.exe` : la fenêtre doit s'ouvrir en moins d'1 s
6. `git init`, premier commit, créer le dépôt GitHub public, ajouter une ligne dans `JOURNAL.md`

Si la première compilation MSVC signale une erreur, c'est normal : le code n'a encore jamais
été compilé par MSVC. Donne l'erreur complète à Claude Code avec `AGENTS.md` ouvert.

---

## 7. Feuille de route après la v1.1 (décidée, pas encore codée)

| Fonction | En bref | Où ce sera dans le code |
|---|---|---|
| Émulateurs | Les jeux d'émulateur (Dolphin, RetroArch, PCSX2, DuckStation, PPSSPP…) apparaissent dans la bibliothèque ; Jouer lance l'émulateur avec le jeu. Aucune ROM, BIOS ou firmware fourni ni cherché par Hurbex. | `src/platforms/emulators` + un profil par émulateur dans `assets/emulators/*.json` |
| Sauvegardes cloud | Pour les jeux sans cloud de plateforme : envoi des sauvegardes compressées vers Supabase Storage après chaque partie, restauration avec copie de sécurité, option facultative avec compte. | `src/services/saves` + un adaptateur de stockage en ligne + `supabase/` |
| Aussi prévu | Manette et mode TV, export/import, captures F12, images complètes, dons | — |

Exigences détaillées : `cahier-des-charges.md` §6.13 (F-EM-01 à 09, F-SC-01 à 05). Règles pour l'IA : section « Roadmap » d'`AGENTS.md`.

## 8. Liens
- Maquette (canvas) : https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi
- Cahier des charges : https://claude.ai/artifact/9zqfCTE2xfigQsefTf5sDQ
- Plan de travail : https://claude.ai/artifact/GHAs57bfrBNAPF2xvyUgnD
- Stack technique : https://claude.ai/artifact/NpqvqJ26m8S2Pzy3YCrQJE
- Plan de projet : https://claude.ai/artifact/BH7HNVc4fCfwoeYcgjtsJu
- Apprendre le C++ : https://www.learncpp.com
- RmlUi (RML, RCSS, liaison de données) : https://mikke89.github.io/RmlUiDoc/pages/data_bindings.html
- Backend RmlUi utilisé : https://github.com/mikke89/RmlUi/tree/6.3/Backends
- vcpkg en mode manifeste : https://learn.microsoft.com/vcpkg/concepts/manifest-mode
- CMake Presets : https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html
- Catch2 : https://github.com/catchorg/Catch2/blob/devel/docs/tutorial.md
- Supabase Auth avec Discord : https://supabase.com/docs/guides/auth/social-login/auth-discord
- Discord OAuth2 (scopes) : https://docs.discord.com/developers/topics/oauth2
- Supabase RLS : https://supabase.com/docs/guides/database/postgres/row-level-security
- Supabase Edge Functions : https://supabase.com/docs/guides/functions
- AGENTS.md (format) : https://agents.md
- CLAUDE.md (mémoire de Claude Code) : https://docs.claude.com/en/docs/claude-code/memory
