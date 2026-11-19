# Journal de bord

Une ligne par session : date · fait · appris · prochain pas.
On relit les 5 dernières lignes au début de chaque session.

- 2026-10-25 · Squelette du projet créé (architecture, CMake, vcpkg, docs, maquette) · — · Semaine 1 : installer les outils avec scripts/setup.ps1, puis compiler l'exemple RmlUi Win32_DX11.
- 2026-10-26 . Installations reussis des outils dont on a besoin, Hurbex reussit a s'ouvre proprement, Appris : la console doit être en x64 ; le profil debug-asan cassait la CI ; .github se met à jour via config/
- 2026-10-29 · Mode démo (hurbex.exe --demo) : 50 jeux fictifs dans une base séparée demo.db, 5 tests · Appris : ajouter une valeur à un enum oblige à vérifier les boucles qui le parcourent (SqliteStorage) ; un disque plein fait échouer l'édition de liens (LNK1180) · Prochain pas : carrousel 3D en verre sur les 50 jaquettes démo.
- 2026-11-19 · Done: autonomous session - home prototype finished (colours, glass, keyboard, sort, search, render on demand, benchmark), versioned SQLite, folder watcher, process tracking, sleep during a game, all 11 stores detected and launched with fallback, launchers at start-up, ASan in CI; 77 tests green · Learned: the GPU (UHD 600) limits the carousel to 30 fps because of a full-screen gradient and a blurred shadow; Windows repeats WM_MOUSEMOVE at the same place; ASAN_OPTIONS splits on ":" · Next step: decide the glass simplification (bench/README.md), free disk space, then verify the stores on a PC with real games.
- 2026-11-19 · Done: glass simplification approved and applied (vignette and card shadow as pre-drawn TGA images): 58.6 fps, 68 MiB, 0 idle frame - decisive gate passed · Learned: a texture stretched by the GPU is far cheaper than a gradient or a blur computed per pixel; the RmlUi DX11 backend only reads TGA · Next step: free disk space, then week 5 (game page and library).
