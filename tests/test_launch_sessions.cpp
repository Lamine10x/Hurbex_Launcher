#include "FakePlatform.h"
#include "FakeSystem.h"
#include "MemoryStorage.h"
#include "hurbex/core/Events.h"
#include "hurbex/launch/LaunchService.h"
#include "hurbex/sessions/SessionService.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;
using namespace std::chrono_literals;

TEST_CASE("Lancer puis quitter un jeu enregistre une session et ferme le launcher ouvert par Hurbex") {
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

TEST_CASE("Un launcher déjà ouvert par le joueur n'est jamais fermé") {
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
