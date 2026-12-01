#include "hurbex/ui/logic/GamepadFocus.h"

#include <catch2/catch_test_macros.hpp>

#include <array>

using namespace hurbex;

TEST_CASE("controller focus starts at the top-left visible control") {
    const std::array items{FocusRect{80, 20, 20, 20}, FocusRect{10, 20, 20, 20}, FocusRect{10, 80, 20, 20}};

    REQUIRE(nextFocusTarget(items, std::nullopt, FocusDirection::Right) == 1);
}

TEST_CASE("controller focus chooses the nearest control in the requested direction") {
    const std::array items{FocusRect{10, 10, 20, 20}, FocusRect{60, 12, 20, 20},
                           FocusRect{35, 90, 20, 20}, FocusRect{120, 10, 20, 20}};

    REQUIRE(nextFocusTarget(items, 0, FocusDirection::Right) == 1);
    REQUIRE(nextFocusTarget(items, 0, FocusDirection::Down) == 2);
}

TEST_CASE("controller focus stays put when no control exists in that direction") {
    const std::array items{FocusRect{10, 10, 20, 20}, FocusRect{60, 10, 20, 20}};

    REQUIRE_FALSE(nextFocusTarget(items, 0, FocusDirection::Up).has_value());
}

TEST_CASE("arrow zone, line (carousel, row): Left and Right move the selection until its ends") {
    // The carousel draws its cards on top of each other (3D): only their order matters.
    const std::array cards{FocusRect{0, 0, 10, 10}, FocusRect{0, 0, 10, 10}, FocusRect{0, 0, 10, 10}};
    REQUIRE(arrowStaysInZone(ArrowZone::Line, cards, 1, FocusDirection::Left));
    REQUIRE(arrowStaysInZone(ArrowZone::Line, cards, 1, FocusDirection::Right));
    REQUIRE_FALSE(arrowStaysInZone(ArrowZone::Line, cards, 0, FocusDirection::Left));  // first game: leaves
    REQUIRE_FALSE(arrowStaysInZone(ArrowZone::Line, cards, 2, FocusDirection::Right)); // last game: leaves
}

TEST_CASE("arrow zone, line: Up and Down always leave it (toward the toolbar, the Play button)") {
    const std::array cards{FocusRect{0, 0, 10, 10}, FocusRect{20, 0, 10, 10}};
    REQUIRE_FALSE(arrowStaysInZone(ArrowZone::Line, cards, 0, FocusDirection::Up));
    REQUIRE_FALSE(arrowStaysInZone(ArrowZone::Line, cards, 1, FocusDirection::Down));
}

TEST_CASE("arrow zone, grid: moves by place, leaves from the top row") {
    // Two rows of two tiles.
    const std::array tiles{FocusRect{0, 0, 10, 10}, FocusRect{20, 0, 10, 10}, FocusRect{0, 20, 10, 10},
                           FocusRect{20, 20, 10, 10}};
    REQUIRE(arrowStaysInZone(ArrowZone::Grid, tiles, 0, FocusDirection::Down));
    REQUIRE(arrowStaysInZone(ArrowZone::Grid, tiles, 3, FocusDirection::Up));
    REQUIRE_FALSE(arrowStaysInZone(ArrowZone::Grid, tiles, 1, FocusDirection::Up)); // top row: to the toolbar
    REQUIRE_FALSE(arrowStaysInZone(ArrowZone::Grid, tiles, 5, FocusDirection::Down)); // no such tile
}

TEST_CASE("Sony HID detection only accepts gamepad and joystick usages") {
    REQUIRE(isSonyGamepad(0x054C, 0x01, 0x05));
    REQUIRE(isSonyGamepad(0x054C, 0x01, 0x04));
    REQUIRE_FALSE(isSonyGamepad(0x045E, 0x01, 0x05));
    REQUIRE_FALSE(isSonyGamepad(0x054C, 0x0C, 0x05));
    REQUIRE_FALSE(isSonyGamepad(0x054C, 0x01, 0x06));
}
