// Tests of the statistics (src/services/sessions/PlayStats.cpp) with hand-made sessions.
#include "hurbex/sessions/PlayStats.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;
using namespace std::chrono_literals;

namespace {

// 2026-11-19 12:00 UTC (a Thursday).
const Clock::time_point kNow = Clock::time_point(std::chrono::sys_days(std::chrono::year(2026) / 11 / 19)) + 12h;

Session session(const GameId& game, int daysAgo, std::chrono::minutes length, std::chrono::hours at = 20h) {
    Session s;
    s.game = game;
    s.start = std::chrono::floor<std::chrono::days>(kNow) - std::chrono::days(daysAgo) + at;
    s.end = s.start + length;
    return s;
}

} // namespace

TEST_CASE("Stats: totals, days played and the period limit") {
    const std::vector<Session> sessions = {
        session("a", 0, 60min), session("a", 0, 30min), session("b", 2, 120min),
        session("b", 10, 45min),  // outside the week, inside the month
        session("a", 400, 600min) // outside every period
    };
    const auto week = computeStats(sessions, StatsPeriod::Week, kNow);
    CHECK(week.playtime == 210min);
    CHECK(week.sessions == 3);
    CHECK(week.daysPlayed == 2);
    CHECK(week.daysInPeriod == 7);
    CHECK(week.calendar.size() == 7);
    CHECK(week.calendar.back() == 3);  // today: 90 min, busiest day 120 min -> 0.75 -> level 3
    CHECK(week.calendar[4] == 4);      // two days ago: the busiest day
    REQUIRE(week.longestSession);
    CHECK(week.longestSession->game == "b");
    REQUIRE(week.topGames.size() == 2);
    CHECK(week.topGames[0].game == "b");

    const auto month = computeStats(sessions, StatsPeriod::Month, kNow);
    CHECK(month.sessions == 4);
    CHECK(month.playtime == 255min);
}

TEST_CASE("Stats: favourite weekday and current streak") {
    // 2026-11-19 is a Thursday (3); 2026-11-14 a Saturday (5).
    const std::vector<Session> sessions = {session("a", 5, 300min), session("a", 0, 20min), session("a", 1, 20min),
                                           session("a", 2, 20min), session("a", 4, 20min)};
    const auto s = computeStats(sessions, StatsPeriod::Week, kNow);
    REQUIRE(s.favoriteWeekday);
    CHECK(*s.favoriteWeekday == 5);
    CHECK(s.currentStreak == 3); // today, yesterday, two days ago (then a gap)

    // Not played yet today: the streak still counts from yesterday.
    const auto fromYesterday = computeStats({session("a", 1, 10min), session("a", 2, 10min)}, StatsPeriod::Week, kNow);
    CHECK(fromYesterday.currentStreak == 2);
    CHECK(computeStats({session("a", 3, 10min)}, StatsPeriod::Week, kNow).currentStreak == 0);
}

TEST_CASE("Stats: nothing played, local time, top 5") {
    const auto empty = computeStats({}, StatsPeriod::Year, kNow);
    CHECK(empty.playtime == 0s);
    CHECK(empty.daysPlayed == 0);
    CHECK_FALSE(empty.favoriteWeekday);
    CHECK_FALSE(empty.longestSession);
    CHECK(empty.calendar.size() == 365);

    // 23:30 UTC is already tomorrow for a player at UTC+2: it is not "today" for them.
    const auto late = session("a", 0, 10min, 23h + std::chrono::hours(0)) ;
    CHECK(computeStats({late}, StatsPeriod::Week, kNow, 2h).calendar.back() == 0);
    CHECK(computeStats({late}, StatsPeriod::Week, kNow).calendar.back() > 0);

    std::vector<Session> many;
    for (int g = 0; g < 8; ++g) {
        many.push_back(session("game" + std::to_string(g), 1, std::chrono::minutes(10 + g)));
    }
    const auto top = computeStats(many, StatsPeriod::Week, kNow).topGames;
    REQUIRE(top.size() == 5);
    CHECK(top[0].game == "game7");
}
