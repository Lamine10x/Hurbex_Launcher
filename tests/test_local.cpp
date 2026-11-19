#include "FakeSystem.h"
#include "TempDir.h"
#include "hurbex/platforms/LocalPlatform.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Local folder: one subfolder = one game, biggest exe except installers") {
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

TEST_CASE("Local folder: the local.folders setting, one folder per line") {
    const auto folders = LocalPlatform::parseFolders("C:/Jeux\r\n  D:/Games/Itch  \n\nC:/Jeux\n\xC3\x89mulation/PC\n");
    REQUIRE(folders.size() == 3); // empty lines and duplicates ignored
    CHECK(folders[0] == std::filesystem::path("C:/Jeux"));
    CHECK(folders[1] == std::filesystem::path("D:/Games/Itch"));
    CHECK(folders[2] == std::filesystem::path(u8"\u00C9mulation/PC")); // accents kept (UTF-8)
    CHECK(LocalPlatform::parseFolders(LocalPlatform::formatFolders(folders)) == folders); // round-trip
    CHECK(LocalPlatform::parseFolders("").empty());

    test::FakeSystem sys;
    LocalPlatform local(sys, {});
    CHECK_FALSE(local.isInstalled());
    local.setFolders(folders);
    CHECK(local.isInstalled());
}
