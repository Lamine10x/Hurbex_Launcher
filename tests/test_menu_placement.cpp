// Tests of the context menu position (src/ui/logic/MenuPlacement.cpp).
#include "hurbex/ui/MenuPlacement.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Menu: opens at the mouse when there is room") {
    const auto m = placeMenu({100, 200, 240, 300}, {0, 0, 1280, 800}, 8);
    CHECK(m.x == 100);
    CHECK(m.y == 200);
}

TEST_CASE("Menu: moves left and up near the right and bottom edges") {
    const auto m = placeMenu({1200, 700, 240, 300}, {0, 0, 1280, 800}, 8);
    CHECK(m.x == 960);  // 1200 - 240: opens to the left of the mouse
    CHECK(m.y == 400);  // 700 - 300: opens above the mouse
}

TEST_CASE("Menu: never leaves the window, even a small one") {
    const auto m = placeMenu({50, 50, 240, 300}, {0, 0, 200, 200}, 8);
    CHECK(m.x == 8);
    CHECK(m.y == 8);
}
