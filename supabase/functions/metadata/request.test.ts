// Tests of the checks of a call (request.ts). Run: node --test supabase/functions/metadata/
import assert from "node:assert/strict";
import { test } from "node:test";

import { cacheText, callerAddress, igdbText, readRequest } from "./request.ts";

const ask = (query: string) => readRequest(new URLSearchParams(query));

test("readRequest: a normal call", () => {
  assert.deepEqual(ask("name=Hades&platform=steam&id=1145360&lang=fr"),
    { name: "Hades", platform: "steam", id: "1145360", lang: "fr" });
  assert.equal((ask("name=Hades&platform=local&id=") as { lang: string }).lang, "en"); // any other language: English
});

test("readRequest: refused before any work", () => {
  assert.equal(typeof ask("platform=steam&id=1"), "string"); // no name
  assert.equal(typeof ask(`name=${"a".repeat(201)}&platform=steam`), "string");
  assert.equal(typeof ask("name=Hades&platform=piratebay"), "string"); // not a store of Hurbex
  assert.equal(typeof ask(`name=Hades&platform=epic&id=${"x".repeat(301)}`), "string");
  assert.equal(typeof ask("name=Hades&platform=steam&id=1%0Aevil"), "string"); // a line break
});

test("igdbText: a name can never end the query string early", () => {
  assert.equal(igdbText('Hades"; fields *; where id = 1'), "Hades  fields *  where id = 1");
  assert.equal(igdbText("Back\slash\\"), "Backslash");
});

test("cacheText: the same game in another language or store is another answer", () => {
  const a = { name: "Hades", platform: "steam", id: "1", lang: "fr" as const };
  assert.equal(cacheText(a), cacheText({ ...a, name: "HADES" }));
  assert.notEqual(cacheText(a), cacheText({ ...a, lang: "en" }));
  assert.notEqual(cacheText(a), cacheText({ ...a, platform: "epic" }));
});

test("callerAddress: the first address of x-forwarded-for", () => {
  assert.equal(callerAddress(new Headers({ "x-forwarded-for": "203.0.113.7, 10.0.0.1" })), "203.0.113.7");
  assert.equal(callerAddress(new Headers()), "unknown");
});
