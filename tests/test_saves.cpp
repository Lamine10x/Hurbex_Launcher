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

TEST_CASE("Sauvegardes : copie, puis restauration avec copie de sécurité") {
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

TEST_CASE("Sauvegardes : un dossier absent ne crée pas de copie") {
    test::TempDir backups;
    test::MemoryStorage storage;
    EventBus bus;
    SaveService saves(storage, bus, backups.path());
    CHECK_FALSE(saves.backup("steam:1", backups.path() / "absent", true));
}
