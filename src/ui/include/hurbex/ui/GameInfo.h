#pragma once
// What Hurbex learned about a game online (IGDB, through the Supabase function): its
// description and genres. Empty when nothing is known yet (offline, or not asked yet).
// The screens get it through a lookup function wired by src/app (MetadataService::cached).

#include <string>
#include <vector>

namespace hurbex {

struct GameInfo {
    std::string description; // in English (IGDB has no other language)
    std::vector<std::string> genres; // "Platform", "Adventure"
};

} // namespace hurbex
