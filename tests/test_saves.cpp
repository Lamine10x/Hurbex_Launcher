#include "MemoryStorage.h"
#include "TempDir.h"
#include "hurbex/saves/SaveService.h"

#include <catch2/catch_test_macros.hpp>
#include <fstream>

using namespace hurbex;

namespace {
std::string read(const std::filesystem::path& p) {
    std::ifstream in(p);
    return {std::istreambuf_iterator<char>(in), {}};
}
} // namespace

TEST_CASE("Saves: backup, then restore with safety copy") {
    test::TempDir game;
    test::TempDir backups;
    test::MemoryStorage storage;
    EventBus bus;
    SaveService saves(storage, bus, backups.path());

    game.write("slot1.sav", "niveau 3");
    const auto first = saves.backup("steam:1", game.path(), true);
    REQUIRE(first);

    game.write("slot1.sav", "niveau 9");
    REQUIRE(saves.restore(*first, game.path()));
    CHECK(read(game.path() / "slot1.sav") == "niveau 3");

    // La version « niveau 9 » existe toujours, en copie de sécurité (manuelle).
    REQUIRE(storage.saves.size() == 2);
    CHECK_FALSE(storage.saves[1].automatic);
    CHECK(read(storage.saves[1].location / "slot1.sav") == "niveau 9");
}

TEST_CASE("Saves: missing folder creates no copy") {
    test::TempDir backups;
    test::MemoryStorage storage;
    EventBus bus;
    SaveService saves(storage, bus, backups.path());
    CHECK_FALSE(saves.backup("steam:1", backups.path() / "absent", true));
}

TEST_CASE("Saves: a drive, a folder of the player or a folder that contains one is never a saves folder") {
    const std::vector<std::filesystem::path> kept = {R"(C:\Users\Me)", R"(C:\Users\Me\Documents)"};
    CHECK(checkSaveFolder("", kept) == SaveFolderProblem::Empty);
    CHECK(checkSaveFolder("saves", kept) == SaveFolderProblem::NotAbsolute);
    CHECK(checkSaveFolder(R"(C:\)", kept) == SaveFolderProblem::TooBroad);
    CHECK(checkSaveFolder("D:/", kept) == SaveFolderProblem::TooBroad);
    CHECK(checkSaveFolder(R"(C:\Users\Me\Documents)", kept) == SaveFolderProblem::TooBroad);
    CHECK(checkSaveFolder("c:/users/me/documents/", kept) == SaveFolderProblem::TooBroad); // case, slashes
    CHECK(checkSaveFolder(R"(C:\Users)", kept) == SaveFolderProblem::TooBroad);             // contains the profile
    CHECK(checkSaveFolder(R"(C:\Users\Me\Documents\My Games\Hades)", kept) == SaveFolderProblem::None);
    CHECK(checkSaveFolder(R"(C:\Users\Me\Documents2)", kept) == SaveFolderProblem::None); // a neighbour, not inside
    CHECK(checkSaveFolder(R"(D:\Games\Old Game\save)", kept) == SaveFolderProblem::None);
}

TEST_CASE("Saves: the game's folder and Hurbex's copies are refused, and nothing is touched") {
    test::TempDir game;
    test::TempDir backups;
    test::MemoryStorage storage;
    EventBus bus;
    SaveService saves(storage, bus, backups.path());
    game.write("game.exe", "the game");
    game.write("save/slot1.sav", "niveau 3");
    const auto copy = saves.backup("local:old", game.path() / "save", false);
    REQUIRE(copy);

    CHECK(saves.check(game.path(), game.path()) == SaveFolderProblem::TooBroad);
    CHECK(saves.check(game.path() / "save", game.path()) == SaveFolderProblem::None); // inside: fine
    CHECK(saves.check(backups.path() / "local_old", game.path()) == SaveFolderProblem::TooBroad);
    CHECK_FALSE(saves.restore(*copy, game.path(), game.path()));
    CHECK(read(game.path() / "game.exe") == "the game"); // the game is still there
}

TEST_CASE("Saves: a protected folder is never copied nor replaced") {
    test::TempDir documents;
    test::TempDir backups;
    test::MemoryStorage storage;
    EventBus bus;
    SaveService saves(storage, bus, backups.path());
    saves.setProtectedFolders({documents.path()});
    documents.write("letter.txt", "important");
    documents.write("My Games/Hades/slot.sav", "old");
    const auto copy = saves.backup("steam:1", documents.path() / "My Games" / "Hades", true);
    REQUIRE(copy);
    CHECK_FALSE(saves.backup("steam:1", documents.path(), false));
    CHECK_FALSE(saves.restore(*copy, documents.path()));
    CHECK(read(documents.path() / "letter.txt") == "important");
}

TEST_CASE("Saves: restore into a folder that does not exist yet") {
    test::TempDir game;
    test::TempDir backups;
    test::MemoryStorage storage;
    EventBus bus;
    SaveService saves(storage, bus, backups.path());
    game.write("save/slot1.sav", "niveau 3");
    const auto copy = saves.backup("steam:1", game.path() / "save", true);
    REQUIRE(copy);
    REQUIRE(saves.restore(*copy, game.path() / "new place"));
    CHECK(read(game.path() / "new place" / "slot1.sav") == "niveau 3");
    CHECK_FALSE(std::filesystem::exists(game.path() / "new place.hurbex-old"));
}

TEST_CASE("Saves: while the game keeps a save open, a restore changes nothing") {
    test::TempDir game;
    test::TempDir backups;
    test::MemoryStorage storage;
    EventBus bus;
    SaveService saves(storage, bus, backups.path());
    game.write("save/slot1.sav", "niveau 3");
    game.write("save/slot2.sav", "niveau 1");
    const auto copy = saves.backup("steam:1", game.path() / "save", true);
    REQUIRE(copy);
    game.write("save/slot1.sav", "niveau 9");
    {
        // Like a running game: a file of the folder is open, so Windows refuses to move the folder.
        std::ofstream open(game.path() / "save" / "slot2.sav", std::ios::app);
        CHECK_FALSE(saves.restore(*copy, game.path() / "save"));
    }
    CHECK(read(game.path() / "save" / "slot1.sav") == "niveau 9"); // untouched
    CHECK(read(game.path() / "save" / "slot2.sav") == "niveau 1");
}
