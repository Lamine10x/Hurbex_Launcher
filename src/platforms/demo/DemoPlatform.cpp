#include "hurbex/platforms/DemoPlatform.h"

#include <array>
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
        games.push_back(std::move(g));
    }
    return games;
}

LaunchResult DemoPlatform::launch(const Game& /*game*/, const LaunchOptions& /*options*/) {
    return {.ok = true, .processId = std::nullopt, .error = {}};
}

} // namespace hurbex
