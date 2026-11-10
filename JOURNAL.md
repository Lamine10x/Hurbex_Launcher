# Journal de bord

Une ligne par session : date · fait · appris · prochain pas.
On relit les 5 dernières lignes au début de chaque session.

- 2026-10-25 · Squelette du projet créé (architecture, CMake, vcpkg, docs, maquette) · — · Semaine 1 : installer les outils avec scripts/setup.ps1, puis compiler l'exemple RmlUi Win32_DX11.
- 2026-10-26 . Installations reussis des outils dont on a besoin, Hurbex reussit a s'ouvre proprement, Appris : la console doit être en x64 ; le profil debug-asan cassait la CI ; .github se met à jour via config/
- 2026-10-29 · Mode démo (hurbex.exe --demo) : 50 jeux fictifs dans une base séparée demo.db, 5 tests · Appris : ajouter une valeur à un enum oblige à vérifier les boucles qui le parcourent (SqliteStorage) ; un disque plein fait échouer l'édition de liens (LNK1180) · Prochain pas : carrousel 3D en verre sur les 50 jaquettes démo.
