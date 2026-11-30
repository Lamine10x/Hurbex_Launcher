[English](decisions.md) · **Français**

# Décisions

Les choix importants du projet, avec leur date et leur raison. Avant de remettre l'un d'eux en
question, lis pourquoi il a été pris ; pour en changer un, ouvre d'abord une issue. Les nouvelles
décisions s'ajoutent à la fin de leur section.

## Produit

| Date | Décision | Pourquoi |
|---|---|---|
| 2026-10 | Montrer **seulement les jeux installés**, jamais la liste des jeux possédés | Hurbex montre ce qui se joue maintenant ; il n'a pas besoin de compte de boutique |
| 2026-10 | **Lancement direct** : l'exécutable du jeu quand c'est possible, sinon la commande officielle de la boutique cachée en arrière-plan ; jamais de contournement de connexion, d'anti-triche ou de protection | Le but est zéro launcher visible, sans aucun risque de bannissement |
| 2026-10 | **Launchers au minimum** : retirés du démarrage de Windows sur demande, fermés après la partie (après la synchro cloud), jamais pendant un jeu ni quand le joueur les a ouverts | De la mémoire pour les jeux ; ne jamais perdre une sauvegarde cloud |
| 2026-10 | **Badge de mise à jour** pour les boutiques qui l'indiquent dans leurs fichiers locaux ; Jouer devient « Mettre à jour » et ouvre la boutique sur la bonne page | Le seul moment où une fenêtre de boutique est utile |
| 2026-10 | Succès des boutiques retirés, remplacés par les **badges et niveaux Hurbex** (+10 XP par heure, +50 par partie entre amis, +100 à +500 par badge, +30 par série de jours) | Pareil pour toutes les boutiques |
| 2026-10 | Seulement les performances du jeu (HUD, derniers FPS, FPS par session, récap) ; **pas de page « Performances »** pour le launcher lui-même | Seules les performances du jeu comptent pour le joueur |
| 2026-10 | **Sauvegardes** : une copie locale après chaque session, restauration toujours précédée d'une copie de sécurité, garder 5/10/20 copies | Une sauvegarde ne doit jamais être perdue |
| 2026-10 | Wishlist avec la meilleure offre **légale** (GG.deals, cité avec un lien) ; ni recherche ni lien vers des sites de piratage | Légal, et protège le projet open source |
| 2026-10 | Comptes de boutique : liaison **facultative**, seulement par les connexions officielles (Steam OpenID, Battle.net OAuth, Epic Account Services), ou un pseudo saisi à la main ; jamais de mot de passe dans Hurbex | Vie privée et confiance |
| 2026-10 | Infos des jeux par **API officielles seulement** (API de la boutique Steam, IGDB, SteamGridDB), gardées en cache local ; aucun scraping | Fiable et respecte les conditions des boutiques |
| 2026-10 | Anglais et français dès la v1 | Les premiers joueurs parlent les deux |
| 2026-11-10 | **Connexion avec Discord uniquement** (OAuth2 via Supabase Auth, dans le navigateur), à la place des codes par e-mail. *Élargie le 2026-11-27, voir plus bas* | Les joueurs l'ont déjà, les amis viennent avec, aucun mot de passe à gérer |
| 2026-11-10 | Amis Discord importés seulement si Discord accorde l'accès Social SDK (`relationships.read`) ; sinon suggestions par serveurs Discord communs (`guilds`), ajout par pseudo et lien d'invitation | Discord limite l'accès à la liste d'amis |
| 2026-11-27 | **Deux façons de se connecter**, toutes deux par Supabase Auth : Discord (la plus simple, recommandée) ou un **e-mail et un mot de passe**. Protection de base d'abord (confirmation de l'e-mail, 8 caractères minimum, limites de tentatives de Supabase) ; sécurité renforcée plus tard | Tous les joueurs n'utilisent pas Discord. Supabase Auth ne garde qu'une empreinte du mot de passe, Hurbex ne le garde jamais |
| 2026-11-30 | **Liens de boutiques seulement** : boutiques officielles intégrées et liens HTTPS personnalisés gardés localement ; ouverture dans le navigateur, sans intégrer les pages ni installer les jeux | Les boutiques gardent la responsabilité de leurs sites, connexions et installations ; Hurbex reste léger |
| 2026-11-30 | Afficher la date/heure locale et le pourcentage/l'état de charge si Windows signale une batterie | Information utile d'un coup d'œil, sans interrogation permanente ni batterie inutile sur un PC fixe |
| 2026-11-30 | **Fonds fixes d'abord** : convertir l'image locale choisie en 1920 × 1080 ; reporter les vidéos jusqu'à l'évaluation de leur coût au repos en CPU, GPU et mémoire | Personnaliser sans compromettre le rendu à la demande ni ajouter de dépendance vidéo |
| 2026-11-30 | **Panneau d'actualités repliable sur l'Accueil** : récupérer les flux RSS/Atom publics seulement à l'ouverture, afficher titre/source/date, ouvrir l'article original dans le navigateur et garder un cache local | Des actualités sans scraping ni republication du texte, sans masquer le carrousel par défaut |
| 2026-11-30 | **Tableau de bord Actu Geek** : une page dédiée dans la navigation avec des widgets Hardware, Jeux vidéo, Comics, Anime/Manga, Films et Tech activables individuellement ; choix mémorisés localement et titres RSS/Atom publics | Chaque joueur peut privilégier ses sujets sans copier le texte des articles ni ajouter de dépendance |

## Technique

| Date | Décision | Pourquoi |
|---|---|---|
| 2026-10 | **C++20** pour tout le launcher (MSVC) ; Rust possible plus tard pour un module isolé qui lit des données non fiables ; pas d'assembleur | Même vitesse et même mémoire que Rust, mais les meilleures briques d'interface et Windows sont en C++. L'assembleur n'apporte rien à un programme qui attend surtout le GPU, le disque et le réseau |
| 2026-10 | **RmlUi** pour l'interface (proche du HTML/CSS, MIT), backend officiel Win32 + Direct3D 11 | Le seul moteur léger qui fait le flou, les ombres, les dégradés et la 3D du design. Écartés : Qt Quick (trop lourd à livrer), WebView2 / Electron / Tauri (100 Mo et plus), WinUI 3 (runtime à installer), Slint (flou seulement avec le moteur Skia, plus lourd ; plan B) |
| 2026-10 | **Rendu à la demande** : aucune image dessinée quand rien ne bouge | 0 % CPU au repos |
| 2026-10 | **Deux bases** : SQLite (WAL) sur le PC pour tout ce qui est personnel ; Supabase (offre gratuite, UE) en ligne seulement pour ce qui se partage avec les amis | Local d'abord, marche hors ligne, RGPD |
| 2026-10 | **Clés secrètes seulement sur le serveur** (Supabase Edge Functions) ; l'appli ne contient que la clé publique anon | Une appli open source ne peut pas cacher une clé |
| 2026-10 | Modules compilés dans un seul .exe, bibliothèques statiques (`x64-windows-static`), aucune DLL | Plus simple, démarrage plus rapide, aucun surcoût en mémoire |
| 2026-10 | FPS mesurés avec **PresentMon** (traces ETW), jamais par injection ; le HUD est une fenêtre séparée par-dessus le jeu | Aucun risque avec les anti-triche |
| 2026-11-24 | Budget mémoire au repos : **90 Mo visés, 140 Mo acceptés** | La fenêtre agrandie, les dix écrans et les jaquettes l'ont fait monter à environ 96 Mo |
| 2026-11-24 | Hurbex s'ouvre agrandi ; le carrousel s'adapte à la fenêtre (taille minimale 1180 × 700) | Profite des grands écrans, tient dans les petits |
| 2026-11-24 | **Pas de MSAA** ; les dégradés de chaque carte remplacés par une image pré-dessinée | Le MSAA divisait par deux les images par seconde en plein écran sur un GPU modeste |
| 2026-11-24 | Installateur : **Inno Setup**, par utilisateur, sans droits administrateur ; la désinstallation garde les données du joueur. Pas encore signé | Gratuit et open source ; MSIX hors Store demande un certificat payant |
| 2026-11-27 | Réglage **Taille de l'interface** : Auto (suit la fenêtre, jusqu'à 125 %), Normale, Grande (115 %), Très grande (130 %), en plus de l'échelle de Windows, réduit quand les écrans ne tiendraient plus | Des testeurs trouvaient le texte trop petit sur certains grands écrans |
| 2026-11-27 | Un jeu dont l'exécutable exige les droits administrateur est lancé en administrateur (confirmation Windows) au lieu d'échouer | Certains jeux locaux refusaient de démarrer |
| 2026-11-30 | **Navigation à la manette** : XInput d'abord sur tous les écrans (croix/stick gauche, A pour valider, B pour revenir) ; DualShock 4 et DualSense passent par DS4Windows, lancé seulement quand une manette Sony est détectée. Pas de HID/DirectInput non XInput ni de clavier virtuel pour cette première version | Windows fournit XInput aux manettes compatibles Xbox ; DS4Windows expose les manettes Sony comme des manettes Xbox virtuelles |

## Fonctions à venir

| Date | Décision | Pourquoi |
|---|---|---|
| 2026-10-25 | **Émulateurs** : les jeux émulés dans la bibliothèque comme les autres ; un profil de données par émulateur ; Hurbex ne fournit, ne télécharge et ne cherche jamais de ROM, BIOS ou firmware | Demandé par les joueurs ; légal seulement avec les fichiers du joueur |
| 2026-11-27 | Émulateurs prévus en **v1.2** | Va bien avec le mode TV |
| 2026-10-25 | **Sauvegardes cloud** seulement pour les jeux sans cloud de boutique (dossier local, émulateurs…), jamais pour les jeux déjà synchronisés (Steam Cloud…) ; facultatif, demande un compte | Deux clouds sur la même sauvegarde entreraient en conflit |
| 2026-11-27 | **Traduction des descriptions de jeux** (anglais ↔ français) après la connexion (v1.1), par une fonction serveur, gardée en cache local ; ensuite d'autres langues d'interface | Beaucoup de descriptions n'existent qu'en anglais ; la clé doit rester sur le serveur |
| 2026-11-27 | Traduction **avancée en v1**, avec **MyMemory** (gratuit, sans clé ni carte ; 50 000 caractères par jour avec un e-mail de contact gardé en secret serveur). Chaque traduction est gardée dans une table partagée (`translations`) : une description n'est traduite qu'une fois pour tout le monde ; mention « traduite automatiquement » dans l'appli | Entièrement gratuit ; la table partagée suffit à tenir le quota du jour. Derrière une seule fonction, pour pouvoir changer de service plus tard (Cloudflare, DeepL) |

Le détail de chaque fonction à venir est dans [roadmap.fr.md](roadmap.fr.md).
