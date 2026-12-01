**English** · [Français](CHANGELOG.fr.md)

# Changelog

What changes in each version of Hurbex, for players. Format inspired by
[Keep a Changelog](https://keepachangelog.com); versions follow [Semantic Versioning](https://semver.org).

## 1.0.0 — 2026-12-05

### Added
- **Intro video** when Hurbex starts, before the logo: skipped by any key, click or controller
  button; "Intro video" in Settings turns it off; its sound follows Interface sounds.
- Home **Row view** (third view, V or the toolbar): large covers on one line, the one you stop on
  growing; the chosen game's banner fills its zone at the top right with a cross-fade and fades
  into your own wallpaper, which stays in sight; its name, Play and Favorite below, and its hub
  on the other side: your captures (Steam, Xbox Game Bar, read on the PC), the game's Steam news,
  "Where I was", last game (when, how long, FPS), playtime and save copies. The carousel and the grid are unchanged.
- Everything works with a controller, without the mouse: the D-pad moves the selection of the
  carousel, the row and the grid and A plays; each screen starts on its own content; text boxes
  and sliders are left with Up/Down and A confirms them; open menus, the notifications panel
  and the session recap keep the controller inside. The chosen control and the selected game
  have a rounded glass edge instead of a white frame.
- Session recap: the game's banner over the whole background and its cover beside its name; the
  average FPS is always shown ("not measured" when the frame rate could not be read), with the
  1% low when known.
- Library of installed games from Steam, Epic, GOG, Ubisoft Connect, EA app, Battle.net, Xbox,
  Riot Client, HoYoPlay, Rockstar Games Launcher and local folders, updated when a game is
  installed or uninstalled.
- Direct launch without the store window, with an "open the launcher" fallback; launchers closed
  after the game; update badge.
- Home screen with a 3D carousel and a grid, sorts, filters, collections, favorites, hidden games,
  cards that can be moved, the random dice, search with / or Ctrl K.
- Game page (overview, sessions, properties, saves), session screen with the end-of-game recap,
  statistics, local profile with levels and badges, share card with the game covers.
- Copies of game saves after each session, restore with a safety copy.
- Covers and game information from official APIs, kept on the PC for offline use.
- Settings, including the interface size for big screens and one animations setting.
- XInput gamepad navigation across all screens, every button has a role: D-pad/left stick to move,
  A confirm, B back, X game menu, Y search, LB/RB previous/next tab, LT/RT page up/down, right
  stick scroll, Start settings, View notifications, L3 home, R3 profile. Xbox and compatible XInput controllers work over USB or Bluetooth; DS4Windows starts only when
  a Sony controller is detected and an installed executable is found. Text entry still requires
  a physical keyboard.
- English and French, interface sounds, tray icon.
- Export of the player's data as JSON and CSV.
- Start-up screen: the Hurbex logo fades in on black while Hurbex loads, instead of a white window.
- Launch screen: the game's cover above its name, on a background in the colour of the cover.
- Profile: the banner of the most played game at the top (SteamGridDB), or the colour of its cover.
- Game page: the game's banner at the top, or a glow in the colour of its cover.
- Game descriptions translated automatically between English and French (MyMemory), marked as such.
- Windows installer, per user, without administrator rights.
- Updates: a new version of Hurbex is offered in the header and installed only when the player
  says so (never during a game), after checking its signature; can be turned off in the settings.
- Legal notice and privacy policy, in Settings → About and in the documentation.

### Fixed (beta)
- Games whose executable requires administrator rights now start (Windows asks for confirmation).
- A cover lost with the connection is asked for again.
- "Original cover" no longer removes the downloaded cover: it only forgets the one the player chose.
- A missing sound file can no longer make Hurbex read freed memory (miniaudio, found by AddressSanitizer).
