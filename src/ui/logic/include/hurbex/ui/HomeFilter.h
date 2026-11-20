#pragma once
// The filter chips of the home screen (design/captures/Main.png): All, Favorites, one chip per
// collection of the player, and Hidden. The chip is kept as a short text key in the screen
// ("all", "favorites", "hidden", "c:12" for the collection 12). Pure functions, unit-tested.

#include "hurbex/core/Game.h"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

enum class HomeFilterKind { All, Favorites, Hidden, Collection };

struct HomeFilter {
    HomeFilterKind kind = HomeFilterKind::All;
    std::int64_t collection = 0; // only for HomeFilterKind::Collection

    bool operator==(const HomeFilter&) const = default;
};

// HomeFilter <-> key used by the chips. An unknown key gives "All".
[[nodiscard]] std::string toKey(const HomeFilter& filter);
[[nodiscard]] HomeFilter parseHomeFilter(std::string_view key);

// Keeps only the games of a collection, in the same order.
[[nodiscard]] std::vector<Game> onlyMembers(std::vector<Game> games, const std::vector<GameId>& members);

} // namespace hurbex
