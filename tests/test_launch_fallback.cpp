// Tests of the "open the launcher" fallback (C2): automatic in LaunchService, and the
// fallback command of every store (LaunchOptions.openPlatformLauncher).
#include "FakePlatform.h"
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/launch/LaunchService.h"
#include "hurbex/platforms/BattleNetPlatform.h"
#include "hurbex/platforms/EaPlatform.h"
#include "hurbex/platforms/EpicPlatform.h"
#include "hurbex/platforms/GogPlatform.h"
#include "hurbex/platforms/HoYoPlayPlatform.h"
#include "hurbex/platforms/RiotPlatform.h"
#include "hurbex/platforms/RockstarPlatform.h"
#include "hurbex/platforms/SteamPlatform.h"
#include "hurbex/platforms/UbisoftPlatform.h"
#include "hurbex/platforms/UninstallRegistry.h"
#include "hurbex/platforms/XboxPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Fallback: a failed direct launch opens the store's launcher") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Ubisoft);
    auto* store = p.get();
    store->launcher = "UbisoftConnect.exe";
    store->failDirect = true;
    reg.add(std::move(p));
    test::FakeSystem sys;
    EventBus bus;
    LaunchService launch(reg, sys, bus);

    const auto game = test::FakePlatform::game(PlatformId::Ubisoft, "5595", "Far Cry 5");
    const auto result = launch.play(game);
    CHECK(result.ok);
    CHECK(result.openedLauncher); // the screen says "launcher opened"
    REQUIRE(store->launchCalls.size() == 2);
    CHECK_FALSE(store->launchCalls[0].openPlatformLauncher);
    CHECK(store->launchCalls[1].openPlatformLauncher);
    CHECK(launch.isRunning(game.id)); // the game may still be started from the launcher: followed

    store->failDirect = false;
    const auto direct = launch.play(test::FakePlatform::game(PlatformId::Ubisoft, "1", "Other"));
    CHECK(direct.ok);
    CHECK_FALSE(direct.openedLauncher);
}

TEST_CASE("Fallback: no launcher (local folder), the error is shown") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Local);
    p->failDirect = true; // no launcher process: no fallback possible
    reg.add(std::move(p));
    test::FakeSystem sys;
    EventBus bus;
    LaunchService launch(reg, sys, bus);
    const auto result = launch.play(test::FakePlatform::game(PlatformId::Local, "x", "Celeste"));
    CHECK_FALSE(result.ok);
    CHECK(result.error == "error.launch_failed");
}

TEST_CASE("Fallback: every store has an 'open the launcher' command") {
    const test::TempDir dir;
    test::FakeSystem sys;
    sys.registry[std::string(RockstarPlatform::kRootKey) + "\\Launcher|InstallFolder"] = dir.path().string();
    sys.registry[std::string(HoYoPlayPlatform::kGlobalKey) + "|InstallPath"] = dir.path().string();
    sys.registry[std::string(kUninstallKey) + "\\Battle.net|DisplayName"] = "Battle.net";
    sys.registry[std::string(kUninstallKey) + "\\Battle.net|InstallLocation"] = dir.path().string();
    dir.write("riot/RiotClientInstalls.json", R"({"rc_default":"C:/Riot Games/Riot Client/RiotClientServices.exe"})");
    sys.signers["C:/Riot Games/Riot Client/RiotClientServices.exe"] = "Riot Games, Inc.";

    std::vector<std::unique_ptr<IPlatform>> stores;
    stores.push_back(std::make_unique<SteamPlatform>(sys));
    stores.push_back(std::make_unique<EpicPlatform>(sys, dir.path()));
    stores.push_back(std::make_unique<GogPlatform>(sys));
    stores.push_back(std::make_unique<UbisoftPlatform>(sys));
    stores.push_back(std::make_unique<EaPlatform>(sys));
    stores.push_back(std::make_unique<BattleNetPlatform>(sys));
    stores.push_back(std::make_unique<RiotPlatform>(sys, dir.path() / "riot"));
    stores.push_back(std::make_unique<HoYoPlayPlatform>(sys));
    stores.push_back(std::make_unique<RockstarPlatform>(sys));
    stores.push_back(std::make_unique<XboxPlatform>(sys, std::vector<std::filesystem::path>{}));

    Game game;
    game.platformGameId = "42";
    for (const auto& store : stores) {
        INFO("platform " << toKey(store->id()));
        const auto before = sys.openedUris.size() + sys.startedExes.size();
        CHECK(store->launch(game, {.openPlatformLauncher = true}).ok);
        CHECK(sys.openedUris.size() + sys.startedExes.size() == before + 1); // exactly one action
        CHECK(store->launcherProcess().has_value());
    }
}

TEST_CASE("Launch: the program chosen by the player replaces the detected one") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Local);
    auto* local = p.get();
    reg.add(std::move(p));
    test::FakeSystem sys;
    EventBus bus;
    LaunchService launch(reg, sys, bus);

    auto game = test::FakePlatform::game(PlatformId::Local, "x", "Ruins");
    game.executable = "D:/Jeux/Ruins/Ruins.exe";
    REQUIRE(launch.play(game, {.executable = "D:/Jeux/Ruins/Ruins/Binaries/Win64/Ruins-Win64-Shipping.exe"}).ok);
    CHECK(local->launchedGames.back().executable.filename() == "Ruins-Win64-Shipping.exe");
    // Nothing chosen: the detected program. (Another game id: the first one is still running.)
    auto other = game;
    other.id = makeGameId(PlatformId::Local, "y");
    REQUIRE(launch.play(other).ok);
    CHECK(local->launchedGames.back().executable.filename() == "Ruins.exe");
}

TEST_CASE("Launch: a game already running is not started again, its window is shown") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Local);
    auto* local = p.get();
    reg.add(std::move(p));
    test::FakeSystem sys;
    EventBus bus;
    LaunchService launch(reg, sys, bus);

    auto game = test::FakePlatform::game(PlatformId::Local, "x", "Ruins");
    game.executable = "D:/Jeux/Ruins/Ruins.exe";
    sys.running.insert("Ruins.exe"); // started by the player outside Hurbex
    sys.processes.push_back({.pid = 77, .exe = "d:\\jeux\\ruins\\RUINS.exe", .started = {}}); // case, slashes
    const auto result = launch.play(game);
    CHECK(result.ok);
    CHECK(result.alreadyRunning);
    CHECK(local->launches == 0);
    REQUIRE(sys.broughtToFront.size() == 1);
    CHECK(sys.broughtToFront[0] == 77);

    sys.running.clear();
    sys.processes.clear();
    REQUIRE(launch.play(game).ok); // started by Hurbex now
    CHECK(local->launches == 1);
    CHECK(launch.play(game).alreadyRunning); // a second click: shown, not started again
    CHECK(local->launches == 1);
}

TEST_CASE("Launch: another game with the same program name does not block this one") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Local);
    auto* local = p.get();
    reg.add(std::move(p));
    test::FakeSystem sys;
    EventBus bus;
    LaunchService launch(reg, sys, bus);

    auto game = test::FakePlatform::game(PlatformId::Local, "b", "Second RPG");
    game.executable = "D:/Jeux/Second RPG/Game.exe";
    // Another RPG Maker game runs: its program is also called Game.exe, in another folder.
    sys.running.insert("Game.exe");
    sys.processes.push_back({.pid = 12, .exe = "D:/Jeux/First RPG/Game.exe", .started = {}});
    const auto result = launch.play(game);
    CHECK(result.ok);
    CHECK_FALSE(result.alreadyRunning);
    CHECK(local->launches == 1);
    CHECK(sys.broughtToFront.empty());
}
