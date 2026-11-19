#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/SteamPlatform.h"

#include <algorithm>
#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

namespace {
std::string manifest(const std::string& id, const std::string& name, int flags) {
    return "\"AppState\"\n{\n \"appid\" \"" + id + "\"\n \"name\" \"" + name + "\"\n \"installdir\" \"" + name +
           "\"\n \"StateFlags\" \"" + std::to_string(flags) + "\"\n}\n";
}
} // namespace

TEST_CASE("Steam: detects installed games in all libraries") {
    test::TempDir steam;
    test::TempDir lib2;
    steam.write("steamapps/libraryfolders.vdf", "\"libraryfolders\" { \"0\" { \"path\" \"" +
                                                    steam.path().generic_string() + "\" } \"1\" { \"path\" \"" +
                                                    lib2.path().generic_string() + "\" } }");
    steam.write("steamapps/appmanifest_570.acf", manifest("570", "Dota 2", 4));
    steam.write("steamapps/appmanifest_228980.acf", manifest("228980", "Steamworks Common Redistributables", 4));
    lib2.write("steamapps/appmanifest_620.acf", manifest("620", "Portal 2", 6)); // 6 = installé + mise à jour requise
    lib2.write("steamapps/appmanifest_999.acf", manifest("999", "En cours", 1026)); // téléchargement

    test::FakeSystem sys;
    SteamPlatform platform(sys, steam.path());
    REQUIRE(platform.isInstalled());
    auto games = platform.detect();
    REQUIRE(games.size() == 2);
    std::ranges::sort(games, [](const Game& a, const Game& b) { return a.name < b.name; });
    CHECK(games[0].id == "steam:570");
    CHECK_FALSE(games[0].needsUpdate);
    CHECK(games[1].name == "Portal 2");
    CHECK(games[1].needsUpdate);
}

TEST_CASE("Steam: direct launch, or game page when an update is needed") {
    test::FakeSystem sys;
    SteamPlatform platform(sys, "C:/Steam");
    Game g;
    g.platformGameId = "570";
    CHECK(platform.launch(g, {}).ok);
    g.needsUpdate = true;
    CHECK(platform.launch(g, {}).ok);
    REQUIRE(sys.openedUris.size() == 2);
    CHECK(sys.openedUris[0] == "steam://rungameid/570");
    CHECK(sys.openedUris[1] == "steam://nav/games/details/570");
}

TEST_CASE("Steam: clean close only when Steam is running") {
    test::FakeSystem sys;
    SteamPlatform platform(sys, "C:/Steam");
    CHECK_FALSE(platform.closeLauncher());
    sys.running.insert("steam.exe");
    CHECK(platform.closeLauncher());
    CHECK(sys.openedUris.back() == "steam://exit");
}

TEST_CASE("Steam: UPDATE badge from the state flags and the bytes left to download") {
    const auto manifest = [](const std::string& flags, const std::string& extra = "") {
        return "\"AppState\" { \"appid\" \"570\" \"name\" \"Dota 2\" \"installdir\" \"dota 2 beta\" "
               "\"StateFlags\" \"" + flags + "\" " + extra + " }";
    };
    const std::filesystem::path lib = "C:/Steam";
    CHECK_FALSE(SteamPlatform::parseAppManifest(manifest("4"), lib)->needsUpdate);       // ready to play
    CHECK(SteamPlatform::parseAppManifest(manifest("6"), lib)->needsUpdate);             // update required
    CHECK(SteamPlatform::parseAppManifest(manifest("1028"), lib)->needsUpdate);          // update started
    CHECK(SteamPlatform::parseAppManifest(manifest("516"), lib)->needsUpdate);           // update paused
    CHECK(SteamPlatform::parseAppManifest(
              manifest("4", "\"BytesToDownload\" \"5000\" \"BytesDownloaded\" \"1200\""), lib)
              ->needsUpdate); // queued update
    CHECK_FALSE(SteamPlatform::parseAppManifest(
                    manifest("4", "\"BytesToDownload\" \"5000\" \"BytesDownloaded\" \"5000\""), lib)
                    ->needsUpdate); // finished
    CHECK_FALSE(SteamPlatform::parseAppManifest(manifest("abc"), lib)); // broken flags: not installed
}
