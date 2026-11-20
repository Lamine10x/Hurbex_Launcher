# Autonomous session — 2026-11-19

Working log of an autonomous session (no human available). If the session stops,
restart from the first unchecked box. Rules: one task at a time, build + tests green,
one commit per task, push to main.

Environment notes:
- Build: Visual Studio 2022 Community (MSVC 14.43), Ninja, vcpkg in C:\dev\vcpkg.
- `gh` is not installed: CI is not checked from this session ("CI not checked").
- Free disk space on C: at start: 4.8 GB (checked before every build, limit 3 GB).

## Tasks

- [x] 0. Git and language rules in AGENTS.md
- [x] A1. Per-game colour (stable colour from id, card gradient, ambient background, 600 ms)
- [x] A2. Keyboard: ←/→, Enter, V, Home/End, letter jump; double-click still works
- [x] A3. Grid sorting (A→Z, My layout, playtime, last played) + letter jump, in a tested service
- [x] A4. Search "/" (case- and accent-insensitive), Esc closes, logic in the service
- [x] A5. Glass effect (diagonal sheen, light edge) + single "animations" setting (Full / Reduced / None)
- [x] A6. Render on demand: no frame when nothing moves; frame counter on F9 (debug)
- [x] A7. Benchmark `--bench` (with `--demo`), bench/run.ps1, bench/README.md, run it
- [x] A8. Update the "Benchmark" command in AGENTS.md
- [x] B1. Versioned SQLite schema (schema_version + migrations)
- [x] B2. GOG detection (registry) + direct launch
- [x] B3. Local folders setting + folder watcher (ReadDirectoryChangesW)
- [x] B4. Tracking of games launched by a platform (processId == 0)
- [x] B5. Sleep during a game (minimised window, resources released)
- [x] C1. Detection: Ubisoft, EA, Battle.net, Riot, HoYoPlay, Rockstar, then Xbox
- [x] C2. Direct launch per platform, fallback "open the launcher"
- [x] C3. "UPDATE" badge (Steam StateFlags and others)
- [x] C4. Launchers at Windows startup (read / remove / restore on request) + clean close after the game
- [x] D1. CI: re-enable debug-asan, update actions/checkout
- [ ] D2. Simple clang-tidy fixes — SKIPPED: free disk space fell to 2.98 GB (< 3 GB) with build/debug-asan already deleted (rule 6: no more compiling)
- [x] D3. Update docs/RECAP.md

## Session 2 — complete v1 front end (asked on 2026-11-19 evening, autonomous)

Screens of design/ that are app screens in v1. Animations and Identite are reference boards,
Systeme is the Windows taskbar/notifications (not an RmlUi screen), Amis and Wishlist are v1.1
(optional social module, hidden without it, AGENTS.md).

- [x] F1. Frame: shared header document + navigation between screens
  header.rml (data model "nav", NavViewModel) is its own document with z-index 10 (RmlUi pulls a
  focused document to the front unless its z-index is set). ScreenHost (View) shows one screen
  document, hides the others, gives it the keyboard focus. Screen names in ui/logic (tested).
  The home name filter moved from the header to the filters row (still "/" and Esc).
- [x] F2. Game page (Fiche): overview, sessions, properties, saves
  game.rml + GameViewModel (data model "game"). Opened by "Game page" on the home hero or a click
  on the already selected card; Esc/Back returns. Overview: "where I was" note (saved on change),
  collections chips (toggle membership), folder + size computed on the BackgroundQueue worker,
  open folder. Sessions table. Properties: arguments, saves folder, administrator, hide -> stored
  by GameSettings (library service, tested) and used by Play on home AND on the page. Saves: copy
  now / restore (SaveService on the worker; safety copy before restore). Format helpers tested.
  Not done: description, screenshots, "Invite" (metadata week 5 / social v1.1).
- [x] F3. Command palette (Ctrl K): games and actions
  palette.rml (z-index 20, modal, dark backdrop) + PaletteViewModel; results by `paletteResults`
  (ui/logic, tested): up to 6 games (most recently played first) then actions (resume last game,
  statistics, profile, settings, platforms), case/accent-insensitive. Up/Down, Tab (other group),
  Enter, Esc, click. Ctrl K from any screen; header "Search" button. "/" stays the home name filter
  (task A4). Friends group of the mockup: v1.1.
- [x] F4. Session: launch overlay and end-of-session recap
  session.rml (z-index 15) + SessionViewModel: "launching" (name, bar, note; Space/Esc/click
  skips) shown 2.5 s / 0.8 s / 0 s depending on the animations setting, THEN Hurbex sleeps;
  "playing" when the player reopens Hurbex during the game; "recap" at the end (this session, total,
  sessions, FPS if known, note for next time). Glow = plain colour + vignette image (no full-screen
  gradient). Debug key F7 ends the running games (demo games never end). Not in benchmark mode.
- [x] F5. Statistics
  computeStats (sessions service, pure, tested): playtime, sessions, days played, favourite weekday,
  current streak, longest session, calendar levels 0-4, top 5 games, per week / month / year, in
  local time. IStorage::allSessions. StatsViewModel + stats.rml (calendar as week columns, month
  labels, bars). Refreshed each time the screen is shown. Demo mode seeds demo.db once with a
  deterministic year of fake sessions (DemoPlatform::demoSessions, tested).
- [x] F6. Profile: level, XP, badges
  computeProgress (sessions service, tested): XP (+10/h, +30 per streak day, badge XP), levels
  (150 x L + 200), 8 badges with progress. ProfileViewModel + profile.rml: editable local name
  (initials in the header), title, XP bar, figures, showcase (top 3), recent activity, badges with
  detail. The recap shows the XP won. Linked accounts / coop status: v1.1.
- [x] S1. UI sound effects: 13 sounds from Kenney "Interface Sounds" (CC0, via OpenGameArt; kenney.nl
  refuses scripts), listed in assets/sfx/LICENCES.md. miniaudio now decodes .ogg with stb_vorbis
  (vcpkg "stb", already a dependency: no new library). Sounds on navigation, carousel steps, view
  and sort changes, palette open/close, tabs/switches, errors, launch, sleep, wake, new badge.
  Settings "ui.sounds" (on/off) and "ui.volume" (0-100); off in benchmark mode. Test: every sound
  decodes (skipped without an audio device).
- [x] S2. Icons: 28 icons from Kenney "Game Icons" (CC0, via OpenGameArt), converted to 64 px TGA
  (assets/icons, licence table in its README), classes in ui/styles/icons.rcss. Used in the header,
  the home and game page buttons, the palette actions and the profile badges.
- [x] F7. Notifications panel: NotificationService (services/notifications, tested): new games
  (grouped when found together, quiet during the very first scan), uninstalled games, updates
  needed, badges; SQLite migration v3 (table notifications). NotificationsViewModel +
  notifications.rml (right panel, filters All/Games/System, mark all as read, actions: game page,
  library, profile), unread count on the header's bell, sound on new notifications. Built after
  build/debug was deleted and rebuilt (approved by Bonfils). Invitations/friends: v1.1.
- [x] F8. Settings: settings.rml + SettingsViewModel, 5 sections. Library: installed stores (found on
  the worker thread), local games folders (add by path, remove, scan now -> App::setLocalFolders),
  welcome again, switches (saves copy, scan at start-up, online metadata). Animations (applied at
  once, replaces the F11 debug key in practice), sounds + volume slider, language (restart needed).
  Game: close launcher after the game, sleep during the game (applied live). Launchers at start-up:
  the C4 service, a launcher is turned off/on ONLY when the player clicks its switch; all-users
  entries are read only. Shortcuts list. Values parsed by settings::read* (ui/logic, tested).
  Not done: a Windows folder picker (type the path), the "Shelf" view (v1.1).
- [x] F9. Welcome (first launch, no account in v1): welcome.rml + WelcomeViewModel, 4 steps (intro,
  name -> local profile, stores found + optional games folder, animations + sounds), Enter = next.
  Shown at start-up until "welcome.done" is set (never in benchmark mode); Settings > "See the
  welcome screen again". No header on it. Discord sign-in: v1.1.
- [x] F10. Difficult cases (Etats), shown where they happen. Rules in ui/logic/Trouble (tested):
  path to check = executable, else install folder; a session under 30 s = "closed right away".
  Game page: "Executable not found" card when that file is gone (checked on the worker thread;
  Search again / Repair in the launcher / Hide the game). Recap: "The game closed right away"
  card with "Run as administrator" (saved in the game properties) and "See the game properties".
  Empty library: buttons to the platforms screen and to the games folders (Settings). One demo
  game (Brisel Drift) has a "moved" executable to show the card. Not done: "Relaunch in DirectX 11"
  (the argument differs per game: the card points to the launch arguments instead), "Game without
  cover" (no covers before the metadata step), "Offline" (no online feature in v1).
- [x] F11. Platforms: platforms.rml + PlatformsViewModel (Settings > Platforms > Manage, or the
  empty library). One card per store + local folders: detected or not (checked on the worker
  thread), installed games, main folder, "Include in my library" (setting platforms.excluded;
  LibraryService leaves those games out of the lists but keeps them, their page and sessions -
  tested), "Scan again", "How it works". Rules in ui/logic/PlatformInfo (tested). Linked accounts
  and the 4th "how it works" card come with the social module (v1.1).

Note: build/release (made by me for the benchmark, 744 MB) was deleted to get back above 3 GB.

## Task notes (plan and result per task)

- A1: pure module `hurbex_ui_logic` (src/ui/logic, GameColor: FNV-1a hash -> hue, muted HSL), card
  gradient through `data-style-decorator`, ambient = `#ambient` background-color animated by
  `HomeView` (RmlUi transitions do not run on inline styles, so `Element::Animate` is used, 600 ms).
- A2-A4: logic in `LibraryQuery` (library service): accent/case folding, 4 sorts, letter jump, name
  filter (tests/test_library_query.cpp). Screen: `HomeViewModel` + `HomeView` (focus, grid scroll).
  Keys: Left/Right, Home/End, Enter, V, letters (V excluded: it toggles the view), "/" opens the
  search, Esc closes it, Up/Down move in the results. Sort chip cycles My layout -> A-Z -> Playtime
  -> Last played. Committed as one logic commit + one screen commit (the view-model holds the three).
- A5: `.gloss` layer on each card (static 115deg gradient + light top edge, from Main.dc.html),
  light 1dp border. Setting `ui.animations` (full/reduced/none) parsed by `AnimationLevel`
  (tested), applied as body classes `anim-reduced` / `anim-none`; None removes the tilt and every
  transition, the ambient colour changes at once. No Settings screen yet: debug builds cycle it
  with F11 (F10 is a Windows system key and never reaches the app). The moving light sweep of the
  mockup was left out on purpose (it needs clipping per card; see the benchmark first).
- A6: `src/app/FrameScheduler` decides each loop turn whether to draw. A WH_GETMESSAGE hook on the
  UI thread only (never another process) flags messages for the Hurbex window; ignored: the
  backend's 10 s wake-up timer, timers, title-bar mouse moves, helper windows, and WM_MOUSEMOVE
  repeated at the same position (Windows sends those when other windows change - that was 2 frames/s
  while idle). A frame is also drawn while RmlUi has an animation scheduled and when UiDispatcher
  ran work. F9 (debug) shows "Frames drawn N". Checked: counter unchanged after 15 s idle.
- A7: `--bench` (forces demo mode) in `src/app/Bench`, memory/CPU in `adapters/windows/ProcessStats`.
  Run with bench/run.ps1 on debug AND release (release built for this: build/release, ~0.7 GB).
  Gate: NOT passed (30 fps instead of 60, 93.6 MiB instead of 90). Idle: 0 frame, 0 % CPU. GPU-bound
  (Intel UHD 600, 6 % of one core). Cause measured: full-screen radial gradient + blurred shadow.
  Proposal written in bench/README.md, not applied.
- B1: migrations list in SqliteStorage.cpp (v1 = old schema, v2 = added_ms, note date, collection
  order, indexes), table `schema_version` + PRAGMA user_version kept in sync, one transaction per
  migration (rollback on error), a database from a newer Hurbex is refused. IStorage gained notes
  and collections. Tests: empty DB, real v1 DB with data, newer DB, notes/collections.
  Your real hurbex.db will be migrated to v2 the next time you start Hurbex (not touched here).
- B2: ISystem gained `registrySubkeys` (read-only RegEnumKeyExW; FakeSystem deduces sub-keys).
  GOG reads HKLM\SOFTWARE\WOW6432Node\GOG.com\Games\<id> (gameName, path, exe), skips DLC
  (dependsOn) and missing executables; launches the exe directly with launchParam/workingDir;
  fallback `openPlatformLauncher` opens goggalaxy://openGameView/<id>. Helper core/Utf8Path.h.
  Not verified on a real PC.
- B3: setting `local.folders` (one folder per line, UTF-8) read at start-up by Composition.
  Port `IFolderWatcher` (core) + `FolderWatcher` (adapters/windows): one thread, ReadDirectoryChangesW
  on every folder + a stop event, no polling; a burst of changes gives ONE rescan after 1.5 s of
  quiet. The rescan runs on the watcher thread, the screen refresh goes through UiDispatcher.
  LibraryService::refresh is now serialised (start-up scan + watcher). Tests: setting parsing, real
  watcher on a TempDir (run 5 times, stable). Limit: a deleted watched folder stops its watch until
  the next start.
- B4: ISystem gained `runningProcesses()` (Toolhelp + QueryFullProcessImageName, least rights,
  protected processes skipped). `GameProcessTracker` (services/launch, pure + tested): finds the
  game process inside the install folder (case-insensitive, crash reporters/updaters ignored, the
  game's own exe preferred), session starts when that process started (not at the click), follows
  a launcher -> game relaunch for 15 s, ends at the real exit, gives up after 3 min (no session).
  App: polling thread every 2 s ONLY while searching, then ProcessWatcher (event-driven).
  LaunchService: setActualStart / onGameExited(end) / abandon. Not verified with a real game.
- B5: `GameSleepPolicy` (ui/logic, tested: sleep on the first game, wake after the last, two games
  at once, opened by hand). `WindowSleep` (app): minimise, Rml::ReleaseTextures +
  ReleaseFontResources, K32EmptyWorkingSet; wake = restore + bring to front. While minimised the
  loop updates RmlUi but draws nothing. Measured (release, demo game): working set 87.6 MiB ->
  4.3 MiB asleep, 5.5 MiB after 30 s, CPU 0 ms over 30 s; screen intact after restore. Not done:
  the D3D11 device/swap chain stay alive (private bytes 68.6 MiB) - releasing them needs changes
  in the RmlUi backend (third_party, "do not modify").
- C1 (one commit per platform, fixtures in tests/test_<platform>.cpp, NOT verified on a real PC):
  shared helper `UninstallRegistry` (Apps & features, 3 registry lists, read only).
  Ubisoft: registry Installs\<id>\InstallDir + "Uplay Install <id>" name; uplay://launch/<id>/0.
  EA app: Apps & features (publisher Electronic Arts) + __Installer/installerdata.xml (content id,
  exe); direct exe. Battle.net: Apps & features (Blizzard) + "--uid=" -> product code table;
  Battle.net.exe --exec="launch <code>". Riot: ProgramData\Riot Games json + yaml;
  RiotClientServices.exe --launch-product. HoYoPlay: HKCU Cognosphere\HYP_0 (keys to confirm);
  direct exe. Rockstar: registry InstallFolder, Play*.exe first; direct exe. Xbox: .GamingRoot +
  MicrosoftGame.config + installed packages list (registry) -> AUMID, shell:AppsFolder. Only
  installed games (folder / exe / registered package must exist). Each platform already has its
  "open the launcher" fallback (see C2).
- C2: every store answers `LaunchOptions.openPlatformLauncher` (Steam game page, Epic
  ?action=show, goggalaxy://, uplay://, origin2://, battlenet://, Riot client, HoYoPlay
  launcher.exe, Rockstar Launcher.exe, xbox://) - one test sweeps them all. LaunchService now
  retries automatically with the launcher when the direct launch fails (only for stores that have a
  launcher), `LaunchResult.openedLauncher` makes the home screen say so (fr + en). No login,
  anti-cheat or DRM is ever bypassed: Ubisoft, Battle.net, Riot always go through their client.
- C3: Steam appmanifest: StateFlags UpdateRequired (2) but also UpdateRunning (256), UpdatePaused
  (512), UpdateStarted (1024), and BytesToDownload > BytesDownloaded (queued update). The badge
  and the "Update" button (Steam game page) already existed on the home screen; LibraryService
  publishes MiseAJourRequise. Other stores: none writes a reliable "update needed" flag in a local
  file Hurbex may read (Epic, GOG, EA, Ubisoft, Battle.net, Riot, Rockstar, Xbox) - no badge for
  them rather than a wrong one (question for Bonfils).
- C4: port `IStartupEntries` (core), adapter `StartupEntries` (reads HKCU/HKLM Run + the
  StartupApproved state; setEnabled writes only HKCU StartupApproved like the Task Manager, never
  deletes, never HKLM). Service `hurbex_startup/LauncherStartupService`: lists only store
  launchers, disable/restore/restoreAll on request, remembers what Hurbex turned off
  (setting startup.disabled_by_hurbex) so the player's own choices are kept. Not instantiated in
  the app yet (Settings screen, week 7): no automatic call exists. Tested with a fake list; the real
  list is only READ in one test. LaunchService no longer closes a launcher while another game of
  the same store runs.
- D1: preset debug-asan without /RTC1 (CMAKE_C/CXX_FLAGS_DEBUG "/Zi /Ob0 /Od"); with HURBEX_ASAN,
  _DISABLE_VECTOR_ANNOTATION and _DISABLE_STRING_ANNOTATION (vcpkg libs have no ASan). Workflow
  (config/github, the source): matrix debug + debug-asan, actions/checkout@v5, clang-tidy on the
  debug job only, comments in English. .github's newer msvc-matcher.json was copied back into
  config/github first so install-config.ps1 does not undo it. install-config.ps1 fixed: it copied
  config\github INTO an existing .github (nested .github\github, .vscodescode); it now copies the
  content. Checked locally: debug-asan build + 77/77 tests, and the app driven 15 s under ASan
  (keys, search, play/sleep, restore, close): no report. build/debug-asan deleted afterwards.
  Note: ASAN_OPTIONS uses ":" as separator, so log_path cannot contain "C:" (use a relative path).

## Session 5 status (2026-11-20)

Done and pushed: varied sound pack (own "tink" and launch chime + Lokif CC0), home screen rebuilt
like Main.dc.html (header, summary sheet, toolbar with sort menu and Random dice, mockup 3D
carousel with reflections and arrows, grid tiles and letter index). 112 tests green, no warning.
Remaining gaps with the mockup: docs/mockup-gaps.md. build/debug was deleted and rebuilt (approved).

## Session 4 status (2026-11-20)

Done and pushed: F7 notifications, F8 settings, F9 welcome, F10 difficult cases, F11 platforms.
The whole v1 front end of the plan now exists (F1-F11). 99 tests green, build without warning.
build/debug was deleted and rebuilt (approved by Bonfils); about 3.5 GB free on C: at the end.
CI not checked (gh is not installed).

## Session 3 status (2026-11-20, stopped: disk below 3 GB)

Done and pushed: S1 CC0 sound effects (Kenney), S2 CC0 icons (Kenney). F7 written but not built
(see above). Left: F8 settings, F9 welcome, F10 difficult cases, F11 platforms.

## Session 2 status (usage limit reached on 2026-11-20)

Done and pushed: F1 frame/navigation, F2 game page, F3 command palette, F4 session screens,
F5 statistics, F6 profile (+ a fix for save copy names after midnight). 87 tests green.
Left: F7 notifications, F8 settings, F9 welcome, F10 difficult cases, F11 platforms.
Restart from F7. build/release was deleted (disk); rebuild it before running the benchmark.

## Questions for Bonfils

1. `git config user.name` is empty on this PC (only `user.email` and `user.username` are set),
   so commits show the author name "unknown", like the previous ones. The rule says not to change
   the identity, so I left it. Run `git config --global user.name "Your Name"` if you want your name.
2. ~~Decisive gate not passed~~ ANSWERED: you chose the simplification. Applied after the session:
   pre-drawn TGA vignette + shadow image. The gate now passes (58.6 fps, 68.1 MiB, 0 idle frame);
   CPU while moving is exactly on the 5 % limit.
3. URGENT — disk C: is below 3 GB again (2.98 GB). Without free space nothing can be compiled.
   Disk C: is almost full (2.98 GB free at the end, below the 3 GB rule). Can you free space (or
   allow deleting build/release, ~0.7 GB, made for the benchmark)? D2 was skipped because of it.
4. HoYoPlay registry keys (`HKCU\Software\Cognosphere\HYP\1_0\<game>` value `GameInstallPath`) and
   the EA app fallback link `origin2://library/open` and Xbox fallback `xbox://` come from public
   descriptions, not from a real PC: to confirm when someone has these launchers installed.
5. Update badge: only Steam writes a reliable "update needed" flag in local files. OK to show no
   badge for the other stores (rather than a wrong one)?
6. ~~Local games folders~~ ANSWERED by the Settings and welcome screens (type the folder path).
   Old text: there is no screen yet to choose them (week 7). Until then the setting
   `local.folders` (one folder per line) can be added with DB Browser for SQLite in
   %LOCALAPPDATA%\Hurbex\hurbex.db. OK, or do you want a temporary command-line option?
7. The "animations" setting is changed with F11 in debug builds only (F10 is a Windows system key).
   Fine until the Settings screen?
8. `.vscode\vscode` is an old nested copy made by the previous install-config.ps1 (fixed now). It is
   ignored by git; you can delete it by hand (I may not delete files outside build/).
9. Sleep during a game: memory goes to ~5 MiB, but the Direct3D device stays alive (private bytes
   ~69 MiB) because the RmlUi backend in third_party must not be modified. May I change the
   backend copy (or wrap it) in a later session to release the GPU completely?
10. Difficult cases: "Relaunch in DirectX 11" needs a different argument per game (-dx11, -d3d11,
   a launcher option…). I made the card point to the game's launch arguments instead. OK, or do you
   want a per-game list later (with the metadata)?
11. A Windows folder picker (instead of typing the path) needs the Windows file dialog (IFileDialog,
   part of Windows, no new library). May I add it to the Settings and welcome screens?

## To check on screen

Run `build\debug\src\app\hurbex.exe --demo` (build first: `cmake --build --preset debug`).
1. Colours: each card has its own gradient colour; the background glow takes the colour of the
   selected game and fades in about 0.6 s when you move. Everything else stays black and white.
2. Glass: a diagonal light reflection on every card, a thin light edge; the selected card has a
   stronger reflection.
3. Keyboard: Left/Right move (the carousel follows), Home/End = first/last game, Enter = Play
   ("Launching…"), double-click still plays, a letter (e.g. K) jumps to the first game with that
   letter (press it again: next one), V = grid/carousel; in the grid the selection stays visible.
4. Sort menu ("My layout" with a chevron): Recent first, Most played, A – Z, My layout; the
   counter "03 / 50". R or "Random": the selection runs fast, slows down and stops, the card
   glows twice and a message names the game. With A – Z in the grid, the letters on the right jump.
5. Search: press "/", type "zep" -> only the Zephine games; type "zzz" -> "No game matches"; Esc
   closes the search and all games come back with the same game selected; accents and capitals are
   ignored ("ÉLAN" = "elan").
6. F9 (debug): "Frames drawn N" bottom right. Do not touch anything for 10 s: N must not change.
   Move the mouse or a key: it increases only while something moves.
7. F11 (debug): animations Full -> Reduced (faster) -> None (no 3D tilt, cards flat, colour changes
   at once). Restart Hurbex: the choice is kept. Press F11 until Full again.
8. Press Enter on a demo game: Hurbex minimises itself (sleep). Click it in the taskbar: the screen
   comes back intact (fonts, colours, reflections).
9. Benchmark (hands off, ~45 s): `powershell -ExecutionPolicy Bypass -File bench/run.ps1 -Preset release`
   (needs `cmake --preset release` and `cmake --build --preset release` first).
10. Platforms: stores need real games (all "not verified on a real PC"). In demo: Settings >
    Platforms > Manage shows the "Demo" card (50 games) and the other stores "Not found". Turn off
    "Include in my library": the home screen becomes empty with two buttons; "See the detected
    platforms" brings you back; turn it on again.
11. Difficult cases (demo): search "Brisel", open its page: an orange "Executable not found" card.
    Press Enter to play it, then F7 at once: the recap shows "The game closed right away" with
    "Run as administrator" (then "Noted…") and "See the game properties".
12. Welcome: delete nothing; in Settings press "See the welcome screen again", go through the 4
    steps with Enter.

## Report

### Tasks
| Task | Result |
|---|---|
| 0 Git and language rules | done |
| A1 Per-game colour, ambient background | done |
| A2 Keyboard | done |
| A3 Sorting + letter jump (tested service) | done |
| A4 Search "/" (tested service) | done |
| A5 Glass effect + animations setting | done (static reflection; no moving light sweep, on purpose) |
| A6 Render on demand + F9 counter | done (0 frame while idle, checked) |
| A7 Benchmark | done and run; **gate not passed** (see below) |
| A8 Benchmark command in AGENTS.md | done |
| B1 Versioned SQLite schema | done |
| B2 GOG | done (not verified on a real PC) |
| B3 Local folders + folder watcher | done |
| B4 Tracking of games started by a store | done (not verified with a real game) |
| B5 Sleep during a game | done (RAM part; Direct3D device not released, see question 9) |
| C1 Ubisoft, EA, Battle.net, Riot, HoYoPlay, Rockstar, Xbox | done, one commit each (none verified on a real PC) |
| C2 Direct launch + "open the launcher" fallback | done |
| C3 Update badge | done for Steam only (others expose nothing reliable) |
| C4 Launchers at Windows start-up + clean close | done (service + adapter, never called automatically) |
| D1 CI debug-asan + checkout | done, checked locally (77/77 under ASan) |
| D2 clang-tidy fixes | **skipped**: disk below 3 GB, no compiling allowed any more |
| D3 RECAP.md | done (changed sections in English) |

No task failed 3 times; nothing was reverted. Tests: 27 at the start, **77** at the end, all green
(debug and debug-asan). Build: no warning (/W4 /WX).

### Benchmark (reference PC: Intel UHD Graphics 600, 60 Hz) — release build
| Measure | Value | Budget | Verdict |
|---|---|---|---|
| First frame | 755 ms | < 1 s | pass |
| Frames per second while moving | 29.7 | 60 | **fail** |
| Dropped frames (20 s) | 567 | — | one frame out of two |
| CPU while moving | 6 % of one core | ≤ 5 % | fail (just over) |
| Frames while idle | 0 | 0 | pass |
| CPU while idle | 0.000 % | 0 % | pass |
| Working set while idle | 93.6 MiB | ≤ 90 MiB | **fail** |
| Private bytes while idle | 74.6 MiB | ≤ 90 MiB | pass |
| Working set asleep during a game | 4.3–5.5 MiB, 0 ms CPU over 30 s | ≤ 25 MiB | pass |

Verdict of the decisive gate: **not passed** at the end of the session; **passed after the
simplification you approved** (58.6 fps, 68.1 MiB idle, 0 idle frame, 0 % idle CPU, first frame
555 ms; CPU while moving 5.0 % of one core, on the limit). Before: The graphics chip is the limit. Measured causes: the
full-screen radial gradient of the ambient background and the blurred shadow of the selected card
(either one removed: ~59 fps; both removed: 58 fps and 66 MiB). Proposal (not applied) in
bench/README.md; plan B (opaque cards) measured at 59.4 fps, 0 dropped frame.

### CI after the last push
CI not checked: `gh` is not installed, and the repository is not readable through the public
GitHub API from here. Please open the Actions tab: two jobs now (debug, debug-asan).

### Other notes
- Disk: 4.9 GB free at the start, 2.98 GB at the end (build/release ~0.7 GB was made for the
  benchmark; build/debug-asan was built for the ASan check and deleted).
- Your real `%LOCALAPPDATA%\Hurbex\hurbex.db` was never opened. It will be migrated to schema v2
  automatically the next time you start Hurbex (all data kept; tested from a v1 database).
- Only `demo.db` was used (its "animations" setting was reset to Full).

### Commits of the session (git log --oneline)
```
d2c6943 docs: update the recap after the autonomous session
82d3632 ci: run the tests with AddressSanitizer too
8676c4d feat: manage store launchers at Windows startup on request
66db307 feat: show the update badge for queued and paused Steam updates
7eba29d feat: open the store launcher when a direct launch fails
fe1f317 feat: detect and launch Xbox and Microsoft Store games
ab42be3 feat: detect and launch Rockstar games
0f6311c feat: detect and launch HoYoPlay games
2c477b5 feat: detect and launch Riot Client games
79b655e feat: detect and launch Battle.net games
b088a54 feat: detect and launch EA app games
d96fa20 feat: detect and launch Ubisoft Connect games
8f39125 feat: sleep while a game runs and come back at the end
634a871 feat: track games started by their platform
76d469d feat: watch local game folders and rescan on change
5ec5394 feat: detect and launch GOG games
8c7d62f feat: add versioned SQLite schema with notes and collections
a921b49 docs: add benchmark command to AGENTS.md
9b90bde feat: add benchmark mode and first results
216a8b5 feat: render frames on demand only
3615f25 feat: add glass effect and animations setting
4d6892c feat: add keyboard, sorting and search to the home screen
32a1504 feat: add library sorting, letter jump and search queries
e2b3fd7 feat: add per-game colour and ambient background
11f818d docs: add git and language rules
(+ this report: docs: add autonomous session report)
```
