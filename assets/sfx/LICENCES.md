# Sound effects — origin and licence

Every sound here MUST have a line in this table (AGENTS.md rule).
Recommended free banks: Kenney (CC0) https://kenney.nl/assets/category:Audio ,
freesound.org (filter CC0 / CC-BY) https://freesound.org .

| File | Use | Source (link) | Author | Licence |
|---|---|---|---|---|
| ui/click.ogg | click on a button | [Interface Sounds](https://opengameart.org/content/interface-sounds) (click_002.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| ui/scroll.ogg | carousel moves by one card | [Interface Sounds](https://opengameart.org/content/interface-sounds) (tick_001.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| ui/select.ogg | screen opened | [Interface Sounds](https://opengameart.org/content/interface-sounds) (select_001.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| ui/back.ogg | back / Esc | [Interface Sounds](https://opengameart.org/content/interface-sounds) (back_001.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| ui/open.ogg | command palette opens | [Interface Sounds](https://opengameart.org/content/interface-sounds) (open_001.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| ui/close.ogg | command palette closes | [Interface Sounds](https://opengameart.org/content/interface-sounds) (close_001.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| ui/toggle.ogg | switch, carousel/grid | [Interface Sounds](https://opengameart.org/content/interface-sounds) (toggle_001.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| ui/error.ogg | a launch failed | [Interface Sounds](https://opengameart.org/content/interface-sounds) (error_004.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| launch/start.ogg | a game is launched | [Interface Sounds](https://opengameart.org/content/interface-sounds) (confirmation_002.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| launch/sleep.ogg | Hurbex goes to sleep | [Interface Sounds](https://opengameart.org/content/interface-sounds) (minimize_004.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| launch/wake.ogg | Hurbex comes back after the game | [Interface Sounds](https://opengameart.org/content/interface-sounds) (maximize_004.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| notify/badge.ogg | a badge is unlocked | [Interface Sounds](https://opengameart.org/content/interface-sounds) (confirmation_004.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |
| notify/notification.ogg | a new notification | [Interface Sounds](https://opengameart.org/content/interface-sounds) (bong_001.ogg) | Kenney (www.kenney.nl) | CC0 1.0 |

Kenney's Interface Sounds 1.0 (11-02-2020) is published under Creative Commons Zero
(http://creativecommons.org/publicdomain/zero/1.0/): free for any use, credit not required
(credited here anyway). Files copied unchanged (.ogg, Vorbis), downloaded on 2026-11-20 from
OpenGameArt (the kenney.nl page refuses scripts).
Format: short .ogg (< 1 s). Hurbex decodes them with miniaudio + stb_vorbis (already in vcpkg's stb).

## Sounds made or chosen on 2026-11-20 (used by the code)

| File | Use | Source | Author | Licence |
|---|---|---|---|---|
| ui/move.wav, ui/move-2.wav | the selection moves to another game (two notes in turn) | synthesised by scripts/make_sfx.py (small glass-bell "tink", G6 / A6) | Hurbex | MIT |
| launch/chime.wav | a game is launched | synthesised by scripts/make_sfx.py (rising C6 E6 G6 C7 chime) | Hurbex | MIT |
| ui/tap.wav | click on a button, tab, sort | [GUI Sound Effects](https://opengameart.org/content/gui-sound-effects) (click_2.wav) | Lokif | CC0 1.0 |
| ui/switch.wav | switch, carousel/grid, hide | GUI Sound Effects (click.wav) | Lokif | CC0 1.0 |
| ui/enter.wav | a screen is opened | GUI Sound Effects (misc_menu.wav) | Lokif | CC0 1.0 |
| ui/deny.wav | a launch or a copy failed | GUI Sound Effects (negative_2.wav) | Lokif | CC0 1.0 |
| ui/arrange.wav | a card dropped at its new place | GUI Sound Effects (misc_menu_3.wav) | Lokif | CC0 1.0 |
| ui/dice.wav | the dice chose a game | GUI Sound Effects (misc_menu_4.wav) | Lokif | CC0 1.0 |
| ui/saved.wav | a save copy is done | GUI Sound Effects (save.wav) | Lokif | CC0 1.0 |
| notify/badge.wav | a badge is unlocked | GUI Sound Effects (positive.wav) | Lokif | CC0 1.0 |
| notify/ping.wav | a new notification | GUI Sound Effects (misc_menu_2.wav) | Lokif | CC0 1.0 |

Lokif's files: silence trimmed, faded out, made mono, peak at -6 dBFS (scripts/make_sfx.py).
Still used from Kenney: ui/back.ogg, ui/open.ogg, ui/close.ogg, launch/sleep.ogg, launch/wake.ogg.
No longer used (kept, can be deleted): ui/click.ogg, ui/scroll.ogg, ui/select.ogg, ui/toggle.ogg,
ui/error.ogg, launch/start.ogg, notify/badge.ogg, notify/notification.ogg.
