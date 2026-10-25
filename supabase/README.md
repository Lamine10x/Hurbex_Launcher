# Supabase — partie en ligne de Hurbex (v1.1)

Hurbex utilise **deux bases** :

| Base | Où | Contenu | Quand |
|---|---|---|---|
| SQLite | PC du joueur (`%LOCALAPPDATA%\Hurbex\hurbex.db`) | bibliothèque, temps de jeu, sessions, sauvegardes, réglages, cache | v1 |
| Supabase (Postgres, offre gratuite, région UE) | en ligne | comptes (code e-mail), profils, amis, présence, chat, invitations, parties prévues, wishlist | v1.1 |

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
