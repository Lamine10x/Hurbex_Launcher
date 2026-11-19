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

## Questions for Bonfils

1. `git config user.name` is empty on this PC (only `user.email` and `user.username` are set),
   so commits show the author name "unknown", like the previous ones. The rule says not to change
   the identity, so I left it. Run `git config --global user.name "Your Name"` if you want your name.

## To check on screen

(filled in at the end)

## Report

(filled in at the end)
