// Tests of Xbox / Microsoft Store games (a TempDir plays a disk with .GamingRoot,
// the installed packages are registry fixtures). Not verified on a real PC.
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/XboxPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

namespace {

constexpr const char* kConfig = R"(<?xml version="1.0" encoding="utf-8"?>
<Game configVersion="1">
  <Identity Name="Microsoft.624F8B84B80" Publisher="CN=Microsoft Corporation" Version="3.594.1015.0"/>
  <ExecutableList>
    <Executable Name="ForzaHorizon5.exe"
                Id="ForzaHorizon5"
                TargetDeviceFamily="PC"/>
  </ExecutableList>
  <ShellVisuals DefaultDisplayName="Forza Horizon 5" PublisherDisplayName="Microsoft Studios"/>
</Game>)";

// .GamingRoot: "RGBX", 4 header bytes, then UTF-16 folder names ending with a zero.
std::string gamingRoot(const std::string& folder) {
    std::string bytes = "RGBX";
    bytes += std::string("\x01\x00\x00\x00", 4);
    for (const char c : folder) {
        bytes += c;
        bytes += '\0';
    }
    bytes += std::string(2, '\0');
    return bytes;
}

} // namespace

TEST_CASE("Xbox: reads MicrosoftGame.config, .GamingRoot and package names") {
    const auto config = XboxPlatform::parseGameConfig(kConfig);
    REQUIRE(config);
    CHECK(config->packageName == "Microsoft.624F8B84B80");
    CHECK(config->displayName == "Forza Horizon 5");
    CHECK(config->executable == "ForzaHorizon5.exe");
    CHECK(config->appId == "ForzaHorizon5");
    CHECK_FALSE(XboxPlatform::parseGameConfig("<Game/>"));

    CHECK(XboxPlatform::parseGamingRoot(gamingRoot("XboxGames")) == std::vector<std::string>{"XboxGames"});
    CHECK(XboxPlatform::parseGamingRoot("garbage").empty());

    CHECK(XboxPlatform::familyName("Microsoft.624F8B84B80_3.594.1015.0_x64__8wekyb3d8bbwe", "Microsoft.624F8B84B80") ==
          "Microsoft.624F8B84B80_8wekyb3d8bbwe");
    CHECK_FALSE(XboxPlatform::familyName("Microsoft.624F8B84B80Other_1.0_x64__abc", "Microsoft.624F8B84B80"));
}

TEST_CASE("Xbox: registered games found on the disks, launched by their AUMID") {
    const test::TempDir drive;
    drive.write(".GamingRoot", gamingRoot("XboxGames"));
    drive.write("XboxGames/Forza Horizon 5/Content/MicrosoftGame.config", kConfig);
    drive.write("XboxGames/Forza Horizon 5/Content/ForzaHorizon5.exe", "MZ");
    drive.write("XboxGames/Copied Game/Content/MicrosoftGame.config",
                R"(<Game><Identity Name="Not.Registered"/><Executable Name="a.exe" Id="App"/></Game>)");
    test::FakeSystem sys;
    sys.registry[std::string(XboxPlatform::kPackagesKey) +
                 "\\Microsoft.624F8B84B80_3.594.1015.0_x64__8wekyb3d8bbwe|PackageRootFolder"] = "x";

    XboxPlatform xbox(sys, {drive.path()});
    CHECK(xbox.isInstalled());
    const auto games = xbox.detect();
    REQUIRE(games.size() == 1); // the copied, unregistered game is not listed
    CHECK(games[0].name == "Forza Horizon 5");
    CHECK(games[0].platformGameId == "Microsoft.624F8B84B80_8wekyb3d8bbwe!ForzaHorizon5");
    CHECK(games[0].executable.filename() == "ForzaHorizon5.exe");

    CHECK(xbox.launch(games[0], {}).ok);
    CHECK(sys.openedUris.back() == "shell:AppsFolder\\Microsoft.624F8B84B80_8wekyb3d8bbwe!ForzaHorizon5");
    CHECK(xbox.launch(games[0], {.openPlatformLauncher = true}).ok);
    CHECK(sys.openedUris.back() == "xbox://");

    XboxPlatform noDisk(sys, {});
    CHECK_FALSE(noDisk.isInstalled());
}
