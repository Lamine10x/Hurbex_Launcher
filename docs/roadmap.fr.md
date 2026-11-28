[English](roadmap.md) · **Français**

# Feuille de route

Ce qui arrive et quand. Les dates sont des objectifs, pas des promesses. Les exigences de la v1
et de la v1.1 sont dans [product.fr.md](product.fr.md) ; les raisons de l'ordre choisi sont dans
[decisions.fr.md](decisions.fr.md). Ce qui a changé dans chaque version publiée :
[CHANGELOG.fr.md](../CHANGELOG.fr.md).

## v1.0 — tout ce qui marche sans serveur (objectif : 20 décembre 2026)

En cours de développement. La bibliothèque des jeux installés de 10 boutiques et des dossiers
locaux, lancement direct, launchers fermés automatiquement, badge de mise à jour, fiche et
propriétés, sessions et récap, FPS et HUD, copies des sauvegardes, recherche, collections,
statistiques, profil local avec badges et image de partage, export des données, icône de la barre
des tâches et notifications, statut Discord, paramètres (dont la taille de l'interface), anglais
et français, descriptions des jeux traduites automatiquement entre l'anglais et le français
(MyMemory, gardées pour tous et sur le PC), sons, installateur Windows, mises à jour d'Hurbex.

Avant la sortie : une bêta sur plusieurs PC, les budgets vérifiés sur 3 PC modestes, les
scénarios de recette de [product.fr.md](product.fr.md#8-recette-v1).

## v1.1 — en ligne (vers fin janvier 2027)

Connexion avec Discord ou avec un e-mail et un mot de passe, profil en ligne, amis (dont amis Discord et Steam), chat, invitations,
parties prévues, comptes de boutique liés, wishlist avec la meilleure offre légale, vue Étagère,
lien de profil public. Tout le local continue de marcher si le serveur est coupé. Une politique de
confidentialité est publiée avant.

## Après la v1.1, dans cet ordre

### 1. Rejoindre un ami en jeu (v1.2)

Savoir quels jeux se jouent à plusieurs (catégories Steam, modes de jeu IGDB), et « Rejoindre » au
niveau que chaque jeu et chaque boutique permettent : rejoindre la partie elle-même par les liens
officiels de Steam quand elle est rejoignable, sinon lancer le jeu et finir depuis sa propre liste
d'amis ; rien pour les jeux solo. Détails : [product.fr.md](product.fr.md#681-ce-que-veut-dire--rejoindre-)
(F-AM-06 à 08).

### 1 bis. Émulateurs (v1.2)

Les jeux joués par émulateur (Dolphin, RetroArch, PCSX2, DuckStation, PPSSPP…) apparaissent dans
la bibliothèque comme les autres.

| ID | Exigence |
|---|---|
| F-EM-01 | Les jeux émulés apparaissent dans la bibliothèque comme les autres (jaquette, fiche, temps de jeu, collections) |
| F-EM-02 | Le joueur choisit l'exécutable de chaque émulateur et ses dossiers de jeux par console |
| F-EM-03 | Jeux détectés par extension de fichier (.iso, .chd, .rvz, .nds, .gba, .m3u pour les jeux à plusieurs disques…), dossiers surveillés |
| F-EM-04 | Jouer lance l'émulateur avec le jeu en une seule action (par exemple `Dolphin.exe -b -e "{rom}"`, `retroarch.exe -L <cœur>.dll "{rom}"`), en plein écran si demandé ; le temps de jeu suit le processus de l'émulateur |
| F-EM-05 | Chaque émulateur est un profil de données (`assets/emulators/<nom>.json` : exécutable, modèle de commande, consoles, extensions, dossiers de sauvegarde) : ajouter un émulateur = ajouter un profil, sans nouveau code |
| F-EM-06 | Par jeu : un autre émulateur ou un autre cœur RetroArch, des arguments en plus |
| F-EM-07 | Étiquette de console sur la jaquette (« GameCube · Dolphin ») et infos du jeu pour la bonne console |
| F-EM-08 | Sauvegardes de l'émulateur (cartes mémoire, sauvegardes d'état) copiées comme celles des autres jeux |
| F-EM-09 | Hurbex ne fournit, ne télécharge, ne cherche et ne pointe vers aucune ROM, BIOS ou firmware — toujours |

Dans le code : une nouvelle plateforme, `src/platforms/emulators` (un `IPlatform`).

### 2. D'autres langues d'interface

De nouveaux fichiers `ui/i18n/<langue>.json` ; les contributions seront les bienvenues après la v1.2.

### Prévu aussi (sans date)

**Sauvegardes cloud**, seulement pour les jeux sans cloud de boutique (dossier local, émulateurs,
boutiques sans synchro), jamais pour les jeux déjà synchronisés par leur launcher :

| ID | Exigence |
|---|---|
| F-SC-01 | Facultatif, désactivé par défaut, demande un compte |
| F-SC-02 | Envoi après la copie locale de fin de session, seulement si la sauvegarde a changé (empreinte) ; fichiers compressés |
| F-SC-03 | Jamais pour un jeu déjà synchronisé par son launcher (Steam Cloud…) |
| F-SC-04 | Restauration avec copie de sécurité préalable ; en cas de conflit entre deux PC, le joueur choisit |
| F-SC-05 | Les 2 ou 3 dernières versions gardées par jeu, quota par joueur affiché |

Stockage : Supabase Storage (un dossier privé par joueur, règles d'accès), la base ne gardant que
l'index (jeu, date, taille, empreinte) ; derrière un port, pour pouvoir passer à Cloudflare R2 ou
Backblaze B2.

**Connexion par e-mail renforcée** : double authentification, vérification des mots de passe
ayant fuité.

**Personnalisation** (peut-être en v1.2, à décider) : thèmes choisis par le joueur, un profil plus
personnel.

**Autres** : manette et mode TV, import de la bibliothèque, captures F12, images complètes
(bannière, logo), dons.
