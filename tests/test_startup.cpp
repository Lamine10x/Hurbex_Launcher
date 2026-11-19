// Tests of the launchers started with Windows (fake list: the real registry is never changed)
// and of the clean close of a launcher after the game.
#include "FakePlatform.h"
#include "FakeStartupEntries.h"
#include "FakeSystem.h"
#include "MemoryStorage.h"
#include "hurbex/launch/LaunchService.h"
#include "hurbex/startup/LauncherStartupService.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

namespace {

test::FakeStartupEntries sampleEntries() {
    test::FakeStartupEntries fake;
    fake.entries = {
        {"HKCU\\Run\\Steam", "Steam", "\"C:\\Program Files (x86)\\Steam\\steam.exe\" -silent", true, true},
        {"HKCU\\Run\\EpicGamesLauncher", "EpicGamesLauncher",
         "\"C:\\Program Files (x86)\\Epic Games\\Launcher\\Portal\\Binaries\\Win32\\EpicGamesLauncher.exe\" -silent",
         true, true},
        {"HKCU\\Run\\Discord", "Discord", "C:\\Users\\me\\AppData\\Local\\Discord\\Update.exe --processStart Discord.exe",
         true, true},
        {"HKLM\\Run\\Battle.net", "Battle.net", "C:/Program Files (x86)/Battle.net/Battle.net Launcher.exe", true,
         false},
        {"HKCU\\Run\\OtherLauncher", "Other", "C:\\Tools\\Launcher.exe", true, true}, // not Rockstar's
    };
    return fake;
}

} // namespace

TEST_CASE("Startup: which commands are store launchers") {
    CHECK(LauncherStartupService::launcherOf("\"C:\\Program Files (x86)\\Steam\\steam.exe\" -silent") ==
          PlatformId::Steam);
    CHECK(LauncherStartupService::launcherOf("C:/Program Files/Rockstar Games/Launcher/Launcher.exe") ==
          PlatformId::Rockstar);
    CHECK(LauncherStartupService::launcherOf("C:\\Riot Games\\Riot Client\\RiotClientServices.exe") == PlatformId::Riot);
    CHECK_FALSE(LauncherStartupService::launcherOf("C:\\Tools\\Launcher.exe"));
    CHECK_FALSE(LauncherStartupService::launcherOf("C:\\Program Files\\notsteam.exe"));
}

TEST_CASE("Startup: only launchers are listed; reading changes nothing") {
    auto fake = sampleEntries();
    test::MemoryStorage storage;
    const LauncherStartupService service(fake, storage);
    const auto launchers = service.launchers();
    REQUIRE(launchers.size() == 3); // Steam, Epic, Battle.net; never Discord or an unknown tool
    CHECK(launchers[0].platform == PlatformId::Steam);
    CHECK(launchers[2].platform == PlatformId::BattleNet);
    CHECK(fake.changes == 0);
}

TEST_CASE("Startup: turned off on request, and put back exactly as before") {
    auto fake = sampleEntries();
    fake.entries[1].enabled = false; // Epic already turned off by the player
    test::MemoryStorage storage;
    LauncherStartupService service(fake, storage);

    CHECK(service.disable("HKCU\\Run\\Steam"));
    CHECK_FALSE(fake.entries[0].enabled);
    CHECK(service.disable("HKCU\\Run\\EpicGamesLauncher")); // already off: nothing to do
    CHECK_FALSE(service.disable("HKCU\\Run\\Discord"));     // not a launcher: never touched
    CHECK(fake.entries[2].enabled);
    CHECK_FALSE(service.disable("HKLM\\Run\\Battle.net")); // all users: needs admin, refused
    CHECK(fake.changes == 1);

    CHECK(service.restoreAll() == 1); // only what Hurbex turned off
    CHECK(fake.entries[0].enabled);
    CHECK_FALSE(fake.entries[1].enabled); // the player's own choice stays
    CHECK(service.restoreAll() == 0);
}

TEST_CASE("Launcher closed after the game, never while another game of the store runs") {
    PlatformRegistry reg;
    auto p = std::make_unique<test::FakePlatform>(PlatformId::Steam);
    auto* steam = p.get();
    steam->launcher = "steam.exe";
    reg.add(std::move(p));
    test::FakeSystem sys;
    EventBus bus;
    LaunchService launch(reg, sys, bus);

    const auto dota = test::FakePlatform::game(PlatformId::Steam, "570", "Dota 2");
    const auto portal = test::FakePlatform::game(PlatformId::Steam, "620", "Portal 2");
    REQUIRE(launch.play(dota).ok);
    REQUIRE(launch.play(portal).ok);
    launch.onGameExited(dota.id);
    CHECK(steam->closes == 0); // Portal 2 still runs
    launch.onGameExited(portal.id);
    CHECK(steam->closes == 1);
}
