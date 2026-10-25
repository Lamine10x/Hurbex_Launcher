#include "FakePlatform.h"
#include "hurbex/core/PlatformRegistry.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Le registre retrouve une plateforme par son identifiant") {
    PlatformRegistry reg;
    reg.add(std::make_unique<test::FakePlatform>(PlatformId::Steam));
    reg.add(std::make_unique<test::FakePlatform>(PlatformId::Epic));
    CHECK(reg.size() == 2);
    REQUIRE(reg.find(PlatformId::Epic) != nullptr);
    CHECK(reg.find(PlatformId::Epic)->id() == PlatformId::Epic);
    CHECK(reg.find(PlatformId::Gog) == nullptr);
}

TEST_CASE("Le registre refuse une plateforme inscrite deux fois") {
    PlatformRegistry reg;
    reg.add(std::make_unique<test::FakePlatform>(PlatformId::Steam));
    CHECK_THROWS(reg.add(std::make_unique<test::FakePlatform>(PlatformId::Steam)));
}

TEST_CASE("Identifiants de jeu") {
    CHECK(makeGameId(PlatformId::Steam, "570") == "steam:570");
    CHECK(toKey(PlatformId::BattleNet) == "battlenet");
}
