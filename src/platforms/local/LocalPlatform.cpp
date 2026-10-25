#include "hurbex/platforms/LocalPlatform.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <string_view>
#include <system_error>

namespace fs = std::filesystem;

namespace hurbex {
namespace {

std::string lower(std::string s) {
    std::ranges::transform(s, s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool looksLikeTool(const std::string& filename) {
    static constexpr std::array<std::string_view, 9> kWords = {
        "unins", "setup", "install", "crash", "redist", "vc_redist", "dxsetup", "update", "launcherhelper"};
    const auto name = lower(filename);
    return std::ranges::any_of(kWords, [&](std::string_view w) { return name.find(w) != std::string::npos; });
}

} // namespace

LocalPlatform::LocalPlatform(ISystem& system, std::vector<fs::path> folders)
    : ExecutablePlatform(system, PlatformId::Local, std::nullopt), folders_(std::move(folders)) {}

fs::path LocalPlatform::pickExecutable(const fs::path& gameDir) {
    fs::path best;
    std::uintmax_t bestSize = 0;
    std::error_code ec;
    // On regarde le dossier du jeu et un niveau en dessous (ex. Jeu/bin/Jeu.exe).
    for (auto it = fs::recursive_directory_iterator(gameDir, ec); it != fs::recursive_directory_iterator();
         it.increment(ec)) {
        if (ec) {
            break;
        }
        if (it.depth() > 1) {
            it.disable_recursion_pending();
            continue;
        }
        const auto& path = it->path();
        if (!it->is_regular_file(ec) || lower(path.extension().string()) != ".exe" ||
            looksLikeTool(path.filename().string())) {
            continue;
        }
        const auto size = it->file_size(ec);
        if (!ec && size > bestSize) {
            best = path;
            bestSize = size;
        }
    }
    return best;
}

std::vector<Game> LocalPlatform::detect() const {
    std::vector<Game> games;
    std::error_code ec;
    for (const auto& folder : folders_) {
        for (const auto& entry : fs::directory_iterator(folder, ec)) {
            if (!entry.is_directory(ec)) {
                continue;
            }
            const auto exe = pickExecutable(entry.path());
            if (exe.empty()) {
                continue;
            }
            Game g;
            g.platform = PlatformId::Local;
            g.platformGameId = exe.generic_string();
            g.id = makeGameId(PlatformId::Local, g.platformGameId);
            g.name = entry.path().filename().string();
            g.installDir = entry.path();
            g.executable = exe;
            games.push_back(std::move(g));
        }
    }
    return games;
}

} // namespace hurbex
