#include "FakePlatform.h"
#include "MemoryStorage.h"
#include "hurbex/core/Events.h"
#include "hurbex/library/LibraryService.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

namespace {
struct Fixture {
    PlatformRegistry reg;
    test::MemoryStorage storage;
    EventBus bus;
    test::FakePlatform* steam = nullptr;
    LibraryService library{reg, storage, bus};

    Fixture() {
        auto p = std::make_unique<test::FakePlatform>(PlatformId::Steam);
        steam = p.get();
        reg.add(std::move(p));
    }
};
} // namespace

TEST_CASE("Bibliothèque : nouveaux jeux, jeux retirés et choix du joueur gardés") {
    Fixture f;
    int detected = 0;
    int removed = 0;
    f.bus.subscribe<events::JeuDetecte>([&](const auto&) { ++detected; });
    f.bus.subscribe<events::JeuRetire>([&](const auto&) { ++removed; });

    f.steam->games = {test::FakePlatform::game(PlatformId::Steam, "1", "Zeta"),
                      test::FakePlatform::game(PlatformId::Steam, "2", "Alpha")};
    f.library.refresh();
    CHECK(detected == 2);
    CHECK(f.library.games().front().name == "Alpha");

    f.library.setFavorite("steam:1", true);
    f.steam->games.pop_back(); // Alpha désinstallé
    f.library.refresh();
    CHECK(removed == 1);
    REQUIRE(f.library.games().size() == 1);
    CHECK(f.library.games().front().favorite); // le favori a survécu à l'analyse
    CHECK(f.storage.games.size() == 1);
}

TEST_CASE("Bibliothèque : masquer et « Ma disposition »") {
    Fixture f;
    f.steam->games = {test::FakePlatform::game(PlatformId::Steam, "1", "A"),
                      test::FakePlatform::game(PlatformId::Steam, "2", "B"),
                      test::FakePlatform::game(PlatformId::Steam, "3", "C")};
    f.library.refresh();

    f.library.moveTo("steam:3", 0);
    const auto layout = f.library.games({.favoritesOnly = false, .showHidden = false, .sort = LibrarySort::MyLayout});
    REQUIRE(layout.size() == 3);
    CHECK(layout[0].name == "C");
    CHECK(layout[1].name == "A");

    f.library.setHidden("steam:2", true);
    CHECK(f.library.games().size() == 2);
    CHECK(f.library.hiddenCount() == 1);
    CHECK(f.library.games({.favoritesOnly = false, .showHidden = true, .sort = LibrarySort::AToZ}).size() == 1);
}

TEST_CASE("Bibliothèque : un jeu qui demande une mise à jour est signalé") {
    Fixture f;
    int updates = 0;
    f.bus.subscribe<events::MiseAJourRequise>([&](const auto&) { ++updates; });
    auto g = test::FakePlatform::game(PlatformId::Steam, "1", "A");
    f.steam->games = {g};
    f.library.refresh();
    CHECK(updates == 0);
    f.steam->games[0].needsUpdate = true;
    f.library.refresh();
    CHECK(updates == 1);
}
