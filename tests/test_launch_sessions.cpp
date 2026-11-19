#include "FakePlatform.h"
#include "FakeSystem.h"
#include "MemoryStorage.h"
#include "hurbex/core/Events.h"
#include "hurbex/launch/LaunchService.h"
#include "hurbex/sessions/SessionService.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;
using namespace std::chrono_literals;

TEST_CASE("Launch then quit records a session and closes the launcher Hurbex opened") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Steam);
    auto* steam = p.get();
    steam->launcher = "steam.exe";
    reg.add(std::move(p));

    test::FakeSystem sys;
    test::MemoryStorage storage;
    EventBus bus;
    Clock::time_point now{};
    LaunchService launch(reg, sys, bus, [&] { return now; });
    SessionService sessions(storage, bus);

    int closed = 0;
    bus.subscribe<events::LauncherFerme>([&](const auto&) { ++closed; });

    const auto game = test::FakePlatform::game(PlatformId::Steam, "570", "Dota 2");
    REQUIRE(launch.play(game).ok);
    CHECK(launch.isRunning(game.id));

    now += 90min;
    launch.onGameExited(game.id);
    CHECK_FALSE(launch.isRunning(game.id));
    CHECK(sessions.totalPlaytime(game.id) == 90min);
    CHECK(closed == 1);
    CHECK(steam->closes == 1);
}

TEST_CASE("A launcher opened by the player is never closed") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Steam);
    auto* steam = p.get();
    steam->launcher = "steam.exe";
    reg.add(std::move(p));
    test::FakeSystem sys;
    sys.running.insert("steam.exe");
    EventBus bus;
    LaunchService launch(reg, sys, bus);

    const auto game = test::FakePlatform::game(PlatformId::Steam, "570", "Dota 2");
    REQUIRE(launch.play(game).ok);
    launch.onGameExited(game.id);
    CHECK(steam->closes == 0);
}

TEST_CASE("Launch service lists the running games") {
    PlatformRegistry reg;
    reg.add(std::make_unique<test::FakePlatform>(PlatformId::Steam));
    test::FakeSystem sys;
    EventBus bus;
    LaunchService launch(reg, sys, bus);
    CHECK(launch.runningGames().empty());
    REQUIRE(launch.play(test::FakePlatform::game(PlatformId::Steam, "570", "Dota 2")).ok);
    CHECK(launch.runningGames() == std::vector<GameId>{"steam:570"});
    launch.onGameExited("steam:570");
    CHECK(launch.runningGames().empty());
}
