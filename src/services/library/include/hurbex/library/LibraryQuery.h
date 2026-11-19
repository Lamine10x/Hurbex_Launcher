#pragma once
// Library queries: sorting, jump to a letter, and search by name.
//
// These are plain functions (no state, no thread, no database): the home screen
// gives them a list of games and gets back a sorted / filtered list or an index.
// That is why they are easy to unit-test (tests/test_library_query.cpp).

#include "hurbex/core/Game.h"
#include "hurbex/core/Session.h"

#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace hurbex {

enum class LibrarySort {
    AToZ,       // by name, ignoring case and accents
    MyLayout,   // the player's own order (drag and drop); games not placed yet go last, A to Z
    Playtime,   // most played first
    LastPlayed, // most recently played first; never played games go last, A to Z
};

// What the sessions tell about a game (filled by the caller from SessionService).
struct GameStats {
    std::chrono::seconds playtime{0};
    std::optional<Clock::time_point> lastPlayed;
};
using GameStatsById = std::unordered_map<GameId, GameStats>;

// Turns a UTF-8 text into a "search key": lower case, accents removed
// ("Élan Vital" -> "elan vital", "Œuvre" -> "oeuvre"). Only Latin letters are
// folded; other characters are kept as they are.
[[nodiscard]] std::string foldForSearch(std::string_view utf8);

// Sorts the games in place. `stats` is only read for Playtime and LastPlayed.
void sortGames(std::vector<Game>& games, LibrarySort sort, const GameStatsById& stats);

// Keeps only the games whose name contains the query (case and accents ignored).
// An empty query keeps everything.
[[nodiscard]] std::vector<Game> filterByName(std::vector<Game> games, std::string_view query);

// Index of the game to select when the player types a letter:
// - the first game whose name starts with that letter;
// - if the current game already starts with it, the next one (and back to the first).
// Returns nothing when no game starts with that letter.
[[nodiscard]] std::optional<std::size_t> jumpToLetter(const std::vector<Game>& games, std::string_view letter,
                                                      std::optional<std::size_t> current);

} // namespace hurbex
