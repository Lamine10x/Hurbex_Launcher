# Supabase — partie en ligne de Hurbex (v1.1)

Hurbex utilise **deux bases** :

| Base | Où | Contenu | Quand |
|---|---|---|---|
| SQLite | PC du joueur (`%LOCALAPPDATA%\Hurbex\hurbex.db`) | bibliothèque, temps de jeu, sessions, sauvegardes, réglages, cache | v1 |
| Supabase (Postgres, offre gratuite, région UE) | en ligne | comptes (connexion avec Discord), profils, amis, présence, chat, invitations, parties prévues, wishlist | v1.1 |

Dès la v1, Supabase sert aussi à une seule chose : les **Edge Functions** qui gardent
les clés secrètes d'IGDB / SteamGridDB / GG.deals. L'application n'a jamais de clé secrète.

## Contenu
- `config.toml` — configuration du projet local (créé par `supabase init`, à compléter)
- `migrations/` — schéma SQL des tables en ligne, avec Row Level Security partout
- `functions/metadata/` — fiche + jaquette d'un jeu (IGDB, SteamGridDB), clés côté serveur
- `functions/deals/` — meilleure offre légale d'un jeu (GG.deals, cité avec lien) — v1.1
- `.env.example` — noms des secrets à définir avec `supabase secrets set` (jamais commités)

## Commandes
```
supabase login
supabase link --project-ref <ref>
supabase db push                       # applique migrations/
supabase secrets set --env-file supabase/.env   # fichier ignoré par Git
supabase functions deploy metadata
```
Docs : https://supabase.com/docs/guides/local-development · https://supabase.com/docs/guides/functions · https://supabase.com/docs/guides/database/postgres/row-level-security

## Covers in Hurbex (v1)
1. Put the SteamGridDB key in `supabase/.env` as `STEAMGRIDDB_API_KEY=...` (ignored by git), then
   `supabase secrets set --env-file supabase/.env` and `supabase functions deploy metadata`.
2. Copy the project's address and its public **anon** key (Project Settings > API) into
   `assets/online.json`. Only these two public values ship in the app; empty = Hurbex stays offline.
3. Hurbex asks the function once per game without a cover (setting "Get covers and information
   online"), downloads the picture and keeps it in `%LOCALAPPDATA%\Hurbex\covers`.

## Connexion avec Discord
1. Crée une application sur https://discord.com/developers/applications (onglet OAuth2) et ajoute l'adresse de rappel de Supabase : `https://<projet>.supabase.co/auth/v1/callback`.
2. Dans Supabase : Authentication > Providers > Discord > colle le Client ID et le Client Secret (le secret reste chez Supabase, jamais dans l'application).
3. Hurbex ouvre la page de connexion dans le navigateur ; le retour se fait par le lien `hurbex://auth-callback`.
4. Amis Discord : le scope `relationships.read` demande l'accès au Social SDK de Discord (formulaire sur la page OAuth2 de la doc Discord). Sans cet accès, Hurbex propose les joueurs qui partagent un serveur Discord (scope `guilds`).
Docs : https://supabase.com/docs/guides/auth/social-login/auth-discord · https://docs.discord.com/developers/topics/oauth2
