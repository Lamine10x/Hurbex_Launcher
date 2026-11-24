# Hurbex — Stack technique

## En bref

Hurbex tourne en C++20 natif sur Win32 + Direct3D 11, avec RmlUi pour l'interface : la maquette HTML/CSS se transpose presque telle quelle, et l'appli ne dessine une image que quand quelque chose bouge.

| Couche             | Choix                                                                                                  | Pourquoi                                                                                                          |
| ------------------ | ------------------------------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------- |
| Langage principal  | C++20 (MSVC, option clang-cl)                                                                          | Contrôle total de la mémoire et des threads, accès direct aux API Windows                                         |
| Interface          | RmlUi (HTML/CSS natif, licence MIT)                                                                    | Animations, transitions, transformations 3D, ombres, dégradés, filtres et flou d'arrière-plan, liaison de données |
| Rendu              | Direct3D 11 : backend officiel Win32_DX11 de RmlUi au départ, le nôtre seulement si une mesure l'exige | Tourne sur les vieux GPU (niveau 10_0), rendu à la demande, repli logiciel WARP                                   |
| Fenêtre et système | Win32 pur (fenêtre sans bordure, DWM, barre des tâches, notifications)                                 | Aucune couche en plus, démarrage rapide                                                                           |
| Texte              | FreeType (via RmlUi) + polices figées (Anybody étirée, Rubik, Oxanium)                                 | Pas de calcul de police variable à l'exécution                                                                    |
| Données            | SQLite en mode WAL                                                                                     | Un seul fichier, fiable, quelques centaines de Ko de RAM                                                          |
| Réseau             | WinHTTP (HTTP, TLS système, WebSocket) + yyjson                                                        | Zéro bibliothèque TLS à embarquer, JSON très rapide                                                               |
| Images             | WIC (décodage Windows intégré), miniatures en cache                                                    | Rien à embarquer, décodage à la taille d'affichage                                                                |
| Son                | miniaudio                                                                                              | Une seule source C, latence faible, quelques centaines de Ko                                                      |
| Mesure des FPS     | PresentMon (ETW, sans injection)                                                                       | Mesure sans toucher au jeu, donc sans risque anti-triche                                                          |
| Mises à jour       | WinSparkle + signature EdDSA                                                                           | Léger, éprouvé sur Windows                                                                                        |
| Rust               | Optionnel, plus tard, pour des modules isolés                                                          | Pas au départ : deux chaînes de compilation coûtent plus qu'elles ne rapportent ici                               |
| Assembleur         | Non                                                                                                    | Les intrinsèques du compilateur suffisent ; voir Langages                                                         |

## Objectifs chiffrés

Ce sont des budgets à tenir, mesurés à chaque version sur un PC modeste de référence : rien n'est encore mesuré.

| Situation                       | RAM (process)           | CPU                                      | GPU / VRAM                           |
| ------------------------------- | ----------------------- | ---------------------------------------- | ------------------------------------ |
| Fenêtre ouverte, rien ne bouge  | ≤ 90 Mo                 | 0 % (aucune image dessinée)              | 0 % · ≤ 150 Mo                       |
| Carrousel en mouvement          | ≤ 120 Mo                | ≤ 5 % d'un cœur                          | 60 images/s tenues                   |
| Réduit dans la barre des tâches | ≤ 25 Mo après nettoyage | \~0 % (un réveil toutes les 2 s au plus) | Ressources GPU libérées              |
| Veille pendant un jeu           | ≤ 25 Mo                 | \~0 %                                    | 0 Mo (fenêtre et textures détruites) |

- **Démarrage** : première image en moins de 1 s sur SSD, moins de 2,5 s sur disque dur.
- **Taille** : installateur de moins de 25 Mo.
- **PC minimum visé** : Windows 10 64 bits, 2 cœurs, 4 Go de RAM, GPU Direct3D 11 de niveau 10_0 (par exemple un Intel HD Graphics 4000).
- **Mode « PC modeste »** : activé tout seul si le GPU est faible ou le PC sur batterie ; il coupe le flou en temps réel et l'inclinaison, sans changer le reste de l'interface.

## Interface

RmlUi est retenu : c'est le seul moteur léger qui fait le flou d'arrière-plan, les ombres, les dégradés et la 3D de la maquette, en C++ et sous licence MIT. Les chiffres de RAM ci-dessous sont des ordres de grandeur, pas des mesures.

| Moteur                                                          | Fidélité à la maquette                                                                                                                                     | RAM à vide (approx.)                                                                                    | Licence                                                                                                                                         | Verdict                                       |
| --------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------- |
| [RmlUi](https://github.com/mikke89/RmlUi/blob/master/readme.md) | Très haute : HTML/CSS, animations, transformations, filtres et flou d'arrière-plan, dégradés                                                               | Quelques dizaines de Mo                                                                                 | MIT                                                                                                                                             | **Choisi**                                    |
| Slint                                                           | Bonne ; flou d'arrière-plan ajouté le 9 oct. 2026 (\[PR #13821\](https://github.com/slint-ui/slint/pull/13821)), seulement avec le moteur Skia, plus lourd | Très faible                                                                                             | GPLv3 ou [licence gratuite](https://unpkg.com/slint-ui@1.12.0/LICENSES/LicenseRef-Slint-Royalty-free-2.0.md) avec mention « Slint » obligatoire | Plan B                                        |
| Qt Quick (QML)                                                  | Très haute                                                                                                                                                 | \~30 Mo pour un projet vide ([forum Qt](https://forum.qt.io/post/432282)), bien plus avec un vrai écran | LGPL v3 ou commerciale                                                                                                                          | Trop lourd à livrer                           |
| WinUI 3                                                         | Haute (effets Windows natifs)                                                                                                                              | Moyenne                                                                                                 | MIT                                                                                                                                             | Runtime à installer, moins libre visuellement |
| WebView2 (Tauri, Electron)                                      | Parfaite (c'est du web)                                                                                                                                    | 100 Mo et plus, plusieurs processus                                                                     | Variable                                                                                                                                        | Contraire à l'objectif                        |

Ce que RmlUi apporte en plus :

- **La maquette se transpose** : les écrans `.dc.html` deviennent des fichiers RML/RCSS très proches, les classes et les animations gardent leurs noms.
- **Liaison de données intégrée** (`data-model`, `data-for`, `data-if`) : la logique reste en C++, l'interface se met à jour seule.
- **Rendu branché sur notre code** : on écrit le moteur de dessin Direct3D 11, donc on décide quand dessiner et ce qu'on garde en mémoire.

Point d'attention : le moteur Direct3D 11 officiel de RmlUi a des filtres « partiels » (Direct3D 12 et Vulkan sont complets). On écrit les quelques shaders manquants nous-mêmes, ce qui est prévu dans le prototype.

## Rendu et fluidité

La règle : zéro image dessinée quand rien ne bouge, et une image parfaitement calée sur l'écran quand ça bouge.

1. **Rendu à la demande** : la boucle attend un événement Windows (`MsgWaitForMultipleObjects`). Elle ne dessine que si une animation tourne ou si une donnée a changé, puis se rendort.
2. **Chaîne d'affichage moderne** : DXGI en mode « flip » avec un objet d'attente de trame, pour suivre la fréquence de l'écran (60, 144 Hz…) sans décalage ni image en retard.
3. **Seul ce qui change est redessiné** : RmlUi met en cache la géométrie ; nous ajoutons un rectangle « sale » pour ne pas tout redessiner quand un seul badge change.
4. **Fond d'ambiance gratuit** : la jaquette est réduite à 32 × 45 pixels une fois, puis agrandie avec lissage. Cela donne un flou parfait sans aucun calcul de flou à chaque image.
5. **Flou d'arrière-plan réservé** aux panneaux en verre (menus, notifications), calculé sur une image réduite de moitié ; coupé en mode PC modeste.
6. **Jaquettes** : décodées par WIC à la taille d'affichage, gardées dans un cache disque de miniatures, chargées seulement quand elles sont visibles, avec un plafond de mémoire vidéo et l'éviction des moins récentes.
7. **Animations** : toutes passent par les transitions RmlUi (courbes « sortie douce » et « rebond » de la maquette). Aucune animation en continu sauf l'écran actif ; les animations hors écran sont gelées.
8. **Veille pendant le jeu** : la fenêtre est cachée, la chaîne d'affichage et les textures sont détruites, le processus passe en priorité basse et en mode économie d'énergie (EcoQoS), puis sa mémoire inutile est rendue à Windows. Au retour, tout se recharge depuis le cache disque en moins de 300 ms (objectif).
9. **Fils d'exécution** : un fil pour l'interface, un petit groupe de fils pour les disques et le décodage, un fil pour la base de données. L'interface n'attend jamais un disque ou le réseau.

## Langages

Tout commence en C++20 ; Rust et l'assembleur ne viennent que si une mesure le justifie.

- **C++20** : tout le launcher. Pas d'exceptions dans les chemins chauds, allocations regroupées (pools, chaînes courtes), compilation avec optimisation globale (LTO) puis optimisation guidée par profil (PGO) sur un scénario réel.
- **Rust, plus tard et seulement si utile** : pour un module isolé qui lit des données venues d'Internet ou de fichiers inconnus (par exemple un analyseur de manifestes ou le client du chat), relié au C++ par la passerelle `cxx`. Gain : la sécurité mémoire là où les entrées sont hostiles. Coût : une deuxième chaîne de compilation et un binaire plus gros.
- **Assembleur : non.** Un launcher passe son temps à attendre le GPU, le disque et le réseau, pas à calculer. Les rares calculs lourds (redimensionner une image, comparer des empreintes) se font mieux avec les intrinsèques SIMD du compilateur, qui restent lisibles et portables entre processeurs. On n'y touche que si le profileur montre une fonction qui pèse plus de 5 % du temps.

### C++ ou Rust

À vitesse et RAM égales, C++ gagne pour Hurbex parce que les meilleures briques d'interface et Windows sont en C++ ; Rust gagnerait si la sécurité mémoire passait avant le rendu.

| Critère                        | C++20                                                        | Rust                                                                                                   | Avantage                                                              |
| ------------------------------ | ------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------ | --------------------------------------------------------------------- |
| Vitesse, RAM, CPU              | Natif, sans ramasse-miettes                                  | Natif, sans ramasse-miettes                                                                            | Égalité : l'écart vient des bibliothèques, pas du langage             |
| Interface fidèle à la maquette | RmlUi : HTML/CSS, flou, ombres, 3D, rendu Direct3D 11 à nous | Slint (flou seulement avec Skia, tout récent), iced et egui (animations limitées), gpui (API instable) | C++                                                                   |
| API Windows                    | Directes (Win32, Direct3D, DWM, ETW)                         | Crate `windows` officiel de Microsoft, très complet                                                    | Léger avantage C++ (exemples et outils PresentMon, WinSparkle en C++) |
| Sécurité mémoire               | À la discipline + AddressSanitizer + analyse statique        | Garantie par le compilateur                                                                            | Rust                                                                  |
| Fils d'exécution               | Libres, erreurs possibles                                    | Erreurs de partage bloquées à la compilation                                                           | Rust                                                                  |
| Outils de profilage            | Tracy, PIX, Visual Studio : parfaits                         | Bons (Tracy, PIX), débogage Windows moins confortable                                                  | C++                                                                   |
| Taille de l'exécutable         | Petite                                                       | Un peu plus grosse, réductible                                                                         | Égalité pratique                                                      |

Décision : **C++20** pour tout le launcher. Rust reste possible plus tard pour un module isolé qui lit des données venues d'Internet.

## Briques

Presque tout s'appuie sur ce que Windows fournit déjà ; on n'embarque que SQLite, RmlUi, FreeType, yyjson, miniaudio et WinSparkle.

&#91;embedded content: architecture · 1 processus, 4 fils, 3 sources externes\]

Le fil interface confie disque, base et réseau à leurs fils, puis affiche le résultat dès qu'il arrive.

| Fonction                                                                   | Brique                                                                                                                            | Note                                            |
| -------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------- |
| Base de données (jeux, temps de jeu, notes, collections, ordre des cartes) | SQLite, mode WAL, requêtes préparées                                                                                              | Un fil dédié, écritures groupées                |
| Détection Steam                                                            | Lecture de `libraryfolders.vdf` et `appmanifest_*.acf` (petit analyseur maison)                                                   | Lancement par `steam://rungameid/`              |
| Détection Epic                                                             | Manifestes JSON dans ProgramData (yyjson)                                                                                         | Lancement par le protocole Epic                 |
| Détection GOG et autres                                                    | Registre Windows (API Reg) + dossiers choisis                                                                                     |                                                 |
| Surveillance des dossiers                                                  | `ReadDirectoryChangesW`                                                                                                           | Nouveau jeu vu sans balayage périodique         |
| Suivi du jeu lancé                                                         | Objet Job pour les jeux lancés directement ; liste des processus toutes les 2 s pour ceux lancés par une plateforme               | Sert au temps de jeu et à la veille             |
| Mesure des FPS                                                             | PresentMon (traces ETW de Windows)                                                                                                | Pas d'injection dans le jeu                     |
| HUD en jeu                                                                 | Fenêtre transparente toujours au premier plan                                                                                     | Marche en plein écran fenêtré ; voir Risques    |
| Réseau                                                                     | WinHTTP asynchrone, WebSocket pour amis et chat                                                                                   | TLS de Windows, rien à mettre à jour soi-même   |
| Jaquettes et infos                                                         | API d'un service de métadonnées (IGDB ou SteamGridDB, à choisir)                                                                  | Clé d'API et conditions d'usage à vérifier      |
| Sauvegardes des jeux                                                       | Copie et compression des dossiers de sauvegarde ; emplacements tirés d'un manifeste communautaire (celui de Ludusavi, à vérifier) | Copie de sécurité avant chaque restauration     |
| Barre des tâches                                                           | `Shell_NotifyIcon` + menu dessiné par RmlUi                                                                                       |                                                 |
| Notifications Windows                                                      | API de notifications Windows via C++/WinRT                                                                                        | Identifiant d'appli enregistré à l'installation |
| Une seule instance, liens `hurbex://`                                      | Mutex nommé + message à la fenêtre déjà ouverte ; protocole dans le registre de l'utilisateur                                     |                                                 |
| Manette                                                                    | XInput (puis GameInput)                                                                                                           |                                                 |
| Sons d'interface                                                           | miniaudio, sons courts préchargés                                                                                                 |                                                 |
| Mises à jour                                                               | WinSparkle, paquets signés                                                                                                        |                                                 |
| Rapports de plantage                                                       | `MiniDumpWriteDump`, envoi seulement si l'utilisateur accepte                                                                     |                                                 |

## Outils

La performance se mesure à chaque version : un test qui dépasse un budget bloque la livraison.

| Besoin          | Outil                                                                                                         |
| --------------- | ------------------------------------------------------------------------------------------------------------- |
| Compilation     | CMake + Ninja, MSVC (clang-cl en second compilateur pour attraper plus d'erreurs)                             |
| Dépendances     | vcpkg en mode manifeste, versions figées                                                                      |
| Optimisation    | LTO, puis PGO sur un scénario enregistré (ouvrir, défiler, lancer, revenir)                                   |
| Tests           | Catch2 pour le code ; tests de captures d'écran pour l'interface                                              |
| Profilage       | Tracy (images et fils en direct), PIX pour le GPU, Windows Performance Analyzer pour le système               |
| Erreurs mémoire | AddressSanitizer de MSVC dans la CI                                                                           |
| Budgets         | Banc automatique : RAM, CPU, temps de démarrage, images perdues, comparés aux objectifs                       |
| CI              | GitHub Actions sur Windows                                                                                    |
| Installation    | Installateur par utilisateur, sans droits administrateur : Inno Setup (choisi le 24/11/2026, gratuit ; MSIX exige un certificat payant) + signature de code plus tard |

## Risques et prototype

Un prototype de 2 à 3 semaines (l'accueil en carrousel + une fiche, avec 50 jaquettes) tranche les risques avant d'écrire le reste.

| Risque                                                                                               | Ce qu'on vérifie dans le prototype                                   | Repli                                                                               |
| ---------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------- | ----------------------------------------------------------------------------------- |
| Filtres partiels du rendu Direct3D 11 de RmlUi                                                       | Flou d'arrière-plan et ombres à 60 images/s sur un GPU Intel HD 4000 | Écrire nos shaders ; sinon verre opaque teinté                                      |
| Carrousel 3D : beaucoup de transformations et de textures                                            | 9 jaquettes en mouvement ≤ 5 % de CPU, aucune image perdue           | Réduire à 7 jaquettes visibles, ombres précalculées                                 |
| HUD en jeu et anti-triche                                                                            | Aucun HUD injecté dans le jeu : seulement une fenêtre par-dessus     | Si le jeu est en plein écran exclusif, HUD indisponible, FPS visibles dans le récap |
| PresentMon demande des droits (groupe « Utilisateurs du journal de performances » ou administrateur) | Mesure des FPS depuis un compte standard                             | Proposer l'ajout au groupe une seule fois ; sinon pas de FPS                        |
| Police Anybody étirée à 125 %                                                                        | Rendu net en petite taille                                           | Instance figée générée à la compilation                                             |
| API de jaquettes (quotas, conditions)                                                                | Conditions d'usage compatibles avec une appli gratuite               | Changer de service ; jaquette générée en local                                      |
| Bibliothèques Epic et GOG non installées                                                             | Pas d'API officielle                                                 | Ne montrer que les jeux installés pour ces plateformes                              |

Après le prototype, on fige la stack et on découpe le développement en étapes.
