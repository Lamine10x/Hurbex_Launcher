#include "hurbex/ui/PlatformInfo.h"

#include <algorithm>
#include <map>

namespace hurbex {

std::vector<PlatformId> listedPlatforms() {
    return {PlatformId::Steam, PlatformId::Epic,     PlatformId::Gog,      PlatformId::Ubisoft,
            PlatformId::Ea,    PlatformId::Xbox,     PlatformId::BattleNet, PlatformId::Riot,
            PlatformId::HoYoPlay, PlatformId::Rockstar, PlatformId::Local};
}

std::optional<PlatformId> platformFromKey(std::string_view key) {
    // Demo is the last value of the enum: every platform is between Steam and Demo.
    for (auto i = static_cast<int>(PlatformId::Steam); i <= static_cast<int>(PlatformId::Demo); ++i) {
        const auto id = static_cast<PlatformId>(i);
        if (toKey(id) == key) {
            return id;
        }
    }
    return std::nullopt;
}

std::string monogram(PlatformId id) {
    switch (id) {
    case PlatformId::Steam: return "ST";
    case PlatformId::Epic: return "EP";
    case PlatformId::Gog: return "GOG";
    case PlatformId::Ubisoft: return "UB";
    case PlatformId::Ea: return "EA";
    case PlatformId::BattleNet: return "BN";
    case PlatformId::Xbox: return "XB";
    case PlatformId::Riot: return "RI";
    case PlatformId::HoYoPlay: return "HY";
    case PlatformId::Rockstar: return "RS";
    case PlatformId::Local: return "DIR";
    case PlatformId::Demo: return "DM";
    }
    return "?";
}

std::filesystem::path mainFolder(const std::vector<Game>& games) {
    // Count the parent folder of each install folder; the most used one wins
    // (the first one seen wins a tie, so the result does not depend on the map order).
    std::map<std::filesystem::path, int> counts;
    std::vector<std::filesystem::path> order;
    for (const auto& g : games) {
        if (g.installDir.empty()) {
            continue;
        }
        const auto parent = g.installDir.parent_path();
        if (counts[parent]++ == 0) {
            order.push_back(parent);
        }
    }
    std::filesystem::path best;
    int bestCount = 0;
    for (const auto& folder : order) {
        if (counts[folder] > bestCount) {
            best = folder;
            bestCount = counts[folder];
        }
    }
    return best;
}

std::vector<PlatformId> parsePlatformKeys(std::string_view text) {
    std::vector<PlatformId> ids;
    std::size_t start = 0;
    while (start <= text.size()) {
        const auto end = std::min(text.find(',', start), text.size());
        if (const auto id = platformFromKey(text.substr(start, end - start));
            id && std::ranges::find(ids, *id) == ids.end()) {
            ids.push_back(*id);
        }
        start = end + 1;
    }
    return ids;
}

std::string joinPlatformKeys(const std::vector<PlatformId>& ids) {
    std::string text;
    for (const auto id : ids) {
        text += (text.empty() ? "" : ",") + std::string(toKey(id));
    }
    return text;
}

} // namespace hurbex
