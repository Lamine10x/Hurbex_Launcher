#include "hurbex/adapters/SqliteStorage.h"
#include "hurbex/platforms/DemoPlatform.h"

#include <catch2/catch_test_macros.hpp>

#include <set>

using namespace hurbex;

TEST_CASE("Demo: DemoPlatform detects exactly 50 games") {
    const DemoPlatform demo;
    CHECK(demo.isInstalled());
    CHECK(demo.detect().size() == 50);
}

TEST_CASE("Demo: all demo game ids are unique and start with demo:") {
    const auto games = DemoPlatform{}.detect();
    std::set<GameId> ids;
    for (const auto& g : games) {
        CHECK(g.id.starts_with("demo:"));
        CHECK(g.platform == PlatformId::Demo);
        CHECK_FALSE(g.name.empty());
        ids.insert(g.id);
    }
    CHECK(ids.size() == games.size());
    CHECK(games.front().id == "demo:001");
    CHECK(games.back().id == "demo:050");
}

TEST_CASE("Demo: demo list is identical between two calls") {
    const DemoPlatform demo;
    const auto first = demo.detect();
    const auto second = demo.detect();
    REQUIRE(first.size() == second.size());
    for (std::size_t i = 0; i < first.size(); ++i) {
        CHECK(first[i].id == second[i].id);
        CHECK(first[i].name == second[i].name);
        CHECK(first[i].needsUpdate == second[i].needsUpdate);
    }
}

TEST_CASE("Demo: launch returns ok without process id") {
    DemoPlatform demo;
    const auto games = demo.detect();
    const auto result = demo.launch(games.front(), {});
    CHECK(result.ok);
    CHECK_FALSE(result.processId.has_value());
    CHECK_FALSE(demo.launcherProcess().has_value());
    CHECK(demo.closeLauncher());
}

TEST_CASE("Demo: demo game keeps its platform after a SQLite round-trip") {
    SqliteStorage db(":memory:");
    db.upsertGame(DemoPlatform{}.detect().front());
    const auto games = db.loadGames();
    REQUIRE(games.size() == 1);
    CHECK(games[0].platform == PlatformId::Demo); // et pas Local
}

TEST_CASE("Demo: a year of fake sessions, always the same, never in the future") {
    const auto now = Clock::time_point(std::chrono::sys_days(std::chrono::year(2026) / 11 / 19)) + std::chrono::hours(15);
    const auto a = DemoPlatform::demoSessions(now);
    const auto b = DemoPlatform::demoSessions(now);
    REQUIRE(a.size() > 150);
    REQUIRE(a.size() == b.size());
    CHECK(a.front().game == b.front().game);
    for (const auto& s : a) {
        CHECK(s.end <= now);
        CHECK(s.end > s.start);
        CHECK(s.game.starts_with("demo:"));
    }
}
