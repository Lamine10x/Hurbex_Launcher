#include "hurbex/ui/Palette.h"

#include "hurbex/library/LibraryQuery.h"

#include <algorithm>

namespace hurbex {

std::vector<PaletteEntry> paletteResults(const std::vector<Game>& games, const std::vector<PaletteAction>& actions,
                                         std::string_view query, std::size_t maxGames) {
    std::vector<PaletteEntry> out;
    for (const auto& g : filterByName(games, query)) {
        if (out.size() >= maxGames) {
            break;
        }
        out.push_back({PaletteEntry::Kind::Game, g.id, g.name, {}});
    }
    const std::string needle = foldForSearch(query);
    for (const auto& a : actions) {
        if (needle.empty() || foldForSearch(a.title).find(needle) != std::string::npos ||
            foldForSearch(a.hint).find(needle) != std::string::npos) {
            out.push_back({PaletteEntry::Kind::Action, a.id, a.title, a.hint});
        }
    }
    return out;
}

std::size_t nextGroup(const std::vector<PaletteEntry>& entries, std::size_t current) {
    if (entries.empty() || current >= entries.size()) {
        return 0;
    }
    const auto kind = entries[current].kind;
    const auto other = std::ranges::find_if(entries, [&](const PaletteEntry& e) { return e.kind != kind; });
    return other == entries.end() ? current : static_cast<std::size_t>(other - entries.begin());
}

} // namespace hurbex
