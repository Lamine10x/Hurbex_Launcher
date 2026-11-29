// The project's tables, for the "metadata" function only, through the database's REST interface.
// Supabase gives the function its secret key: the new kind (SUPABASE_SECRET_KEYS, a JSON
// dictionary, sent as "apikey" only) or the older service role key (a JWT, also sent as Bearer).
// Players, with the public anon key, can read or write none of these tables (Row Level Security
// on, no policy: supabase/migrations).
//
// - translations: every translated description (translate.ts);
// - metadata_cache: every answer of the function, kept 30 days and shared by all players (one
//   game asked by a thousand players = one search at Steam, SteamGridDB and IGDB);
// - metadata_allow(): at most 1000 NEW answers per hour for one caller (answers from the cache
//   do not count), so that the public key cannot empty the quotas of the API keys. The caller is
//   kept as a SHA-256 of its address only, for one day.

type Service = { base: string; headers: Record<string, string> };

export function service(): Service | null {
  const base = Deno.env.get("SUPABASE_URL");
  if (!base) return null;
  try {
    const keys = JSON.parse(Deno.env.get("SUPABASE_SECRET_KEYS") ?? "{}");
    const key = Object.values(keys).find((v) => typeof v === "string") as string | undefined;
    if (key) return { base, headers: { apikey: key, "Content-Type": "application/json" } };
  } catch {
    // not set or not JSON: the older key below
  }
  const legacy = Deno.env.get("SUPABASE_SERVICE_ROLE_KEY");
  if (!legacy) return null;
  return { base, headers: { apikey: legacy, Authorization: `Bearer ${legacy}`, "Content-Type": "application/json" } };
}

export async function sha256Hex(text: string): Promise<string> {
  const digest = await crypto.subtle.digest("SHA-256", new TextEncoder().encode(text));
  return Array.from(new Uint8Array(digest)).map((b) => b.toString(16).padStart(2, "0")).join("");
}

const KEEP_DAYS = 30;
const MAX_NEW_PER_HOUR = 1000;

// The kept answer for this key, when younger than KEEP_DAYS; null otherwise (or without database).
export async function cachedAnswer(key: string): Promise<unknown | null> {
  const db = service();
  if (!db) return null;
  const r = await fetch(`${db.base}/rest/v1/metadata_cache?key=eq.${key}&select=answer,created_at`, { headers: db.headers });
  if (!r.ok) return null;
  const rows = await r.json();
  if (!Array.isArray(rows) || rows.length === 0) return null;
  const age = Date.now() - Date.parse(rows[0].created_at);
  return age >= 0 && age < KEEP_DAYS * 86_400_000 ? rows[0].answer : null;
}

export async function keepAnswer(key: string, answer: unknown): Promise<void> {
  const db = service();
  if (!db) return;
  await fetch(`${db.base}/rest/v1/metadata_cache`, {
    method: "POST",
    headers: { ...db.headers, Prefer: "resolution=merge-duplicates" },
    body: JSON.stringify({ key, answer, created_at: new Date().toISOString() }),
  });
}

// May this caller get one more new answer this hour? True without database (nothing to count with).
export async function allowNewAnswer(callerHash: string): Promise<boolean> {
  const db = service();
  if (!db) return true;
  const r = await fetch(`${db.base}/rest/v1/rpc/metadata_allow`, {
    method: "POST",
    headers: db.headers,
    body: JSON.stringify({ caller: callerHash, max_per_hour: MAX_NEW_PER_HOUR }),
  });
  if (!r.ok) return true; // the counter is down: the function keeps working
  return (await r.json()) !== false;
}
