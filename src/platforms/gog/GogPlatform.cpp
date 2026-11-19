#include "hurbex/platforms/GogPlatform.h"

#include "hurbex/core/Utf8Path.h"

#include <filesystem>
#include <system_error>

namespace hurbex {

GogPlatform::GogPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Gog, "GalaxyClient.exe") {}

bool GogPlatform::isInstalled() const {
    // Games installed with the offline installers count too, even without Galaxy.
    return system_.registryString(RegistryRoot::LocalMachine, kGalaxyKey, "client").has_value() ||
           !system_.registrySubkeys(RegistryRoot::LocalMachine, kGamesKey).empty();
}

std::vector<Game> GogPlatform::detect() const {
    std::vector<Game> games;
    for (const auto& gogId : system_.registrySubkeys(RegistryRoot::LocalMachine, kGamesKey)) {
        if (auto game = readGame(gogId)) {
            games.push_back(std::move(*game));
        }
    }
    return games;
}

std::optional<Game> GogPlatform::readGame(const std::string& gogId) const {
    const std::string key = std::string(kGamesKey) + "\\" + gogId;
    const auto value = [&](const char* name) { return system_.registryString(RegistryRoot::LocalMachine, key, name); };

    const auto dependsOn = value("dependsOn");
    if (dependsOn && !dependsOn->empty()) {
        return std::nullopt; // a DLC of another game
    }
    const auto exe = value("exe");
    const auto path = value("path");
    if (!exe || exe->empty()) {
        return std::nullopt;
    }
    std::error_code ec;
    const std::filesystem::path executable = pathFromUtf8(*exe);
    if (!std::filesystem::is_regular_file(executable, ec)) {
        return std::nullopt; // deleted by hand, or on a disconnected drive: not installed now
    }

    Game g;
    g.platform = PlatformId::Gog;
    g.platformGameId = gogId;
    g.id = makeGameId(g.platform, gogId);
    g.name = value("gameName").value_or(value("startMenu").value_or(pathToUtf8(executable.stem())));
    g.installDir = path ? pathFromUtf8(*path) : executable.parent_path();
    g.executable = executable;
    return g;
}

LaunchResult GogPlatform::launch(const Game& game, const LaunchOptions& options) {
    if (options.openPlatformLauncher) {
        // Fallback asked by the player: open the game page in GOG Galaxy.
        if (system_.openUri("goggalaxy://openGameView/" + game.platformGameId)) {
            return {.ok = true, .processId = std::nullopt, .error = {}};
        }
        return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
    }
    // The GOG installers can ask for arguments and a working folder: read them at launch time
    // (they change when the game is updated).
    const std::string key = std::string(kGamesKey) + "\\" + game.platformGameId;
    const auto param = system_.registryString(RegistryRoot::LocalMachine, key, "launchParam").value_or("");
    const auto workingDir = system_.registryString(RegistryRoot::LocalMachine, key, "workingDir").value_or("");
    if (game.executable.empty()) {
        return {.ok = false, .processId = std::nullopt, .error = "error.executable_missing"};
    }
    std::string arguments = param;
    if (!options.extraArguments.empty()) {
        arguments += (arguments.empty() ? "" : " ") + options.extraArguments;
    }
    const std::filesystem::path folder =
        !workingDir.empty() ? pathFromUtf8(workingDir)
                            : (game.executable.has_parent_path() ? game.executable.parent_path() : game.installDir);
    const auto pid = system_.startProcess(game.executable, arguments, folder, options.runAsAdministrator);
    if (!pid) {
        return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
    }
    return {.ok = true, .processId = pid, .error = {}};
}

} // namespace hurbex
