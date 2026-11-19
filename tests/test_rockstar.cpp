// Tests of the Rockstar Games Launcher (registry fixtures, game folders in a TempDir).
// Not verified on a real PC with Rockstar games yet.
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/RockstarPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Rockstar: the Play*.exe starter first, otherwise the biggest exe") {
    const test::TempDir dir;
    dir.write("GTAV/GTA5.exe", std::string(9000, 'x'));
    dir.write("GTAV/PlayGTAV.exe", std::string(100, 'x'));
    dir.write("LANoire/LANoire.exe", std::string(5000, 'x'));
    dir.write("LANoire/uninstall.exe", std::string(90000, 'x'));
    CHECK(RockstarPlatform::pickExecutable(dir.path() / "GTAV").filename() == "PlayGTAV.exe");
    CHECK(RockstarPlatform::pickExecutable(dir.path() / "LANoire").filename() == "LANoire.exe");
    CHECK(RockstarPlatform::pickExecutable(dir.path() / "Missing").empty());
}

TEST_CASE("Rockstar: games from the registry, the launcher is not a game") {
    const test::TempDir dir;
    dir.write("GTAV/PlayGTAV.exe", "MZ");
    test::FakeSystem sys;
    const std::string root = RockstarPlatform::kRootKey;
    sys.registry[root + "\\Launcher|InstallFolder"] = (dir.path() / "Launcher").string();
    sys.registry[root + "\\Grand Theft Auto V|InstallFolder"] = (dir.path() / "GTAV").string();
    sys.registry[root + "\\Red Dead Redemption 2|InstallFolder"] = (dir.path() / "RDR2").string(); // removed

    RockstarPlatform rockstar(sys);
    CHECK(rockstar.isInstalled());
    const auto games = rockstar.detect();
    REQUIRE(games.size() == 1);
    CHECK(games[0].id == "rockstar:Grand Theft Auto V");
    CHECK(games[0].name == "Grand Theft Auto V");

    CHECK(rockstar.launch(games[0], {}).ok);
    CHECK(sys.startedExes.back().filename() == "PlayGTAV.exe");
    CHECK(rockstar.launch(games[0], {.openPlatformLauncher = true}).ok);
    CHECK(sys.startedExes.back() == dir.path() / "Launcher" / "Launcher.exe");
}
