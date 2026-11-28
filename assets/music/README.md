# Menu music

Hurbex plays `menu.ogg` from this folder in a loop while the menu is open (Settings > Menu music).
The file is streamed from disk, never fully loaded in memory, and stopped while a game runs.

- Format: Ogg Vorbis, stereo, 44.1 kHz, about 96-128 kbps (3 minutes is roughly 2-3 MB).
- If `menu.ogg` is missing, Hurbex stays silent: nothing breaks.
- Every track MUST be listed in `LICENCES.md` here (author, source, licence) before it is committed.
