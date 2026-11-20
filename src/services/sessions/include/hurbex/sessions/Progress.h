#pragma once
// Local profile progression (specification F-ST-02 to 05): XP, level and badges,
// computed only from the recorded sessions and the library size (no account in v1).
// Pure function: unit-tested.
//
// XP: +10 per whole hour played, +30 per day that continues a streak (a day played right
// after another played day), + the XP of every unlocked badge.
// Level L -> L+1 needs 150 × L + 200 XP (level 12 -> 13: 2 000 XP).

#include "hurbex/core/Session.h"

#include <chrono>
#include <string>
#include <vector>

namespace hurbex {

struct BadgeState {
    std::string id;     // "night_owl", "marathon"… (translation keys profile.badge_<id>)
    int xp = 0;         // XP given when unlocked
    double progress = 0; // 0 to 1
    bool unlocked = false;
};

struct Progress {
    long long xp = 0;
    int level = 1;
    long long xpInLevel = 0;   // XP gathered since the start of the current level
    long long xpForNextLevel = 350;
    int unlockedBadges = 0;
    std::vector<BadgeState> badges; // always in the same order
};

[[nodiscard]] long long xpToNextLevel(int level);

[[nodiscard]] Progress computeProgress(const std::vector<Session>& sessions, int gamesInLibrary,
                                       std::chrono::seconds utcOffset = {});

} // namespace hurbex
