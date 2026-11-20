#include "hurbex/ui/HomeSheet.h"

#include <algorithm>
#include <format>

namespace hurbex {

std::string formatCounter(int position, int total) {
    total = std::max(total, 0);
    position = total == 0 ? 0 : std::clamp(position, 1, total);
    return std::format("{:02} / {:02}", position, total);
}

bool steadyFrames(double averageFps, std::optional<double> onePercentLowFps) {
    if (!onePercentLowFps || averageFps <= 0.0) {
        return true;
    }
    return *onePercentLowFps >= averageFps * 0.6;
}

int diceMoves(int gameCount, unsigned random) {
    if (gameCount < 2) {
        return 0;
    }
    int moves = 1 + static_cast<int>(random % static_cast<unsigned>(gameCount - 1)); // lands on any other game
    while (moves < 8) {
        moves += gameCount; // one more lap: same game, longer roll
    }
    return moves;
}

double diceMoveTime(int move, int moves) {
    double ms = 0.0;
    for (int k = 1; k <= move; ++k) {
        const int left = moves - k; // moves still to come after this one
        ms += 35.0;
        if (left < 8) {
            ms += 6.0 * (8 - left) * (8 - left);
        }
    }
    return ms / 1000.0;
}

} // namespace hurbex
