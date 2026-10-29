#include "hurbex/core/Types.h"

namespace hurbex {

std::string_view toKey(PlatformId id) {
    switch (id) {
    case PlatformId::Steam: return "steam";
    case PlatformId::Epic: return "epic";
    case PlatformId::Gog: return "gog";
    case PlatformId::Ubisoft: return "ubisoft";
    case PlatformId::Ea: return "ea";
    case PlatformId::BattleNet: return "battlenet";
    case PlatformId::Xbox: return "xbox";
    case PlatformId::Riot: return "riot";
    case PlatformId::HoYoPlay: return "hoyoplay";
    case PlatformId::Rockstar: return "rockstar";
    case PlatformId::Local: return "local";
    case PlatformId::Demo: return "demo";
    }
    return "unknown";
}

GameId makeGameId(PlatformId platform, std::string_view platformGameId) {
    GameId id{toKey(platform)};
    id += ':';
    id += platformGameId;
    return id;
}

} // namespace hurbex
