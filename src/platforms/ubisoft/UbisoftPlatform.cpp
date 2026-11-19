#include "hurbex/platforms/UbisoftPlatform.h"

#include "hurbex/core/Utf8Path.h"
#include "hurbex/platforms/UninstallRegistry.h"

#include <filesystem>
#include <system_error>

namespace hurbex {

UbisoftPlatform::UbisoftPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Ubisoft, "UbisoftConnect.exe") {}

bool UbisoftPlatform::isInstalled() const {
    return system_.registryString(RegistryRoot::LocalMachine, kLauncherKey, "InstallDir").has_value();
}

std::vector<Game> UbisoftPlatform::detect() const {
    std::vector<Game> games;
    for (const auto& id : system_.registrySubkeys(RegistryRoot::LocalMachine, kInstallsKey)) {
        const auto dir = system_.registryString(RegistryRoot::LocalMachine, std::string(kInstallsKey) + "\\" + id,
                                                "InstallDir");
        if (!dir || dir->empty()) {
            continue;
        }
        std::error_code ec;
        const auto folder = pathFromUtf8(*dir).lexically_normal();
        if (!std::filesystem::is_directory(folder, ec)) {
            continue; // uninstalled by hand: only owned now
        }
        Game g;
        g.platform = PlatformId::Ubisoft;
        g.platformGameId = id;
        g.id = makeGameId(g.platform, id);
        g.installDir = folder;
        // "Apps & features" knows the real name; the folder name is the fallback.
        auto name = system_.registryString(RegistryRoot::LocalMachine,
                                           std::string(kUninstallKey) + "\\Uplay Install " + id, "DisplayName");
        if (!name) {
            name = system_.registryString(RegistryRoot::LocalMachine,
                                          std::string(kUninstallKey32) + "\\Uplay Install " + id, "DisplayName");
        }
        auto fallback = folder;
        if (!fallback.has_filename()) {
            fallback = fallback.parent_path(); // "C:/Games/Far Cry 5/" -> "C:/Games/Far Cry 5"
        }
        g.name = name.value_or(pathToUtf8(fallback.filename()));
        games.push_back(std::move(g));
    }
    return games;
}

LaunchResult UbisoftPlatform::launch(const Game& game, const LaunchOptions& options) {
    const std::string uri = options.openPlatformLauncher ? "uplay://" : "uplay://launch/" + game.platformGameId + "/0";
    if (!system_.openUri(uri)) {
        return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
    }
    return {.ok = true, .processId = std::nullopt, .error = {}}; // the process is found by the tracker
}

} // namespace hurbex
