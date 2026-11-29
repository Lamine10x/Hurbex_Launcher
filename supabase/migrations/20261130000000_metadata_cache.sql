-- The "metadata" function (supabase/functions/metadata) is public: the anon key ships in the app.
-- Two tables keep it from emptying the quotas of the API keys it uses (SteamGridDB, IGDB,
-- MyMemory) and the free invocations of the project:
--   * metadata_cache: every answer, shared by all players for 30 days (db.ts reads the age);
--   * metadata_calls: how many NEW answers one caller got this hour (at most 1000, answers from
--     the cache do not count). The caller is a SHA-256 of its address, kept one day at most.
-- Only the function touches them, with the service role key (Row Level Security on, no policy).

create table if not exists public.metadata_cache (
    key        text primary key,          -- SHA-256 of "<platform>|<id>|<name>|<lang>" (request.ts)
    answer     jsonb not null,
    created_at timestamptz not null default now()
);
alter table public.metadata_cache enable row level security;
revoke all on public.metadata_cache from anon, authenticated;
grant select, insert, update on public.metadata_cache to service_role;

create table if not exists public.metadata_calls (
    caller text not null,                  -- SHA-256 of the address, never the address itself
    hour   timestamptz not null,
    count  int not null default 0,
    primary key (caller, hour)
);
alter table public.metadata_calls enable row level security;
revoke all on public.metadata_calls from anon, authenticated;

-- One more new answer for this caller: true while it stays within max_per_hour. Rows older
-- than a day are deleted on the way.
create or replace function public.metadata_allow(caller text, max_per_hour int default 1000) returns boolean
language plpgsql security definer set search_path = public as $$
declare
    used int;
begin
    delete from metadata_calls where hour < now() - interval '1 day';
    insert into metadata_calls as c (caller, hour, count) values (caller, date_trunc('hour', now()), 1)
        on conflict on constraint metadata_calls_pkey do update set count = c.count + 1
        returning c.count into used;
    return used <= max_per_hour;
end;
$$;
revoke all on function public.metadata_allow(text, int) from public, anon, authenticated;
grant execute on function public.metadata_allow(text, int) to service_role;
