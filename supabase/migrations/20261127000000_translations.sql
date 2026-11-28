-- Translations of game descriptions (English <-> French), shared by every player: a description
-- is translated once (MyMemory, supabase/functions/metadata/translate.ts), then read from here.
-- Only the server function reads and writes this table, with the service role key (which
-- bypasses Row Level Security). Row Level Security is on with no policy: players, with the
-- public anon key, can neither read nor write it.

create table if not exists public.translations (
    key         text primary key,           -- SHA-256 of "<from>|<to>|<original text>"
    source_lang text not null check (source_lang in ('en', 'fr')),
    target_lang text not null check (target_lang in ('en', 'fr')),
    translated  text not null,
    created_at  timestamptz not null default now()
);

alter table public.translations enable row level security;

-- New tables are not reachable by any role on this project: only the server function may read
-- and add translations (the anon and authenticated roles get nothing).
grant select, insert on public.translations to service_role;
