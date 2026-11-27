# Hurbex — décisions de design (oct. 2026)

Launcher de jeux Windows, en C++, local d'abord (Internet seulement pour jaquettes/infos, promos et la partie amis). « Hurbex » est un nom provisoire. Gratuit, open source (MIT).

But principal : un seul endroit pour lancer tous ses jeux installés, sans 10 launchers ouverts qui prennent de la RAM en arrière-plan.

## Maquette
- Canvas Claude Design « Hurbex — Launcher » : https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi
- Écrans : Accueil (carrousel + grille), Recherche (« / » ou Ctrl K, recherche unique), Session (lancement → veille → récap), Fiche détaillée, Statistiques, Amis (hub + fiche d'ami en panneau), Profil joueur, Notifications, Wishlist, Paramètres, Premier lancement, Cas difficiles, Plateformes détectées, Barre des tâches et notifications Windows, Langage d'animation, Identité visuelle. Page Performances supprimée (24/10/2026).
- Test persona « joueur exigeant » fait le 25/10/2026 ; corrections intégrées le même jour (voir ci-dessous).

## Stack technique (proposition, à valider par un prototype)
- Doc détaillé « Hurbex — Stack technique » : https://claude.ai/artifact/NpqvqJ26m8S2Pzy3YCrQJE ; plan : « Hurbex — Plan de projet » https://claude.ai/artifact/BH7HNVc4fCfwoeYcgjtsJu
- C++20 (MSVC Build Tools + VS Code), Win32, Direct3D 11 via le backend officiel Win32_DX11 de RmlUi (interface HTML/CSS natif, MIT) ; rendu à la demande (0 image quand rien ne bouge).
- SQLite (WAL) + Supabase gratuit (phase 6), WinHTTP + yyjson, WIC pour les images, miniaudio, PresentMon (FPS sans injection), WinSparkle (mises à jour).
- Rust : optionnel plus tard. Assembleur : non.
- Budgets visés : ≤ 90 Mo RAM fenêtre ouverte au repos, ≤ 25 Mo réduit ou en veille, 0 % CPU au repos, première image < 1 s sur SSD, installateur < 25 Mo. PC minimum : Windows 10/11 64 bits, 2 cœurs, 4 Go, GPU DX11 niveau 10_0.
- Délai souhaité par l'utilisateur : 1 à 2 mois (à confronter à l'estimation du plan, ~26 semaines à temps partiel pour un débutant) → périmètre à réduire dans le plan final.

## Identité
- Noir et blanc ; la seule couleur vient des jaquettes (reprise par le fond d'ambiance).
- Polices (Google Fonts, OFL) : Anybody (titres, étirée 125 %), Rubik (texte), Oxanium (chiffres, libellés).
- Jaquettes en verre avec reflets différents ; modes Coverflow et Étagère (gardés, choix dans Paramètres) + vue grille avec tri et saut par lettre.

## Choix produit
- Succès retirés ; remplacés par badges et niveaux Hurbex dans le profil joueur. Gain d'XP expliqué dans le profil : +10/heure de jeu, +50/partie entre amis, +100 à +500/badge, +30/série de jours.
- Médiathèque (comics) reportée. Mode TV et manette après la v1. Émulateurs après la v1.
- Français + anglais dès la v1.
- Animations partout, langage commun : 140 / 260 / 600 / 900 ms, courbes « sortie douce » et « rebond ».
- UN SEUL réglage d'animation : Complètes / Réduites / Aucune (pilote aussi l'inclinaison des cartes et l'animation de lancement). Choisi automatiquement sur un PC modeste.
- Lancer un jeu : bouton Jouer, touche Entrée, ou double-clic sur la jaquette / la tuile (carrousel et grille).
- Cartes inclinables (penchent vers le curseur, reflet qui suit la souris) et déplaçables (ordre mémorisé, tri « Ma disposition »).
- Accueil allégé : pas de bouton de synchro, plateforme en étiquette, description limitée à 3 lignes, filtres Tous / Favoris / collections, barre de raccourcis réduite à 3. Avatar de l'en-tête = photo/pseudo du compte.
- Mises à jour : badge « MISE À JOUR » sur la jaquette pour les jeux des plateformes reconnues (ex. Steam l'indique dans ses fichiers locaux) ; le bouton Jouer devient « Mettre à jour » et ouvre la plateforme sur la bonne page. Rien pour les jeux du dossier local.
- Performances du jeu lancé seulement, sans page dédiée : HUD en jeu, ligne « Dernière partie : X FPS · stable » sur l'accueil, FPS par session sur la fiche, récap de fin de partie.
- Amis : hub (demandes, « En jeu maintenant », « Tes amis Steam » trouvés via le compte Steam lié avec Ajouter / Inviter sur Hurbex, « Tous tes amis », Parties prévues, Activité) + panneau d'ami (Profil / Messages). Statut Discord (« Joue à X · via Hurbex ») dès la v1, désactivable.
- Wishlist : on tape juste le nom du jeu ; Hurbex cherche la meilleure offre LÉGALE (prix actuel, boutique, plus bas historique, bouton « Voir l'offre ») via GG.deals, crédité avec lien ; alertes sortie/promo ; wishlist visible par les amis (« Aya le veut aussi »), réglable. PAS de recherche ni de liens vers des sites de piratage (refusé).
- Récap de fin de session, « Où j'en étais », collections perso, dé « Je sais pas à quoi jouer », easter eggs (code Konami → mode arcade, logo cliqué 5 fois).
- Sons d'interface (banques gratuites, licences notées).

## Conventions de launcher retenues
- Barre des tâches Windows : la croix réduit Hurbex (réglable). Clic sur l'icône = ouvrir ; clic droit = menu (profil, 3 derniers jeux, ligne « launchers ouverts pour rien » si besoin, Amis, Notifications, Hors ligne, Paramètres, Quitter). Invitations en notification Windows.
- Quand un jeu se lance : En veille (recommandé) / Fermer.
- Menu clic droit sur un jeu : Jouer (ou Mettre à jour), Voir la fiche, Propriétés, Sauvegardes, Ouvrir le dossier, Raccourci bureau, Favori, Masquer, Désinstaller.
- Propriétés d'un jeu : exécutable, rendu, résolution, arguments, mode de lancement (direct / ouvrir le launcher), administrateur, optimisations plein écran, compatibilité, scripts avant/après, avant de lancer (Ne pas déranger, HUD), masquer, vérifier, désinstaller.
- Jeux masqués (filtre « Masqués · N », Annuler). Mode hors ligne visible + « Démarrer hors ligne ».
- Sauvegarde des sauvegardes : copie locale après chaque session, restauration avec copie de sécurité, garder 5/10/20 copies.
- Plus tard : export/import, captures F12, images complètes (bannière, logo, icône).

## Émulateurs (validé pour PLUS TARD, 25/10/2026)
- Les jeux jouables par émulateur (Dolphin, RetroArch, PCSX2, DuckStation, PPSSPP…) sont listés dans la bibliothèque comme les autres.
- Jouer lance l'émulateur avec le jeu en une action (ex. `Dolphin.exe -b -e "{rom}"`, `retroarch.exe -L <cœur>.dll "{rom}"`) ; temps de jeu et sessions suivis par le processus de l'émulateur.
- Module src/platforms/emulators ; un émulateur = un profil de données (assets/emulators/<nom>.json : exécutable, modèle de commande, consoles, extensions, dossiers de sauvegarde).
- Le joueur choisit l'exécutable et ses dossiers de jeux par console ; détection par extension (.iso, .chd, .rvz, .nds, .gba, .m3u…).
- Hurbex ne fournit, ne télécharge, ne cherche ni ne pointe vers aucune ROM, BIOS ou firmware.
- En v1.2 (décidé le 27/11/2026 ; va bien avec la manette et le mode TV).

## Sauvegardes cloud (validé pour PLUS TARD, 25/10/2026)
- Seulement pour les jeux sans cloud de plateforme (dossier local, émulateurs…), jamais pour ceux déjà synchronisés (Steam Cloud…).
- Supabase Storage (fichiers zip, dossier privé par joueur, RLS) ; la base ne garde que l'index (jeu, date, taille, empreinte).
- Offre gratuite ≈ 1 Go par projet, ≈ 50 Mo par fichier (à revérifier) → compresser, garder 2–3 versions, quota par joueur ; sinon Cloudflare R2 / Backblaze B2.
- Envoi après la copie locale de fin de session si changement ; restauration avec copie de sécurité ; conflit entre deux PC → le joueur choisit. Option désactivée par défaut, compte requis. S'appuie sur SaveService.

## Compte
- Connexion avec son compte DISCORD (décidé le 10/11/2026, remplace le code par e-mail) : OAuth2 officiel via Supabase Auth, page de Discord dans le navigateur, aucun mot de passe dans Hurbex. Compte créé à la première connexion avec pseudo et avatar Discord (modifiables), puis @username Hurbex unique et bio de 140 caractères.
- Amis Discord : import automatique de la liste d'amis seulement si Discord accorde l'accès Social SDK (scope relationships.read, sur demande) ; sinon suggestions des joueurs Hurbex présents sur les mêmes serveurs Discord (scope guilds) ; toujours possible : ajout par pseudo et lien d'invitation. RGPD respecté (confidentialité, suppression de compte, hébergement UE). Rapports de plantage seulement après accord.

## Plateformes
- Hurbex n'affiche QUE les jeux installés : jamais la liste des jeux possédés.
- v1 : Steam, Epic, GOG, Ubisoft Connect, EA app, Battle.net, Xbox, Riot Client, HoYoPlay, Rockstar Games Launcher + dossier local ; détection par les fichiers locaux, surveillance des dossiers.
- Comptes de plateforme : liaison FACULTATIVE, pour le jeu en ligne et pour retrouver ses amis Steam. Liaison officielle pour Steam (OpenID ; amis via profils publics), Battle.net (OAuth 2.0, BattleTag), Epic (Epic Account Services) ; pour les autres : simple pseudo saisi à la main. Jamais de mot de passe dans Hurbex.
- Lancement direct : Hurbex ouvre le jeu sans afficher son launcher (exécutable direct quand possible ; sinon commande officielle de la plateforme cachée en arrière-plan). Jamais de contournement de connexion, d'anti-triche ou de protection.
- Launchers au minimum : retirés du démarrage de Windows, fermés proprement après la partie (après synchro cloud) ; gain affiché dans le récap et, si besoin, dans le menu de la barre des tâches.
- Métadonnées par API gratuites (pas de scraper) : API de la boutique Steam (noms, descriptions et genres en français, sans clé), IGDB en secours, SteamGridDB, GG.deals ; cache local ; clés secrètes uniquement côté serveur.

## Fenêtre et performances (24/11/2026)
- Hurbex s'ouvre en plein écran (fenêtre agrandie) ; le carrousel grandit sur un grand écran et rétrécit dans une petite fenêtre (taille minimale 1180 × 700).
- Budget mémoire au repos : 90 Mo visés, marge acceptée jusqu'à 140 Mo (le plein écran, les 10 écrans et les jaquettes ont fait monter la mémoire à environ 96 Mo).
- Pas d'anticrénelage MSAA : en plein écran, il divisait par deux les images par seconde sur une puce graphique modeste ; les dégradés posés sur chaque carte sont remplacés par une image pré-dessinée.
- Installateur : Inno Setup (gratuit, open source ; MSIX demanderait un certificat payant pour une installation hors Store). Par utilisateur, sans droits administrateur, dans %LOCALAPPDATA%\Programs\Hurbex ; la désinstallation garde les données du joueur. Pas encore signé : SmartScreen avertit. Icône de l'application dessinée d'après le logo (scripts/make_icon.py).

## Langues et traduction (27/11/2026)
- Après la connexion Discord (v1.1) : traduction automatique des descriptions de jeux. Une description reçue en anglais est traduite en français quand Hurbex est en français, et l'inverse quand il est en anglais.
- Par une fonction serveur Supabase (la clé du service de traduction reste côté serveur, jamais dans l'application) ; traduction gardée dans le cache local, donc disponible hors connexion. Service à choisir (licence, quota gratuit) avant de coder.
- Ensuite : d'autres langues que le français et l'anglais (nouveaux fichiers ui/i18n/<langue>.json).

## Taille de l'interface (27/11/2026)
- Retour de testeurs : texte trop petit sur certains grands écrans (Omen 16). Réglage Apparence > Taille de l'interface : Auto (suit la fenêtre, jusqu'à 125 %), Normale, Grande (115 %), Très grande (130 %), multiplié par l'échelle de Windows ; réduit si les écrans ne tiennent plus en 1180 × 700.
- Un jeu dont l'exécutable exige les droits administrateur est relancé en administrateur (confirmation Windows) au lieu d'échouer.
