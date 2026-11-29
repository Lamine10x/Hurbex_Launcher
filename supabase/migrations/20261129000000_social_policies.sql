-- Fixes the Row Level Security of the social tables (20261025000000_init.sql), before v1.1.
-- What the old rules allowed, with any account and the public anon key:
--   * friendships: a player could insert, or switch himself, a friendship to 'accepted' with
--     anyone, then read that player's presence and wishlist and send him messages;
--   * profiles: a player could change his own level, discord_id and discord_username;
--   * invites: the recipient could change the sender and the game of an invitation;
--   * plans: the friend of a plan could make himself its owner, and a plan needed no friendship;
--   * are_friends(): callable by anyone through the REST API (/rest/v1/rpc/are_friends), which
--     told who is friends with whom.
-- Rules now: a friendship starts 'pending' (asked by the requester), only the addressee accepts
-- it, and only its status can change. Columns that only the server may write are not granted.
-- are_friends() moves to the schema "private", which the REST API does not show.

-- ---- are_friends(), out of reach of the REST API ----
create schema if not exists private;
revoke all on schema private from public, anon;
grant usage on schema private to authenticated;

create or replace function private.are_friends(a uuid, b uuid) returns boolean
language sql stable security definer set search_path = public as $$
    select exists (select 1 from public.friendships
                   where status = 'accepted'
                     and ((requester = a and addressee = b) or (requester = b and addressee = a)));
$$;
revoke all on function private.are_friends(uuid, uuid) from public, anon;
grant execute on function private.are_friends(uuid, uuid) to authenticated;

-- The policies that used public.are_friends() are made again with private.are_friends().
drop policy if exists "presence_read" on public.presence;
drop policy if exists "messages_send" on public.messages;
drop policy if exists "invites_send" on public.invites;
drop policy if exists "wishlist_read" on public.wishlist;
drop function if exists public.are_friends(uuid, uuid);

create policy "presence_read" on public.presence for select to authenticated
    using (user_id = auth.uid() or (private.are_friends(auth.uid(), user_id)
           and (select share_playing from public.profiles p where p.id = user_id)));
create policy "messages_send" on public.messages for insert to authenticated
    with check (sender = auth.uid() and private.are_friends(sender, recipient));
create policy "invites_send" on public.invites for insert to authenticated
    with check (sender = auth.uid() and private.are_friends(sender, recipient));
create policy "wishlist_read" on public.wishlist for select to authenticated
    using (user_id = auth.uid() or (private.are_friends(auth.uid(), user_id)
           and (select share_wishlist from public.profiles p where p.id = user_id)));

-- ---- friendships ----
drop policy if exists "friendships_mine" on public.friendships;
create policy "friendships_read" on public.friendships for select to authenticated
    using (auth.uid() in (requester, addressee));
-- Asking: always by the requester, always 'pending', never to oneself.
create policy "friendships_ask" on public.friendships for insert to authenticated
    with check (requester = auth.uid() and status = 'pending' and addressee <> auth.uid());
-- Accepting: only the addressee, only from 'pending' to 'accepted'.
create policy "friendships_accept" on public.friendships for update to authenticated
    using (addressee = auth.uid() and status = 'pending')
    with check (addressee = auth.uid() and status = 'accepted');
-- Refusing, cancelling or ending a friendship: either of the two.
create policy "friendships_end" on public.friendships for delete to authenticated
    using (auth.uid() in (requester, addressee));
-- Only the status can change (never the requester or the addressee of an existing row).
revoke update on public.friendships from anon, authenticated;
grant update (status) on public.friendships to authenticated;

-- ---- profiles ----
drop policy if exists "profiles_write" on public.profiles;
create policy "profiles_create" on public.profiles for insert to authenticated with check (id = auth.uid());
create policy "profiles_update" on public.profiles for update to authenticated
    using (id = auth.uid()) with check (id = auth.uid());
create policy "profiles_delete" on public.profiles for delete to authenticated using (id = auth.uid());
-- level, discord_id and discord_username are written by the server only (service role, v1.1).
revoke insert, update on public.profiles from anon, authenticated;
grant insert (id, username, bio, avatar_url, accent_color, status, linked_accounts, share_playing, share_wishlist)
    on public.profiles to authenticated;
grant update (username, bio, avatar_url, accent_color, status, linked_accounts, share_playing, share_wishlist)
    on public.profiles to authenticated;

-- ---- invites: the recipient only answers ----
drop policy if exists "invites_answer" on public.invites;
create policy "invites_answer" on public.invites for update to authenticated
    using (recipient = auth.uid()) with check (recipient = auth.uid());
revoke update on public.invites from anon, authenticated;
grant update (answer) on public.invites to authenticated;

-- ---- plans: made by their owner, with a friend; either may delete it ----
drop policy if exists "plans_mine" on public.plans;
create policy "plans_read" on public.plans for select to authenticated using (auth.uid() in (owner, friend));
create policy "plans_create" on public.plans for insert to authenticated
    with check (owner = auth.uid() and private.are_friends(owner, friend));
create policy "plans_update" on public.plans for update to authenticated
    using (owner = auth.uid()) with check (owner = auth.uid() and private.are_friends(owner, friend));
create policy "plans_delete" on public.plans for delete to authenticated using (auth.uid() in (owner, friend));
