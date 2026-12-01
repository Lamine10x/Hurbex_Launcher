[English](CHANGELOG.md) · **Français**

# Journal des changements

Ce qui change dans chaque version d'Hurbex, pour les joueurs. Format inspiré de
[Keep a Changelog](https://keepachangelog.com) ; les versions suivent le
[versionnage sémantique](https://semver.org/lang/fr/).

## 1.0.0 — 2026-12-05

### Ajouté
- **Vidéo d'intro** au démarrage d'Hurbex, avant le logo : une touche, un clic ou un bouton de
  manette la passe ; « Vidéo d'intro » dans les Paramètres la coupe ; son son suit Sons de l'interface.
- **Vue Rangée** de l'Accueil (3e vue, V ou la barre d'outils) : de grandes jaquettes sur une ligne,
  celle du jeu sur lequel on s'arrête s'agrandit ; la bannière du jeu choisi remplit sa zone en haut
  à droite en fondu enchaîné et se fond dans ton propre fond d'écran, qui reste visible ; son nom,
  Jouer et Favori dessous, et son hub de l'autre côté : tes captures (Steam, Xbox Game Bar, lues
  sur le PC), les actualités Steam du jeu, « Où j'en étais », dernière partie (quand, combien de
  temps, FPS), temps de jeu et copies de sauvegarde. Le carrousel et la grille ne changent pas.
- Tout se fait à la manette, sans la souris : la croix déplace la sélection du carrousel, de la
  rangée et de la grille et A lance le jeu ; chaque écran démarre sur son propre contenu ; on
  sort des champs de texte et des curseurs avec Haut/Bas et A les valide ; les menus ouverts, le
  panneau des notifications et le récap de session gardent la manette. L'élément choisi et le
  jeu sélectionné ont un contour arrondi en verre au lieu d'un cadre blanc.
- Récap de session : la bannière du jeu sur tout le fond et sa jaquette à côté de son nom ; les FPS
  moyens toujours affichés (« non mesurés » quand la fréquence n'a pas pu être lue), avec le
  1 % bas quand il est connu.
- Bibliothèque des jeux installés de Steam, Epic, GOG, Ubisoft Connect, EA app, Battle.net, Xbox,
  Riot Client, HoYoPlay, Rockstar Games Launcher et des dossiers locaux, mise à jour quand un jeu
  est installé ou désinstallé.
- Lancement direct sans la fenêtre de la boutique, avec un repli « ouvrir le launcher » ;
  launchers fermés après la partie ; badge de mise à jour.
- Accueil avec un carrousel 3D et une grille, tris, filtres, collections, favoris, jeux masqués,
  cartes déplaçables, le dé au hasard, recherche avec / ou Ctrl K.
- Fiche d'un jeu (aperçu, sessions, propriétés, sauvegardes), écran de session avec le récap de
  fin de partie, statistiques, profil local avec niveaux et badges, image de partage avec les
  jaquettes des jeux.
- Copies des sauvegardes après chaque session, restauration avec copie de sécurité.
- Jaquettes et infos des jeux par des API officielles, gardées sur le PC pour le hors ligne.
- Paramètres, dont la taille de l'interface pour les grands écrans et un seul réglage d'animations.
- Navigation à la manette XInput sur tous les écrans, chaque bouton a un rôle : croix/stick gauche
  pour se déplacer, A valider, B retour, X menu du jeu, Y recherche, LB/RB onglet précédent/suivant,
  LT/RT page précédente/suivante, stick droit pour défiler, Start paramètres, View notifications,
  L3 accueil, R3 profil. Les manettes Xbox et compatibles XInput fonctionnent en USB ou Bluetooth ; DS4Windows
  ne démarre que si une manette Sony est détectée et que son exécutable est installé à un
  emplacement reconnu. La saisie de texte demande toujours un clavier physique.
- Anglais et français, sons d'interface, icône dans la barre des tâches.
- Export des données du joueur en JSON et CSV.
- Écran de démarrage : le logo Hurbex apparaît en fondu sur fond noir pendant le chargement, au lieu d'une fenêtre blanche.
- Écran de lancement : la jaquette du jeu au-dessus de son nom, sur un fond de la couleur de la jaquette.
- Profil : la bannière du jeu le plus joué en haut (SteamGridDB), ou la couleur de sa jaquette.
- Fiche d'un jeu : sa bannière en haut, ou une lueur de la couleur de sa jaquette.
- Descriptions des jeux traduites automatiquement entre l'anglais et le français (MyMemory), avec une mention.
- Installateur Windows, par utilisateur, sans droits administrateur.
- Mises à jour : une nouvelle version d'Hurbex est proposée dans l'en-tête et installée seulement si
  le joueur le veut (jamais pendant une partie), après vérification de sa signature ; désactivable
  dans les réglages.
- Mentions légales et politique de confidentialité, dans Paramètres → À propos et dans la documentation.

### Corrigé (bêta)
- Les jeux dont l'exécutable exige les droits administrateur démarrent maintenant (Windows demande
  une confirmation).
- Une jaquette perdue avec la connexion est redemandée.
- « Jaquette d'origine » n'efface plus la jaquette téléchargée : elle oublie seulement celle choisie par le joueur.
- Un fichier son manquant ne peut plus faire lire à Hurbex de la mémoire déjà libérée (miniaudio, trouvé par AddressSanitizer).
