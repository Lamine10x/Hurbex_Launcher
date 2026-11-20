#pragma once
// Small rules of the platforms screen (design/captures/Plateformes.png): which platforms are
// listed, their two-letter badge, the folder shown on their card, and the "include in my
// library" setting. Pure functions, unit-tested.

#include "hurbex/core/Game.h"
#include "hurbex/core/Types.h"

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

// Setting that lists the platforms the player removed from the library ("steam,ea").
inline constexpr std::string_view kExcludedPlatformsSetting = "platforms.excluded";

// The platforms shown on the screen, in the order of the design (stores, then local folders).
[[nodiscard]] std::vector<PlatformId> listedPlatforms();

// "steam" -> PlatformId::Steam; nothing for an unknown key.
[[nodiscard]] std::optional<PlatformId> platformFromKey(std::string_view key);

// Badge of the card: "ST" for Steam, "GOG", "BN" for Battle.net…
[[nodiscard]] std::string monogram(PlatformId id);

// Folder shown on a card: the parent folder shared by most of the platform's games
// (e.g. "C:/Program Files (x86)/Steam/steamapps/common"). Empty if no game has a folder.
[[nodiscard]] std::filesystem::path mainFolder(const std::vector<Game>& games);

// The setting value <-> list of platforms. Unknown keys are ignored.
[[nodiscard]] std::vector<PlatformId> parsePlatformKeys(std::string_view text);
[[nodiscard]] std::string joinPlatformKeys(const std::vector<PlatformId>& ids);

} // namespace hurbex
