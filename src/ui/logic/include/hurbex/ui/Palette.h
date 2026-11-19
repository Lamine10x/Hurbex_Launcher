#pragma once
// Results of the command palette (Ctrl K): games first, then actions, filtered by the
// text typed (case and accents ignored, same rule as the library search).
// Pure logic, unit-tested; PaletteViewModel only displays the result.

#include "hurbex/core/Game.h"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

struct PaletteAction {
    std::string id;    // "stats", "settings", "resume"…
    std::string title; // already translated
    std::string hint;  // second line, already translated
};

struct PaletteEntry {
    enum class Kind { Game, Action };
    Kind kind = Kind::Game;
    std::string id;    // GameId or action id
    std::string title;
    std::string hint;
};

// At most `maxGames` games (in the given order: the caller passes them sorted), then the
// matching actions. An empty query shows the first games and every action.
[[nodiscard]] std::vector<PaletteEntry> paletteResults(const std::vector<Game>& games,
                                                       const std::vector<PaletteAction>& actions,
                                                       std::string_view query, std::size_t maxGames = 6);

// Index of the first entry of the other group (Tab key): from a game to the first action and back.
[[nodiscard]] std::size_t nextGroup(const std::vector<PaletteEntry>& entries, std::size_t current);

} // namespace hurbex
