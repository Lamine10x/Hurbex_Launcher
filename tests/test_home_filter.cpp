// Tests of the home filter chips (src/ui/logic/HomeFilter.cpp).
#include "hurbex/ui/HomeFilter.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Home filter: keys are read back the same") {
    for (const HomeFilter f : {HomeFilter{}, HomeFilter{HomeFilterKind::Favorites, 0},
                               HomeFilter{HomeFilterKind::Hidden, 0}, HomeFilter{HomeFilterKind::Collection, 12}}) {
        CHECK(parseHomeFilter(toKey(f)) == f);
    }
    CHECK(toKey(HomeFilter{HomeFilterKind::Collection, 7}) == "c:7");
}

TEST_CASE("Home filter: a broken key means All") {
    CHECK(parseHomeFilter("") == HomeFilter{});
    CHECK(parseHomeFilter("c:") == HomeFilter{});
    CHECK(parseHomeFilter("c:12x") == HomeFilter{});
    CHECK(parseHomeFilter("nothing") == HomeFilter{});
}

TEST_CASE("Home filter: only the games of the collection stay, in order") {
    std::vector<Game> games(4);
    games[0].id = "steam:1";
    games[1].id = "steam:2";
    games[2].id = "epic:3";
    games[3].id = "gog:4";
    const auto kept = onlyMembers(games, {"gog:4", "steam:1", "unknown:9"});
    REQUIRE(kept.size() == 2);
    CHECK(kept[0].id == "steam:1");
    CHECK(kept[1].id == "gog:4");
    CHECK(onlyMembers(games, {}).empty());
}
