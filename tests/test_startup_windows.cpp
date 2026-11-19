// Reads the real list of programs started with Windows (read only: nothing is changed).
#include "hurbex/adapters/StartupEntries.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Startup (Windows): the real list can be read") {
    const hurbex::StartupEntries entries;
    for (const auto& e : entries.list()) {
        CHECK_FALSE(e.id.empty());
        CHECK(e.canChange == e.id.starts_with("HKCU"));
    }
}
