**English** · [Français](privacy.fr.md)

# Privacy

Hurbex is local first: your library, your playtime and your saves stay on your PC. This page says
what stays on the PC, what goes online and when, and what Hurbex never does. It describes the
code as it is; a formal privacy policy will be published before v1.1 (accounts).

## 1. On your PC only

Everything below is in `%LOCALAPPDATA%\Hurbex` and never leaves the PC:

| What | Where |
|---|---|
| Your library: installed games, favorites, hidden games, collections, card order | `hurbex.db` (SQLite) |
| Playtime, sessions, FPS, notes ("Where I was"), badges, XP, settings, news widgets, custom feeds, website bookmarks and article actions | `hurbex.db` |
| Cached news titles, source, date, feed-provided image URLs and article links | `hurbex.db` |
| Covers downloaded or chosen by you | `covers\` |
| Cached news thumbnails | `news\images\` |
| Copies of your game saves | `saves\` |

To detect your games, Hurbex **reads** the local files and registry entries of your stores. It
never changes them, except the Windows start-up entries of a launcher, and only when you ask.

You can export all your data as JSON and CSV (Settings), and delete it by deleting the
`%LOCALAPPDATA%\Hurbex` folder. Uninstalling Hurbex keeps this folder, so that a reinstall finds
your library again.

## 2. What goes online, and when

### v1 — game information and covers (can be turned off)

When the setting **"Get covers and information online"** is on, Hurbex asks the project's server
function, once per game, for its name, description, genres, cover and banner. The request contains:

- the game's name, its store and its store identifier (for example `steam` and `570`);
- the interface language (`en` or `fr`).

It contains no account, no identifier of you or of your PC, and nothing about your playtime.
When the description is not in your language, the server function has it translated by
MyMemory: only the game's public description is sent, never anything about you. The
server function asks the Steam store, IGDB and SteamGridDB, and Hurbex then downloads the cover
and banner pictures. The answers are kept on your PC, so each game is asked only once. With the setting off,
or without an Internet connection, Hurbex makes no request at all.

As with any web request, the servers involved (Supabase, the cover host) see your IP address.

### v1 — news views (only when opened)

The Home "Featured" newspaper reads its cached stories locally. Hurbex requests public RSS/Atom
feeds only when you open Alerts or the Featured page. Requests contain no account, game library,
or player identifier. Hurbex keeps story titles, publisher names, dates, categories, HTTPS links
and thumbnail URLs supplied by those feeds; article descriptions and full text are ignored. Feed
thumbnails are downloaded and cached locally. Custom feeds, website bookmarks, widget preferences
and Save/Read/Not interested choices stay in the local database. Hurbex never scrapes websites.
Feed and image hosts see your IP address as with any web request; opening an article or bookmark
sends you to that website in your system browser.

### v1.1 — account and friends (optional)

Only if you sign in:

- **Discord login** (OAuth2, on Discord's own page in your browser): Hurbex receives your Discord
  identifier, name and avatar, and the list of your Discord servers (to suggest friends). Your
  friends list only if Discord grants Hurbex that access. Hurbex never sees your Discord password.
- **E-mail login**: your e-mail and password go only to Supabase Auth (HTTPS). Supabase keeps your
  e-mail and a hash of the password, never the password itself; Hurbex never stores it. Your
  e-mail is used for the confirmation and "Forgot password" messages only.
- **Online data** (Supabase, hosted in the EU): your profile (@username, bio, picture, level),
  friendships, the game you are playing (only if you share it), messages, invitations, planned
  games, wishlist. Row Level Security on every table: a player only reads their own data and what
  their friends share.
- **Linked store accounts** (optional): store names only, through the official login pages.
- You can delete your account and its online data in one click.

### Planned

- **Discord status** ("Playing X · via Hurbex"): sent to the Discord app on your PC, can be turned off.
- **Crash reports**: sent only after you agree, each time.
- **Hurbex updates**: a check for a new version (WinSparkle).

## 3. What Hurbex never does

- Ask for or store a store password.
- Read or send the list of games you own but have not installed.
- Inject anything into a game, or bypass anti-cheat, login or protection.
- Sell, share or analyse your data for advertising. There is no advertising and no tracking.
- Put a secret key in the app: the API keys stay on the server.

Questions or a privacy concern: open an issue, or see [SECURITY.md](../SECURITY.md) for anything
sensitive.
