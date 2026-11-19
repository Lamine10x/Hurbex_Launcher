#include "hurbex/platforms/RockstarPlatform.h"

#include "hurbex/core/Utf8Path.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <string>
#include <string_view>
#include <system_error>

namespace fs = std::filesystem;

namespace hurbex {
namespace {

std::string lower(std::string text) {
    std::ranges::transform(text, text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}

bool isTool(const std::string& name) {
    static constexpr std::array<std::string_view, 6> kWords = {"unins", "setup", "install", "crash", "redist", "dxsetup"};
    return std::ranges::any_of(kWords, [&](std::string_view w) { return name.find(w) != std::string::npos; });
}

bool isLauncherKey(const std::string& key) {
    return key == "Launcher" || key == "Rockstar Games Social Club" || key == "Social Club";
}

} // namespace

RockstarPlatform::RockstarPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Rockstar, "Launcher.exe") {}

fs::path RockstarPlatform::pickExecutable(const fs::path& folder) {
    fs::path starter;
    fs::path biggest;
    std::uintmax_t biggestSize = 0;
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(folder, ec)) {
        const std::string name = lower(pathToUtf8(entry.path().filename()));
        if (!entry.is_regular_file(ec) || !name.ends_with(".exe") || isTool(name)) {
            continue;
        }
        if (name.starts_with("play")) {
            starter = entry.path(); // PlayGTAV.exe, PlayRDR2.exe: the official starter
        }
        const auto size = entry.file_size(ec);
        if (!ec && size > biggestSize) {
            biggest = entry.path();
            biggestSize = size;
        }
    }
    return starter.empty() ? biggest : starter;
}

std::optional<fs::path> RockstarPlatform::launcherExe() const {
    const auto dir = system_.registryString(RegistryRoot::LocalMachine, std::string(kRootKey) + "\\Launcher",
                                            "InstallFolder");
    if (!dir) {
        return std::nullopt;
    }
    return pathFromUtf8(*dir) / "Launcher.exe";
}

bool RockstarPlatform::isInstalled() const { return launcherExe().has_value(); }

std::vector<Game> RockstarPlatform::detect() const {
    std::vector<Game> games;
    for (const auto& title : system_.registrySubkeys(RegistryRoot::LocalMachine, kRootKey)) {
        if (isLauncherKey(title)) {
            continue;
        }
        const auto dir = system_.registryString(RegistryRoot::LocalMachine, std::string(kRootKey) + "\\" + title,
                                                "InstallFolder");
        if (!dir) {
            continue;
        }
        const auto folder = pathFromUtf8(*dir);
        const auto exe = pickExecutable(folder);
        if (exe.empty()) {
            continue; // folder gone or empty: not installed
        }
        Game g;
        g.platform = PlatformId::Rockstar;
        g.platformGameId = title;
        g.id = makeGameId(g.platform, title);
        g.name = title;
        g.installDir = folder;
        g.executable = exe;
        games.push_back(std::move(g));
    }
    return games;
}

LaunchResult RockstarPlatform::launch(const Game& game, const LaunchOptions& options) {
    if (!options.openPlatformLauncher) {
        return ExecutablePlatform::launch(game, options); // the game opens the Rockstar launcher itself
    }
    const auto launcher = launcherExe();
    if (!launcher || !system_.startProcess(*launcher, "", launcher->parent_path(), false)) {
        return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
    }
    return {.ok = true, .processId = std::nullopt, .error = {}};
}

} // namespace hurbex
