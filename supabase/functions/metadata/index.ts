// Edge Function « metadata » : fiche d'un jeu depuis IGDB, avec la clé GARDÉE ICI.
// Appel depuis Hurbex : GET /functions/v1/metadata?name=<nom>&platform=steam&id=570
// Secrets : TWITCH_CLIENT_ID, TWITCH_CLIENT_SECRET (supabase secrets set).
// Doc IGDB : https://api-docs.igdb.com/

let token: { value: string; expires: number } | null = null;

async function twitchToken(): Promise<string> {
  if (token && token.expires > Date.now()) return token.value;
  const id = Deno.env.get("TWITCH_CLIENT_ID")!;
  const secret = Deno.env.get("TWITCH_CLIENT_SECRET")!;
  const r = await fetch(
    `https://id.twitch.tv/oauth2/token?client_id=${id}&client_secret=${secret}&grant_type=client_credentials`,
    { method: "POST" },
  );
  const j = await r.json();
  token = { value: j.access_token, expires: Date.now() + (j.expires_in - 60) * 1000 };
  return token.value;
}

Deno.serve(async (req) => {
  const name = new URL(req.url).searchParams.get("name");
  if (!name) return new Response("missing name", { status: 400 });

  const r = await fetch("https://api.igdb.com/v4/games", {
    method: "POST",
    headers: {
      "Client-ID": Deno.env.get("TWITCH_CLIENT_ID")!,
      "Authorization": `Bearer ${await twitchToken()}`,
    },
    body: `search "${name.replaceAll('"', "")}"; fields name,summary,genres.name,cover.image_id,first_release_date; limit 1;`,
  });
  // TODO (semaine 5) : jaquettes SteamGridDB, cache côté serveur.
  return new Response(await r.text(), { status: r.status, headers: { "Content-Type": "application/json" } });
});
