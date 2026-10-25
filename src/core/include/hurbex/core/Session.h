#pragma once
// Une partie jouée : début, fin, et mesures prises pendant la partie.

#include "hurbex/core/Types.h"

#include <chrono>
#include <cstdint>
#include <optional>

namespace hurbex {

using Clock = std::chrono::system_clock;

struct Session {
    GameId game;
    Clock::time_point start{};
    Clock::time_point end{};
    std::optional<double> averageFps;  // PresentMon, si disponible
    std::optional<double> onePercentLowFps;
    std::uint64_t freedRamBytes = 0;   // mémoire rendue en fermant les launchers

    [[nodiscard]] std::chrono::seconds duration() const {
        return std::chrono::duration_cast<std::chrono::seconds>(end - start);
    }
};

} // namespace hurbex
