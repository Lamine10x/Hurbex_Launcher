#include "hurbex/platforms/HoYoPlayPlatform.h"

#include "hurbex/core/Utf8Path.h"

#include <array>
#include <string_view>
#include <system_error>

namespace fs = std::filesystem;

namespace hurbex {
namespace {

struct KnownGame {
    std::string_view prefix; // game id without the region ("hk4e" in "hk4e_global")
    std::string_view name;
    std::string_view exe;
};

constexpr std::array<KnownGame, 4> kGames = {{
    {"hk4e", "Genshin Impact", "GenshinImpact.exe"},
    {"hkrpg", "Honkai: Star Rail", "StarRail.exe"},
    {"nap", "Zenless Zone Zero", "ZenlessZoneZero.exe"},
    {"bh3", "Honkai Impact 3rd", "BH3.exe"},
}};

const KnownGame* knownGame(std::string_view gameId) {
    for (const auto& g : kGames) {
        if (gameId.starts_with(g.prefix) && gameId.size() > g.prefix.size() && gameId[g.prefix.size()] == '_') {
            return &g;
        }
    }
    return nullptr;
}

} // namespace

HoYoPlayPlatform::HoYoPlayPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::HoYoPlay, "HYP.exe") {}

std::optional<fs::path> HoYoPlayPlatform::launcherExe() const {
    for (const char* key : {kGlobalKey, kChinaKey}) {
        if (const auto dir = system_.registryString(RegistryRoot::CurrentUser, key, "InstallPath")) {
            return pathFromUtf8(*dir) / "launcher.exe";
        }
    }
    return std::nullopt;
}

bool HoYoPlayPlatform::isInstalled() const { return launcherExe().has_value(); }

std::vector<Game> HoYoPlayPlatform::detect() const {
    std::vector<Game> games;
    for (const char* key : {kGlobalKey, kChinaKey}) {
        for (const auto& gameId : system_.registrySubkeys(RegistryRoot::CurrentUser, key)) {
            const KnownGame* known = knownGame(gameId);
            const auto dir =
                system_.registryString(RegistryRoot::CurrentUser, std::string(key) + "\\" + gameId, "GameInstallPath");
            if (known == nullptr || !dir) {
                continue; // a game Hurbex does not know yet: its executable name is unknown
            }
            const auto folder = pathFromUtf8(*dir);
            const auto exe = folder / known->exe;
            std::error_code ec;
            if (!fs::is_regular_file(exe, ec)) {
                continue; // still downloading, or removed
            }
            Game g;
            g.platform = PlatformId::HoYoPlay;
            g.platformGameId = gameId;
            g.id = makeGameId(g.platform, gameId);
            g.name = std::string(known->name);
            g.installDir = folder;
            g.executable = exe;
            games.push_back(std::move(g));
        }
    }
    return games;
}

LaunchResult HoYoPlayPlatform::launch(const Game& game, const LaunchOptions& options) {
    if (!options.openPlatformLauncher && !game.executable.empty()) {
        return ExecutablePlatform::launch(game, options); // the game starts on its own
    }
    const auto launcher = launcherExe();
    if (!launcher || !system_.startProcess(*launcher, "", launcher->parent_path(), false)) {
        return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
    }
    return {.ok = true, .processId = std::nullopt, .error = {}};
}

} // namespace hurbex
