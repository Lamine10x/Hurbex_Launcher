#include "hurbex/platforms/DemoPlatform.h"

#include <array>
#include <chrono>
#include <cstdint>
#include <format>
#include <string_view>
#include <utility>

namespace hurbex {

namespace {

// Mots inventés : 10 × 5 combinaisons = 50 noms uniques, sans vrai titre de jeu.
constexpr std::array<std::string_view, 10> kFirstWords = {"Lumen", "Vortel", "Kassia", "Noctra", "Brisel",
                                                          "Orvane", "Teskar", "Ombrel", "Zephine", "Quorin"};
constexpr std::array<std::string_view, 5> kSecondWords = {"Drift", "Frontier", "Tactics", "Echoes", "Rally"};

} // namespace

std::vector<Game> DemoPlatform::detect() const {
    // Aucun hasard : la liste est la même à chaque lancement.
    std::vector<Game> games;
    games.reserve(kGameCount);
    for (int i = 0; i < kGameCount; ++i) {
        Game g;
        g.platform = PlatformId::Demo;
        g.platformGameId = std::format("{:03}", i + 1);
        g.id = makeGameId(g.platform, g.platformGameId);
        g.name = std::format("{} {}", kFirstWords[static_cast<std::size_t>(i % 10)],
                             kSecondWords[static_cast<std::size_t>(i / 10)]);
        g.needsUpdate = i % 10 == 3; // un jeu sur dix affiche le badge « MISE À JOUR »
        if (i == 4) {
            // One game whose executable "was moved": shows the "executable not found" card.
            g.executable = "C:/HurbexDemo/moved/Brisel Drift.exe";
        }
        games.push_back(std::move(g));
    }
    return games;
}

std::vector<Session> DemoPlatform::demoSessions(Clock::time_point now) {
    // Small fixed pseudo-random generator (linear congruential): no <random>, same numbers everywhere.
    std::uint32_t state = 20261119U;
    const auto next = [&state](std::uint32_t range) {
        state = state * 1664525U + 1013904223U;
        return (state >> 8U) % range;
    };
    using namespace std::chrono;
    std::vector<Session> sessions;
    const auto today = floor<days>(now);
    for (int day = 364; day >= 0; --day) {
        const auto date = today - days(day);
        const unsigned weekday = std::chrono::weekday(date).c_encoding(); // 0 = Sunday
        const bool weekend = weekday == 0 || weekday == 6;
        if (next(100) >= (weekend ? 80U : 50U)) {
            continue; // not played that day
        }
        const int count = 1 + static_cast<int>(next(weekend ? 3 : 2));
        Clock::time_point start = date + hours(17 + next(4)) + minutes(next(60));
        for (int i = 0; i < count; ++i) {
            // A few favourite games are played much more than the others.
            const auto pick = next(100) < 70 ? next(6) : next(kGameCount);
            Session s;
            s.game = makeGameId(PlatformId::Demo, std::format("{:03}", pick + 1));
            s.start = start;
            s.end = start + minutes(20 + next(weekend ? 200 : 110));
            if (next(3) == 0) {
                s.averageFps = 55.0 + static_cast<double>(next(90));
            }
            if (s.end > now) {
                break;
            }
            sessions.push_back(s);
            start = s.end + minutes(10 + next(40));
        }
    }
    return sessions;
}

LaunchResult DemoPlatform::launch(const Game& /*game*/, const LaunchOptions& /*options*/) {
    return {.ok = true, .processId = std::nullopt, .error = {}};
}

} // namespace hurbex
