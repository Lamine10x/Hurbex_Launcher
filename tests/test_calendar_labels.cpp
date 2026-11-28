// Tests of the month names above the year calendar (src/ui/logic/CalendarLabels.cpp).
#include "hurbex/ui/CalendarLabels.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Calendar months: a name where each month starts") {
    // Four columns of November, then four of December.
    const auto shown = monthLabelColumns({11, 11, 11, 11, 12, 12, 12, 12});
    CHECK(shown == std::vector<bool>{true, false, false, false, true, false, false, false});
}

TEST_CASE("Calendar months: a month that only fills the first column gives way to the next") {
    // The year view of 28 November: one column of November, then December ("NOVDÉC" before).
    const auto shown = monthLabelColumns({11, 12, 12, 12, 12, 1, 1, 1, 1});
    CHECK(shown == std::vector<bool>{false, true, false, false, false, true, false, false, false});
    // Two columns: still too close.
    CHECK(monthLabelColumns({11, 11, 12, 12, 12}) == std::vector<bool>{false, false, true, false, false});
    // Three columns: room for both names.
    CHECK(monthLabelColumns({11, 11, 11, 12, 12}) == std::vector<bool>{true, false, false, true, false});
}

TEST_CASE("Calendar months: nothing to show without columns") {
    CHECK(monthLabelColumns({}).empty());
    CHECK(monthLabelColumns({5}) == std::vector<bool>{true});
}
