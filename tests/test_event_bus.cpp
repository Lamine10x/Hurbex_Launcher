#include "hurbex/core/EventBus.h"
#include "hurbex/core/Events.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Le bus livre un événement à tous ses abonnés") {
    EventBus bus;
    int a = 0;
    int b = 0;
    bus.subscribe<events::JeuRetire>([&](const events::JeuRetire& e) { a += e.game == "steam:570" ? 1 : 100; });
    bus.subscribe<events::JeuRetire>([&](const events::JeuRetire&) { ++b; });
    bus.publish(events::JeuRetire{"steam:570"});
    CHECK(a == 1);
    CHECK(b == 1);
}

TEST_CASE("Un abonné ne reçoit que son type d'événement") {
    EventBus bus;
    int count = 0;
    bus.subscribe<events::PartieCommencee>([&](const auto&) { ++count; });
    bus.publish(events::JeuRetire{"x"});
    CHECK(count == 0);
}

TEST_CASE("Après désabonnement, plus rien n'arrive") {
    EventBus bus;
    int count = 0;
    const auto id = bus.subscribe<events::JeuRetire>([&](const auto&) { ++count; });
    bus.unsubscribe(id);
    bus.publish(events::JeuRetire{"x"});
    CHECK(count == 0);
}
