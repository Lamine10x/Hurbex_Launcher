// Tests of sorting, letter jump and search (src/services/library/LibraryQuery.cpp).
#include "FakePlatform.h"
#include "MemoryStorage.h"
#include "hurbex/library/LibraryQuery.h"
#include "hurbex/library/LibraryService.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;
using namespace std::chrono_literals;
using hurbex::test::FakePlatform;

namespace {

std::vector<Game> sample() {
    // Names written with accents and capitals on purpose (UTF-8).
    return {
        FakePlatform::game(PlatformId::Steam, "1", "zelos"),
        FakePlatform::game(PlatformId::Steam, "2", "\xC3\x89lan Vital"),     // Élan Vital
        FakePlatform::game(PlatformId::Epic, "3", "Celeste"),
        FakePlatform::game(PlatformId::Gog, "4", "\xC5\x92uvre noire"),     // Œuvre noire
        FakePlatform::game(PlatformId::Local, "5", "ember Rift"),
        FakePlatform::game(PlatformId::Local, "6", "Echo"),
    };
}

std::vector<std::string> names(const std::vector<Game>& games) {
    std::vector<std::string> out;
    for (const auto& g : games) {
        out.push_back(g.name);
    }
    return out;
}

} // namespace

TEST_CASE("Search key: lower case and accents removed") {
    CHECK(foldForSearch("\xC3\x89lan VITAL") == "elan vital");
    CHECK(foldForSearch("\xC5\x92uvre") == "oeuvre");
    CHECK(foldForSearch("Stra\xC3\x9F" "e") == "strasse"); // Straße
    CHECK(foldForSearch("\xC3\xA7\xC3\xA0 \xC3\xAF\xC3\xB1") == "ca in");   // çà ïñ
    CHECK(foldForSearch("\xE6\x97\xA5\xE6\x9C\xAC") == "\xE6\x97\xA5\xE6\x9C\xAC"); // Japanese kept as is
    CHECK(foldForSearch("broken \xC3") == "broken \xC3"); // cut UTF-8: no crash
}

TEST_CASE("Sort A to Z ignores case and accents") {
    auto games = sample();
    sortGames(games, LibrarySort::AToZ, {});
    CHECK(names(games) == std::vector<std::string>{"Celeste", "Echo", "\xC3\x89lan Vital", "ember Rift",
                                                    "\xC5\x92uvre noire", "zelos"});
}

TEST_CASE("Sort My layout: placed games first, others A to Z") {
    auto games = sample();
    games[0].customOrder = 1; // zelos
    games[3].customOrder = 0; // Œuvre noire
    sortGames(games, LibrarySort::MyLayout, {});
    CHECK(names(games) == std::vector<std::string>{"\xC5\x92uvre noire", "zelos", "Celeste", "Echo",
                                                    "\xC3\x89lan Vital", "ember Rift"});
}

TEST_CASE("Sort by playtime and by last played") {
    auto games = sample();
    const Clock::time_point t0(1000h);
    GameStatsById stats;
    stats["steam:1"] = {.playtime = 2h, .lastPlayed = t0};
    stats["epic:3"] = {.playtime = 10h, .lastPlayed = t0 - 48h};
    stats["local:6"] = {.playtime = 2h, .lastPlayed = t0 + 1h};

    sortGames(games, LibrarySort::Playtime, stats);
    // Celeste 10 h, then Echo and zelos (2 h each, A to Z), then never played A to Z.
    CHECK(names(games) == std::vector<std::string>{"Celeste", "Echo", "zelos", "\xC3\x89lan Vital", "ember Rift",
                                                    "\xC5\x92uvre noire"});

    sortGames(games, LibrarySort::LastPlayed, stats);
    CHECK(names(games) == std::vector<std::string>{"Echo", "zelos", "Celeste", "\xC3\x89lan Vital", "ember Rift",
                                                    "\xC5\x92uvre noire"});
}

TEST_CASE("Letter jump: first game, then the next one with the same letter") {
    auto games = sample();
    sortGames(games, LibrarySort::AToZ, {}); // Celeste, Echo, Élan, ember, Œuvre, zelos
    CHECK(jumpToLetter(games, "e", std::nullopt) == 1U);
    CHECK(jumpToLetter(games, "E", 0U) == 1U);         // on Celeste: first E
    CHECK(jumpToLetter(games, "e", 1U) == 2U);         // on Echo: next E (Élan)
    CHECK(jumpToLetter(games, "e", 3U) == 1U);         // on ember (last E): back to the first
    CHECK(jumpToLetter(games, "\xC3\xA9", 0U) == 1U);  // typing "é" works like "e"
    CHECK(jumpToLetter(games, "o", 0U) == 4U);         // Œuvre starts with "oe"
    CHECK_FALSE(jumpToLetter(games, "q", 0U));
    CHECK_FALSE(jumpToLetter({}, "a", std::nullopt));
}

TEST_CASE("Search by name ignores case and accents") {
    CHECK(names(filterByName(sample(), "ELAN")) == std::vector<std::string>{"\xC3\x89lan Vital"});
    CHECK(names(filterByName(sample(), "\xC3\xA9LA")) == std::vector<std::string>{"\xC3\x89lan Vital"}); // "éLA"
    CHECK(filterByName(sample(), "el").size() == 3); // Celeste, Élan Vital, zelos
    CHECK(names(filterByName(sample(), "rift")) == std::vector<std::string>{"ember Rift"});
    CHECK(filterByName(sample(), "").size() == 6);
    CHECK(filterByName(sample(), "xyz").empty());
}

TEST_CASE("LibraryService applies sort, stats and search together") {
    PlatformRegistry registry;
    auto platform = std::make_unique<FakePlatform>(PlatformId::Steam);
    platform->games = {FakePlatform::game(PlatformId::Steam, "1", "Beta"),
                       FakePlatform::game(PlatformId::Steam, "2", "Alpha"),
                       FakePlatform::game(PlatformId::Steam, "3", "Gamma")};
    registry.add(std::move(platform));
    test::MemoryStorage storage;
    EventBus bus;
    LibraryService library(registry, storage, bus);
    library.refresh();

    GameStatsById stats;
    stats["steam:3"].playtime = 5h;
    const auto byPlaytime = library.games({.sort = LibrarySort::Playtime, .stats = &stats});
    CHECK(names(byPlaytime) == std::vector<std::string>{"Gamma", "Alpha", "Beta"});

    const auto found = library.games({.sort = LibrarySort::AToZ, .search = "ta"});
    CHECK(names(found) == std::vector<std::string>{"Beta"});
}

#include "hurbex/library/GameSettings.h"

TEST_CASE("Game settings: properties saved per game and used to launch") {
    test::MemoryStorage storage;
    GameSettings settings(storage);
    CHECK(settings.load("steam:570").arguments.empty());
    settings.save("steam:570", {.arguments = "-novid -high", .runAsAdministrator = true, .saveFolder = "C:/Saves/Dota"});
    const auto p = settings.load("steam:570");
    CHECK(p.arguments == "-novid -high");
    CHECK(p.runAsAdministrator);
    CHECK(p.saveFolder == std::filesystem::path("C:/Saves/Dota"));
    CHECK(settings.load("steam:620").arguments.empty()); // another game: its own properties

    const auto options = settings.launchOptions("steam:570", true);
    CHECK(options.extraArguments == "-novid -high");
    CHECK(options.runAsAdministrator);
    CHECK(options.openPlatformLauncher);
}

#include "hurbex/ui/Palette.h"

TEST_CASE("Palette: games then actions, filtered without case or accents") {
    const std::vector<PaletteAction> actions = {{"stats", "See my statistics", "Playtime and calendar"},
                                                {"settings", "Settings", "Language, animations"}};
    auto all = paletteResults(sample(), actions, "");
    REQUIRE(all.size() == 6 + 2); // at most 6 games, then every action
    CHECK(all[5].kind == PaletteEntry::Kind::Game);
    CHECK(all[6].kind == PaletteEntry::Kind::Action);

    const auto found = paletteResults(sample(), actions, "ELAN");
    REQUIRE(found.size() == 1);
    CHECK(found[0].title == "\xC3\x89lan Vital");

    const auto statsOnly = paletteResults(sample(), actions, "calendar"); // the hint matches too
    REQUIRE(statsOnly.size() == 1);
    CHECK(statsOnly[0].id == "stats");

    CHECK(paletteResults(sample(), actions, "xyz").empty());
    CHECK(paletteResults(sample(), actions, "", 2).size() == 2 + 2);

    // Tab: from the games to the first action, and back.
    CHECK(nextGroup(all, 0) == 6);
    CHECK(nextGroup(all, 7) == 0);
    CHECK(nextGroup({}, 3) == 0);
}
