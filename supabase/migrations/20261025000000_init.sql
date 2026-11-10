-- Schéma en ligne de Hurbex (v1.1). Un joueur ne lit que ses données
-- et ce que ses amis partagent. RLS activée sur CHAQUE table.

create table public.profiles (
    id uuid primary key references auth.users on delete cascade,
    username text unique not null check (username ~ '^[a-z0-9_.]{3,20}$'),
    bio text check (char_length(bio) <= 140),
    discord_id text unique,          -- compte Discord utilisé pour se connecter
    discord_username text,
    avatar_url text,
    accent_color text,
    status text,
    level int not null default 1,
    linked_accounts jsonb not null default '{}'::jsonb, -- pseudos seulement, jamais de mot de passe
    share_playing boolean not null default true,
    share_wishlist boolean not null default true,
    created_at timestamptz not null default now()
);

create table public.friendships (
    requester uuid not null references public.profiles on delete cascade,
    addressee uuid not null references public.profiles on delete cascade,
    status text not null check (status in ('pending', 'accepted')),
    created_at timestamptz not null default now(),
    primary key (requester, addressee)
);

create table public.presence (
    user_id uuid primary key references public.profiles on delete cascade,
    game_name text,
    since timestamptz,
    updated_at timestamptz not null default now()
);

create table public.messages (
    id bigint generated always as identity primary key,
    sender uuid not null references public.profiles on delete cascade,
    recipient uuid not null references public.profiles on delete cascade,
    body text not null check (char_length(body) <= 2000),
    created_at timestamptz not null default now()
);

create table public.invites (
    id bigint generated always as identity primary key,
    sender uuid not null references public.profiles on delete cascade,
    recipient uuid not null references public.profiles on delete cascade,
    game_name text not null,
    answer text check (answer in ('join', 'later', 'no')),
    created_at timestamptz not null default now()
);

create table public.plans (
    id bigint generated always as identity primary key,
    owner uuid not null references public.profiles on delete cascade,
    friend uuid not null references public.profiles on delete cascade,
    game_name text not null,
    starts_at timestamptz not null
);

create table public.wishlist (
    id bigint generated always as identity primary key,
    user_id uuid not null references public.profiles on delete cascade,
    game_name text not null,
    alert_release boolean not null default true,
    alert_deal boolean not null default true,
    created_at timestamptz not null default now()
);

-- Deux joueurs sont-ils amis ?
create function public.are_friends(a uuid, b uuid) returns boolean
language sql stable security definer set search_path = public as $$
    select exists (select 1 from friendships
                   where status = 'accepted'
                     and ((requester = a and addressee = b) or (requester = b and addressee = a)));
$$;

alter table public.profiles    enable row level security;
alter table public.friendships enable row level security;
alter table public.presence    enable row level security;
alter table public.messages    enable row level security;
alter table public.invites     enable row level security;
alter table public.plans       enable row level security;
alter table public.wishlist    enable row level security;

-- Profils : lisibles par les joueurs connectés (recherche par pseudo), modifiables par soi.
create policy "profiles_read"  on public.profiles for select to authenticated using (true);
create policy "profiles_write" on public.profiles for all to authenticated using (id = auth.uid()) with check (id = auth.uid());

create policy "friendships_mine" on public.friendships for all to authenticated
    using (auth.uid() in (requester, addressee)) with check (auth.uid() in (requester, addressee));

create policy "presence_read" on public.presence for select to authenticated
    using (user_id = auth.uid() or (public.are_friends(auth.uid(), user_id)
           and (select share_playing from public.profiles p where p.id = user_id)));
create policy "presence_write" on public.presence for all to authenticated
    using (user_id = auth.uid()) with check (user_id = auth.uid());

create policy "messages_mine" on public.messages for select to authenticated using (auth.uid() in (sender, recipient));
create policy "messages_send" on public.messages for insert to authenticated
    with check (sender = auth.uid() and public.are_friends(sender, recipient));

create policy "invites_mine" on public.invites for select to authenticated using (auth.uid() in (sender, recipient));
create policy "invites_send" on public.invites for insert to authenticated
    with check (sender = auth.uid() and public.are_friends(sender, recipient));
create policy "invites_answer" on public.invites for update to authenticated using (recipient = auth.uid());

create policy "plans_mine" on public.plans for all to authenticated
    using (auth.uid() in (owner, friend)) with check (owner = auth.uid());

create policy "wishlist_read" on public.wishlist for select to authenticated
    using (user_id = auth.uid() or (public.are_friends(auth.uid(), user_id)
           and (select share_wishlist from public.profiles p where p.id = user_id)));
create policy "wishlist_write" on public.wishlist for all to authenticated
    using (user_id = auth.uid()) with check (user_id = auth.uid());
