// Tests of Battle.net (Apps & features fixtures in FakeSystem, game folders in a TempDir).
// Not verified on a real PC with Blizzard games yet.
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/BattleNetPlatform.h"
#include "hurbex/platforms/UninstallRegistry.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

namespace {

void addEntry(test::FakeSystem& sys, const std::string& key, const std::map<std::string, std::string>& values) {
    for (const auto& [name, data] : values) {
        sys.registry[std::string(kUninstallKey32) + "\\" + key + "|" + name] = data;
    }
}

} // namespace

TEST_CASE("Battle.net: uid of the uninstaller and product code") {
    // Raw string kept out of CHECK(): MSVC misreads raw strings inside macro arguments.
    constexpr std::string_view kCommand =
        R"("C:\ProgramData\Battle.net\Agent\Blizzard Uninstaller.exe" --lang=enUS --uid=prometheus --displayname="Overwatch")";
    CHECK(BattleNetPlatform::uidOf(kCommand) == "prometheus");
    CHECK(BattleNetPlatform::uidOf("uninstall.exe --uid=hs_beta") == "hs_beta");
    CHECK_FALSE(BattleNetPlatform::uidOf("uninstall.exe --lang=frFR"));
    CHECK(BattleNetPlatform::productCode("prometheus") == "Pro");
    CHECK(BattleNetPlatform::productCode("osi") == "OSI");
    CHECK_FALSE(BattleNetPlatform::productCode("unknown_game"));
}

TEST_CASE("Battle.net: Blizzard games detected, launched by the official command") {
    const test::TempDir dir;
    dir.write("Overwatch/Overwatch Launcher.exe", "MZ");
    dir.write("Battle.net/Battle.net.exe", "MZ");
    test::FakeSystem sys;
    addEntry(sys, "Battle.net", {{"DisplayName", "Battle.net"}, {"Publisher", "Blizzard Entertainment"},
                                 {"InstallLocation", (dir.path() / "Battle.net").string()}});
    addEntry(sys, "Overwatch", {{"DisplayName", "Overwatch"}, {"Publisher", "Blizzard Entertainment"},
                                {"InstallLocation", (dir.path() / "Overwatch").string()},
                                {"UninstallString", "\"Blizzard Uninstaller.exe\" --lang=frFR --uid=prometheus"}});
    addEntry(sys, "Hearthstone", {{"DisplayName", "Hearthstone"}, {"Publisher", "Blizzard Entertainment"},
                                  {"InstallLocation", (dir.path() / "Hearthstone").string()}, // folder deleted
                                  {"UninstallString", "x --uid=hs_beta"}});

    BattleNetPlatform bnet(sys);
    CHECK(bnet.isInstalled());
    const auto games = bnet.detect();
    REQUIRE(games.size() == 1);
    CHECK(games[0].id == "battlenet:Pro");
    CHECK(games[0].name == "Overwatch");

    CHECK(bnet.launch(games[0], {}).ok);
    CHECK(sys.startedExes.back() == dir.path() / "Battle.net" / "Battle.net.exe");
    CHECK(sys.startedArguments.back() == "--exec=\"launch Pro\"");
    CHECK(sys.openedUris.empty());

    CHECK(bnet.launch(games[0], {.openPlatformLauncher = true}).ok);
    CHECK(sys.openedUris.back() == "battlenet://Pro");
    Game unknown = games[0];
    unknown.platformGameId = "newgame";
    CHECK(bnet.launch(unknown, {}).ok);
    CHECK(sys.openedUris.back() == "battlenet://"); // unknown code: just open Battle.net
}
