// Tests of the Riot Client (fixture files in a TempDir that plays C:\ProgramData\Riot Games).
// Not verified on a real PC with Riot games yet.
#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/RiotPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Riot: reads the yaml and json files") {
    CHECK(RiotPlatform::installPath("auto_patching_enabled_by_player: true\r\n"
                                    "product_install_full_path: \"C:/Riot Games/VALORANT/live\"\r\n") ==
          "C:/Riot Games/VALORANT/live");
    CHECK(RiotPlatform::installPath("product_install_full_path: D:/LoL\n") == "D:/LoL");
    CHECK_FALSE(RiotPlatform::installPath("nothing: here"));
    CHECK(RiotPlatform::clientPath(R"({"rc_default":"C:/Riot Games/Riot Client/RiotClientServices.exe"})") ==
          "C:/Riot Games/Riot Client/RiotClientServices.exe");
    CHECK_FALSE(RiotPlatform::clientPath("not json"));
}

TEST_CASE("Riot: installed products, launched with the official command line") {
    const test::TempDir data;
    const test::TempDir games;
    games.write("VALORANT/live/VALORANT.exe", "MZ");
    data.write("RiotClientInstalls.json",
               R"({"rc_default":")" + (games.path() / "Riot Client/RiotClientServices.exe").generic_string() + R"("})");
    data.write("Metadata/valorant.live/valorant.live.product_settings.yaml",
               "product_install_full_path: \"" + (games.path() / "VALORANT/live").generic_string() + "\"\n");
    data.write("Metadata/league_of_legends.live/league_of_legends.live.product_settings.yaml",
               "product_install_full_path: \"" + (games.path() / "League of Legends").generic_string() + "\"\n");
    data.write("Metadata/valorant.pbe/valorant.pbe.product_settings.yaml", "product_install_full_path: x\n");
    data.write("Metadata/Riot Client.live/Riot Client.live.product_settings.yaml", "product_install_full_path: x\n");

    test::FakeSystem sys;
    sys.signers[games.path() / "Riot Client/RiotClientServices.exe"] = "Riot Games, Inc.";
    RiotPlatform riot(sys, data.path());
    CHECK(riot.isInstalled());
    const auto found = riot.detect();
    REQUIRE(found.size() == 1); // League folder missing, PBE and the client itself ignored
    CHECK(found[0].id == "riot:valorant");
    CHECK(found[0].name == "VALORANT");

    CHECK(riot.launch(found[0], {}).ok);
    CHECK(sys.startedExes.back().filename() == "RiotClientServices.exe");
    CHECK(sys.startedArguments.back() == "--launch-product=valorant --launch-patchline=live");
    CHECK(riot.launch(found[0], {.openPlatformLauncher = true}).ok);
    CHECK(sys.startedArguments.back().empty());

    RiotPlatform none(sys, data.path() / "missing");
    CHECK_FALSE(none.isInstalled());
    CHECK_FALSE(none.launch(found[0], {}).ok);
}

TEST_CASE("Riot: a client that is not signed by Riot Games, or not the Riot Client, is never started") {
    const test::TempDir data;
    const test::TempDir games;
    games.write("VALORANT/live/VALORANT.exe", "MZ");
    data.write("Metadata/valorant.live/valorant.live.product_settings.yaml",
               "product_install_full_path: \"" + (games.path() / "VALORANT/live").generic_string() + "\"\n");
    // Written by another account of the PC (C:\ProgramData accepts new files from everyone).
    data.write("RiotClientInstalls.json",
               R"({"rc_default":")" + (games.path() / "evil/RiotClientServices.exe").generic_string() + R"("})");
    test::FakeSystem sys;
    sys.signers[games.path() / "evil/RiotClientServices.exe"] = "Someone Else";
    RiotPlatform riot(sys, data.path());
    const auto found = riot.detect();
    REQUIRE(found.size() == 1);
    const auto result = riot.launch(found[0], {});
    CHECK_FALSE(result.ok);
    CHECK(result.error == "error.not_signed");
    CHECK(sys.startedExes.empty());

    // Another program name: not even seen as the Riot Client.
    data.write("RiotClientInstalls.json", R"({"rc_default":"C:/Users/Public/tool.exe"})");
    CHECK_FALSE(riot.isInstalled());

    CHECK(RiotPlatform::isProductId("league_of_legends"));
    CHECK_FALSE(RiotPlatform::isProductId("valorant --other-option"));
    CHECK_FALSE(RiotPlatform::isProductId(""));
}
