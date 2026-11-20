#include "hurbex/ui/HomeSheet.h"

#include <algorithm>
#include <array>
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

CardTilt cardTilt(float x, float y, float widthDp) {
    constexpr float kMaxDegrees = 7.0F;
    x = std::clamp(x, 0.0F, 1.0F) - 0.5F;
    y = std::clamp(y, 0.0F, 1.0F) - 0.5F;
    const float k = widthDp > 0 ? std::min(1.0F, 320.0F / widthDp) : 1.0F;
    return CardTilt{-y * 2 * kMaxDegrees, x * 2 * kMaxDegrees * k, (x + 0.5F) * 100, (y + 0.5F) * 100};
}

bool KonamiCode::feed(KonamiKey key) {
    static constexpr std::array kCode = {KonamiKey::Up,   KonamiKey::Up,    KonamiKey::Down, KonamiKey::Down,
                                         KonamiKey::Left, KonamiKey::Right, KonamiKey::Left, KonamiKey::Right,
                                         KonamiKey::B,    KonamiKey::A};
    if (key == kCode[static_cast<std::size_t>(progress_)]) {
        ++progress_;
    } else {
        // A wrong key: start again, this key may itself start the code ("up up up down…").
        progress_ = key == KonamiKey::Up ? (progress_ == 2 ? 2 : 1) : 0;
    }
    if (progress_ == static_cast<int>(kCode.size())) {
        progress_ = 0;
        return true;
    }
    return false;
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
