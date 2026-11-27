# Hurbex — project rules

## What Hurbex is
A game launcher for Windows 10/11 64-bit, free and open source (MIT).
It shows ONLY installed games, launches them without showing their store launcher,
and keeps other launchers closed when they are not needed.
Reference mockup: https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi (local copy in design/)
Specification (French): docs/cahier-des-charges.md · Work plan: docs/plan-de-travail.md · Full recap: docs/RECAP.md

## Stack (do not change without asking)
- C++20, MSVC (Build Tools), CMake + Ninja, vcpkg in manifest mode (vcpkg.json)
- UI: RmlUi with the official Win32_DX11 backend (copied in third_party/rmlui_backends); screens are RML/RCSS in ui/
- Data: TWO databases
  - SQLite (WAL) on the player's PC: library, playtime, sessions, saves, settings, cache (src/adapters/sqlite)
  - Supabase (free tier, EU region) online, v1.1 only: accounts, profiles, friends, presence, chat, invites, wishlist (supabase/)
- Login: with the player's DISCORD account only (OAuth2 through Supabase Auth's Discord provider, opened in the system browser). Scopes: identify, guilds; relationships.read (friends list) only if Discord grants Social SDK access — otherwise suggest friends from shared Discord servers. No email codes, no passwords in Hurbex
- WinHTTP + yyjson, WIC, miniaudio, PresentMon, WinSparkle
- Metadata from APIs only (Steam store API, IGDB, SteamGridDB, GG.deals, Ludusavi manifest) — no scraping
- No new library without telling me why, its license and its size

## Budgets (exceeding one = task not done)
- Window open and idle: <= 140 MB (90 MB aimed + 50 MB margin, owner decision 2026-11-24), 0 % CPU, no frame drawn
- Minimized or sleeping during a game: <= 25 MB, GPU released
- 60 fps during animations on the reference PC
- First frame in under 1 s

## Architecture (see specification, section 9.1)
- Layers: src/core (domain, ports, event bus) <- src/services <- src/ui; src/platforms and src/adapters implement the core ports; src/app wires everything
- core includes nothing from Windows, RmlUi, SQLite or Supabase; every module is its own CMake target (cmake/HurbexModule.cmake)
- Each module exposes its headers in `<module>/include/hurbex/...`: a module only sees the headers of the modules it depends on
- One platform = one folder src/platforms/<name> implementing IPlatform; it is registered in src/app/Composition.cpp
- Modules talk through events (core/Events.h, core/EventBus.h), not direct calls
- Screens use MVVM: View (ui/screens/*.rml + ui/styles/*.rcss), one view-model per screen in src/ui (data + actions, no business logic), Model = services
- The social module is optional (CMake option HURBEX_WITH_SOCIAL): without it Hurbex builds and works offline

## Where things go
| I want to add…                                  | Folder                                  |
|-------------------------------------------------|-----------------------------------------|
| a domain type, an event, a port                 | src/core                                |
| business logic (library, sessions, saves…)      | src/services/<feature>                  |
| detect / launch games of a store                | src/platforms/<platform>                |
| an emulator (later)                             | assets/emulators/<name>.json (profile)  |
| talk to Windows, SQLite, network, audio         | src/adapters/<tech>                     |
| an online table, policy or server function      | supabase/migrations, supabase/functions |
| a screen                                        | ui/screens + ui/styles + src/ui         |
| a displayed text                                | ui/i18n/fr.json and en.json             |
| a sound                                         | assets/sfx/<ui/launch/notify> + LICENCES.md |
| a test                                          | tests/                                  |

## Code rules
- No raw new/delete: std::unique_ptr, std::vector, standard containers
- /W4 /WX, AddressSanitizer in Debug (preset debug-asan), clang-tidy in CI
- The UI never waits for disk or network (dedicated threads; UiDispatcher brings results back)
- No hard-coded text: everything goes through translation files (fr, en)
- No secret key in the repo; secrets live server-side (Supabase Edge Functions secrets). Only the public "anon" key may ship in the app
- Every Supabase table has Row Level Security enabled
- Never inject into a game, never bypass anti-cheat, login or protection
- Never ask for a platform password; never link to or search piracy sites; no scraping
- A game save is never overwritten without a safety copy
- commits in english, format type: summary

## How we work
- One visible step per session; propose a short plan before coding
- Build, run the tests, then tell me what to check on screen
- Explain every new file as if to a beginner (I am learning C++) — answer me in French
- One commit per working step; one line in JOURNAL.md at the end
- Commits use the owner's git identity, no AI co-author or AI mention; push to main after each green task; repository docs are written in English.

## Roadmap after v1.1 (planned, NOT to build yet — keep the architecture ready for it)
Order decided by the owner (2026-11-27): emulators in v1.2; automatic translation of game descriptions (fr <-> en, through a Supabase function, cached locally) after the Discord login; more UI languages after that.
Details: docs/cahier-des-charges.md §6.13 and docs/decisions.md.

### Emulators (v1.2)
- Games playable through an emulator (Dolphin, RetroArch, PCSX2, DuckStation, PPSSPP…) appear in the library like any other game.
- Clicking Play launches the emulator with the game file in one step (e.g. `Dolphin.exe -b -e "{rom}"`, `retroarch.exe -L <core>.dll "{rom}"`); Hurbex tracks the emulator process for playtime and sessions.
- Lives in src/platforms/emulators (one IPlatform). Each emulator is a data profile (assets/emulators/<name>.json: exe, command template, systems, file extensions, save folders), so adding an emulator = adding a profile, no new code.
- The player chooses the emulator executable and the game folders per system; detection scans files by extension (.iso, .chd, .rvz, .nds, .gba, .m3u for multi-disc…).
- Hurbex NEVER downloads, provides, links to or searches for ROMs, BIOS or firmware: only the player's own files.

### Cloud saves (only for games without platform cloud)
- For local-folder games, emulators and stores without their own cloud. Never for games already synced by their launcher (Steam Cloud…): conflict risk.
- Files go to Supabase Storage (zipped, private folder per player, RLS); the database only keeps the index (game, date, size, hash).
- Upload after the local end-of-session copy, only when the hash changed; keep the last 2–3 versions; per-player quota (free tier ≈ 1 GB per project, ≈ 50 MB per file — re-check).
- Restore uses the same path as local restore (safety copy first); conflict between two PCs → ask the player. Opt-in, requires an account.
- Built on top of SaveService (src/services/saves); storage behind a port so it can move to Cloudflare R2 / Backblaze B2 later.

## Commands (from "Developer PowerShell for VS 2026")
- Install tools (once): powershell -ExecutionPolicy Bypass -File scripts/setup.ps1, then scripts/install-config.ps1 (.vscode, .github)
- Build: cmake --preset debug && cmake --build --preset debug
- Run: build/debug/src/app/hurbex.exe
- Tests: ctest --preset debug
- Optimized build: cmake --preset release && cmake --build --preset release
- Supabase (v1.1): supabase start / supabase db push / supabase functions deploy metadata
- Installer: powershell -ExecutionPolicy Bypass -File scripts/make_installer.ps1 (needs Inno Setup 6.3+; writes build/installer/Hurbex-<version>-setup.exe; script: installer/hurbex.iss)
- Benchmark: cmake --build --preset release, then powershell -ExecutionPolicy Bypass -File bench/run.ps1 -Preset release (about 45 s, hands off; writes bench/results/<date>_<time>.csv, see bench/README.md)
- Demo screen checks: build/debug/src/app/hurbex.exe --demo (debug keys: F8 reload styles, F9 frame counter, F11 cycle the animations setting)
