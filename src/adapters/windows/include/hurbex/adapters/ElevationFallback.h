#pragma once
// When to start a game "as administrator" without being asked (WindowsSystem::startProcess).
// Some games ask for administrator rights in their own .exe (or the player ticked "Run as
// administrator" in the file's properties): Windows then refuses a normal start with error 740,
// ERROR_ELEVATION_REQUIRED. A double click in the Explorer would show the Windows confirmation
// (UAC) instead, so Hurbex does the same. Any other failure is a real failure: no second try.
// Kept apart from WindowsSystem.cpp (no windows.h here) so the rule is unit-tested.

#include <cstdint>
#include <functional>
#include <optional>

namespace hurbex {

// Value of ERROR_ELEVATION_REQUIRED in winerror.h.
inline constexpr unsigned long kErrorElevationRequired = 740;

// What a normal start gives: the process id, or the Windows error code (GetLastError).
struct NormalStart {
    std::optional<std::uint32_t> pid;
    unsigned long error = 0;
};

// Runs `normal`; only when Windows answered "elevation required", runs `elevated` instead.
inline std::optional<std::uint32_t> startWithElevationFallback(const std::function<NormalStart()>& normal,
                                                               const std::function<std::optional<std::uint32_t>()>& elevated) {
    const NormalStart first = normal();
    if (first.pid) {
        return first.pid;
    }
    if (first.error == kErrorElevationRequired) {
        return elevated();
    }
    return std::nullopt;
}

} // namespace hurbex
