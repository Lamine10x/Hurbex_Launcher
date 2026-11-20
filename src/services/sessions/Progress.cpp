#include "hurbex/sessions/Progress.h"

#include <algorithm>
#include <map>
#include <set>

namespace hurbex {
namespace {

using Days = std::chrono::duration<std::int64_t, std::ratio<86400>>;

std::int64_t dayOf(Clock::time_point t, std::chrono::seconds offset) {
    return std::chrono::floor<Days>(t.time_since_epoch() + offset).count();
}

int localHour(Clock::time_point t, std::chrono::seconds offset) {
    const auto sinceMidnight = (t.time_since_epoch() + offset) - Days(dayOf(t, offset));
    return static_cast<int>(std::chrono::duration_cast<std::chrono::hours>(sinceMidnight).count());
}

double ratio(double value, double goal) { return std::clamp(value / goal, 0.0, 1.0); }

} // namespace

long long xpToNextLevel(int level) { return 150LL * level + 200LL; }

Progress computeProgress(const std::vector<Session>& sessions, int gamesInLibrary, std::chrono::seconds utcOffset) {
    using namespace std::chrono;
    Progress p;

    seconds total{0};
    seconds longest{0};
    int lateSessions = 0;
    int earlySessions = 0;
    std::map<GameId, seconds> perGame;
    std::set<std::int64_t> days;
    for (const auto& s : sessions) {
        const auto length = std::max(seconds{0}, s.duration());
        total += length;
        longest = std::max(longest, length);
        perGame[s.game] += length;
        days.insert(dayOf(s.start, utcOffset));
        const int hour = localHour(s.start, utcOffset);
        lateSessions += hour < 5 ? 1 : 0;
        earlySessions += hour >= 5 && hour < 9 ? 1 : 0;
    }
    // Streaks: every played day right after another played day; and the longest run.
    int streakDays = 0;
    int run = 0;
    int bestRun = 0;
    std::int64_t previous = 0;
    bool first = true;
    for (const auto d : days) {
        run = (!first && d == previous + 1) ? run + 1 : 1;
        streakDays += run > 1 ? 1 : 0;
        bestRun = std::max(bestRun, run);
        previous = d;
        first = false;
    }
    seconds bestGame{0};
    for (const auto& [game, time] : perGame) {
        bestGame = std::max(bestGame, time);
    }
    const double playedHours = duration<double, std::ratio<3600>>(total).count();

    p.badges = {
        {"night_owl", 150, ratio(lateSessions, 5), lateSessions >= 5},
        {"marathon", 200, ratio(duration<double, std::ratio<3600>>(longest).count(), 4), longest >= 4h},
        {"streak", 250, ratio(bestRun, 7), bestRun >= 7},
        {"loyal", 300, ratio(duration<double, std::ratio<3600>>(bestGame).count(), 50), bestGame >= 50h},
        {"explorer", 150, ratio(static_cast<double>(perGame.size()), 10), perGame.size() >= 10},
        {"collector", 100, ratio(gamesInLibrary, 25), gamesInLibrary >= 25},
        {"early_bird", 150, ratio(earlySessions, 5), earlySessions >= 5},
        {"centurion", 500, ratio(playedHours, 100), playedHours >= 100.0},
    };

    p.xp = static_cast<long long>(playedHours) * 10 + streakDays * 30LL;
    for (const auto& b : p.badges) {
        if (b.unlocked) {
            p.xp += b.xp;
            ++p.unlockedBadges;
        }
    }
    long long left = p.xp;
    p.level = 1;
    while (left >= xpToNextLevel(p.level)) {
        left -= xpToNextLevel(p.level);
        ++p.level;
    }
    p.xpInLevel = left;
    p.xpForNextLevel = xpToNextLevel(p.level);
    return p;
}

} // namespace hurbex
