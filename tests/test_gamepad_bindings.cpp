#include "hurbex/ui/SettingValues.h"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

using namespace hurbex::settings;
using namespace hurbex::core;

TEST_CASE("gamepad bindings: empty text falls back to the default Xbox mapping") {
    const auto bindings = readGamepadBindings(std::nullopt);
    REQUIRE(bindings == defaultGamepadBindings());

    const auto bindingsEmpty = readGamepadBindings(std::string{});
    REQUIRE(bindingsEmpty == defaultGamepadBindings());
}

TEST_CASE("gamepad bindings: invalid text falls back to the default mapping") {
    const auto bindings = readGamepadBindings(std::string{"garbage"});
    REQUIRE(bindings == defaultGamepadBindings());

    const auto bindingsBad = readGamepadBindings(std::string{"up:button,0"});
    REQUIRE(bindingsBad == defaultGamepadBindings());
}

TEST_CASE("gamepad bindings: parse a valid custom mapping") {
    const std::string serialized{
        "up:dpad,0,1,0;"
        "down:dpad,1,1,0;"
        "confirm:button,1,1,0;"   // B instead of A
        "back:button,0,1,0;"      // A instead of B
        "menu:axis,2,1,8000;"     // right stick X as menu
    };
    const auto bindings = readGamepadBindings(serialized);
    REQUIRE(bindings.size() == 5);

    REQUIRE(bindings[0].action == GamepadAction::Up);
    REQUIRE(bindings[0].code.type == GamepadInputCode::Type::Dpad);
    REQUIRE(bindings[0].code.index == 0);

    REQUIRE(bindings[1].action == GamepadAction::Down);
    REQUIRE(bindings[1].code.type == GamepadInputCode::Type::Dpad);
    REQUIRE(bindings[1].code.index == 1);

    REQUIRE(bindings[2].action == GamepadAction::Confirm);
    REQUIRE(bindings[2].code.type == GamepadInputCode::Type::Button);
    REQUIRE(bindings[2].code.index == 1);

    REQUIRE(bindings[3].action == GamepadAction::Back);
    REQUIRE(bindings[3].code.type == GamepadInputCode::Type::Button);
    REQUIRE(bindings[3].code.index == 0);

    REQUIRE(bindings[4].action == GamepadAction::Menu);
    REQUIRE(bindings[4].code.type == GamepadInputCode::Type::Axis);
    REQUIRE(bindings[4].code.index == 2);
    REQUIRE(bindings[4].code.direction == 1);
    REQUIRE(bindings[4].code.threshold == 8000);
}

TEST_CASE("gamepad bindings: write then read round-trip") {
    const auto original = defaultGamepadBindings();
    const std::string serialized = writeGamepadBindings(original);
    REQUIRE_FALSE(serialized.empty());

    const auto roundTrip = readGamepadBindings(serialized);
    REQUIRE(roundTrip == original);
}

TEST_CASE("gamepad bindings: write custom mapping round-trip") {
    std::vector<GamepadBinding> custom{
        {GamepadAction::Up, {GamepadInputCode::Type::Axis, 1, -1, 6000}},
        {GamepadAction::Confirm, {GamepadInputCode::Type::Button, 2, 1, 0}},
    };
    const std::string serialized = writeGamepadBindings(custom);
    const auto roundTrip = readGamepadBindings(serialized);
    REQUIRE(roundTrip == custom);
}
