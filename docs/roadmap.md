**English** · [Français](roadmap.fr.md)

# Roadmap

What comes when. Dates are targets, not promises. The requirements of v1 and v1.1 are in
[product.md](product.md); the reasons behind the order are in [decisions.md](decisions.md).
What changed in each released version: [CHANGELOG.md](../CHANGELOG.md).

## v1.0 — everything that works without a server (target: 20 December 2026)

In development. The library of installed games from 10 stores and local folders, direct launch,
launchers closed automatically, update badge, game page and properties, sessions and recap, FPS
and HUD, save copies, search, collections, statistics, local profile with badges and share card,
data export, tray icon and notifications, Discord status, settings (including the interface size),
English and French, game descriptions translated automatically between English and French
(MyMemory, kept for everyone and on the PC), sounds, Windows installer, Hurbex updates.

Before the release: a beta on several PCs, the budgets checked on 3 modest PCs, the acceptance
scenarios of [product.md](product.md#8-acceptance-v1).

## v1.1 — online (about end of January 2027)

Login with Discord or with an e-mail and a password, online profile, friends (Discord and Steam friends included), chat, invitations,
planned games, linked store accounts, wishlist with the best legal deal, Shelf view, public profile
link. Everything local keeps working if the server is down. A privacy policy is published first.

## After v1.1, in this order

### 1. Join a friend in game (v1.2)

Knowing which games are played together (Steam categories, IGDB game modes), and "Join" at the
level each game and store allow: join the session itself through Steam's official links when the
friend's session is joinable, otherwise launch the game and finish from its own friends list;
nothing for solo games. Details: [product.md](product.md#681-what-join-means) (F-AM-06 to 08).

### 1 bis. Emulators (v1.2)

Games played through an emulator (Dolphin, RetroArch, PCSX2, DuckStation, PPSSPP…) appear in the
library like any other game.

| ID | Requirement |
|---|---|
| F-EM-01 | Emulated games appear in the library like the others (cover, page, playtime, collections) |
| F-EM-02 | The player chooses each emulator's executable and the games folders per system |
| F-EM-03 | Games detected by file extension (.iso, .chd, .rvz, .nds, .gba, .m3u for multi-disc…), folders watched |
| F-EM-04 | Play launches the emulator with the game in one step (for example `Dolphin.exe -b -e "{rom}"`, `retroarch.exe -L <core>.dll "{rom}"`), full screen when asked; playtime follows the emulator's process |
| F-EM-05 | Each emulator is a data profile (`assets/emulators/<name>.json`: executable, command template, systems, extensions, save folders): adding an emulator = adding a profile, no new code |
| F-EM-06 | Per game: another emulator or RetroArch core, extra arguments |
| F-EM-07 | System label on the cover ("GameCube · Dolphin") and game information for the right system |
| F-EM-08 | Emulator saves (memory cards, save states) copied like the other games' saves |
| F-EM-09 | Hurbex never provides, downloads, searches for or links to ROMs, BIOS or firmware — always |

In the code: one new platform, `src/platforms/emulators` (one `IPlatform`).

### 2. More interface languages

New files `ui/i18n/<language>.json`; contributions welcome once v1.2 is out.

### Also planned (no date yet)

**Cloud saves**, only for games without a store cloud (local folder, emulators, stores without
sync), never for games already synced by their launcher:

| ID | Requirement |
|---|---|
| F-SC-01 | Optional, off by default, needs an account |
| F-SC-02 | Sent after the local end-of-session copy, only when the save changed (hash); files compressed |
| F-SC-03 | Never for a game already synced by its launcher (Steam Cloud…) |
| F-SC-04 | Restore with a safety copy first; on a conflict between two PCs, the player chooses |
| F-SC-05 | The last 2 or 3 versions kept per game, quota per player shown |

Storage: Supabase Storage (a private folder per player, access rules), the database keeping only
the index (game, date, size, hash); behind a port, so it can move to Cloudflare R2 or Backblaze B2.

**Stronger e-mail login**: two-factor authentication, a check against leaked passwords.

**Customisation** (maybe v1.2, to be decided): themes chosen by the player, a more personal
profile.

**Others**: gamepad and TV mode, library import, F12 screenshots, full artwork (banner, logo),
donations.
