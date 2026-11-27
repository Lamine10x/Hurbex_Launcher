[English](SECURITY.md) · **Français**

# Sécurité

## Signaler une faille

Merci de **ne pas ouvrir d'issue publique** pour un problème de sécurité. Utilise plutôt le
signalement privé de GitHub : dans le dépôt, ouvre l'onglet **Security**, puis **Report a vulnerability**.

Dis quel est le problème, comment le reproduire, et ce qu'il permet. Tu recevras une réponse dès
que possible ; la correction est publiée avant les détails, et tu es crédité si tu le souhaites.

## Versions prises en charge

Hurbex n'a pas encore de version stable. Les corrections de sécurité vont seulement dans la
dernière version.

## Ce qui compte comme un problème de sécurité

Par exemple :

- une clé secrète, un jeton ou une donnée personnelle exposés par l'appli ou le dépôt ;
- une table en ligne lisible ou modifiable par le mauvais joueur (Row Level Security) ;
- un moyen de faire lancer à Hurbex un programme ou une commande qu'il ne devrait pas lancer (par
  exemple par un lien `hurbex://`, les propriétés d'un jeu ou un fichier téléchargé) ;
- un moyen d'écraser ou de supprimer une sauvegarde de jeu sans la copie de sécurité.

Les promesses d'Hurbex (aucune injection dans les jeux, aucun mot de passe de boutique, aucune clé
secrète dans l'appli) sont décrites dans [docs/privacy.fr.md](docs/privacy.fr.md).
