# Website screenshots — plan (not started)

Status: **approach approved by the owner: showcase mode** (2026-11-27). Nothing below is built yet;
next decision: the sample library (§3).
Today the site mockup shows the screens of the app **mockup** (`design/captures/*.png`, tagged
`MAQUETTE`). The real site needs screenshots of the **real app** showing **real games** with
their real covers, names, descriptions and genres: the final product.

## 1. Problem
- `hurbex.exe --demo` shows 50 invented games (`Lumen Drift`, `Vortel Frontier`…) with no cover:
  good for testing, useless for selling.
- The owner's own library shows real games, but also private things: folder names and paths
  (Properties tab), personal play history, games the owner may not want on a public site.
- Some screens need data a fresh PC does not have: a year of sessions (Stats, Profile
  badges), a running game (Session), friends online (Friends).

## 2. Chosen approach: a "showcase" mode
`hurbex.exe --showcase` = the real app with a curated sample library, used only to take
screenshots. Same idea as `--demo`, but with real games.

| Piece | What it does | Where |
|---|---|---|
| Showcase platform | ~40 well-known games, each declared under its **real** store and id (Steam app id, Epic, Riot, HoYoPlay…), so the normal metadata path brings real covers, names, French/English descriptions and genres. No executable: Play shows the session screen without starting anything. | `src/platforms/showcase` (one `IPlatform`, registered only with `--showcase`) |
| Own database | `showcase.db`, never mixed with `hurbex.db` or `demo.db`. | `src/app/Composition.cpp` |
| Sample history | A year of believable sessions (reuse `DemoPlatform::demoSessions`) so Stats, the calendar, the top games and the badges are full. | same as demo |
| Fixed window | Opens at exactly 1920 × 1080, interface size Normal, animations on. | `src/app` |
| Capture key | One key (e.g. F10, showcase only) saves the window to `screens/<screen>-<lang>.png` without the cursor. | `src/adapters/windows` (WIC already used for images) |

Rules it must keep (AGENTS.md):
- No launcher, no game, nothing installed or injected. Covers and texts come through the
  existing `metadata` function, so no key in the repo and no scraping.
- Visible on screenshots = sample data. The site says so once, discreetly (stats page footnote).
- Friends: the Friends screen does not exist yet. Its screenshot waits for the screen; until
  then the site keeps the drawn friends panel.

Alternative (no code): the owner installs free games (Fortnite, Valorant, League of Legends,
Genshin Impact, Marvel Rivals, Counter-Strike 2, Apex Legends, Warframe, Rocket League…) and
captures his own library after a few weeks of play. Cheaper to build, but slow, heavy
(hundreds of GB) and exposes private paths and history. **Not recommended.**

## 3. Sample library (draft, to be chosen by the owner)
A mix of stores so every platform tag is true, and of genres so the covers are colourful:
- Steam: Counter-Strike 2 (730), Elden Ring (1245620), Cyberpunk 2077 (1091500),
  Baldur's Gate 3 (1086940), Hades II (1145350), Hollow Knight: Silksong (1030300),
  Balatro (2379780), Stardew Valley (413150), Marvel Rivals (2767030), Helldivers 2 (553850),
  Black Myth: Wukong (2358720), Red Dead Redemption 2 (1174180), Forza Horizon 5 (1551360),
  Monster Hunter Wilds (2246340), Clair Obscur: Expedition 33 (1903340).
- Epic: Fortnite. Riot: Valorant, League of Legends. HoYoPlay: Genshin Impact, Honkai: Star Rail,
  Zenless Zone Zero. Battle.net: Overwatch 2, Diablo IV. EA app: EA Sports FC. Ubisoft
  Connect: Assassin's Creed Valhalla. Xbox: Minecraft. Rockstar: GTA V. GOG: The Witcher 3.
- Local folder: two or three itch.io / DRM-free indie games, to show "Tes dossiers".

## 4. Shot list
One file per screen and language (`fr`, `en`), PNG, 1920 × 1080, saved by the capture key, then
exported to WebP for the site (`website/public/screens/`).

| File | Screen and state | Used on the site |
|---|---|---|
| `home` | Library, 3D carousel centred on a colourful cover, summary and ▶ Jouer visible | Home hero, Download hero, News "À la une", release article |
| `session` | A game "running": session screen with time and FPS | Home "Un clic. Le jeu démarre." |
| `game` | Game page of a well-known game: cover, description, sessions, genres | Features: "Une bibliothèque qui claque" |
| `palette` | Ctrl K open, three letters typed, results shown | Features: "Trouve tout, tout de suite" |
| `stats` | Statistics, full year, top games with real covers | Features, Stats page hero |
| `profile` | Level, badges, showcase of favourite games | Features, Stats page "Profil" |
| `settings` | Appearance (interface size; later themes) | News about interface size and themes |
| `platforms` | Detected stores with game counts | Optional: Download page |
| `friends` | Friends online, an invitation (when the screen exists) | Home "Joue avec tes potes" |

## 5. Steps, later (one visible step per session)
1. Owner picks the sample library (§3) and approves the showcase approach.
2. Showcase platform + `showcase.db` + sample sessions; tests.
3. Fixed 1920 × 1080 window and the capture key.
4. Capture every screen in French and English; owner checks each picture.
5. Replace the mockup pictures in the site; remove the `MAQUETTE` tags.

## 6. Open questions for the owner
- The sample library: which games, how many?
- Hero screenshot: which game in the centre of the carousel?
- Is the showcase mode shipped in the installer (hidden flag) or only in debug builds?
  Proposal: debug builds only.
