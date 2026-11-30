[English](privacy.md) · **Français**

# Vie privée

Hurbex est local d'abord : ta bibliothèque, ton temps de jeu et tes sauvegardes restent sur ton
PC. Cette page dit ce qui reste sur le PC, ce qui part en ligne et quand, et ce qu'Hurbex ne fait
jamais. Elle décrit le code tel qu'il est ; une politique de confidentialité officielle sera
publiée avant la v1.1 (les comptes).

## 1. Seulement sur ton PC

Tout ce qui suit est dans `%LOCALAPPDATA%\Hurbex` et ne quitte jamais le PC :

| Quoi | Où |
|---|---|
| Ta bibliothèque : jeux installés, favoris, jeux masqués, collections, ordre des cartes | `hurbex.db` (SQLite) |
| Temps de jeu, sessions, FPS, notes (« Où j'en étais »), badges, XP, réglages, widgets d'actualités, flux personnalisés, favoris de sites et actions sur les articles | `hurbex.db` |
| Titres, sources, dates, URL des miniatures fournies par les flux et liens des articles en cache | `hurbex.db` |
| Jaquettes téléchargées ou choisies par toi | `covers\` |
| Miniatures d'actualités en cache | `news\images\` |
| Copies des sauvegardes de tes jeux | `saves\` |

Pour détecter tes jeux, Hurbex **lit** les fichiers locaux et les entrées du registre de tes
boutiques. Il ne les modifie jamais, sauf les entrées de démarrage Windows d'un launcher, et
seulement quand tu le demandes.

Tu peux exporter toutes tes données en JSON et CSV (Paramètres), et les effacer en supprimant le
dossier `%LOCALAPPDATA%\Hurbex`. La désinstallation garde ce dossier, pour qu'une réinstallation
retrouve ta bibliothèque.

## 2. Ce qui part en ligne, et quand

### v1 — infos des jeux et jaquettes (désactivable)

Quand le réglage **« Récupérer jaquettes et infos sur Internet »** est activé, Hurbex demande
à la fonction serveur du projet, une fois par jeu, son nom, sa description, ses genres, sa
jaquette et sa bannière. La demande contient :

- le nom du jeu, sa boutique et son identifiant dans la boutique (par exemple `steam` et `570`) ;
- la langue de l'interface (`en` ou `fr`).

Elle ne contient aucun compte, aucun identifiant de toi ou de ton PC, et rien sur ton temps de
jeu. Quand la description n'est pas dans ta langue, la fonction serveur la fait traduire par
MyMemory : seule la description publique du jeu est envoyée, jamais rien sur toi. La fonction serveur interroge la boutique Steam, IGDB et SteamGridDB, puis Hurbex télécharge
les images de la jaquette et de la bannière. Les réponses sont gardées sur ton PC : chaque jeu n'est demandé qu'une
fois. Réglage désactivé, ou sans connexion, Hurbex ne fait aucune demande.

Comme pour toute requête web, les serveurs concernés (Supabase, l'hébergeur des jaquettes) voient
ton adresse IP.

### v1 — écrans d'actualités (à la demande)

La rubrique « À la une » de l'Accueil lit ses articles en cache local. Hurbex demande les flux
RSS/Atom publics uniquement quand tu ouvres Alertes ou la page À la une. Les requêtes n'envoient ni
compte, ni bibliothèque de jeux, ni identifiant du joueur. Hurbex garde les titres, noms des
médias, dates, catégories, liens HTTPS et URL de miniatures fournis par les flux ; les descriptions
et le texte intégral des articles sont ignorés. Les miniatures des flux sont téléchargées et mises
en cache localement. Les flux personnalisés, favoris de sites, préférences des widgets et actions
Enregistrer/Lire/Pas intéressé restent dans la base locale. Hurbex n'extrait pas le contenu des
sites. Les hébergeurs de flux et d'images voient ton adresse IP comme pour toute requête web ;
ouvrir un article ou un favori t'envoie sur le site dans ton navigateur système.

### v1.1 — compte et amis (facultatif)

Seulement si tu te connectes :

- **Connexion Discord** (OAuth2, sur la page de Discord dans ton navigateur) : Hurbex reçoit ton
  identifiant, ton pseudo et ton avatar Discord, et la liste de tes serveurs Discord (pour
  suggérer des amis). Ta liste d'amis seulement si Discord accorde cet accès à Hurbex. Hurbex ne
  voit jamais ton mot de passe Discord.
- **Connexion par e-mail** : ton e-mail et ton mot de passe ne partent que vers Supabase Auth
  (HTTPS). Supabase garde ton e-mail et une empreinte du mot de passe, jamais le mot de passe
  lui-même ; Hurbex ne le garde jamais. Ton e-mail ne sert qu'aux messages de confirmation et de
  « Mot de passe oublié ».
- **Données en ligne** (Supabase, hébergé dans l'UE) : ton profil (@username, bio, photo, niveau),
  tes amitiés, le jeu auquel tu joues (seulement si tu le partages), tes messages, invitations,
  parties prévues, ta wishlist. Row Level Security sur chaque table : un joueur ne lit que ses
  données et ce que ses amis partagent.
- **Comptes de boutique liés** (facultatif) : seulement les pseudos, par les pages de connexion officielles.
- Tu peux supprimer ton compte et ses données en ligne en un clic.

### Prévu

- **Statut Discord** (« Joue à X · via Hurbex ») : envoyé à l'application Discord de ton PC, désactivable.
- **Rapports de plantage** : envoyés seulement après ton accord, à chaque fois.
- **Mises à jour d'Hurbex** : une vérification de nouvelle version (WinSparkle).

## 3. Ce qu'Hurbex ne fait jamais

- Demander ou garder un mot de passe de boutique.
- Lire ou envoyer la liste des jeux que tu possèdes sans les avoir installés.
- Injecter quoi que ce soit dans un jeu, ou contourner un anti-triche, une connexion ou une protection.
- Vendre, partager ou analyser tes données pour de la publicité. Il n'y a ni publicité ni pistage.
- Mettre une clé secrète dans l'appli : les clés d'API restent sur le serveur.

Une question ou une inquiétude sur ta vie privée : ouvre une issue, ou consulte
[SECURITY.fr.md](../SECURITY.fr.md) pour tout ce qui est sensible.
