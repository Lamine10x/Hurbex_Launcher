# Maquette de Hurbex

Référence visuelle de chaque écran. **La version vivante (à jour, interactive) est le canvas :**
https://claude.ai/artifact/NfMgwYgvdsU9pixE2oftZi

| Dossier | Contenu |
|---|---|
| `captures/` | une image PNG par écran (1440 × 900), à ouvrir directement |
| `ecrans/` | sources HTML/CSS de chaque écran (`.dc.html`) — elles s'affichent dans Claude Design (le canvas ci-dessus), pas seules dans un navigateur |
| `canvas.json` | disposition des écrans sur le canvas |

## Écrans
| Fichier | Écran | Exigences (cahier des charges) |
|---|---|---|
| Main | Accueil : carrousel 3D, grille, résumé du jeu, colonne amis | F-BI-01 à 13 |
| Commande | Recherche unique (/ ou Ctrl K) | F-RE-01, 02 |
| Session | Lancement, veille, récap de fin de partie | F-SE-01 à 05 |
| Fiche | Fiche d'un jeu : Aperçu, Sessions, Propriétés, Sauvegardes | F-FI-01 à 05 |
| Stats | Statistiques | F-ST-01 |
| Amis | Hub amis + panneau d'ami (Profil / Messages) | F-AM-01 à 06 (v1.1) |
| Profil | Profil joueur, niveau, badges | F-ST-02 à 05 |
| Notifications | Panneau de notifications | F-NO-01 |
| Wishlist | Wishlist et meilleure offre légale (GG.deals) | F-WI-01 à 04 (v1.1) |
| Parametres | Paramètres | F-PA-01 à 07 |
| Bienvenue | Premier lancement, création de compte | F-PL-01 à 05 |
| Etats | Cas difficiles (exécutable introuvable, bibliothèque vide…) | F-CD-01 à 05 |
| Plateformes | Plateformes détectées, comptes liés facultatifs | F-LA-08, 09 |
| Systeme | Barre des tâches Windows et notifications | F-NO-02 à 06 |
| Animations | Langage d'animation (140 / 260 / 600 / 900 ms) | §8 |
| Identite | Identité visuelle : couleurs, polices, jaquettes | §8 |

Pour coder un écran : ouvrir la capture + la source `.dc.html`, puis écrire
`ui/screens/<ecran>.rml` + `ui/styles/<ecran>.rcss` + `src/ui/<Ecran>ViewModel`.
