// Tests of Ubisoft Connect (registry fixtures in FakeSystem, game folders in a TempDir).
// Not verified on a real PC with Ubisoft games yet.
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/UbisoftPlatform.h"
#include "hurbex/platforms/UninstallRegistry.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Ubisoft: installed games from the registry, names from Apps & features") {
    const test::TempDir dir;
    dir.write("Far Cry 5/FarCry5.exe", "MZ");
    dir.write("Anno 1800/Bin/Win64/Anno1800.exe", "MZ");
    test::FakeSystem sys;
    const std::string installs = UbisoftPlatform::kInstallsKey;
    sys.registry[std::string(UbisoftPlatform::kLauncherKey) + "|InstallDir"] = "C:/Program Files (x86)/Ubisoft/";
    sys.registry[installs + "\\5595|InstallDir"] = (dir.path() / "Far Cry 5").generic_string() + "/";
    sys.registry[installs + "\\4553|InstallDir"] = (dir.path() / "Anno 1800").generic_string() + "/";
    sys.registry[installs + "\\1111|InstallDir"] = (dir.path() / "Uninstalled").generic_string() + "/";
    sys.registry[std::string(kUninstallKey32) + "\\Uplay Install 5595|DisplayName"] = "Far Cry\xC2\xAE 5";

    const UbisoftPlatform ubisoft(sys);
    CHECK(ubisoft.isInstalled());
    const auto games = ubisoft.detect();
    REQUIRE(games.size() == 2); // the missing folder is ignored
    CHECK(games[0].id == "ubisoft:4553");
    CHECK(games[0].name == "Anno 1800"); // no Apps & features entry: folder name
    CHECK(games[1].id == "ubisoft:5595");
    CHECK(games[1].name == "Far Cry\xC2\xAE 5");
}

TEST_CASE("Ubisoft: launch through the official URI, or open Ubisoft Connect") {
    test::FakeSystem sys;
    UbisoftPlatform ubisoft(sys);
    CHECK_FALSE(ubisoft.isInstalled());
    Game g;
    g.platformGameId = "5595";
    const auto result = ubisoft.launch(g, {});
    CHECK(result.ok);
    CHECK_FALSE(result.processId); // found later by the process tracker
    CHECK(sys.openedUris.back() == "uplay://launch/5595/0");
    CHECK(ubisoft.launch(g, {.openPlatformLauncher = true}).ok);
    CHECK(sys.openedUris.back() == "uplay://");
}

TEST_CASE("Apps & features: icon path without index and quotes") {
    CHECK(iconPath("\"C:\\Games\\Foo\\foo.exe\",0") == "C:\\Games\\Foo\\foo.exe");
    CHECK(iconPath("C:\\Games\\Foo\\foo.exe") == "C:\\Games\\Foo\\foo.exe");
    CHECK(iconPath("C:\\Games\\Foo,Bar\\foo.ico") == "C:\\Games\\Foo,Bar\\foo.ico");
}
