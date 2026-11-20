# Gaps between the app and the mockup

The mockup (design/ecrans/*.dc.html, design/captures/*.png) is the target for every screen.
This list says, screen by screen, what still differs. Update it when a gap is closed.

## Home (Main.dc.html) — rebuilt on 2026-11-20

Done: header (logo square, icon tabs with label, icon buttons, Ctrl K pill), summary sheet
(facts, last session frame rate, "Where I was" note, Play + favourite), toolbar (filters and
collections in one pill, sort menu, carousel/grid switch, Random dice with spin, glow and toast,
counter "03 / 28"), 3D carousel with the mockup geometry, darker side cards, reflections, side
arrows, one slow float of the chosen card, grid tiles with name and playtime, letter index with
the A to Z sort, shortcut hints with "All shortcuts".

Left, with the reason:
- Friends column on the right, "Online" button, offline bar: social module, v1.1.
- Cards tilting toward the mouse and the light spot following it: needs the mouse position per
  frame on each card (to do with a small HomeView helper).
- Gloss sweep on hover and the light sweep on the Play button: RmlUi cannot animate a gradient
  position; to do with a moving gloss element.
- Endless effects (ambient drift 18 s, endless float of the chosen card): they would draw frames
  all the time, against the 0 % CPU budget at rest. The float plays once after each move.
- Edge fade of the carousel (CSS mask): RmlUi has no mask; the carousel is scaled to stay inside
  its box instead.
- Letter headers inside the grid in A to Z: not possible with one flat list in RmlUi; the letter
  index is there.
- Grid columns stretch to the full width (CSS grid 1fr): tiles have a fixed width for now.
- Description and genre chips in the sheet: need the metadata step (IGDB).
- Retro mode (Konami code) and the logo word spin: fun extras, not done.

## Other screens — not compared in detail yet

Fiche (game page), Stats, Profil, Notifications, Parametres, Bienvenue, Etats, Plateformes,
Session, Commande: built in the v1 front end with the same colours and fonts, but not yet
checked line by line against their .dc.html. Known: the "Month" calendar of Stats looks odd.
Amis, Wishlist, Systeme, Identite: v1.1 or reference only.
