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
- WinHTTP + yyjson, WIC, miniaudio, PresentMon, WinSparkle
- Metadata from APIs only (IGDB, SteamGridDB, GG.deals, Ludusavi manifest) — no scraping
- No new library without telling me why, its license and its size

## Budgets (exceeding one = task not done)
- Window open and idle: <= 90 MB, 0 % CPU, no frame drawn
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

## How we work
- One visible step per session; propose a short plan before coding
- Build, run the tests, then tell me what to check on screen
- Explain every new file as if to a beginner (I am learning C++) — answer me in French
- One commit per working step; one line in JOURNAL.md at the end

## Commands (from "Developer PowerShell for VS 2026")
- Install tools (once): powershell -ExecutionPolicy Bypass -File scripts/setup.ps1, then scripts/install-config.ps1 (.vscode, .github)
- Build: cmake --preset debug && cmake --build --preset debug
- Run: build/debug/src/app/hurbex.exe
- Tests: ctest --preset debug
- Optimized build: cmake --preset release && cmake --build --preset release
- Supabase (v1.1): supabase start / supabase db push / supabase functions deploy metadata
- Benchmark: (to be completed in week 2, see bench/README.md)
