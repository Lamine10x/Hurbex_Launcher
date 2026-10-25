#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/LocalPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Dossier local : un sous-dossier = un jeu, le plus gros .exe hors installateurs") {
    test::TempDir dir;
    dir.write("Celeste/Celeste.exe", std::string(5000, 'x'));
    dir.write("Celeste/unins000.exe", std::string(90000, 'x'));
    dir.write("Celeste/tools/CrashReporter.exe", std::string(80000, 'x'));
    dir.write("Vide/readme.txt", "rien");

    test::FakeSystem sys;
    LocalPlatform local(sys, {dir.path()});
    const auto games = local.detect();
    REQUIRE(games.size() == 1);
    CHECK(games[0].name == "Celeste");
    CHECK(games[0].executable.filename() == "Celeste.exe");

    CHECK(local.launch(games[0], {}).ok);
    CHECK(sys.startedExes.size() == 1);
}
