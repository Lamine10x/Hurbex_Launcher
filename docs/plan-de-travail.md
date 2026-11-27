# Hurbex — Plan de travail

## En bref

Hurbex v1 sort en 8 semaines, du 26 octobre au 20 décembre 2026 : un launcher local complet qui trouve, lance et suit tous tes jeux installés. La partie en ligne (compte, amis, chat, wishlist) arrive en v1.1, environ 4 semaines plus tard.

- **Rythme supposé** : 20 à 25 heures par semaine, en codant avec l'IA. Avec moins de temps, chaque semaine s'allonge d'autant.
- **Règle d'or** : une semaine n'est finie que quand son critère est tenu. Si une semaine déborde, on retire une fonction de la v1, on ne repousse pas la sortie.
- **Ce que la v1 promet à un joueur** : tous ses jeux au même endroit, lancés sans ouvrir leurs launchers, moins de RAM gaspillée, son temps de jeu, ses FPS et ses sauvegardes protégées.
- **Documents liés** : [maquette](https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi), [stack technique](https://claude.ai/artifact/NpqvqJ26m8S2Pzy3YCrQJE), [plan de projet](https://claude.ai/artifact/BH7HNVc4fCfwoeYcgjtsJu).

## Périmètre

Tout ce qui marche sans serveur entre dans la v1 ; tout ce qui demande un compte attend la v1.1.

| Domaine        | v1 (20 déc. 2026)                                                                                                                                                                                         | v1.1 (\~ fin janv. 2027)                                                                                                          | Plus tard                         |
| -------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------- | --------------------------------- |
| Bibliothèque   | Détection des 10 plateformes + dossier local, surveillance des dossiers, carrousel, grille, tri, lettres, favoris, collections, jeux masqués, ordre « Ma disposition », recherche / et Ctrl K, clic droit | Mode Étagère                                                                                                                      | Export / import, émulateurs       |
| Lancement      | Lancement direct, launchers cachés puis fermés, badge « Mise à jour », propriétés, veille                                                                                                                 |                                                                                                                                   |                                   |
| Partie         | Temps de jeu, sessions, récap, « Où j'en étais », FPS (PresentMon), HUD, sauvegardes et restauration                                                                                                      |                                                                                                                                   | Captures F12                      |
| Fiche et infos | Fiche, jaquettes et infos (IGDB, SteamGridDB), statistiques, dé, profil local avec badges et XP                                                                                                           |                                                                                                                                   | Images complètes (bannière, logo) |
| Windows        | Barre des tâches, notifications, une seule instance, liens hurbex://, statut Discord                                                                                                                      |                                                                                                                                   |                                   |
| Réglages       | Paramètres, premier lancement sans compte, français et anglais, animations, sons                                                                                                                          |                                                                                                                                   | Manette, mode TV                  |
| En ligne       | Hors ligne par défaut                                                                                                                                                                                     | Connexion avec Discord, profil, amis, chat, invitations, parties prévues, amis Steam, comptes liés, wishlist et promos (GG.deals) |                                   |
| Livraison      | Installateur, mises à jour (WinSparkle), rapports de plantage sur accord, page GitHub                                                                                                                     | Signature de code si budget                                                                                                       |                                   |

Après la v1.1, plusieurs grosses fonctions sont déjà décidées (voir cahier des charges §6.13 et docs/decisions.md) : **les émulateurs en v1.2** (jeux d'émulateur dans la bibliothèque, Jouer lance l'émulateur avec le jeu), **la traduction automatique des descriptions de jeux** (fr ↔ en, après la connexion Discord) puis d'autres langues, et **les sauvegardes cloud** pour les jeux sans cloud de plateforme (Supabase Storage).

Pour tenir 8 semaines, on retire de la v1 le mode Étagère et tout le social. Ce sont les deux plus gros morceaux qui ne bloquent pas l'usage quotidien.

## Jalons

| Date              | Jalon                                                    |
| ----------------- | -------------------------------------------------------- |
| 8 nov. 2026       | Porte décisive : prototype de l'accueil dans les budgets |
| 22 nov. 2026      | Toutes les plateformes détectées et lancées              |
| 6 déc. 2026       | Une soirée de jeu complète sans autre launcher           |
| 20 déc. 2026      | Sortie de la v1.0                                        |
| \~ fin janv. 2027 | Sortie de la v1.1 (en ligne)                             |

## Semaine par semaine

Chaque semaine se termine par un critère vérifiable sur ton PC ; tu coches au fur et à mesure.

### Semaine 1 · 26 oct. – 1er nov. · Installation

- [ ] Installer Build Tools 2026, VS Code (extensions C/C++ et CMake Tools), Git, vcpkg, Claude Code
- [ ] Créer le dépôt GitHub public (licence MIT), `AGENTS.md`, `CLAUDE.md`, `JOURNAL.md`, l'arborescence des dossiers
- [ ] Compiler l'exemple RmlUi `Win32_DX11` avec CMake + Ninja
- [ ] Fenêtre Hurbex sans bordure, fond noir, polices Anybody, Rubik, Oxanium chargées
- [ ] GitHub Actions : compilation + tests à chaque envoi

Critère : la fenêtre s'ouvre en moins de 1 s et se ferme sans avertissement ni fuite signalée par AddressSanitizer.

### Semaine 2 · 2 – 8 nov. · Prototype de l'accueil

- [ ] Carrousel 3D en verre avec 50 jaquettes fictives, fond d'ambiance, clavier et double-clic
- [ ] Grille, tri, saut par lettre, recherche /
- [ ] Rendu à la demande : aucune image dessinée quand rien ne bouge
- [ ] Banc de mesure : RAM, CPU au repos, images perdues

Critère (la porte décisive) : sur ton PC, 60 images/s en mouvement, ≤ 90 Mo de RAM et 0 % de CPU immobile. Sinon, on simplifie l'effet de verre avant d'aller plus loin.

### Semaine 3 · 9 – 15 nov. · Fondations

- [ ] Base SQLite (jeux, sessions, notes, collections, réglages)
- [ ] Détection Steam, Epic, GOG et dossier local, surveillance des dossiers
- [ ] Lancement direct (Steam, Epic) et suivi du processus
- [ ] Temps de jeu et sessions enregistrés, veille pendant la partie

Critère : tes vrais jeux apparaissent, se lancent sans ouvrir leur launcher, et le temps de jeu est juste à la minute.

### Semaine 4 · 16 – 22 nov. · Toutes les plateformes

- [ ] Détection Ubisoft, EA, Battle.net, Xbox, Riot, HoYoPlay, Rockstar
- [ ] Commandes de lancement direct par plateforme, avec repli « ouvrir le launcher »
- [ ] Launchers retirés du démarrage (avec ton accord) et fermés après la partie
- [ ] Badge « Mise à jour » pour les jeux des plateformes qui l'indiquent

Critère : chaque plateforme installée chez toi lance au moins un jeu sans fenêtre de launcher ; Xbox peut passer en semaine 8 si besoin.

### Semaine 5 · 23 – 29 nov. · Fiche et bibliothèque

- [ ] Fiche : aperçu, sessions, propriétés, modification de la jaquette
- [ ] Clic droit, favoris, collections, jeux masqués, ordre « Ma disposition », cartes inclinables et déplaçables
- [ ] Recherche unique (/ et Ctrl K) avec jeux et actions
- [ ] Jaquettes et infos via IGDB et SteamGridDB, par une fonction serveur qui garde les clés, avec cache

Critère : tu retrouves et lances n'importe quel jeu en moins de 3 secondes, au clavier ou à la souris.

### Semaine 6 · 30 nov. – 6 déc. · Partie et Windows

- [ ] Animation de lancement, récap de session, « Où j'en étais », RAM libérée affichée
- [ ] FPS avec PresentMon, HUD par-dessus le jeu, FPS par session sur la fiche
- [ ] Sauvegardes des jeux : copie après chaque session, restauration avec copie de sécurité
- [ ] Barre des tâches, notifications Windows, une seule instance, liens hurbex://

Critère : une soirée de jeu complète sans toucher à un autre launcher, et une restauration de sauvegarde testée sans perte.

### Semaine 7 · 7 – 13 déc. · Réglages et finitions

- [ ] Paramètres complets, premier lancement sans compte
- [ ] Français et anglais, sons d'interface, réglage d'animation unique et mode PC modeste
- [ ] Statistiques, dé, profil local avec badges et XP, easter eggs
- [ ] Export of the player's data (JSON, CSV) and a share card picture (PNG) of the profile (F-ST-06, F-ST-07; the share link F-ST-08 comes with v1.1)
- [ ] Statut Discord « Joue à X · via Hurbex »

Critère : chaque écran de la v1 correspond à la maquette, en français et en anglais.

### Semaine 8 · 14 – 20 déc. · Bêta et sortie

- [ ] Tests sur 2 ou 3 PC modestes d'amis, correction des bugs
- [ ] Installateur sans droits administrateur, mises à jour WinSparkle, rapports de plantage sur accord
- [ ] Page GitHub (captures, installation, licences des polices, sons et API)
- [ ] Sortie de la v1.0

Critère : budgets tenus sur tous les PC de test, aucun plantage connu.

### v1.1 · \~ 4 semaines après · En ligne

- [ ] Supabase : connexion avec Discord (fournisseur Supabase Auth), profil, règles d'accès, hébergement UE, suppression de compte
- [ ] Amis : hub, panneau Profil / Messages, invitations, parties prévues, amis Discord (ou serveurs communs) et amis Steam
- [ ] Comptes liés (Steam, Battle.net, Epic) et pseudos
- [ ] Wishlist avec meilleure offre légale (GG.deals), alertes, visibilité par les amis
- [ ] Mode Étagère

## À préparer avant de commencer

Tout est gratuit ; les clés secrètes ne vont jamais dans le dépôt public, seulement côté serveur ou dans un fichier local ignoré par Git.

| Compte ou clé                                               | Sert à                                                         | Quand     |
| ----------------------------------------------------------- | -------------------------------------------------------------- | --------- |
| GitHub (dépôt public, licence MIT)                          | Code, CI, sorties                                              | Semaine 1 |
| Abonnement Claude Code                                      | Coder avec l'IA                                                | Semaine 1 |
| Compte développeur Twitch (pour IGDB)                       | Fiches des jeux                                                | Semaine 5 |
| Clé SteamGridDB                                             | Jaquettes au choix                                             | Semaine 5 |
| Projet Supabase gratuit (région UE)                         | Fonction serveur qui garde les clés dès la v1, comptes en v1.1 | Semaine 5 |
| Application Discord (identifiant public + secret côté Supabase ; demande d'accès Social SDK pour les amis)                    | Statut « Joue à X · via Hurbex »                               | Semaine 7 |
| 2 ou 3 amis testeurs avec un PC modeste                     | Bêta                                                           | Semaine 8 |
| Clé Steam Web API, client Battle.net, Epic Account Services | Comptes liés et amis Steam                                     | v1.1      |
| Clé GG.deals                                                | Wishlist et promos                                             | v1.1      |

## Le fichier AGENTS.md de départ

À copier tel quel à la racine du dépôt en semaine 1, puis à tenir à jour. `CLAUDE.md` contient seulement la ligne `@AGENTS.md`.

```markdown
# Hurbex — règles du projet

## Ce qu'est Hurbex

Launcher de jeux Windows 10/11 64 bits, gratuit, open source (MIT).
Il affiche UNIQUEMENT les jeux installés, les lance sans afficher leur launcher,
et garde les autres launchers fermés quand ils ne servent pas.
Maquette de référence : https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi

## Stack (ne pas changer sans demander)

- C++20, MSVC (Build Tools), CMake + Ninja, vcpkg en mode manifeste
- Interface : RmlUi, backend officiel Win32_DX11 ; écrans en RML/RCSS dans ui/
- SQLite (WAL), WinHTTP + yyjson, WIC, miniaudio, PresentMon, WinSparkle
- Aucune nouvelle bibliothèque sans me dire pourquoi, sa licence et son poids

## Budgets (un dépassement = tâche non finie)

- Fenêtre ouverte au repos : <= 90 Mo, 0 % CPU, aucune image dessinée
- Réduit ou en veille pendant un jeu : <= 25 Mo, GPU libéré
- 60 images/s pendant les animations sur le PC de référence
- Première image en moins de 1 s

## Architecture (voir cahier des charges, section 9.1)

- Couches : src/core (domaine, interfaces, bus) <- src/services <- src/ui ; src/platforms et src/adapters implémentent les interfaces du cœur ; src/app assemble tout
- core n'inclut rien de Windows, RmlUi ou SQLite ; chaque couche = une cible CMake
- Une plateforme = un dossier qui implémente IPlatform et s'inscrit au registre
- Les modules communiquent par événements, pas par appels directs
- Écrans en MVVM : Vue (RML/RCSS), un modèle de vue par écran (données + actions, sans logique métier), Modèle = services

## Règles de code

- Pas de new/delete : std::unique_ptr, std::vector, conteneurs standards
- /W4 /WX, AddressSanitizer en Debug, clang-tidy dans la CI
- L'interface n'attend jamais le disque ni le réseau (fils dédiés)
- Aucun texte en dur : tout passe par les fichiers de traduction (fr, en)
- Aucune clé secrète dans le dépôt ; elles restent côté serveur
- Jamais d'injection dans un jeu, jamais de contournement d'anti-triche
- Une sauvegarde de jeu n'est jamais écrasée sans copie de sécurité

## Façon de travailler

- Une étape visible par session ; propose un plan court avant de coder
- Compile, lance les tests, puis dis-moi quoi vérifier à l'écran
- Explique chaque nouveau fichier comme à un débutant
- Un commit par étape qui marche ; une ligne dans JOURNAL.md à la fin

## Commandes

- Compiler : cmake --preset debug && cmake --build --preset debug
- Tests : ctest --preset debug
- Banc de mesure : (à compléter en semaine 2)
```

## Rituels et définition de « fini »

Une tâche est finie quand elle marche sur ton PC, pas quand le code est écrit.

**Chaque session (1 à 2 h)**

1. Relire les 5 dernières lignes de `JOURNAL.md` et la case suivante du plan.
2. Donner à l'IA un seul objectif visible, valider son plan court.
3. Compiler, lancer, comparer à la maquette.
4. Commit, puis une ligne dans le journal : fait, appris, prochain pas.

**Chaque fin de semaine (30 min)**

- Lancer le banc de mesure et noter RAM, CPU et images/s.
- Vérifier le critère de la semaine ; s'il n'est pas tenu, choisir quoi retirer.
- Cocher les cases ici et dire à l'IA de mettre `AGENTS.md` à jour si une règle a changé.

**Une tâche est « finie » quand**

- [ ] Elle compile sans avertissement et les tests passent
- [ ] Tu l'as utilisée à la main et elle ressemble à la maquette
- [ ] Les budgets tiennent toujours
- [ ] Ses textes existent en français et en anglais
- [ ] Elle est dans Git avec une ligne dans le journal

## Ce qui peut faire déraper le délai

Le délai tient si on coupe vite : chaque risque a déjà sa coupe prévue.

| Risque                                                    | Signe d'alerte                       | Plan B                                                                 |
| --------------------------------------------------------- | ------------------------------------ | ---------------------------------------------------------------------- |
| L'effet de verre ou le carrousel 3D trop lourd sur ton PC | Semaine 2 : moins de 60 images/s     | Verre opaque teinté, 7 jaquettes visibles au lieu de 9                 |
| Apprentissage du C++ plus lent que prévu                  | Semaine 3 pas finie le 15 nov.       | Retirer de la v1 : statistiques, dé, badges (passent en v1.1)          |
| Une plateforme résiste (Xbox, Rockstar)                   | Plus d'une journée bloqué dessus     | La passer en v1.1, ses jeux restent ajoutables par le dossier local    |
| PresentMon demande des droits                             | Pas de FPS depuis un compte standard | HUD et FPS en option, activés une fois avec l'accord du joueur         |
| L'IA tourne en rond sur un bug                            | 2 sessions sans progrès              | Revenir au dernier commit qui marchait, découper l'étape en plus petit |
| Fatigue, motivation                                       | Une semaine sans session             | Ne garder que le prochain résultat visible, même petit                 |

Si au 29 novembre on a plus d'une semaine de retard, la v1 sort sans les sauvegardes et sans le statut Discord, qui passent en v1.0.1 juste après.
