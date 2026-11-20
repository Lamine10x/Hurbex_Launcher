#include "hurbex/ui/HomeFilter.h"

#include <algorithm>
#include <charconv>
#include <unordered_set>

namespace hurbex {

std::string toKey(const HomeFilter& filter) {
    switch (filter.kind) {
    case HomeFilterKind::All: return "all";
    case HomeFilterKind::Favorites: return "favorites";
    case HomeFilterKind::Hidden: return "hidden";
    case HomeFilterKind::Collection: return "c:" + std::to_string(filter.collection);
    }
    return "all";
}

HomeFilter parseHomeFilter(std::string_view key) {
    if (key == "favorites") {
        return {HomeFilterKind::Favorites, 0};
    }
    if (key == "hidden") {
        return {HomeFilterKind::Hidden, 0};
    }
    if (key.starts_with("c:")) {
        std::int64_t id = 0;
        const auto digits = key.substr(2);
        const auto [end, error] = std::from_chars(digits.data(), digits.data() + digits.size(), id);
        if (error == std::errc() && end == digits.data() + digits.size() && !digits.empty()) {
            return {HomeFilterKind::Collection, id};
        }
    }
    return {};
}

std::vector<Game> onlyMembers(std::vector<Game> games, const std::vector<GameId>& members) {
    const std::unordered_set<GameId> keep(members.begin(), members.end());
    std::erase_if(games, [&keep](const Game& g) { return !keep.contains(g.id); });
    return games;
}

} // namespace hurbex
