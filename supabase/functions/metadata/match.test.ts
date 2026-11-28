// Tests of the matching rules (match.ts). Run: node --test supabase/functions/metadata/
// (Node 22.6+ reads TypeScript directly; Deno can run them too: deno test).
import assert from "node:assert/strict";
import { test } from "node:test";

import { bestMatch, looksLikeExtra, looksLikePatchNotes, namesOf, sameGame, words } from "./match.ts";

test("words: no accents, symbols or case", () => {
  assert.deepEqual(words("Overwatch® 2"), ["overwatch", "2"]);
  assert.deepEqual(words("Honkai: Star Rail"), ["honkai", "star", "rail"]);
  assert.deepEqual(words("Assassin’s Creed Origins"), ["assassins", "creed", "origins"]);
  assert.deepEqual(words("Pokémon"), ["pokemon"]);
});

test("sameGame: an edition of the game yes, another game no", () => {
  assert.ok(sameGame("Portal 2", "Portal 2"));
  assert.ok(sameGame("Overwatch® 2", "Overwatch 2"));
  assert.ok(sameGame("The Witcher 3: Wild Hunt - Game of the Year Edition", "The Witcher 3 Wild Hunt"));
  assert.ok(sameGame("Celeste", "Celeste Deluxe Edition")); // a local folder named after its edition
  assert.ok(!sameGame("Minecraft Dungeons II", "Minecraft"));
  assert.ok(!sameGame("Minecraft Legends", "Minecraft"));
  assert.ok(!sameGame("Portal", "Portal 2"));
  assert.ok(!sameGame("", "Portal"));
});

test("looksLikeExtra: bundles, packs and passes are not the game", () => {
  assert.ok(looksLikeExtra("Overwatch® - Ultimate Battle Pass Bundle 2026: Season 5"));
  assert.ok(looksLikeExtra("Overwatch® Starter Pack 2026: Season 5"));
  assert.ok(looksLikeExtra("Overwatch 2: Invasion Bundle"));
  assert.ok(looksLikeExtra("Minecraft Dungeons II Deluxe Upgrade"));
  assert.ok(!looksLikeExtra("Overwatch 2"));
  assert.ok(!looksLikeExtra("Packing Up")); // "pack" must be a whole word
});

test("looksLikePatchNotes: version notes are not a description", () => {
  assert.ok(looksLikePatchNotes("Version 4.2 of Genshin Impact, which includes: • New characters"));
  assert.ok(looksLikePatchNotes("Version 2.3 of Honkai: Star Rail, which includes: • New characters"));
  assert.ok(looksLikePatchNotes("Patch 1.3 is live with new maps"));
  assert.ok(looksLikePatchNotes("Update 2.0: the biggest update yet"));
  assert.ok(!looksLikePatchNotes("Step into Teyvat, a vast world teeming with life and flowing with elemental energy."));
  assert.ok(!looksLikePatchNotes("Honkai Impact 3rd - Ultimate anime action made real!"));
});

test("bestMatch: the real game first, nothing rather than a wrong one", () => {
  const minecraft = [
    { name: "Minecraft Dungeons II", id: 1 },
    { name: "Minecraft Dungeons", id: 2 },
    { name: "Minecraft Legends", id: 3 },
  ];
  assert.equal(bestMatch(minecraft, "Minecraft"), null);
  const overwatch = [
    { name: "Overwatch® - Ultimate Battle Pass Bundle 2026: Season 5", id: 1 },
    { name: "Overwatch® Starter Pack 2026: Season 5", id: 2 },
  ];
  assert.equal(bestMatch(overwatch, "Overwatch 2"), null);
  // The game itself, renamed "Overwatch" by Blizzard, is found under its old name.
  const steam = [{ name: "Overwatch® - Invasion Bundle", id: 2437280 }, { name: "Overwatch®", id: 2357570 }];
  assert.equal(bestMatch(steam, "Overwatch 2")?.id, 2357570);
  const portal = [{ name: "Portal 2 - Soundtrack", id: 1 }, { name: "Portal", id: 2 }, { name: "Portal 2", id: 3 }];
  assert.equal(bestMatch(portal, "Portal 2")?.id, 3);
  const witcher = [{ name: "The Witcher 3: Wild Hunt - Game of the Year Edition", id: 9 }];
  assert.equal(bestMatch(witcher, "The Witcher 3 Wild Hunt")?.id, 9);
});

test("namesOf: a renamed game is also looked for under its new name, others are not", () => {
  assert.deepEqual(namesOf("Overwatch 2"), ["Overwatch 2", "Overwatch"]);
  assert.deepEqual(namesOf("Portal 2"), ["Portal 2"]);
  assert.ok(sameGame("Overwatch®", "Overwatch 2"));
  assert.ok(!sameGame("Portal", "Portal 2"));
});
