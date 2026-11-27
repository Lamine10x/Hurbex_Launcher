// Tests of the "start as administrator when the game requires it" rule
// (src/adapters/windows/include/hurbex/adapters/ElevationFallback.h, used by WindowsSystem).
// The real Windows calls are replaced by small functions that count how often they run.
#include "hurbex/adapters/ElevationFallback.h"
#include "hurbex/adapters/WindowsSystem.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

namespace {

struct Calls {
    int normal = 0;
    int elevated = 0;
};

std::optional<std::uint32_t> start(Calls& calls, NormalStart normalResult,
                                   std::optional<std::uint32_t> elevatedResult = 99) {
    return startWithElevationFallback(
        [&] {
            ++calls.normal;
            return normalResult;
        },
        [&] {
            ++calls.elevated;
            return elevatedResult;
        });
}

} // namespace

TEST_CASE("Elevation: a game that starts normally is never started as administrator") {
    Calls calls;
    CHECK(start(calls, {.pid = 1234, .error = 0}) == 1234U);
    CHECK(calls.normal == 1);
    CHECK(calls.elevated == 0);
}

TEST_CASE("Elevation: error 740 (the .exe requires administrator) starts it again as administrator") {
    Calls calls;
    CHECK(start(calls, {.pid = std::nullopt, .error = kErrorElevationRequired}) == 99U);
    CHECK(calls.normal == 1);
    CHECK(calls.elevated == 1);
}

TEST_CASE("Elevation: the player says no to the Windows confirmation, the launch fails") {
    Calls calls;
    CHECK_FALSE(start(calls, {.pid = std::nullopt, .error = kErrorElevationRequired}, std::nullopt).has_value());
    CHECK(calls.elevated == 1);
}

TEST_CASE("Elevation: any other error (missing file, bad format) is a failure, no second try") {
    Calls calls;
    CHECK_FALSE(start(calls, {.pid = std::nullopt, .error = 2}).has_value());   // ERROR_FILE_NOT_FOUND
    CHECK_FALSE(start(calls, {.pid = std::nullopt, .error = 193}).has_value()); // ERROR_BAD_EXE_FORMAT
    CHECK(calls.normal == 2);
    CHECK(calls.elevated == 0);
}

TEST_CASE("Elevation: the real WindowsSystem fails quietly on a missing .exe (no administrator prompt)") {
    WindowsSystem system;
    CHECK_FALSE(system.startProcess("C:/hurbex-test/does-not-exist.exe", "", "", false).has_value());
}
