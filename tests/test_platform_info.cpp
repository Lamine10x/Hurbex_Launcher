// Tests of the platforms screen rules (src/ui/logic/PlatformInfo.cpp)
// and of the "include in my library" choice (LibraryService).
#include "FakePlatform.h"
#include "MemoryStorage.h"
#include "hurbex/library/LibraryService.h"
#include "hurbex/ui/PlatformInfo.h"

#include <catch2/catch_test_macros.hpp>

#include <set>

using namespace hurbex;

TEST_CASE("Platforms: every listed platform has a key, a badge, and no demo") {
    const auto list = listedPlatforms();
    CHECK(list.size() == 11);
    std::set<std::string> badges;
    for (const auto id : list) {
        CHECK(id != PlatformId::Demo);
        CHECK(platformFromKey(toKey(id)) == id);
        badges.insert(monogram(id));
    }
    CHECK(badges.size() == list.size()); // two cards never share a badge
    CHECK(monogram(PlatformId::Gog) == "GOG");
    CHECK_FALSE(platformFromKey("nintendo").has_value());
}

TEST_CASE("Platforms: the folder shown is the parent shared by most games") {
    std::vector<Game> games(4);
    games[0].installDir = "C:/Steam/common/Alpha";
    games[1].installDir = "D:/Other/Beta";
    games[2].installDir = "C:/Steam/common/Gamma";
    // games[3] has no folder (a store link only)
    CHECK(mainFolder(games) == std::filesystem::path("C:/Steam/common"));
    CHECK(mainFolder({}).empty());
    CHECK(mainFolder({games[1]}) == std::filesystem::path("D:/Other"));
}

TEST_CASE("Platforms: the excluded list is read and written back") {
    CHECK(parsePlatformKeys("").empty());
    CHECK(parsePlatformKeys("steam,ea") == std::vector{PlatformId::Steam, PlatformId::Ea});
    CHECK(parsePlatformKeys("steam,,unknown,steam,gog") == std::vector{PlatformId::Steam, PlatformId::Gog});
    CHECK(joinPlatformKeys({PlatformId::Epic, PlatformId::Local}) == "epic,local");
    CHECK(joinPlatformKeys({}).empty());
}

TEST_CASE("Platforms: an excluded platform leaves the library but keeps its games") {
    PlatformRegistry reg;
    test::MemoryStorage storage;
    EventBus bus;
    auto steam = std::make_unique<test::FakePlatform>(PlatformId::Steam);
    steam->games = {test::FakePlatform::game(PlatformId::Steam, "1", "Alpha")};
    auto epic = std::make_unique<test::FakePlatform>(PlatformId::Epic);
    epic->games = {test::FakePlatform::game(PlatformId::Epic, "2", "Beta")};
    reg.add(std::move(steam));
    reg.add(std::move(epic));
    LibraryService library{reg, storage, bus};
    library.refresh();
    REQUIRE(library.games().size() == 2);

    library.setExcludedPlatforms({PlatformId::Epic});
    CHECK(library.games().size() == 1);
    CHECK(library.games().front().name == "Alpha");
    CHECK(library.games({.allPlatforms = true}).size() == 2); // the platforms screen still counts them
    CHECK(library.find("epic:2").has_value());                 // its page, sessions and notes are kept

    library.setExcludedPlatforms({});
    CHECK(library.games().size() == 2);
}
