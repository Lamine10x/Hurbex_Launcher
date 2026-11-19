#include "hurbex/platforms/BattleNetPlatform.h"

#include "hurbex/core/Utf8Path.h"
#include "hurbex/platforms/UninstallRegistry.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <system_error>
#include <utility>

namespace hurbex {
namespace {

// uid of the uninstaller -> product code of "Battle.net.exe --exec=launch <code>".
// Collected from the Battle.net command line (public); to complete when a new game is out.
constexpr std::array<std::pair<std::string_view, std::string_view>, 18> kProducts = {{
    {"prometheus", "Pro"},  // Overwatch 2
    {"hs_beta", "WTCG"},    // Hearthstone
    {"wow", "WoW"},         // World of Warcraft
    {"wow_classic", "WoWC"},// World of Warcraft Classic
    {"fenris", "Fen"},      // Diablo IV
    {"diablo3", "D3"},      // Diablo III
    {"osi", "OSI"},         // Diablo II: Resurrected
    {"anbs", "ANBS"},       // Diablo Immortal
    {"s2", "S2"},           // StarCraft II
    {"s1", "S1"},           // StarCraft Remastered
    {"heroes", "Hero"},     // Heroes of the Storm
    {"w3", "W3"},           // Warcraft III: Reforged
    {"rtro", "RTRO"},       // Blizzard Arcade Collection
    {"auks", "AUKS"},       // Call of Duty (HQ)
    {"viper", "VIPR"},      // Call of Duty: Black Ops 4
    {"odin", "ODIN"},       // Call of Duty: Modern Warfare (2019)
    {"zeus", "ZEUS"},       // Call of Duty: Black Ops Cold War
    {"fore", "FORE"},       // Call of Duty: Vanguard
}};

} // namespace

BattleNetPlatform::BattleNetPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::BattleNet, "Battle.net.exe") {}

std::optional<std::string> BattleNetPlatform::uidOf(std::string_view uninstallString) {
    constexpr std::string_view kTag = "--uid=";
    const auto start = uninstallString.find(kTag);
    if (start == std::string_view::npos) {
        return std::nullopt;
    }
    auto uid = uninstallString.substr(start + kTag.size());
    uid = uid.substr(0, uid.find_first_of(" \t\""));
    if (uid.empty()) {
        return std::nullopt;
    }
    return std::string(uid);
}

std::optional<std::string> BattleNetPlatform::productCode(std::string_view uid) {
    const auto it = std::ranges::find(kProducts, uid, &std::pair<std::string_view, std::string_view>::first);
    if (it == kProducts.end()) {
        return std::nullopt;
    }
    return std::string(it->second);
}

std::optional<std::filesystem::path> BattleNetPlatform::battleNetExe() const {
    for (const auto& e : readUninstallEntries(system_)) {
        if (e.displayName == "Battle.net" && !e.installLocation.empty()) {
            return pathFromUtf8(e.installLocation) / "Battle.net.exe";
        }
    }
    return std::nullopt;
}

bool BattleNetPlatform::isInstalled() const { return battleNetExe().has_value(); }

std::vector<Game> BattleNetPlatform::detect() const {
    std::vector<Game> games;
    for (const auto& e : readUninstallEntries(system_)) {
        if (e.publisher != "Blizzard Entertainment" || e.displayName == "Battle.net" || e.installLocation.empty()) {
            continue;
        }
        const auto uid = uidOf(e.uninstallString);
        std::error_code ec;
        const auto folder = pathFromUtf8(e.installLocation);
        if (!uid || !std::filesystem::is_directory(folder, ec)) {
            continue;
        }
        Game g;
        g.platform = PlatformId::BattleNet;
        g.platformGameId = productCode(*uid).value_or(*uid);
        g.id = makeGameId(g.platform, g.platformGameId);
        if (std::ranges::any_of(games, [&](const Game& other) { return other.id == g.id; })) {
            continue; // listed for all users and for this user
        }
        g.name = e.displayName.empty() ? e.name : e.displayName;
        g.installDir = folder;
        games.push_back(std::move(g)); // no executable: the process tracker finds the game in its folder
    }
    return games;
}

LaunchResult BattleNetPlatform::launch(const Game& game, const LaunchOptions& options) {
    const bool knownCode = std::ranges::any_of(kProducts, [&](const auto& p) { return p.second == game.platformGameId; });
    const auto exe = battleNetExe();
    if (!options.openPlatformLauncher && knownCode && exe) {
        const auto pid = system_.startProcess(*exe, "--exec=\"launch " + game.platformGameId + "\"", exe->parent_path(),
                                              false);
        if (pid) {
            // Battle.net starts the game itself: the game's process is found by the tracker.
            return {.ok = true, .processId = std::nullopt, .error = {}};
        }
    }
    // Fallback: open Battle.net (on the game's page when the code is known).
    if (system_.openUri(knownCode ? "battlenet://" + game.platformGameId : "battlenet://")) {
        return {.ok = true, .processId = std::nullopt, .error = {}};
    }
    return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
}

} // namespace hurbex
