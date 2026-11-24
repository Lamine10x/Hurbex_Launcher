# Hurbex — Cahier des charges

## 1. Présentation du projet

Hurbex est un launcher de jeux pour Windows, gratuit et open source, qui réunit tous les jeux installés d'un joueur au même endroit et les lance sans ouvrir leurs launchers d'origine.

**Contexte.** Un joueur PC a aujourd'hui Steam, Epic, Battle.net, EA, Ubisoft, Riot, HoYoPlay… Chacun a sa fenêtre, démarre avec Windows et prend de la mémoire en arrière-plan. Les jeux sont éparpillés et les PC modestes en souffrent.

**Ce que fait Hurbex.**

- Il trouve tout seul les jeux installés, sans compte ni connexion.
- Il les lance en un clic, sans afficher leur launcher.
- Il garde les autres launchers fermés quand ils ne servent pas, et montre la mémoire libérée.
- Il suit le temps de jeu, les FPS et protège les sauvegardes.
- Il rend la bibliothèque belle et amusante, et permet de jouer avec ses amis.

**Principes non négociables.**

| Principe                        | Conséquence                                                                                                   |
| ------------------------------- | ------------------------------------------------------------------------------------------------------------- |
| Local d'abord                   | Tout marche hors ligne ; Internet sert seulement aux jaquettes, aux promos et aux amis                        |
| Léger                           | Fluide sur un PC modeste, presque rien en mémoire pendant qu'on joue                                          |
| Seulement les jeux installés    | Jamais la liste des jeux possédés                                                                             |
| Respect des jeux et des joueurs | Aucune injection dans un jeu, aucun contournement d'anti-triche ou de protection, aucun lien vers du piratage |
| Vie privée                      | Pas de mot de passe de plateforme dans Hurbex, données personnelles minimales, RGPD respecté                  |

**Identité du projet.** « Hurbex » est un nom provisoire. Logiciel gratuit, code source ouvert sous licence MIT. Dons envisagés après les premiers retours d'utilisateurs.

## 2. Objectifs et indicateurs de réussite

Hurbex réussit si un joueur peut désinstaller l'habitude d'ouvrir ses autres launchers, sur n'importe quel PC.

| Objectif                      | Indicateur                                             | Cible                                              |
| ----------------------------- | ------------------------------------------------------ | -------------------------------------------------- |
| Tous les jeux au même endroit | Jeux installés détectés automatiquement                | 100 % des jeux des 10 plateformes prises en charge |
| Lancer sans friction          | Temps entre l'ouverture d'Hurbex et le jeu qui démarre | Moins de 3 s d'action côté joueur                  |
| Lancer sans launcher visible  | Lancements sans fenêtre de launcher                    | Au moins 9 lancements sur 10 (hors mises à jour)   |
| Légèreté                      | RAM fenêtre ouverte au repos                           | ≤ 90 Mo                                            |
| Légèreté en jeu               | RAM en veille pendant une partie                       | ≤ 25 Mo, GPU libéré                                |
| Discrétion                    | CPU quand rien ne bouge                                | 0 % (aucune image dessinée)                        |
| Fluidité                      | Images par seconde pendant les animations              | 60 sur le PC de référence                          |
| Démarrage                     | Première image                                         | < 1 s sur SSD, < 2,5 s sur disque dur              |
| Poids                         | Taille de l'installateur                               | < 25 Mo                                            |
| Fiabilité                     | Sauvegardes de jeux perdues                            | Aucune                                             |
| Plaisir                       | Retour des testeurs « j'ai envie de l'ouvrir »         | Au moins 2 testeurs sur 3                          |

## 3. Utilisateurs cibles

Trois profils guident les choix ; le joueur exigeant est la référence, le PC modeste est la contrainte.

| Profil                   | Situation                                                                      | Ce qu'il attend d'Hurbex                                                                     |
| ------------------------ | ------------------------------------------------------------------------------ | -------------------------------------------------------------------------------------------- |
| Le joueur exigeant       | 100 jeux et plus sur 5 à 10 plateformes, joue tous les soirs, connaît Playnite | Tout voir, tout lancer vite, propriétés avancées, FPS, sauvegardes sûres, zéro risque de ban |
| Le joueur sur PC modeste | 4 Go de RAM, GPU intégré, chaque Mo compte                                     | Un launcher qui ne ralentit pas ses jeux et ferme les launchers gourmands                    |
| Le joueur en groupe      | Joue en ligne avec ses amis, vit sur Discord                                   | Voir qui joue, inviter, rejoindre, prévoir une partie, statut Discord                        |

**Concurrents de référence.** Playnite (gratuit, open source, toutes plateformes) et GOG Galaxy. Hurbex se distingue par le design et le plaisir d'usage, la gestion active de la mémoire des autres launchers, et le jeu entre amis intégré.

## 4. Périmètre

La v1 couvre tout ce qui marche sans serveur ; la v1.1 ajoute le compte et le social. Les exclusions sont des choix définitifs, pas des oublis.

**Inclus en v1 (20 décembre 2026)** : bibliothèque des jeux installés sur 10 plateformes + dossier local, lancement direct, launchers fermés automatiquement, badge de mise à jour, fiche et propriétés, sessions et récap, FPS et HUD, sauvegardes, recherche, collections, statistiques, profil local avec badges, barre des tâches et notifications Windows, statut Discord, paramètres, français et anglais, sons, mises à jour d'Hurbex.

**Inclus en v1.1 (\~ fin janvier 2027)** : connexion avec son compte Discord, profil en ligne, amis (dont amis Discord et Steam), chat, invitations, parties prévues, comptes de plateforme liés, wishlist avec meilleure offre légale, mode Étagère.

**Plus tard (après la v1.1)** : émulateurs (§6.13), sauvegardes cloud pour les jeux sans cloud de plateforme (§6.13), manette et mode TV, import de la bibliothèque (export: F-ST-06, v1), captures F12, images complètes (bannière, logo), médiathèque (BD), dons.

**Exclu définitivement**

| Exclusion                                                                           | Raison                                                                         |
| ----------------------------------------------------------------------------------- | ------------------------------------------------------------------------------ |
| Afficher les jeux possédés non installés                                            | Choix produit : Hurbex montre ce qui se joue maintenant                        |
| Télécharger ou installer des jeux                                                   | Les plateformes le font ; Hurbex les ouvre au bon endroit                      |
| Succès des plateformes                                                              | Remplacés par les badges et niveaux Hurbex                                     |
| Injection dans les jeux, contournement d'anti-triche, de connexion ou de protection | Risque de bannissement, conditions d'utilisation                               |
| Liens ou recherche vers des sites de piratage                                       | Illégal ; mettrait le projet open source en danger                             |
| Fournir, télécharger ou chercher des ROM, BIOS ou firmwares d'émulateurs            | Illégal ; seuls les fichiers du joueur sont utilisés                           |
| Scraping de sites                                                                   | Fragile et contraire aux conditions des boutiques ; API officielles à la place |
| Saisie de mots de passe de plateforme dans Hurbex                                   | Connexion uniquement sur les pages officielles                                 |
| Page « Performances » du launcher                                                   | Inutile : seules les performances du jeu comptent                              |
| macOS et Linux                                                                      | Windows 10 et 11 seulement                                                     |

## 5. Parcours principal d'un joueur

Le cœur du produit tient en une boucle : choisir, jouer, voir son récap, sans jamais passer par un autre launcher.

&#91;embedded content: parcours d'une partie · 7 étapes, 1 décision\]

La seule fois où une plateforme s'affiche, c'est quand un jeu exige une mise à jour ; sinon elle reste cachée puis se ferme après la partie.

## 6. Exigences fonctionnelles

Chaque exigence a un identifiant pour la suivre pendant le développement et la recette ; la colonne Version dit quand elle arrive.

### 6.1 Premier lancement

| ID      | Exigence                                                                                                                                                             | Version             |
| ------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------- |
| F-PL-01 | Écran d'accueil : « Commencer » sans compte, ou « Se connecter avec Discord »                                                                                              | v1 (compte en v1.1) |
| F-PL-02 | Analyse automatique des plateformes et d'un dossier de jeux choisi, avec progression visible                                                                         | v1                  |
| F-PL-03 | Choix de l'exécutable quand un jeu en a plusieurs                                                                                                                    | v1                  |
| F-PL-04 | Jaquette générée quand aucune info n'existe en ligne                                                                                                                 | v1                  |
| F-PL-05 | Connexion avec Discord (OAuth2 officiel : la page de connexion de Discord s'ouvre dans le navigateur, aucun mot de passe dans Hurbex). À la première connexion, le compte Hurbex est créé avec le pseudo et l'avatar Discord (modifiables), puis @username Hurbex unique (3 à 20 caractères, a-z 0-9 \_ .) et bio de 140 caractères | v1.1 |

### 6.2 Bibliothèque (accueil)

| ID      | Exigence                                                                                                                                                        | Version |
| ------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------- |
| F-BI-01 | Vue carrousel 3D en verre et vue grille, bascule avec V                                                                                                         | v1      |
| F-BI-02 | Mode Étagère (tranches de jeux)                                                                                                                                 | v1.1    |
| F-BI-03 | Tri : récents, plus joués, A → Z avec saut par lettre, « Ma disposition »                                                                                       | v1      |
| F-BI-04 | Filtres : Tous, Favoris, collections personnelles (création avec +), Masqués quand il y en a                                                                    | v1      |
| F-BI-05 | Résumé du jeu choisi : nom, genres, plateforme, description sur 3 lignes, heures, sessions, dernière fois, « Dernière partie : X FPS », « Où j'en étais »       | v1      |
| F-BI-06 | Lancer : bouton Jouer, Entrée, double-clic                                                                                                                      | v1      |
| F-BI-07 | Menu clic droit (aussi touche Menu, Maj+F10) : Jouer ou Mettre à jour, fiche, propriétés, sauvegardes, dossier, raccourci bureau, favori, masquer, désinstaller | v1      |
| F-BI-08 | Masquer un jeu avec « Annuler » pendant 5 s                                                                                                                     | v1      |
| F-BI-09 | Cartes inclinables vers le curseur avec reflet ; cartes déplaçables, ordre mémorisé                                                                             | v1      |
| F-BI-10 | Dé « Je sais pas à quoi jouer » (R)                                                                                                                             | v1      |
| F-BI-11 | Fond d'ambiance aux couleurs de la jaquette                                                                                                                     | v1      |
| F-BI-12 | Barre de raccourcis : Jouer, clic droit, recherche, lien vers tous les raccourcis                                                                               | v1      |
| F-BI-13 | Colonne des amis connectés                                                                                                                                      | v1.1    |

### 6.3 Recherche

| ID      | Exigence                                                                       | Version           |
| ------- | ------------------------------------------------------------------------------ | ----------------- |
| F-RE-01 | Une seule recherche, ouverte par / ou Ctrl K                                   | v1                |
| F-RE-02 | Trouve jeux (nom et genre), actions et amis ; Entrée lance le premier résultat | v1 (amis en v1.1) |

### 6.4 Lancement et plateformes

| ID      | Exigence                                                                                                                                                       | Version |
| ------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------- |
| F-LA-01 | Détection des jeux installés : Steam, Epic, GOG, Ubisoft Connect, EA app, Battle.net, Xbox, Riot Client, HoYoPlay, Rockstar Games Launcher, dossier local      | v1      |
| F-LA-02 | Surveillance des dossiers : un jeu installé apparaît, un jeu désinstallé disparaît, sans action                                                                | v1      |
| F-LA-03 | Lancement direct : exécutable quand le jeu démarre seul, sinon commande officielle de la plateforme cachée en arrière-plan                                     | v1      |
| F-LA-04 | Repli par jeu : « Ouvrir le launcher de la plateforme »                                                                                                        | v1      |
| F-LA-05 | Proposer de retirer les launchers du démarrage de Windows ; les lancer seulement quand un jeu l'exige                                                          | v1      |
| F-LA-06 | Fermer proprement le launcher après la partie, après la synchronisation des sauvegardes cloud ; jamais pendant un jeu, jamais un launcher ouvert par le joueur | v1      |
| F-LA-07 | Badge « MISE À JOUR » pour les jeux des plateformes qui l'indiquent ; Jouer devient « Mettre à jour » et ouvre la plateforme au bon endroit                    | v1      |
| F-LA-08 | Page Plateformes : par plateforme, jeux installés, dossier, inclure ou non, « Analyser à nouveau »                                                             | v1      |
| F-LA-09 | Liaison facultative des comptes (Steam, Battle.net, Epic) ou pseudo saisi à la main, pour le jeu en ligne                                                      | v1.1    |

### 6.5 Session de jeu

| ID      | Exigence                                                                                                                                 | Version |
| ------- | ---------------------------------------------------------------------------------------------------------------------------------------- | ------- |
| F-SE-01 | Animation de lancement, complète puis raccourcie après 5 parties, toujours passable (Espace, Échap, clic)                                | v1      |
| F-SE-02 | Veille pendant le jeu (ou fermeture, au choix) : rendu coupé, mémoire rendue à Windows                                                   | v1      |
| F-SE-03 | Temps de jeu et sessions enregistrés automatiquement                                                                                     | v1      |
| F-SE-04 | Récap de fin : durée, série de la semaine, FPS, XP, badge gagné, sauvegarde copiée, launcher fermé et mémoire libérée, « Où en es-tu ? » | v1      |
| F-SE-05 | FPS mesurés sans injection (PresentMon) ; HUD par-dessus le jeu, position réglable, Maj+F1                                               | v1      |

### 6.6 Fiche d'un jeu

| ID      | Exigence                                                                                                                                                                                                                                       | Version |
| ------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------- |
| F-FI-01 | Onglet Aperçu : description, captures, « Où j'en étais » modifiable, collections, emplacement et taille sur le disque                                                                                                                          | v1      |
| F-FI-02 | Onglet Sessions : dernières sessions avec durée et FPS, FPS moyen, 1 % bas, session moyenne et la plus longue                                                                                                                                  | v1      |
| F-FI-03 | Onglet Propriétés : exécutable, rendu, résolution, arguments, mode de lancement, administrateur, optimisations plein écran, compatibilité, scripts avant et après, « avant de lancer » (Ne pas déranger, HUD), masquer, vérifier, désinstaller | v1      |
| F-FI-04 | Onglet Sauvegardes : copie après chaque session, copie manuelle, restauration confirmée avec copie de sécurité préalable, garder 5, 10 ou 20 copies                                                                                            | v1      |
| F-FI-05 | Modifier la fiche : nom affiché, jaquette parmi plusieurs propositions ou image importée, genres                                                                                                                                               | v1      |

### 6.7 Statistiques, profil et badges

| ID      | Exigence                                                                                                                                   | Version |
| ------- | ------------------------------------------------------------------------------------------------------------------------------------------ | ------- |
| F-ST-01 | Statistiques : temps total, sessions, jeux, calendrier d'activité, semaine, jeux les plus joués (ouvrent la fiche), jour et heure préférés | v1      |
| F-ST-02 | Profil : niveau, titre, barre d'XP, explication des gains d'XP (+10/heure, +50/partie entre amis, +100 à +500/badge, +30/série de jours)   | v1      |
| F-ST-03 | Badges débloqués et à débloquer avec progression, dont un badge secret                                                                     | v1      |
| F-ST-04 | Vitrine de 3 jeux et activité récente                                                                                                      | v1      |
| F-ST-05 | Pseudo, bio, statut, photo modifiables ; comptes de jeu liés affichés                                                                      | v1.1    |
| F-ST-06 | Export of the player's data: library, playtime, sessions, notes and collections, as JSON (everything) and CSV (sessions, for a spreadsheet), saved where the player chooses. Local, no network | v1 |
| F-ST-07 | Share card: a PNG picture of the profile (name, level, title, playtime, top 3 games, badges) saved or copied to the clipboard, to send to friends. Made on the PC, no network | v1 |
| F-ST-08 | Share link: a public profile page online (needs an account and Supabase), with what the player chooses to show | v1.1 |

### 6.8 Amis

| ID      | Exigence                                                                                                                                                                      | Version |
| ------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------- |
| F-AM-01 | Hub : demandes d'ami, « En jeu maintenant » (jeu, depuis quand, badge « T'invite », Rejoindre, Message, Profil), tous les amis, parties prévues, activité des amis            | v1.1    |
| F-AM-02 | Ajouter un ami par pseudo ; accepter ou refuser une demande                                                                                                                   | v1.1    |
| F-AM-03 | Amis Discord : importés automatiquement si Discord accorde l'accès Social SDK (scope `relationships.read`) ; sinon, suggestions des joueurs Hurbex qui partagent un serveur Discord avec toi (scope `guilds`). Amis Steam via le compte Steam lié. Dans tous les cas : « Ajouter » s'ils utilisent Hurbex, sinon « Inviter sur Hurbex » (lien d'invitation) | v1.1 |
| F-AM-04 | Panneau d'ami, onglet Profil : Rejoindre, pseudos de plateforme, jeux installés en commun avec Inviter, prévoir une partie (rappel 15 min avant pour les deux), temps comparé | v1.1    |
| F-AM-05 | Panneau d'ami, onglet Messages : chat et invitations (Rejoindre, Plus tard) ; le chat ne s'ouvre que sur demande                                                              | v1.1    |
| F-AM-06 | Rejoindre : lance le bon jeu directement quand il est installé                                                                                                                | v1.1    |

### 6.9 Notifications et barre des tâches

| ID      | Exigence                                                                                                                                                                | Version               |
| ------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------- |
| F-NO-01 | Panneau de notifications filtrable (Tout, Invitations, Amis, Système), « Tout marquer comme lu », actions directes                                                      | v1 (sociales en v1.1) |
| F-NO-02 | La croix réduit Hurbex dans la barre des tâches (réglable : Réduire ou Quitter), avec une notification la première fois                                                 | v1                    |
| F-NO-03 | Clic sur l'icône : ouvrir ; clic droit : profil, 3 derniers jeux, ligne « launchers ouverts pour rien » si besoin, Amis, Notifications, Hors ligne, Paramètres, Quitter | v1                    |
| F-NO-04 | Notifications Windows pour les invitations et les promos quand Hurbex est réduit                                                                                        | v1.1                  |
| F-NO-05 | Une seule instance ; liens hurbex:// pour lancer un jeu ; raccourcis bureau                                                                                             | v1                    |
| F-NO-06 | Statut Discord « Joue à X · via Hurbex », désactivable                                                                                                                  | v1                    |

### 6.10 Wishlist

| ID      | Exigence                                                                                                                                        | Version |
| ------- | ----------------------------------------------------------------------------------------------------------------------------------------------- | ------- |
| F-WI-01 | Ajouter un jeu par son seul nom                                                                                                                 | v1.1    |
| F-WI-02 | Meilleure offre légale trouvée automatiquement : prix, boutique, plus bas historique, bouton « Voir l'offre » ; source GG.deals citée avec lien | v1.1    |
| F-WI-03 | Alertes de sortie et de promo, par jeu                                                                                                          | v1.1    |
| F-WI-04 | Wishlist visible par les amis (réglable), mention « Aya le veut aussi »                                                                         | v1.1    |

### 6.11 Paramètres et modes

| ID      | Exigence                                                                                                                                                                                                    | Version             |
| ------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------- |
| F-PA-01 | Bibliothèque : affichage (Coverflow ou Étagère), plateformes, dossiers, copie des sauvegardes, jeux masqués, détection au démarrage, infos en ligne                                                         | v1                  |
| F-PA-02 | Animations : un seul réglage (Complètes, Réduites, Aucune), choisi seul sur PC modeste ; fond d'ambiance et sa force ; sons d'interface                                                                     | v1                  |
| F-PA-03 | Jeu : quand un jeu se lance (En veille ou Fermer), HUD par défaut et sa position, récap, launchers seulement si besoin, les fermer après la partie, bouton fermer, démarrer hors ligne, lancer avec Windows | v1                  |
| F-PA-04 | Amis et confidentialité : qui peut m'inviter, montrer à quoi je joue, partager badges, statut Discord, wishlist visible                                                                                     | v1 (social en v1.1) |
| F-PA-05 | Raccourcis clavier listés                                                                                                                                                                                   | v1                  |
| F-PA-06 | Mode hors ligne : pastille EN LIGNE / HORS LIGNE, bandeau explicatif, tout le local reste utilisable                                                                                                        | v1                  |
| F-PA-07 | Langue : français et anglais                                                                                                                                                                                | v1                  |

### 6.12 Cas difficiles et petits plaisirs

| ID      | Exigence                                                                                             | Version |
| ------- | ---------------------------------------------------------------------------------------------------- | ------- |
| F-CD-01 | Exécutable introuvable : chercher automatiquement, choisir le fichier, retirer le jeu (avec Annuler) | v1      |
| F-CD-02 | Jeu sans infos : jaquette générée, choix ou import d'image                                           | v1      |
| F-CD-03 | Bibliothèque vide : choisir un autre dossier, ajouter un jeu à la main                               | v1      |
| F-CD-04 | Jeu fermé aussitôt : relancer en DirectX 11, en administrateur, voir les propriétés                  | v1      |
| F-CD-05 | Easter eggs : code Konami (mode arcade), logo cliqué 5 fois                                          | v1      |

### 6.13 Plus tard : émulateurs et sauvegardes cloud

Ces deux fonctions sont prévues après la v1.1. L'architecture est pensée pour les accueillir sans rien casser.

**Émulateurs**

| ID      | Exigence                                                                                                                                                            | Version   |
| ------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------- |
| F-EM-01 | Les jeux jouables par émulateur apparaissent dans la bibliothèque comme les autres (jaquette, fiche, temps de jeu, collections)                                     | Plus tard |
| F-EM-02 | Le joueur choisit l'exécutable de chaque émulateur (Dolphin, RetroArch, PCSX2, DuckStation, PPSSPP…) et ses dossiers de jeux par console                            | Plus tard |
| F-EM-03 | Détection des jeux par extension de fichier (.iso, .chd, .rvz, .nds, .gba, .m3u pour les jeux à plusieurs disques…), avec surveillance des dossiers                 | Plus tard |
| F-EM-04 | Jouer lance l'émulateur avec le jeu en une seule action (ex. `Dolphin.exe -b -e "{rom}"`, `retroarch.exe -L <cœur>.dll "{rom}"`), en plein écran si demandé         | Plus tard |
| F-EM-05 | Chaque émulateur est décrit par un profil (exécutable, modèle de commande, consoles, extensions, dossiers de sauvegarde) : ajouter un émulateur = ajouter un profil | Plus tard |
| F-EM-06 | Par jeu : choisir un autre émulateur ou un autre cœur RetroArch, ajouter des arguments                                                                              | Plus tard |
| F-EM-07 | Étiquette de console sur la jaquette (« GameCube · Dolphin ») et infos IGDB pour la bonne console                                                                   | Plus tard |
| F-EM-08 | Copie des sauvegardes de l'émulateur (cartes mémoire, sauvegardes d'état) comme pour les autres jeux                                                                | Plus tard |
| F-EM-09 | Hurbex ne fournit, ne télécharge, ne cherche et ne pointe vers aucune ROM, BIOS ou firmware                                                                         | Toujours  |

**Sauvegardes cloud** (seulement pour les jeux sans cloud de plateforme : dossier local, émulateurs, boutiques sans synchro)

| ID      | Exigence                                                                                                             | Version   |
| ------- | -------------------------------------------------------------------------------------------------------------------- | --------- |
| F-SC-01 | Option facultative, désactivée par défaut, qui demande un compte                                                     | Plus tard |
| F-SC-02 | Envoi après la copie locale de fin de session, seulement si la sauvegarde a changé (empreinte) ; fichiers compressés | Plus tard |
| F-SC-03 | Jamais pour un jeu déjà synchronisé par son launcher (Steam Cloud…)                                                  | Plus tard |
| F-SC-04 | Restauration avec copie de sécurité préalable ; en cas de conflit entre deux PC, le joueur choisit                   | Plus tard |
| F-SC-05 | Garder les 2 ou 3 dernières versions par jeu, quota par joueur affiché                                               | Plus tard |

Stockage prévu : Supabase Storage (fichiers dans un dossier privé par joueur, règles d'accès), la base ne gardant que l'index (jeu, date, taille, empreinte). L'offre gratuite donne environ 1 Go de fichiers par projet et environ 50 Mo par fichier (à revérifier) ; au-delà, offre payante ou stockage moins cher (Cloudflare R2, Backblaze B2) derrière la même interface.

## 7. Exigences non fonctionnelles

Les budgets de performance sont des exigences au même titre qu'une fonction : une version qui les dépasse ne sort pas.

| ID       | Domaine        | Exigence                                                                                                                   |
| -------- | -------------- | -------------------------------------------------------------------------------------------------------------------------- |
| NF-PE-01 | Performance    | RAM ≤ 90 Mo visés fenêtre ouverte au repos (marge acceptée jusqu'à 140 Mo, décision du 24/11/2026) ; ≤ 25 Mo réduit ou en veille                                                         |
| NF-PE-02 | Performance    | 0 % CPU et aucune image dessinée quand rien ne bouge ; 60 images/s pendant les animations                                  |
| NF-PE-03 | Performance    | Première image < 1 s sur SSD, < 2,5 s sur disque dur ; installateur < 25 Mo                                                |
| NF-PE-04 | Performance    | Mode PC modeste automatique : flou en temps réel et inclinaison coupés                                                     |
| NF-CO-01 | Compatibilité  | Windows 10 et 11, 64 bits ; 2 cœurs, 4 Go de RAM, GPU Direct3D 11 niveau 10_0                                              |
| NF-CO-02 | Compatibilité  | Installation par utilisateur, sans droits administrateur                                                                   |
| NF-AC-01 | Accessibilité  | Tout est utilisable au clavier ; vrais boutons et liens, libellés pour les lecteurs d'écran                                |
| NF-AC-02 | Accessibilité  | Respect du réglage Windows « réduire les animations » ; contraste du texte d'au moins 4,5:1                                |
| NF-IN-01 | Langues        | Aucun texte en dur ; français et anglais complets                                                                          |
| NF-SE-01 | Sécurité       | Aucune clé secrète dans l'appli ni dans le dépôt public ; appels aux API par une fonction serveur                          |
| NF-SE-02 | Sécurité       | Aucun mot de passe de plateforme saisi dans Hurbex ; connexions sur les pages officielles                                  |
| NF-SE-03 | Sécurité       | Aucune injection dans un jeu ; aucun contournement d'anti-triche, de connexion ou de protection                            |
| NF-VP-01 | Vie privée     | RGPD : politique de confidentialité, suppression du compte en un clic, hébergement dans l'UE, données minimales (de Discord : identifiant, pseudo, avatar, e-mail si fourni)            |
| NF-VP-02 | Vie privée     | Rapports de plantage envoyés uniquement après accord du joueur                                                             |
| NF-FI-01 | Fiabilité      | Aucune sauvegarde de jeu écrasée sans copie de sécurité ; base locale en mode WAL                                          |
| NF-FI-02 | Fiabilité      | Hors ligne, tout le local reste utilisable ; le social se rétablit seul au retour du réseau                                |
| NF-MA-01 | Maintenabilité | Code open source MIT ; tests automatiques, CI, avertissements traités comme des erreurs                                    |
| NF-LE-01 | Légal          | Licences des bibliothèques, polices (OFL) et sons listées ; conditions des API respectées (citation de GG.deals avec lien) |

## 8. Charte graphique et interactions

Noir et blanc, et la seule couleur vient des jaquettes : c'est le jeu qui habille l'interface. La [maquette](https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi) fait référence.

| Élément            | Règle                                                                                               |
| ------------------ | --------------------------------------------------------------------------------------------------- |
| Couleurs           | Fond #000, surfaces #0b0b0b et #161616, lignes #262626, texte #f2f2f2, texte discret #a3a3a3        |
| Couleur d'ambiance | Le fond reprend les couleurs de la jaquette du jeu choisi, force réglable                           |
| Polices            | Anybody (titres, étirée à 125 %), Rubik (texte), Oxanium (chiffres et libellés) ; licence OFL       |
| Jaquettes          | Effet verre avec reflets variés, coins arrondis, reflet qui suit la souris                          |
| Animations         | Durées 140, 260, 600 et 900 ms ; courbes « sortie douce » et « rebond » ; rien ne bouge sans raison |
| Icônes             | Trait fin, sans emoji                                                                               |

**Interactions de référence**

- **Lancer** : double-clic, Entrée ou bouton Jouer.
- **Agir** : clic droit sur une jaquette, ou touche Menu.
- **Chercher** : / ou Ctrl K, une seule recherche.
- **Ranger** : glisser une carte pour la déplacer ; elle penche vers le curseur au survol.
- **Raccourcis** : flèches (parcourir), F (favori), R (au hasard), V (grille ou carrousel), Maj+F1 (HUD), Échap (fermer).
- **Retour** : chaque action importante confirme par un message bref, avec « Annuler » quand elle est réversible.
- **Panneaux** : le chat et la fiche d'un ami s'ouvrent en panneau latéral, fermé par Échap ou un clic à côté.

## 9. Architecture technique et sources de données

Une application native C++20 en un seul processus ; le détail et les justifications sont dans la [stack technique](https://claude.ai/artifact/NpqvqJ26m8S2Pzy3YCrQJE).

| Couche                | Choix                                                                                          |
| --------------------- | ---------------------------------------------------------------------------------------------- |
| Langage               | C++20, compilateur MSVC (Build Tools) ; Rust éventuel plus tard ; pas d'assembleur             |
| Interface             | RmlUi (HTML/CSS natif, MIT), rendu officiel Win32 + Direct3D 11, rendu à la demande            |
| Fenêtre et système    | Win32 : fenêtre sans bordure, barre des tâches, notifications, instance unique                 |
| Données locales       | SQLite en mode WAL                                                                             |
| Données en ligne      | Supabase gratuit (région UE) : comptes, amis, messages, fonctions serveur qui gardent les clés |
| Réseau                | WinHTTP (TLS de Windows), WebSocket, JSON avec yyjson                                          |
| Images et son         | WIC pour les images, miniaudio pour les sons                                                   |
| Mesure des FPS        | PresentMon (traces ETW, sans injection)                                                        |
| Mises à jour d'Hurbex | WinSparkle, paquets signés                                                                     |
| Outils                | VS Code, CMake + Ninja, vcpkg, Git et GitHub Actions, Tracy, RenderDoc, Claude Code            |

**Sources de données** (aucun scraping)

| Donnée                                                       | Source                                                                                       |
| ------------------------------------------------------------ | -------------------------------------------------------------------------------------------- |
| Jeux installés, dossiers, exécutables, mises à jour requises | Fichiers locaux de chaque plateforme                                                         |
| Fiches (description, genres, captures)                       | API de la boutique Steam (texte en français, sans clé), IGDB en secours (compte Twitch)      |
| Jaquettes, logos, bannières                                  | SteamGridDB                                                                                  |
| Prix et promos                                               | GG.deals (cité avec lien)                                                                    |
| Emplacements des sauvegardes                                 | Manifeste communautaire de Ludusavi                                                          |
| Compte Hurbex, amis Discord | Discord OAuth2 via Supabase Auth (`identify`, `guilds` ; `relationships.read` seulement si l'accès Social SDK est accordé) |
| Amis Steam, identité de plateforme                           | Steam (connexion officielle, profils publics), Battle.net (OAuth 2.0), Epic Account Services |
| Temps de jeu, sessions, FPS                                  | Mesurés par Hurbex                                                                           |

Toutes les réponses sont mises en cache : une fiche ou une jaquette n'est téléchargée qu'une fois.

### 9.1 Architecture modulaire

Architecture en couches « ports et adaptateurs » : un cœur pur au centre, et tout ce qui touche Windows, le disque, le réseau ou une plateforme se branche dessus par une interface. Ajouter une plateforme, c'est ajouter un dossier ; changer de base de données, c'est changer un adaptateur.

&#91;embedded content: architecture modulaire · 4 couches, plateformes en modules\]

**Règles qui gardent le code maintenable**

1. **Les dépendances descendent seulement** : Interface → Services → Cœur. Le cœur n'inclut rien de Windows, de RmlUi ni de SQLite. Chaque couche est une bibliothèque CMake séparée, donc un mauvais `#include` ne compile pas.
2. **Une plateforme = un module** qui implémente `IPlatform` : `detect()`, `launch()`, `needsUpdate()`, `launcherProcess()`, `closeLauncher()`. Elle s'inscrit dans un registre au démarrage ; le reste du code ne connaît pas son nom.
3. **Les modules se parlent par événements** (`JeuDetecte`, `PartieCommencee`, `PartieTerminee`, `SauvegardeCopiee`…) via le bus, pas en s'appelant directement. Le récap écoute `PartieTerminee` ; les sauvegardes aussi ; aucun ne connaît l'autre.
4. **L'interface n'a pas de logique** : chaque écran suit le modèle MVVM : la Vue (fichiers RML/RCSS), un modèle de vue (données + actions) lié par la liaison de données de RmlUi, et le Modèle (services et cœur).
5. **Un module optionnel peut manquer** : sans le module Social (v1.1), Hurbex compile et marche ; les écrans amis se cachent.
6. **Chaque module a ses tests** avec de faux adaptateurs (faux dossiers Steam, fausse base), donc on teste sans lancer Windows ni un vrai jeu.

| Module (dossier `src/`)                                                          | Rôle                                                                   | Dépend de          |
| -------------------------------------------------------------------------------- | ---------------------------------------------------------------------- | ------------------ |
| `core/`                                                                          | Types du domaine, règles, interfaces, bus d'événements                 | Rien               |
| `services/library`, `launch`, `sessions`, `saves`, `metadata`, `social`          | Logique de chaque fonction                                             | `core`             |
| `platforms/steam`, `epic`, `gog`, … `local`                                      | Détection, lancement, mise à jour, launcher de chaque plateforme       | `core`             |
| `platforms/emulators` (plus tard)                                                | Jeux par émulateur, décrits par des profils `assets/emulators/*.json`  | `core`             |
| `adapters/sqlite`, `http`, `images`, `audio`, `presentmon`, `discord`, `windows` | Accès techniques                                                       | `core`             |
| `ui/`                                                                            | Modèles de vue et liaison RmlUi                                        | `services`, `core` |
| `app/`                                                                           | Assemble tout au démarrage (seul endroit qui connaît tous les modules) | Tout               |

Les modules sont compilés dans l'exécutable (pas de DLL) : plus simple, plus rapide au démarrage, aucun surcoût en mémoire.

## 10. Modèle de données

Presque tout vit sur le PC du joueur ; le serveur ne garde que ce qui doit être partagé avec les amis.

**Base locale (SQLite, dans `%LOCALAPPDATA%\Hurbex`)**

| Table                             | Contenu principal                                                                                                                     |
| --------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------- |
| `platforms`                       | Plateforme, détectée ou non, dossier, incluse ou non, lancée par Hurbex ou par le joueur                                              |
| `games`                           | Nom, plateforme, identifiant plateforme, dossier, exécutable, commande de lancement, mise à jour requise, masqué, favori, ordre perso |
| `game_props`                      | Arguments, rendu, résolution, mode de lancement, administrateur, compatibilité, scripts avant/après, options « avant de lancer »      |
| `metadata`                        | Description, genres, date, captures, jaquette choisie ou importée, date de mise en cache                                              |
| `sessions`                        | Jeu, début, fin, durée, FPS moyen, 1 % bas, mémoire libérée                                                                           |
| `notes`                           | « Où j'en étais » par jeu                                                                                                             |
| `collections`, `collection_games` | Collections personnelles et leurs jeux                                                                                                |
| `saves`                           | Copies de sauvegarde : jeu, date, taille, auto ou manuelle, chemin                                                                    |
| `badges`, `xp_events`             | Badges débloqués, progression, gains d'XP                                                                                             |
| `settings`                        | Tous les réglages                                                                                                                     |

**Base en ligne (Supabase, v1.1)**

| Table         | Contenu principal                                                                     |
| ------------- | ------------------------------------------------------------------------------------- |
| `profiles`    | @username, bio, photo, statut, niveau, comptes de plateforme liés (pseudos seulement) |
| `friendships` | Demandes et amitiés, avec leur état                                                   |
| `presence`    | Jeu en cours et depuis quand (si le joueur le partage)                                |
| `messages`    | Messages entre deux amis                                                              |
| `invites`     | Invitations à jouer et leur réponse                                                   |
| `plans`       | Parties prévues : amis, jeu, créneau                                                  |
| `wishlist`    | Jeux voulus, visibilité pour les amis, alertes                                        |

Chaque table en ligne est protégée par des règles d'accès : un joueur ne lit que ses données et ce que ses amis partagent.

## 11. Contraintes, planning et livrables

Un développeur débutant qui code avec l'IA, 0 € de budget et un PC modeste : le planning est serré, donc chaque semaine a sa coupe prévue. Le détail des tâches est dans le [plan de travail](https://claude.ai/artifact/GHAs57bfrBNAPF2xvyUgnD).

**Contraintes**

- **Compétences** : C++ débutant, Rust inconnu ; code écrit avec Claude Code, règles dans `AGENTS.md`.
- **Matériel** : le PC de développement, modeste, sert aussi de PC de référence ; compilations lourdes sur GitHub Actions.
- **Budget** : 0 € ; uniquement des outils et offres gratuites. Certificat de signature plus tard si possible.
- **Rythme** : environ 20 à 25 heures par semaine.

**Planning**

| Semaine | Dates               | Contenu                                                | Critère de fin                                      |
| ------- | ------------------- | ------------------------------------------------------ | --------------------------------------------------- |
| 1       | 26 oct. – 1er nov.  | Installation, dépôt, fenêtre RmlUi                     | Fenêtre en moins de 1 s, aucun avertissement        |
| 2       | 2 – 8 nov.          | Prototype de l'accueil                                 | 60 images/s, ≤ 90 Mo, 0 % CPU immobile              |
| 3       | 9 – 15 nov.         | Base, Steam, Epic, GOG, local, lancement, temps de jeu | Tes vrais jeux se lancent sans launcher visible     |
| 4       | 16 – 22 nov.        | 7 autres plateformes, launchers fermés, mises à jour   | Chaque plateforme lance au moins un jeu             |
| 5       | 23 – 29 nov.        | Fiche, clic droit, collections, recherche, jaquettes   | N'importe quel jeu lancé en moins de 3 s            |
| 6       | 30 nov. – 6 déc.    | Récap, FPS, HUD, sauvegardes, barre des tâches         | Une soirée sans autre launcher, restauration testée |
| 7       | 7 – 13 déc.         | Paramètres, langues, sons, stats, profil, Discord      | Chaque écran conforme à la maquette en FR et EN     |
| 8       | 14 – 20 déc.        | Bêta, installateur, mises à jour, sortie               | Budgets tenus sur 3 PC, aucun plantage connu        |
| v1.1    | \~ 4 semaines après | Compte, amis, chat, wishlist, Étagère                  | Tout reste utilisable si le serveur est coupé       |

**Livrables**

- Hurbex v1.0 : installateur Windows et code source sur GitHub (MIT), le 20 décembre 2026.
- Page GitHub : présentation, captures, installation, licences des polices, sons et API.
- Politique de confidentialité (avant la v1.1).
- Hurbex v1.1 vers fin janvier 2027.

## 12. Critères de recette

La v1 est acceptée quand ces scénarios passent tous sur 3 PC modestes, de bout en bout, sans aide.

- [ ] Installer Hurbex sans droits administrateur ; première analyse : tous les jeux installés des plateformes présentes apparaissent avec une jaquette
- [ ] Installer puis désinstaller un jeu depuis sa plateforme : il apparaît puis disparaît seul, son temps de jeu est gardé
- [ ] Lancer un jeu Steam, Epic, Battle.net et Riot par double-clic : aucune fenêtre de launcher ne s'affiche (hors mise à jour)
- [ ] Jouer 30 minutes : Hurbex reste à 25 Mo ou moins, le récap affiche la bonne durée, les FPS, la sauvegarde copiée et la mémoire libérée
- [ ] Restaurer une ancienne sauvegarde : le jeu la charge, et la sauvegarde précédente existe toujours en copie
- [ ] Un jeu Steam qui demande une mise à jour affiche le badge, et « Mettre à jour » ouvre Steam au bon endroit
- [ ] Retrouver un jeu parmi 100 avec / ou Ctrl K et le lancer en moins de 3 secondes
- [ ] Masquer un jeu, annuler, le masquer à nouveau, le retrouver dans « Masqués »
- [ ] Fermer la fenêtre : Hurbex passe dans la barre des tâches ; relancer un jeu récent depuis son menu
- [ ] Couper Internet : tout le local marche, le bandeau hors ligne s'affiche ; au retour, tout se rétablit
- [ ] Fenêtre ouverte immobile : 0 % CPU et ≤ 90 Mo pendant 10 minutes ; carrousel à 60 images/s
- [ ] Passer l'interface en anglais : aucun texte français restant
- [ ] Activer « réduire les animations » dans Windows : Hurbex le respecte
- [ ] Tout faire au clavier, de l'accueil au lancement d'un jeu

**Pour la v1.1 en plus** : se connecter avec Discord, retrouver ses amis Discord, ajouter un ami, voir qu'il joue, le rejoindre sur le bon jeu, prévoir une partie et recevoir le rappel, ajouter un jeu à la wishlist et voir sa meilleure offre légale, supprimer son compte.

## 13. Risques

Le risque principal est le délai ; chaque risque a son plan B décidé à l'avance.

| Risque                                                                        | Impact                  | Plan B                                                                                    |
| ----------------------------------------------------------------------------- | ----------------------- | ----------------------------------------------------------------------------------------- |
| Effet de verre et carrousel 3D trop lourds sur PC modeste                     | Budgets non tenus       | Verre opaque teinté, 7 jaquettes visibles au lieu de 9                                    |
| Apprentissage du C++ plus lent que prévu                                      | Retard                  | Statistiques, dé et badges repoussés en v1.1                                              |
| Une plateforme résiste à la détection ou au lancement direct (Xbox, Rockstar) | Plateforme absente      | Report en v1.1 ; jeux ajoutables via le dossier local ; repli « ouvrir le launcher »      |
| Fermer un launcher trop tôt coupe une synchro cloud                           | Sauvegarde perdue       | Attendre le signal de fin de synchro ; sinon délai de sécurité et option désactivable     |
| PresentMon demande des droits                                                 | Pas de FPS              | FPS et HUD en option, activés une fois avec accord                                        |
| Conditions d'une API (IGDB, GG.deals, SteamGridDB) qui changent               | Infos ou prix manquants | Cache local, jaquette générée, source de remplacement                                     |
| Offre gratuite Supabase (pause après 1 semaine sans activité, limites)        | Social indisponible     | Tout le local continue de marcher ; passage à une offre payante ou à PocketBase si besoin |
| Discord refuse l'accès Social SDK (lecture de la liste d'amis) | Pas d'import automatique des amis | Suggestions par serveurs Discord communs, ajout par pseudo et lien d'invitation |
| Code généré par l'IA difficile à maintenir                                    | Projet bloqué           | Petits pas, explications systématiques, tests, `AGENTS.md` et journal tenus               |
| Nom « Hurbex » déjà pris                                                      | Changement de nom       | Vérifier marque et domaine avant la sortie ; nom provisoire jusque-là                     |

## 14. Glossaire et documents liés

| Terme                      | Sens                                                                       |
| -------------------------- | -------------------------------------------------------------------------- |
| Launcher                   | Programme d'une plateforme (Steam, Epic…) qui installe et lance ses jeux   |
| Lancement direct           | Lancer un jeu sans afficher son launcher                                   |
| Veille                     | État d'Hurbex pendant un jeu : fenêtre cachée, rendu coupé, mémoire rendue |
| Récap                      | Écran de fin de partie avec durée, FPS, XP, badges                         |
| HUD                        | Petit affichage des FPS par-dessus le jeu                                  |
| 1 % bas                    | FPS des 1 % d'images les plus lentes ; révèle les saccades                 |
| Coverflow, Étagère, Grille | Les trois façons d'afficher la bibliothèque                                |
| Budget                     | Limite de mémoire, de CPU ou de temps à ne pas dépasser                    |
| PC de référence            | Le PC modeste sur lequel les budgets sont mesurés                          |
| Fonction serveur           | Petit programme en ligne qui garde les clés d'API secrètes                 |

**Documents liés**

- [Maquette interactive](https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi) : référence visuelle de chaque écran
- [Stack technique](https://claude.ai/artifact/NpqvqJ26m8S2Pzy3YCrQJE) : choix techniques et budgets
- [Plan de projet](https://claude.ai/artifact/BH7HNVc4fCfwoeYcgjtsJu) : méthode, outils, apprentissage, décisions
- [Plan de travail](https://claude.ai/artifact/GHAs57bfrBNAPF2xvyUgnD) : tâches semaine par semaine, comptes à créer, `AGENTS.md` de départ
