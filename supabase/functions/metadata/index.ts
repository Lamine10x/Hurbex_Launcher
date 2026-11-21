// Edge Function "metadata": the cover (SteamGridDB), the proper name, the description and the
// genres of one game, in the player's language when possible. The API keys STAY HERE, in the
// function's secrets; Hurbex only knows the public "anon" key of the project.
//
// Sources: the Steam store API (official names and descriptions, in French too; no key),
// IGDB as a fallback (English only), SteamGridDB for the cover.
//
// Call from Hurbex: GET /functions/v1/metadata?name=<name>&platform=steam&id=570&lang=fr
// Answer (JSON): { "name": "...", "cover": "<image url>" | null, "coverSource": ...,
//                  "description": "...", "descriptionLang": "fr" | "en", "genres": ["..."] }
// Secrets (supabase secrets set): STEAMGRIDDB_API_KEY; optional TWITCH_CLIENT_ID and
// TWITCH_CLIENT_SECRET for IGDB.
// Docs: https://www.steamgriddb.com/api/v2 · https://api-docs.igdb.com/

const SGDB = "https://www.steamgriddb.com/api/v2";

type Answer = {
  name: string;
  cover: string | null;
  coverSource: string | null;
  description: string;
  descriptionLang: string;
  genres: string[];
};

// ---- Steam store (official name, description and genres in the player's language) ----
const STEAM_LANG: Record<string, string> = { fr: "french", en: "english" };

// The store's short description is HTML-escaped text, sometimes with a few tags.
function plain(html: string): string {
  return html
    .replace(/<[^>]*>/g, " ")
    .replace(/&quot;/g, '"').replace(/&#39;|&apos;/g, "'").replace(/&amp;/g, "&")
    .replace(/&lt;/g, "<").replace(/&gt;/g, ">").replace(/&nbsp;/g, " ")
    .replace(/\s+/g, " ").trim();
}

async function steamStore(name: string, platform: string, id: string, lang: string):
    Promise<{ name: string; description: string; genres: string[] } | null> {
  const l = STEAM_LANG[lang] ?? "english";
  let appid = platform === "steam" && /^\d+$/.test(id) ? id : "";
  if (!appid) {
    // Search by name; keep a result only when its name matches the game's name.
    const r = await fetch(
      `https://store.steampowered.com/api/storesearch/?term=${encodeURIComponent(name)}&l=${l}&cc=FR`,
    );
    if (!r.ok) return null;
    const j = await r.json();
    const items = Array.isArray(j?.items) ? j.items : [];
    const wanted = simple(name);
    const hit = items.find((it: { name: string }) => simple(it.name) === wanted) ??
      items.find((it: { name: string }) => {
        const n = simple(it.name);
        return n.length >= 4 && wanted.length >= 4 && (n.startsWith(wanted) || wanted.startsWith(n));
      });
    if (!hit) return null;
    appid = String(hit.id);
  }
  const r = await fetch(`https://store.steampowered.com/api/appdetails?appids=${appid}&l=${l}&filters=basic,genres`);
  if (!r.ok) return null;
  const j = await r.json();
  const data = j?.[appid]?.success ? j[appid].data : null;
  if (!data) return null;
  return {
    name: data.name ?? "",
    description: plain(data.short_description ?? ""),
    genres: Array.isArray(data.genres) ? data.genres.map((g: { description: string }) => g.description) : [],
  };
}

async function sgdb(path: string): Promise<any | null> {
  const key = Deno.env.get("STEAMGRIDDB_API_KEY");
  if (!key) return null;
  const r = await fetch(`${SGDB}${path}`, { headers: { Authorization: `Bearer ${key}` } });
  if (!r.ok) return null;
  const j = await r.json();
  return j?.success ? j.data : null;
}

// A box cover (600 × 900, still picture, no logo-only or animated grids).
const GRID = "?dimensions=600x900&types=static&nsfw=false&humor=false";

async function steamGridCover(name: string, platform: string, id: string): Promise<string | null> {
  // Steam games: SteamGridDB knows them by their Steam app id, the surest match.
  if (platform === "steam" && /^\d+$/.test(id)) {
    const grids = await sgdb(`/grids/steam/${id}${GRID}`);
    if (Array.isArray(grids) && grids.length > 0) return grids[0].url;
  }
  // Other stores and local folders: search by name, take the best match.
  const found = await sgdb(`/search/autocomplete/${encodeURIComponent(name)}`);
  if (!Array.isArray(found) || found.length === 0) return null;
  const grids = await sgdb(`/grids/game/${found[0].id}${GRID}`);
  return Array.isArray(grids) && grids.length > 0 ? grids[0].url : null;
}

// IGDB (optional): description and genres. Skipped when the Twitch secrets are not set.
let token: { value: string; expires: number } | null = null;

type IgdbGame = { name?: string; summary?: string; genres?: { name: string }[]; total_rating_count?: number };
const NONE = { name: "", description: "", genres: [] as string[] };

async function igdbQuery(endpoint: string, body: string): Promise<any[]> {
  const id = Deno.env.get("TWITCH_CLIENT_ID");
  const secret = Deno.env.get("TWITCH_CLIENT_SECRET");
  if (!id || !secret) return [];
  if (!token || token.expires <= Date.now()) {
    const t = await fetch(
      `https://id.twitch.tv/oauth2/token?client_id=${id}&client_secret=${secret}&grant_type=client_credentials`,
      { method: "POST" },
    );
    if (!t.ok) return [];
    const j = await t.json();
    token = { value: j.access_token, expires: Date.now() + (j.expires_in - 60) * 1000 };
  }
  const r = await fetch(`https://api.igdb.com/v4/${endpoint}`, {
    method: "POST",
    headers: { "Client-ID": id, Authorization: `Bearer ${token.value}` },
    body,
  });
  if (!r.ok) return [];
  const j = await r.json();
  return Array.isArray(j) ? j : [];
}

function simple(s: string): string {
  return s.toLowerCase().normalize("NFD").replace(/[^a-z0-9]/g, "");
}
const page = (g: IgdbGame | null) =>
  g ? { name: g.name ?? "", description: g.summary ?? "", genres: (g.genres ?? []).map((x) => x.name) } : NONE;

async function igdb(name: string, platform: string, id: string): Promise<{ name: string; description: string; genres: string[] }> {
  const fields = "name,summary,genres.name,total_rating_count";
  // Steam games: IGDB knows them by their Steam app id (external game source 1 = Steam).
  if (platform === "steam" && /^\d+$/.test(id)) {
    const found = await igdbQuery(
      "external_games",
      `fields ${fields.split(",").map((f) => "game." + f).join(",")}; where uid = "${id}" & external_game_source = 1; limit 1;`,
    );
    const game = found[0]?.game as IgdbGame | undefined;
    if (game?.summary) return page(game);
  }
  // Otherwise by name: no editions or versions, the exact name first, then the best known game.
  const games = (await igdbQuery(
    "games",
    `search "${name.replaceAll('"', "")}"; fields ${fields}; where version_parent = null & summary != null; limit 10;`,
  )) as IgdbGame[];
  if (games.length === 0) return NONE;
  const wanted = simple(name);
  const exact = games.filter((g) => simple(g.name ?? "") === wanted);
  const pool = exact.length > 0 ? exact : games;
  pool.sort((a, b) => (b.total_rating_count ?? 0) - (a.total_rating_count ?? 0));
  return page(pool[0]);
}

Deno.serve(async (req) => {
  const params = new URL(req.url).searchParams;
  const name = (params.get("name") ?? "").trim();
  if (!name || name.length > 200) return new Response("missing name", { status: 400 });
  const platform = params.get("platform") ?? "";
  const id = params.get("id") ?? "";
  const lang = params.get("lang") === "fr" ? "fr" : "en";

  const [cover, store, info] = await Promise.all([
    steamGridCover(name, platform, id),
    steamStore(name, platform, id, lang).catch(() => null),
    igdb(name, platform, id),
  ]);
  // The store's text is in the player's language: it wins; IGDB fills what is missing.
  const useStore = !!store && store.description !== "";
  const answer: Answer = {
    name: store?.name || info.name || "",
    cover,
    coverSource: cover ? "steamgriddb" : null,
    description: useStore ? store!.description : info.description,
    descriptionLang: useStore ? lang : "en",
    genres: useStore && store!.genres.length > 0 ? store!.genres : info.genres,
  };
  return new Response(JSON.stringify(answer), {
    headers: { "Content-Type": "application/json", "Cache-Control": "public, max-age=86400" },
  });
});
