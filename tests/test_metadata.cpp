// Tests of the covers from SteamGridDB through the Supabase function
// (src/services/metadata/MetadataService.cpp), with a fake network.
#include "FakeNetwork.h"
#include "MemoryStorage.h"
#include "TempDir.h"
#include "hurbex/metadata/MetadataService.h"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <map>
#include <set>

using namespace hurbex;

namespace {

const std::string kEndpoint = "https://demo.supabase.co/functions/v1/metadata";

Game portal() {
    Game g;
    g.id = "steam:620";
    g.platform = PlatformId::Steam;
    g.platformGameId = "620";
    g.name = "Portal 2";
    return g;
}

std::string askUrl(const Game& g) {
    return kEndpoint + "?name=" + urlEncode(g.name) + "&platform=steam&id=" + g.platformGameId + "&lang=en";
}

struct Setup {
    test::TempDir dir;
    test::FakeNetwork network;
    test::MemoryStorage storage;
    std::set<GameId> covers;              // games that have a cover
    std::map<GameId, std::string> saved;  // picture content given to saveCover
    MetadataService service{network, storage,
                            MetadataLinks{kEndpoint, "anon-key",
                                          [this](const GameId& id) { return covers.contains(id); },
                                          [this](const GameId& id, const std::filesystem::path& picture) {
                                              std::ifstream in(picture, std::ios::binary);
                                              saved[id] = std::string(std::istreambuf_iterator<char>(in), {});
                                              covers.insert(id);
                                              return true;
                                          }},
                            dir.path() / "tmp"};
};

} // namespace

TEST_CASE("Metadata: the function's answer is read, only https covers are kept") {
    const auto m = parseMetadata(R"({"name":"Portal 2","descriptionLang":"fr","cover":"https://cdn2.steamgriddb.com/grid/a.png","description":"Puzzles","genres":["Puzzle","Shooter"]})");
    REQUIRE(m.has_value());
    CHECK(m->name == "Portal 2");
    CHECK(m->descriptionLang == "fr");
    CHECK(m->coverUrl == "https://cdn2.steamgriddb.com/grid/a.png");
    CHECK(m->description == "Puzzles");
    CHECK(m->genres.size() == 2);
    CHECK(parseMetadata(R"({"cover":"file:///C:/x.png"})")->coverUrl.empty());
    CHECK(parseMetadata(R"({"cover":null})")->coverUrl.empty());
    CHECK_FALSE(parseMetadata("not json").has_value());
}

TEST_CASE("Metadata: English text announced as French is marked English") {
    // The Steam store answers in English when a game has no French description.
    CHECK(looksEnglish("You've inherited your grandfather's old farm plot in Stardew Valley. Armed with tools and a few coins."));
    CHECK_FALSE(looksEnglish("Vous héritez de la vieille ferme de votre grand-père dans la vallée de Stardew."));
    CHECK_FALSE(looksEnglish("Puzzles"));
    CHECK_FALSE(looksEnglish(""));
    const auto m = parseMetadata(R"({"descriptionLang":"fr","description":"Explore the ruins and fight with your friends in the dark."})");
    REQUIRE(m.has_value());
    CHECK(m->descriptionLang == "en");
    const auto f = parseMetadata(R"({"descriptionLang":"fr","description":"Explorez les ruines et combattez avec vos amis dans le noir."})");
    CHECK(f->descriptionLang == "fr");
}

TEST_CASE("Metadata: the cover is asked with the anon key, downloaded and saved once", "[cover]") {
    Setup s;
    const auto game = portal();
    s.network.answers[askUrl(game)] = {200, R"({"cover":"https://cdn2.steamgriddb.com/grid/p2.png"})"};
    s.network.answers["https://cdn2.steamgriddb.com/grid/p2.png"] = {200, "PNGDATA"};

    bool added = false;
    s.service.fetch(game, [&](bool ok) { added = ok; });
    CHECK(added);
    CHECK(s.saved.at("steam:620") == "PNGDATA");
    REQUIRE(s.network.headersSent.size() == 2);
    CHECK(s.network.headersSent[0][0].second == "Bearer anon-key");
    CHECK(s.network.headersSent[1].empty()); // the picture itself: no key sent to the image server
    CHECK(std::filesystem::is_empty(s.dir.path() / "tmp")); // the downloaded file was removed

    // Asked once: the second time nothing is asked.
    s.covers.clear();
    s.service.fetch(game, [](bool) {});
    CHECK(s.network.asked.size() == 2);
}

TEST_CASE("Metadata: a game with a cover gets its page, never a new picture; offline is asked again") {
    Setup s;
    const auto game = portal();
    s.covers.insert(game.id);
    s.network.answers[askUrl(game)] = {200, R"({"cover":"https://cdn2.steamgriddb.com/grid/p2.png","description":"Puzzles","genres":["Puzzle"]})"};
    bool changed = false;
    s.service.fetch(game, [&](bool ok) { changed = ok; });
    CHECK(changed);
    CHECK(s.network.asked.size() == 1); // the page only: the player's cover stays
    CHECK(s.saved.empty());
    const auto page = s.service.cached(game.id);
    REQUIRE(page.has_value());
    CHECK(page->description == "Puzzles");
    s.network.answers.clear();
    s.storage.settings.erase(MetadataService::cacheKey(game.id));

    s.covers.clear();
    s.service.fetch(game, [](bool ok) { CHECK_FALSE(ok); }); // no answer = no network
    CHECK_FALSE(s.storage.settings.contains(MetadataService::cacheKey(game.id))); // asked again later

    s.network.answers[askUrl(game)] = {200, R"({"cover":null})"};
    s.service.fetch(game, [](bool) {});
    CHECK(s.storage.settings.contains(MetadataService::cacheKey(game.id))); // nothing found: not asked again
}

TEST_CASE("Metadata: without a configured project, Hurbex stays offline") {
    test::FakeNetwork network;
    test::MemoryStorage storage;
    MetadataService service(network, storage, MetadataLinks{}, "unused");
    bool called = false;
    service.fetch(portal(), [&](bool ok) { called = true; CHECK_FALSE(ok); });
    CHECK(called);
    CHECK(network.asked.empty());
}

TEST_CASE("Metadata: the online config gives the function's address, empty means offline") {
    test::TempDir dir;
    dir.write("online.json", R"({"supabaseUrl":"https://abc.supabase.co/","anonKey":"public"})");
    const auto config = readOnlineConfig(dir.path() / "online.json");
    CHECK(config.metadataEndpoint == "https://abc.supabase.co/functions/v1/metadata");
    CHECK(config.anonKey == "public");
    dir.write("empty.json", R"({"supabaseUrl":"","anonKey":""})");
    CHECK(readOnlineConfig(dir.path() / "empty.json").metadataEndpoint.empty());
    CHECK(readOnlineConfig(dir.path() / "missing.json").metadataEndpoint.empty());
}

TEST_CASE("Metadata: a picture lost with the connection is asked again alone; a dead link is not", "[cover]") {
    Setup s;
    const auto game = portal();
    s.network.answers[askUrl(game)] = {200, R"({"cover":"https://cdn2.steamgriddb.com/grid/p2.png","description":"Puzzles"})"};
    // The page arrives, then the connection drops before the picture (no answer = status 0).
    s.service.fetch(game, [](bool changed) { CHECK(changed); }); // the page is new
    CHECK(s.saved.empty());
    CHECK(s.service.cached(game.id).has_value());

    // Next scan, network back: only the picture is asked, the page is not asked again.
    s.network.asked.clear();
    s.network.answers["https://cdn2.steamgriddb.com/grid/p2.png"] = {200, "PNGDATA"};
    bool changed = false;
    s.service.fetch(game, [&](bool ok) { changed = ok; });
    CHECK(changed);
    CHECK(s.network.asked == std::vector<std::string>{"https://cdn2.steamgriddb.com/grid/p2.png"});
    CHECK(s.saved.at("steam:620") == "PNGDATA");

    // Saved: never asked again, even if the cover goes away (the player reset it).
    s.covers.clear();
    s.network.asked.clear();
    s.service.fetch(game, [](bool) {});
    CHECK(s.network.asked.empty());

    // A picture that no longer exists (404) is not asked again either.
    Game other = portal();
    other.id = "steam:400";
    other.platformGameId = "400";
    s.network.answers[askUrl(other)] = {200, R"({"cover":"https://cdn2.steamgriddb.com/grid/gone.png"})"};
    s.network.answers["https://cdn2.steamgriddb.com/grid/gone.png"] = {404, ""};
    s.service.fetch(other, [](bool) {});
    s.network.asked.clear();
    s.service.fetch(other, [](bool) {});
    CHECK(s.network.asked.empty());
}
