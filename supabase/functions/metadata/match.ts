// Is this result the player's game? Small rules for the "metadata" function, kept apart so they
// are tested (match.test.ts, run with: node --test supabase/functions/metadata/).
//
// Mistakes these rules prevent (seen on real libraries):
// - "Minecraft" matched "Minecraft Dungeons II" (another game whose name starts the same);
// - "Overwatch 2" matched "Overwatch 2: Invasion Bundle" (a bundle, not the game);
// - Genshin Impact and Honkai: Star Rail got the notes of a version ("Version 4.2 of …") because
//   IGDB lists each update as its own entry.
// A doubtful match is refused: the next source is asked, or the game keeps no text.

// Words that only name an edition of the same game: "Portal 2 Game of the Year Edition" is still
// Portal 2, "Minecraft Dungeons II" is not Minecraft.
const EDITION_WORDS = new Set([
  "edition", "deluxe", "goty", "game", "of", "the", "year", "complete", "definitive", "ultimate",
  "enhanced", "remastered", "directors", "director", "cut", "anniversary", "standard", "gold",
  "premium", "collectors", "collector", "special", "legendary", "digital", "classic", "pc",
]);

// Lower-case words without accents, symbols (® ™ : -) or apostrophes: "Overwatch® 2" -> overwatch 2.
export function words(name: string): string[] {
  return name
    .normalize("NFD")
    .replace(/[\u0300-\u036f]/g, "")
    .toLowerCase()
    .replace(/['’]/g, "")
    .split(/[^a-z0-9]+/)
    .filter((w) => w !== "");
}

// Games renamed by their publisher, under their old name in the stores' local files: Blizzard
// dropped the "2" of Overwatch 2 (same Steam app 2357570, now "Overwatch®"). Old words -> new name.
const RENAMED: Record<string, string> = {
  "overwatch 2": "Overwatch",
};

// The names to look for: the game's own, and its new name when it was renamed.
export function namesOf(wanted: string): string[] {
  const renamed = RENAMED[words(wanted).join(" ")];
  return renamed ? [wanted, renamed] : [wanted];
}

// Same game: the same words, or one name is the other plus edition words only (also under the
// game's new name when it was renamed).
export function sameGame(candidate: string, wanted: string): boolean {
  return namesOf(wanted).some((name) => sameWords(candidate, name));
}

function sameWords(candidate: string, wanted: string): boolean {
  const c = words(candidate);
  const w = words(wanted);
  if (c.length === 0 || w.length === 0) return false;
  const [short, long] = c.length <= w.length ? [c, w] : [w, c];
  for (let i = 0; i < short.length; i++) {
    if (short[i] !== long[i]) return false;
  }
  return long.slice(short.length).every((x) => EDITION_WORDS.has(x));
}

// Store items that are never the game itself, whatever their name says.
const NOT_A_GAME = /\b(bundle|pack|season pass|battle pass|soundtrack|ost|dlc|demo|upgrade|expansion pass|skin|cosmetic)\b/i;

export function looksLikeExtra(name: string): boolean {
  return NOT_A_GAME.test(name);
}

// The notes of one version instead of a description: "Version 4.2 of Genshin Impact, which
// includes: …", "Patch 1.3 notes", "Update 2.0: …".
export function looksLikePatchNotes(text: string): boolean {
  const start = text.trim().slice(0, 120);
  return /^(version|update|patch|v)\s*\d+(\.\d+)+/i.test(start) ||
    /\bversion\s+\d+(\.\d+)+\s+of\b/i.test(start) ||
    /\bpatch notes\b/i.test(start);
}

// The best result of a name search: the same game (exact words first), never an extra.
export function bestMatch<T extends { name: string }>(items: T[], wanted: string): T | null {
  const games = items.filter((it) => !looksLikeExtra(it.name));
  const exact = namesOf(wanted)
    .map((name) => games.find((it) => words(it.name).join(" ") === words(name).join(" ")))
    .find((it) => it !== undefined);
  return exact ?? games.find((it) => sameGame(it.name, wanted)) ?? null;
}
