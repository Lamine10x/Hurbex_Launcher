# Hurbex — Plan de projet

## En bref

On garde C++20 + RmlUi, mais en prenant le chemin le plus simple partout : briques officielles, petits pas, et des outils qui attrapent les erreurs que ni toi ni l'IA ne verriez. Compte 6 à 9 mois à temps partiel jusqu'à une première version publique (estimation).

Ce qui change par rapport à la [stack technique](https://claude.ai/artifact/NpqvqJ26m8S2Pzy3YCrQJE) parce que tu débutes et que l'IA écrit le code :

- **Pas de moteur de rendu maison au départ** : on utilise le rendu Win32 + Direct3D 11 fourni par RmlUi (`Win32_DX11`). On ne réécrit rien tant qu'une mesure ne l'exige pas.
- **Le flou et la 3D arrivent après le fonctionnel** : d'abord une appli qui marche et qui est légère, ensuite les effets, un par un, chacun mesuré.
- **Les outils de sécurité sont obligatoires dès le premier jour** : avertissements traités comme des erreurs, AddressSanitizer, tests automatiques. C'est le filet que Rust donnerait gratuitement.
- **Le serveur en ligne (compte, amis, chat) est la toute dernière phase** : Hurbex doit être complet et utile hors ligne avant.
- **Ton rôle** : chef de produit et testeur. Tu décris, tu lances, tu vérifies, tu valides. L'IA écrit et explique.

Pourquoi pas Rust, même pour un débutant : son compilateur rattrape beaucoup d'erreurs de l'IA, mais aucune bibliothèque d'interface Rust ne fait aujourd'hui le carrousel 3D avec perspective et le verre flouté aussi légèrement que RmlUi. Le visuel est le cœur d'Hurbex.

## À installer

Tout est gratuit pour un projet perso ; seuls le certificat de signature et l'hébergement du serveur coûteront, et seulement à la fin.

| Outil                                                                                            | Rôle                                                                                                            | Quand   |
| ------------------------------------------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------- | ------- |
| Build Tools for Visual Studio 2026, charge « Développement Desktop en C++ » (MSVC + Windows SDK) | Le compilateur seul, sans l'éditeur Visual Studio ([guide](https://code.visualstudio.com/docs/cpp/config-msvc)) | Phase 0 |
| Visual Studio Code + extensions C/C++ et CMake Tools                                             | Ton éditeur ; lancé depuis la « Developer Command Prompt » pour trouver le compilateur                          | Phase 0 |
| Git + compte GitHub                                                                              | Historique : chaque étape qui marche est sauvegardée et récupérable                                             | Phase 0 |
| vcpkg                                                                                            | Installe RmlUi, FreeType, SQLite, yyjson, Catch2, miniaudio en une commande                                     | Phase 0 |
| Claude Code (dans le dossier du projet)                                                          | L'IA qui lit, écrit, compile et lance le code avec toi                                                          | Phase 0 |
| Ninja + sccache                                                                                  | Compilation plus rapide, et seulement de ce qui a changé : important sur un PC modeste                          | Phase 0 |
| RenderDoc                                                                                        | Voir image par image ce que le GPU dessine                                                                      | Phase 1 |
| Tracy                                                                                            | Mesurer le temps de chaque image et de chaque fil                                                               | Phase 1 |
| DB Browser for SQLite                                                                            | Regarder la base de données d'Hurbex                                                                            | Phase 2 |
| GitHub Actions                                                                                   | Compile et teste sur une machine plus puissante à chaque envoi (version optimisée, analyses longues)            | Phase 2 |
| Supabase (offre gratuite)                                                                        | Connexion avec Discord, amis, chat ; voir Données                                                               | Phase 6 |
| Certificat de signature de code                                                                  | Windows n'affiche plus d'alerte « éditeur inconnu »                                                             | Phase 7 |

Ton PC modeste est aussi le PC de référence : si Hurbex est fluide chez toi, les budgets sont tenus. Les compilations longues partent sur GitHub Actions pour ne pas bloquer ta machine.

## Comment vibe coder sans se perdre

Une session = un seul objectif visible à l'écran, qui compile, se lance et part dans Git avant la suivante.

**Les règles**

- **Un fichier `AGENTS.md` à la racine du projet** : la stack, les budgets, les règles ci-dessous, les commandes pour compiler et tester. L'IA le relit à chaque session, donc elle ne dérive pas. Claude Code lit `CLAUDE.md`, qui contient juste `@AGENTS.md` : un seul fichier à tenir à jour, lisible par n'importe quel outil d'IA.
- **Petits pas** : jamais « fais l'écran d'accueil » ; plutôt « affiche 10 jaquettes fictives en ligne », puis « ajoute le défilement au clavier ».
- **Rien n'est fini tant que tu ne l'as pas vu tourner** : compilé sans avertissement, lancé, testé à la main, tests automatiques verts.
- **Un commit Git par étape qui marche**, avec une phrase claire. Si l'IA casse tout, on revient en arrière en une commande.
- **Demande toujours l'explication** : « explique-moi ce que fait ce code comme à un débutant ». C'est comme ça que tu apprends.
- **Pas de copier-coller d'erreur sans contexte** : donne l'erreur complète, ce que tu faisais et ce que tu attendais.
- **Mesure avant d'optimiser** : on ne touche à la performance que quand le banc de mesure montre un dépassement de budget.
- **Une nouvelle bibliothèque = une décision** : l'IA ne l'ajoute pas sans te dire pourquoi, sa licence et son poids.

**Une session type (1 à 2 h)**

1. Relire où on en est (le journal du projet, 5 lignes max par session).
2. Choisir un objectif visible et le dire à l'IA.
3. L'IA propose un plan court ; tu valides.
4. Elle code, compile, lance les tests.
5. Tu testes à la main et tu compares à la maquette.
6. Commit, puis une ligne dans le journal : fait, appris, prochain pas.

## Organisation du code

Chaque dossier a un seul rôle : quand quelque chose casse, tu sais où chercher, et l'IA aussi.

```
hurbex/
  AGENTS.md          règles du projet pour l'IA (la référence)
  CLAUDE.md          une seule ligne : @AGENTS.md
  JOURNAL.md         une ligne par session
  CMakeLists.txt     comment compiler
  vcpkg.json         liste des bibliothèques et leurs versions
  src/
    app/             démarrage, boucle de messages, veille
    ui/              liaison entre RmlUi et les données (modèles)
    library/         jeux, collections, temps de jeu, base SQLite
    platforms/       steam/, epic/, gog/, local/ : détection et lancement
    metadata/        fiches, jaquettes, promos (cache + appels aux API)
    system/          barre des tâches, notifications, instance unique, hurbex://
    saves/           copies et restauration des sauvegardes
    audio/           lecture des effets sonores (miniaudio)
    perf/            PresentMon, HUD, mesures
    net/             WinHTTP, compte, amis (phase 6)
  ui/                écrans RML et styles RCSS (traduits depuis la maquette)
  assets/
    fonts/           Anybody, Rubik, Oxanium
    icons/
    sfx/
      ui/            survol, clic, défilement du carrousel
      launch/        lancement d'un jeu, retour de veille
      notify/        invitation, badge, promo
      LICENCES.md    origine et licence de chaque son
  tests/             tests automatiques
  bench/             banc de mesure des budgets
  docs/              notes et décisions
```

## Données : d'où elles viennent

Pas de scraper : chaque donnée vient des fichiers de ton PC ou d'une API gratuite. Un scraper casse dès qu'un site change sa page, et il viole souvent les conditions d'utilisation des boutiques.

| Donnée                                                          | Source                                                                                                   | Coût                                                 | Conditions                                                                                                                                                                          |
| --------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------- | ---------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Jeux installés, dossiers, exécutables (la bibliothèque entière) | Fichiers des plateformes sur ton disque : Steam, Epic, GOG, Ubisoft, EA, Battle.net, Xbox, dossier local | Gratuit                                              | Aucun compte, marche hors ligne                                                                                                                                                     |
| Fiche : description, genres, date, captures                     | IGDB, via un compte développeur Twitch                                                                   | Gratuit                                              | Accord développeur Twitch ; usage commercial jamais clarifié ([forum, 2020](https://discuss.dev.twitch.com/t/commercial-use-of-igdb-api/23567)), sans souci pour une appli gratuite |
| Jaquettes, logos, bannières (plusieurs au choix)                | SteamGridDB (clé gratuite)                                                                               | Gratuit                                              | Images faites par la communauté ; conditions à lire avant la phase 6                                                                                                                |
| Prix et promos de la wishlist                                   | [GG.deals API](https://gg.deals/api/)                                                                    | Gratuit pour un projet non commercial ou open source | Citer GG.deals avec un lien sur chaque écran qui affiche ses prix                                                                                                                   |
| Emplacements des sauvegardes de jeux                            | Manifeste communautaire de Ludusavi (issu de PCGamingWiki)                                               | Gratuit                                              | Licence à vérifier                                                                                                                                                                  |
| Temps de jeu, sessions, notes, FPS                              | Mesuré par Hurbex                                                                                        | —                                                    | Reste sur ton PC                                                                                                                                                                    |

Hurbex n'affiche que les jeux installés, jamais la liste des jeux possédés. Lier un compte de plateforme reste possible mais facultatif, uniquement pour le jeu en ligne : tes amis voient ton pseudo et peuvent te rejoindre.

| Plateforme             | Liaison possible                                                                                                                                          | Ce qu'on récupère                                                                                          | À vérifier                                                             |
| ---------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------- |
| Steam                  | Connexion officielle Steam (OpenID)                                                                                                                       | Identifiant Steam et pseudo ; avec un profil public, le jeu en cours et parfois de quoi rejoindre le salon | Rejoindre directement dépend du jeu et de la confidentialité du profil |
| Discord | Connexion PRINCIPALE au compte Hurbex : OAuth2 officiel, fournisseur Discord de Supabase Auth | Identifiant, pseudo, avatar, serveurs ; liste d'amis seulement si Discord accorde l'accès Social SDK (`relationships.read`) | Demande d'accès Social SDK à faire auprès de Discord |
| Battle.net             | OAuth 2.0 officiel, client enregistré sur develop.battle.net ([guide](https://www.ory.com/docs/integrates-with/social-sign-in/battle-net))                | BattleTag (pas d'e-mail)                                                                                   | Conditions du portail développeur                                      |
| Epic Games             | Epic Account Services, gratuit ([annonce](https://onlineservices.epicgames.com/en-US/news/epic-online-services-featuring-epic-account-and-game-services)) | Compte Epic, pseudo                                                                                        | Inscription et validation de l'appli par Epic                          |
| Xbox, GOG, Ubisoft, EA | Pas d'accès public simple                                                                                                                                 | Pseudo saisi à la main par le joueur                                                                       | Rien à lier techniquement                                              |

Dans tous les cas, la connexion se fait sur la page officielle de la plateforme : Hurbex ne voit jamais de mot de passe.

## Lancement direct des jeux

Le but : un seul endroit pour tous tes jeux, et le moins de launchers possible en mémoire. Hurbex ouvre chaque jeu sans afficher son launcher ; quand la plateforme est obligatoire, elle tourne cachée, seulement le temps de la partie.

**Garder les launchers au minimum**

- **Démarrage à la demande** : Hurbex propose de retirer Steam, Epic, EA… du démarrage de Windows. Une plateforme n'est lancée que quand un de ses jeux l'exige.
- **Fermeture après la partie** : quand le jeu se ferme, Hurbex ferme proprement la plateforme qu'il avait lancée, après la synchronisation des sauvegardes dans le cloud. Fermer trop tôt pourrait perdre une sauvegarde : le signal « synchro terminée » est à valider plateforme par plateforme.
- **Signal plutôt que panneau** : pas de panneau permanent. Le gain s'affiche au bon moment : dans le récap de session (« Steam fermé après ta partie · 412 Mo libérés ») et, seulement s'il y en a, une ligne « launchers ouverts pour rien » avec Fermer dans le menu de la barre des tâches.
- **Jamais de fermeture forcée pendant un jeu**, et jamais de fermeture d'une plateforme que le joueur a ouverte lui-même.

| Cas                                               | Exemple                                                                                                                                                                                                                                                                                                                                                                                                               | Ce que fait Hurbex                                                           | La fenêtre du launcher                                                         |
| ------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------- | ------------------------------------------------------------------------------ |
| Le jeu démarre seul                               | Jeux du dossier local, beaucoup de jeux GOG ; souvent les jeux à launcher maison comme Genshin Impact (à vérifier jeu par jeu)                                                                                                                                                                                                                                                                                        | Lance l'exécutable du jeu                                                    | Aucune                                                                         |
| Plateforme obligatoire, lancement direct possible | Steam (`steam://rungameid/…`), Epic (`com.epicgames.launcher://apps/…?action=launch&silent=true`, [exemple](https://github.com/WombatFromHell/OriginSteamOverlayLauncher/wiki/Epic-Games-Launcher)), Battle.net (`--exec="launch WTCG"`, [exemple](https://lutris.net/games/install/36198/view)), Riot ([raccourcis directs](https://support-wildrift.riotgames.com/hc/en-us/articles/4406274302099-Riot-Client-FAQ)) | Envoie la commande officielle « lance ce jeu »                               | La plateforme reste en arrière-plan, sans fenêtre (à confirmer par plateforme) |
| Le jeu appelle lui-même son launcher              | Certains jeux EA ou Ubisoft                                                                                                                                                                                                                                                                                                                                                                                           | Lance le jeu ; le launcher s'ouvre réduit                                    | Brève, parfois visible                                                         |
| Mise à jour obligatoire                           | Tout jeu en ligne après un patch                                                                                                                                                                                                                                                                                                                                                                                      | Détecte que le jeu refuse de démarrer et ouvre le launcher sur la bonne page | Visible le temps de la mise à jour                                             |

Ce qu'on ne fera jamais : contourner la connexion, l'anti-triche ou la protection d'un jeu (modifier ses fichiers, fabriquer de faux jetons de connexion). C'est interdit par leurs conditions d'utilisation et c'est le moyen le plus sûr de faire bannir les joueurs. Chaque jeu garde aussi un réglage « Ouvrir le launcher de la plateforme » dans ses Propriétés, au cas où.

Deux règles :

- **Tout est mis en cache** : une fiche ou une jaquette est téléchargée une fois, gardée dans SQLite et sur le disque, puis rafraîchie rarement. Hurbex reste rapide et hors ligne.
- **Aucune clé secrète dans l'appli** : IGDB exige une clé secrète qu'un curieux pourrait extraire de l'exécutable. Les appels passent par une petite fonction serveur gratuite (Supabase Edge Functions) qui garde la clé.

## Bases de données

Deux bases, toutes deux gratuites : SQLite sur le PC pour presque tout, Supabase en ligne seulement pour le compte et les amis.

| Base                               | Ce qu'elle garde                                                                   | Coût                     | Limites                                                                                                                                                                                                               |
| ---------------------------------- | ---------------------------------------------------------------------------------- | ------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| SQLite (dans l'appli)              | Bibliothèque, temps de jeu, notes, collections, ordre des cartes, cache des fiches | Gratuit, rien à héberger | Aucune pour cet usage                                                                                                                                                                                                 |
| Supabase, offre gratuite (phase 6) | Comptes, profils, amis, messages, invitations                                      | 0 €                      | 500 Mo de base, 50 000 utilisateurs actifs par mois, 5 Go de trafic par mois, 500 000 appels de fonctions par mois, 2 projets ([résumé mai 2026](https://automationatlas.io/answers/supabase-free-tier-limits-2026/)) |

Le piège de Supabase gratuit : un projet sans activité pendant une semaine est mis en pause jusqu'à ce que tu le réactives. Sans gravité pendant le développement ; à surveiller après la sortie. Autres options si besoin : PocketBase (gratuit mais il faut un serveur) ou Firebase (gratuit, base NoSQL). La connexion se fait avec Discord (fournisseur intégré à Supabase Auth) : pas d'envoi d'e-mails à gérer.

## Feuille de route

Huit phases d'environ 26 semaines au total, à temps partiel : on ne passe à la suivante que quand le critère de la précédente est tenu. Les durées sont des estimations pour un débutant qui code avec l'IA.

&#91;embedded content: feuille de route · 8 phases, environ 26 semaines à temps partiel\]

Le prototype (phase 1) est la porte la plus importante : s'il ne tient pas les budgets, on revoit la stack avant d'aller plus loin.

## Apprendre en route

Tu n'apprends que ce dont la phase en cours a besoin, sur ton propre code : c'est le plus rapide et le plus motivant.

| Phase | Ce qu'il faut comprendre                                                                                     | Comment                                                                                 |
| ----- | ------------------------------------------------------------------------------------------------------------ | --------------------------------------------------------------------------------------- |
| 0     | Compiler, lancer, déboguer ; Git (commit, retour arrière, branche) ; ce qu'est CMake                         | Faire tourner l'exemple de RmlUi, poser un point d'arrêt                                |
| 1     | Bases du C++ : variables, fonctions, classes, `std::vector`, `std::string`, références ; HTML/CSS côté RmlUi | Demander à l'IA d'expliquer chaque fichier qu'elle crée ; learncpp.com chapitres 1 à 10 |
| 2     | Durée de vie des objets (RAII, `std::unique_ptr`), erreurs mémoire, SQL de base, fils d'exécution simples    | Lire les rapports d'AddressSanitizer avec l'IA ; requêtes dans DB Browser               |
| 3     | Liaison de données RmlUi, événements, organisation du code en modules                                        | Traduire un écran de la maquette soi-même, puis comparer avec l'IA                      |
| 4     | API Windows : boucle de messages, registre, icône de notification                                            | Documentation Microsoft Learn, avec l'IA comme guide                                    |
| 5     | Profilage : lire Tracy, comprendre une image à 16 ms                                                         | Chasser un dépassement de budget réel                                                   |
| 6     | HTTP, JSON, WebSocket, sécurité des comptes                                                                  | Petit prototype réseau isolé avant de l'intégrer                                        |
| 7     | Installateur, signature, mises à jour                                                                        | Suivre la doc de WinSparkle et de l'installateur                                        |

## Garde-fous qualité et performance

Ces règles sont écrites dans `AGENTS.md` et vérifiées par la machine, pas par la mémoire.

- [ ] Avertissements au niveau maximal (`/W4`), traités comme des erreurs (`/WX`)
- [ ] Une configuration « Debug + AddressSanitizer » utilisée au quotidien : elle signale toute erreur mémoire au moment où elle arrive
- [ ] Analyse statique (clang-tidy et l'analyseur de Visual Studio) à chaque compilation dans la CI
- [ ] Pas de `new`/`delete` à la main : uniquement `std::unique_ptr`, `std::vector`, conteneurs standards
- [ ] Tests automatiques pour la détection des jeux, la base de données et les sauvegardes (avec de faux dossiers Steam/Epic/GOG)
- [ ] Banc de mesure lancé avant chaque version : RAM au repos, RAM en veille, CPU au repos, images perdues sur le carrousel, temps de démarrage
- [ ] Un budget dépassé bloque la version, comme un test rouge
- [ ] Captures d'écran de référence de chaque écran, comparées automatiquement pour repérer une régression visuelle
- [ ] Rapport de plantage (minidump) local, lisible dans Visual Studio
- [ ] Une sauvegarde de jeu n'est jamais écrasée sans copie de sécurité (test dédié)

## Plan d'amélioration après la version 1

Après la v1, on alterne : une version « plus léger, plus fluide », puis une version « nouvelles fonctions », guidées par les mesures et les retours des joueurs.

| Piste       | Contenu                                                                                                                                    | Déclencheur                                       |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------- |
| Performance | Moteur de rendu Direct3D 11 maison, textures de jaquettes compressées (BC7), optimisation guidée par profil (PGO), démarrage en deux temps | Un budget tenu de justesse sur le PC de référence |
| Interface   | Mode Étagère, images complètes (bannière, logo, icône), thèmes de reflets, sons d'interface                                                | Retours des testeurs                              |
| Confort     | Export et import de la bibliothèque, captures F12 avec galerie, statut Discord, langue anglaise                                            | Demandes récurrentes                              |
| Manette     | Navigation complète à la manette, puis mode TV plein écran                                                                                 | Après une v1 stable                               |
| Sécurité    | Module Rust pour lire les données venues d'Internet, si des plantages viennent de là                                                       | Rapports de plantage                              |
| Plateformes | Ubisoft, EA, Battle.net, Xbox, émulateurs                                                                                                  | Demandes des joueurs                              |
| Communauté  | Badges partagés, comparaison de temps de jeu entre amis                                                                                    | Après la phase en ligne                           |

Chaque piste passe par le même chemin : maquette, prototype mesuré, intégration, banc de mesure vert.

## Risques du vibe coding

Le plus grand risque n'est pas technique : c'est un code que personne ne comprend plus, qui grossit jusqu'à ce qu'on n'ose plus y toucher.

| Risque                                                               | Parade                                                                                                   |
| -------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------- |
| L'IA écrit du C++ qui compile mais plante plus tard (erreur mémoire) | AddressSanitizer au quotidien, pas de `new`/`delete`, tests                                              |
| Le code grossit sans plan, tout dépend de tout                       | Dossiers à rôle unique, une petite étape par session, relecture de l'architecture à chaque fin de phase  |
| Tu ne comprends plus ton propre projet                               | Explication demandée à chaque ajout, journal tenu, `AGENTS.md` à jour                                    |
| Découragement sur une phase longue                                   | Toujours un résultat visible par session ; phases courtes avec un critère clair                          |
| La performance se dégrade sans qu'on le voie                         | Banc de mesure automatique, budget dépassé = version bloquée                                             |
| Anti-triche : HUD ou mesure qui touchent au jeu                      | Jamais d'injection dans un jeu ; PresentMon et fenêtre par-dessus seulement                              |
| Données perdues (sauvegardes de jeux, temps de jeu)                  | Copie de sécurité avant toute écriture, tests dédiés, base SQLite en mode WAL                            |
| Licences des bibliothèques et des API                                | Chaque ajout listé avec sa licence dans `docs/` ; conditions de l'API de jaquettes lues avant la phase 6 |

## Décisions à prendre

Presque tout est tranché : Hurbex est gratuit, open source sous licence MIT, en français et en anglais, pour Windows 10 et 11 en 64 bits. Seule la distribution reste ouverte.

| Décision                    | Choix                                                                                                       | Avant    | Statut     |
| --------------------------- | ----------------------------------------------------------------------------------------------------------- | -------- | ---------- |
| Licence du code d'Hurbex    | Open source, licence MIT                                                                                    | Phase 0  | Tranché    |
| Modèle                      | Entièrement gratuit ; dons ajoutés après plusieurs retours d'utilisateurs                                   | Phase 0  | Tranché    |
| Nom                         | « Hurbex » est un nom provisoire ; le nom définitif sera vérifié (marque, domaine, réseaux) avant la sortie | Phase 7  | Tranché    |
| Versions de Windows         | Windows 10 et 11, 64 bits                                                                                   | Phase 0  | Tranché    |
| Langue                      | Français et anglais, tous les textes dans des fichiers de traduction dès la phase 1                         | Phase 1  | Tranché    |
| Plateformes en v1           | Les plus populaires : Steam, Epic, GOG, Ubisoft Connect, EA app, Battle.net, Xbox, plus un dossier local    | Phase 2  | Tranché    |
| Où ranger les données       | `%LOCALAPPDATA%\Hurbex` proposé ; mode portable plus tard                                                   | Phase 2  | À trancher |
| Sons (sfx)                  | Banques gratuites, chaque son noté avec sa licence dans `assets/sfx/LICENCES.md`                            | Phase 3  | Tranché    |
| Manette                     | Après la v1, avec le mode TV                                                                                | Après v1 | Tranché    |
| Données personnelles (RGPD) | Respectées : politique de confidentialité, suppression de compte, hébergement dans l'UE                     | Phase 6  | Tranché    |
| Rapports de plantage        | Envoi seulement après accord du joueur                                                                      | Phase 7  | Tranché    |
| Distribution et signature   | GitHub Releases, itch.io, site perso ; certificat ou alerte Windows au début                                | Phase 7  | À trancher |
| Compilateur                 | MSVC (Build Tools) + VS Code                                                                                | Phase 0  | Tranché    |
| Bases de données            | SQLite en local + Supabase gratuit                                                                          | Phase 6  | Tranché    |

Conséquences de ces choix :

- **Open source MIT** : les API gratuites pour l'open source (GG.deals) restent accessibles ; aucune clé secrète ne doit jamais entrer dans le dépôt public (elles restent côté Supabase).
- **Sept plateformes en v1** : Steam, Epic et GOG restent faciles. Ubisoft, EA, Battle.net et Xbox se gèrent comme les autres, puisque seuls les jeux installés comptent : lecture des fichiers locaux, aucun compte à connecter. Xbox (jeux du Microsoft Store) reste la plus délicate ; prévoir environ 1 semaine de plus en phase 2.
- **Anglais dès la v1** : aucun texte écrit en dur dans le code ou les écrans.
