#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

ExecutablePlatform::ExecutablePlatform(ISystem& system, PlatformId id, std::optional<std::string> launcherExe)
    : system_(system), id_(id), launcherExe_(std::move(launcherExe)) {}

LaunchResult ExecutablePlatform::launch(const Game& game, const LaunchOptions& options) {
    if (game.executable.empty()) {
        return {.ok = false, .processId = std::nullopt, .error = "error.executable_missing"};
    }
    const auto workDir = game.executable.has_parent_path() ? game.executable.parent_path() : game.installDir;
    auto pid = system_.startProcess(game.executable, options.extraArguments, workDir, options.runAsAdministrator);
    if (!pid) {
        return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
    }
    return {.ok = true, .processId = pid, .error = {}};
}

bool ExecutablePlatform::closeLauncher() {
    if (!launcherExe_ || !system_.isProcessRunning(*launcherExe_)) {
        return false;
    }
    return system_.requestClose(*launcherExe_); // fermeture polie, jamais forcée
}

} // namespace hurbex
