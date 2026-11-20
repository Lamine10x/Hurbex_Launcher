# Gaps between the app and the mockup

The mockup (design/ecrans/*.dc.html, design/captures/*.png) is the target for every screen.
This list says, screen by screen, what still differs and why. Update it when a gap is closed.
Every screen was compared side by side with its capture on 2026-11-20 (demo mode, 1280 × 800).

## Shared

Done: header only on the tab screens (Home, Stats), "Back" pill on the full-screen pages, page
titles at the mockup size, Rubik pill buttons (white for the main action, dark for the others),
capital tags with accents.

## Home (Main.dc.html)

Done: header (logo square, icon tabs with label, icon buttons, Ctrl K pill), summary sheet,
toolbar (filters and collections, sort menu, carousel/grid switch, Random dice with spin, glow
and toast, counter), 3D carousel with the mockup geometry, darker side cards, reflections, side
arrows, one slow float of the chosen card, cards leaning toward the mouse with a light spot,
grid tiles with name and playtime, letter index with the A to Z sort, shortcut hints.

Left, with the reason:
- Friends column, "Online" button, offline bar: social module, v1.1.
- Gloss sweep on hover and light sweep on the Play button: RmlUi cannot animate a gradient
  position, and it does not cut 3D-turned children at the card edge.
- Endless effects (ambient drift, endless float): they would draw frames all the time, against
  the 0 % CPU budget at rest. The float plays once after each move.
- Edge fade of the carousel (CSS mask): no mask in RmlUi; the carousel is scaled to its box.
- Letter headers inside the grid: not possible with one flat list in RmlUi; the letter index is there.
- Description and genre chips: need the metadata step (IGDB).
- Retro mode (Konami code) and logo word spin: done (no colour filter: RmlUi has none here).

## Game page (Fiche)

Close to the mockup. "Change the cover" (a picture from the PC) and "Choose the executable"
(Properties) are done. Left: genre chips, description and screenshots (metadata step), covers
from SteamGridDB (metadata step), "Invite" (v1.1), install path and date added on the disk card
(the demo games have no folder; real games show it).

## Stats

Close. Week and month views now show a real calendar (Monday to Sunday, day numbers). Left:
the mockup's gap between months in the year view.

## Profile

Close (band, Back pill, facts, XP bar, showcase, recent activity, badges). Left: short bio and
"available for coop" status (v1.1, needs an account), linked accounts (v1.1).

## Settings

Close. "Hidden games" row and games per folder are done. Left: "Library display" choice
Coverflow / Shelf (Shelf view is F-BI-02, v1.1), "Friends and privacy" (v1.1).

## Platforms

Close. Left: per-platform "Scan again" and "last scan" figure, linked accounts (v1.1).

## Welcome

Close. Left: "I already have an account" (accounts are v1.1).

## Notifications, Command palette, Session

Same structure as the mockups; invitations and friends lines are v1.1. The session screens
only appear with a real game (not checked in demo).

## Reference only

Amis, Wishlist (v1.1), Systeme (Windows taskbar), Animations and Identite (style guides).
