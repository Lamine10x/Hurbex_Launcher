#include "FakeSystem.h"
#include "hurbex/platforms/EpicPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Epic : lecture d'un manifeste .item") {
    const auto g = EpicPlatform::parseManifest(R"({
        "DisplayName": "Fortnite", "AppName": "Fortnite", "CatalogNamespace": "fn",
        "CatalogItemId": "4fe75bbc", "InstallLocation": "C:/Epic/Fortnite",
        "LaunchExecutable": "FortniteGame/Binaries/Win64/FortniteLauncher.exe", "bIsIncompleteInstall": false })");
    REQUIRE(g);
    CHECK(g->id == "epic:Fortnite");
    CHECK(g->name == "Fortnite");
    CHECK(g->platformGameId == "fn%3A4fe75bbc%3AFortnite");
}

TEST_CASE("Epic : installation incomplète ignorée, lancement silencieux") {
    CHECK_FALSE(EpicPlatform::parseManifest(
        R"({"AppName":"A","CatalogNamespace":"n","CatalogItemId":"i","bIsIncompleteInstall":true})"));
    test::FakeSystem sys;
    EpicPlatform epic(sys, "C:/nowhere");
    Game g;
    g.platformGameId = "fn%3A4fe75bbc%3AFortnite";
    CHECK(epic.launch(g, {}).ok);
    CHECK(sys.openedUris.back() == "com.epicgames.launcher://apps/fn%3A4fe75bbc%3AFortnite?action=launch&silent=true");
}
