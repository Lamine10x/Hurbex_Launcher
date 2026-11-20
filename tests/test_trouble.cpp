// Tests of the difficult-case rules (src/ui/logic/Trouble.cpp).
#include "hurbex/platforms/DemoPlatform.h"
#include "hurbex/ui/Trouble.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>

using namespace hurbex;

TEST_CASE("Trouble: the executable is checked first, then the install folder") {
    Game g;
    CHECK(pathToCheck(g).empty()); // nothing known: nothing to check

    g.installDir = "D:/Games/Lumen";
    CHECK(pathToCheck(g) == std::filesystem::path("D:/Games/Lumen"));

    g.executable = "D:/Games/Lumen/lumen.exe";
    CHECK(pathToCheck(g) == std::filesystem::path("D:/Games/Lumen/lumen.exe"));
}

TEST_CASE("Trouble: a session under 30 seconds means the game closed right away") {
    const auto start = Clock::now();
    Session s;
    s.start = start;

    s.end = start + std::chrono::seconds(4);
    CHECK(closedRightAway(s));

    s.end = start + std::chrono::seconds(29);
    CHECK(closedRightAway(s));

    s.end = start + kQuickExitLimit;
    CHECK_FALSE(closedRightAway(s));

    s.end = start + std::chrono::minutes(45);
    CHECK_FALSE(closedRightAway(s));

    s.end = start - std::chrono::seconds(5); // clock changed during the game: no false alarm
    CHECK_FALSE(closedRightAway(s));
}

TEST_CASE("Trouble: one demo game has a moved executable, the others nothing to check") {
    const auto games = DemoPlatform{}.detect();
    const auto withPath = std::ranges::count_if(games, [](const Game& g) { return !pathToCheck(g).empty(); });
    CHECK(withPath == 1);
}
