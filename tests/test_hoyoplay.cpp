// Tests of HoYoPlay (registry fixtures in FakeSystem, game folders in a TempDir).
// Not verified on a real PC: the registry keys must be confirmed (see the header).
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/HoYoPlayPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("HoYoPlay: known games with their executable, launched directly") {
    const test::TempDir dir;
    dir.write("Genshin Impact game/GenshinImpact.exe", "MZ");
    test::FakeSystem sys;
    const std::string key = HoYoPlayPlatform::kGlobalKey;
    sys.registry[key + "|InstallPath"] = (dir.path() / "HoYoPlay").string();
    sys.registry[key + "\\hk4e_global|GameInstallPath"] = (dir.path() / "Genshin Impact game").string();
    sys.registry[key + "\\hkrpg_global|GameInstallPath"] = (dir.path() / "Star Rail").string(); // not downloaded
    sys.registry[key + "\\newgame_global|GameInstallPath"] = dir.path().string();                 // unknown game

    HoYoPlayPlatform hoyo(sys);
    CHECK(hoyo.isInstalled());
    const auto games = hoyo.detect();
    REQUIRE(games.size() == 1);
    CHECK(games[0].id == "hoyoplay:hk4e_global");
    CHECK(games[0].name == "Genshin Impact");

    CHECK(hoyo.launch(games[0], {}).ok);
    CHECK(sys.startedExes.back() == dir.path() / "Genshin Impact game" / "GenshinImpact.exe");
    CHECK(hoyo.launch(games[0], {.openPlatformLauncher = true}).ok);
    CHECK(sys.startedExes.back() == dir.path() / "HoYoPlay" / "launcher.exe");
}

TEST_CASE("HoYoPlay: nothing when HoYoPlay is absent") {
    test::FakeSystem sys;
    HoYoPlayPlatform hoyo(sys);
    CHECK_FALSE(hoyo.isInstalled());
    CHECK(hoyo.detect().empty());
    CHECK_FALSE(hoyo.launch(Game{}, {.openPlatformLauncher = true}).ok);
}
