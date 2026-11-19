// Tests of the GOG platform (registry read through FakeSystem, game files in a TempDir).
// Not verified on a real PC with GOG games yet.
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/GogPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;
using hurbex::test::FakeSystem;
using hurbex::test::TempDir;

namespace {

// Writes the registry values of one GOG game, like the GOG installer does.
void addGame(FakeSystem& sys, const std::string& id, const std::map<std::string, std::string>& values) {
    for (const auto& [name, data] : values) {
        sys.registry[std::string(GogPlatform::kGamesKey) + "\\" + id + "|" + name] = data;
    }
}

} // namespace

TEST_CASE("GOG: not installed when the registry has nothing") {
    FakeSystem sys;
    const GogPlatform gog(sys);
    CHECK_FALSE(gog.isInstalled());
    CHECK(gog.detect().empty());
}

TEST_CASE("GOG: detects installed games, skips DLC and missing executables") {
    const TempDir dir;
    dir.write("Witcher/bin/witcher3.exe", "MZ");
    dir.write("Celeste/Celeste.exe", "MZ");
    FakeSystem sys;
    addGame(sys, "1207664663", {{"gameName", "The Witcher 3"},
                                {"path", (dir.path() / "Witcher").string()},
                                {"exe", (dir.path() / "Witcher/bin/witcher3.exe").string()}});
    addGame(sys, "1207664643", {{"gameName", "Hearts of Stone"},
                                {"dependsOn", "1207664663"}, // DLC
                                {"exe", (dir.path() / "Witcher/bin/witcher3.exe").string()}});
    addGame(sys, "1234", {{"gameName", "Deleted Game"}, {"exe", (dir.path() / "Gone/gone.exe").string()}});
    addGame(sys, "5678", {{"exe", (dir.path() / "Celeste/Celeste.exe").string()}}); // no name in the registry

    const GogPlatform gog(sys);
    CHECK(gog.isInstalled());
    const auto games = gog.detect();
    REQUIRE(games.size() == 2);
    CHECK(games[0].id == "gog:1207664663");
    CHECK(games[0].name == "The Witcher 3");
    CHECK(games[0].installDir == dir.path() / "Witcher");
    CHECK(games[1].id == "gog:5678");
    CHECK(games[1].name == "Celeste"); // file name when the registry has no name
}

TEST_CASE("GOG: direct launch with the installer's arguments, or open Galaxy on request") {
    FakeSystem sys;
    addGame(sys, "42", {{"launchParam", "-skipintro"}, {"workingDir", "C:/Games/Foo/bin"}});
    GogPlatform gog(sys);
    Game g;
    g.platform = PlatformId::Gog;
    g.platformGameId = "42";
    g.executable = "C:/Games/Foo/bin/foo.exe";

    const auto direct = gog.launch(g, {.extraArguments = "-windowed"});
    CHECK(direct.ok);
    CHECK(direct.processId == 4242U);
    CHECK(sys.startedExes.back() == g.executable);
    CHECK(sys.startedArguments.back() == "-skipintro -windowed");
    CHECK(sys.startedFolders.back() == std::filesystem::path("C:/Games/Foo/bin"));
    CHECK(sys.openedUris.empty()); // Galaxy is not opened

    const auto viaGalaxy = gog.launch(g, {.openPlatformLauncher = true});
    CHECK(viaGalaxy.ok);
    CHECK(sys.openedUris.back() == "goggalaxy://openGameView/42");
    CHECK(gog.launcherProcess() == "GalaxyClient.exe");
}
