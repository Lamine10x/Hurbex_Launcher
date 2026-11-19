// Tests of the EA app platform (Apps & features fixtures, installerdata.xml in a TempDir).
// Not verified on a real PC with EA games yet.
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/EaPlatform.h"
#include "hurbex/platforms/UninstallRegistry.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

namespace {

constexpr const char* kInstallerXml = R"(<?xml version="1.0" encoding="utf-8"?>
<DiPManifest version="4.0">
  <contentIDs>
    <contentID>Origin.OFR.50.0002694</contentID>
    <contentID>1035052</contentID>
  </contentIDs>
  <runtime>
    <launcher>
      <filePath>[HKEY_LOCAL_MACHINE\SOFTWARE\Respawn\Apex\Install Dir]r5apex.exe</filePath>
      <trial>0</trial>
    </launcher>
  </runtime>
</DiPManifest>)";

void addEntry(test::FakeSystem& sys, const std::string& key, const std::map<std::string, std::string>& values) {
    for (const auto& [name, data] : values) {
        sys.registry[std::string(kUninstallKey) + "\\" + key + "|" + name] = data;
    }
}

} // namespace

TEST_CASE("EA: installerdata.xml gives the content id and the executable") {
    const auto data = EaPlatform::parseInstallerData(kInstallerXml);
    REQUIRE(data.contentIds.size() == 2);
    CHECK(data.contentIds[0] == "Origin.OFR.50.0002694");
    CHECK(data.launcherPath == "r5apex.exe");
    CHECK(EaPlatform::parseInstallerData("<broken").contentIds.empty());
}

TEST_CASE("EA: games of Electronic Arts with an installer file, launched directly") {
    const test::TempDir dir;
    dir.write("Apex/__Installer/installerdata.xml", kInstallerXml);
    dir.write("Apex/r5apex.exe", "MZ");
    dir.write("Other/game.exe", "MZ"); // EA publisher but no installer file
    test::FakeSystem sys;
    addEntry(sys, "EA Desktop", {{"DisplayName", "EA app"}, {"Publisher", "Electronic Arts"}});
    addEntry(sys, "{APEX}", {{"DisplayName", "Apex Legends"}, {"Publisher", "Electronic Arts"},
                             {"InstallLocation", (dir.path() / "Apex").string()}});
    addEntry(sys, "{OTHER}", {{"DisplayName", "Other"}, {"Publisher", "Electronic Arts"},
                              {"InstallLocation", (dir.path() / "Other").string()}});
    addEntry(sys, "{NOT EA}", {{"DisplayName", "Celeste"}, {"Publisher", "Maddy Makes Games"},
                               {"InstallLocation", (dir.path() / "Apex").string()}});

    EaPlatform ea(sys);
    CHECK(ea.isInstalled());
    const auto games = ea.detect();
    REQUIRE(games.size() == 1);
    CHECK(games[0].id == "ea:Origin.OFR.50.0002694");
    CHECK(games[0].name == "Apex Legends");
    CHECK(games[0].executable == (dir.path() / "Apex" / "r5apex.exe").lexically_normal());

    CHECK(ea.launch(games[0], {}).ok);
    CHECK(sys.startedExes.back() == games[0].executable); // direct, no EA app window
    CHECK(ea.launch(games[0], {.openPlatformLauncher = true}).ok);
    CHECK(sys.openedUris.back() == "origin2://library/open");
}
