#pragma once
// A collection made by the player ("Coop", "To finish"…): a named list of games.

#include <cstdint>
#include <string>

namespace hurbex {

struct Collection {
    std::int64_t id = 0; // given by the database
    std::string name;
    int position = 0;    // order of the collections in the filter bar
};

} // namespace hurbex
