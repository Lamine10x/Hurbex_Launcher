#include "hurbex/startup/LauncherStartupService.h"

#include <algorithm>
#include <array>
#include <cctype>

namespace hurbex {
namespace {

std::string lower(std::string_view text) {
    std::string out(text);
    std::ranges::transform(out, out.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
}

struct Known {
    std::string_view needle; // lower-case text found in the command line
    PlatformId platform;
};

// Executables of the store launchers. Rockstar's "Launcher.exe" is too generic: the folder is checked.
constexpr std::array<Known, 13> kLaunchers = {{
    {"\\steam.exe", PlatformId::Steam},
    {"epicgameslauncher.exe", PlatformId::Epic},
    {"galaxyclient.exe", PlatformId::Gog},
    {"ubisoftconnect.exe", PlatformId::Ubisoft},
    {"\\upc.exe", PlatformId::Ubisoft},
    {"eadesktop.exe", PlatformId::Ea},
    {"battle.net launcher.exe", PlatformId::BattleNet},
    {"battle.net.exe", PlatformId::BattleNet},
    {"riotclientservices.exe", PlatformId::Riot},
    {"\\hyp.exe", PlatformId::HoYoPlay},
    {"rockstar games\\launcher\\launcher.exe", PlatformId::Rockstar},
    {"xboxpcapp.exe", PlatformId::Xbox},
    {"\\gamebar", PlatformId::Xbox},
}};

} // namespace

LauncherStartupService::LauncherStartupService(IStartupEntries& entries, IStorage& storage)
    : entries_(entries), storage_(storage) {}

std::optional<PlatformId> LauncherStartupService::launcherOf(std::string_view command) {
    std::string text = lower(command);
    std::ranges::replace(text, '/', '\\');
    for (const auto& k : kLaunchers) {
        if (text.find(k.needle) != std::string::npos) {
            return k.platform;
        }
    }
    return std::nullopt;
}

std::vector<LauncherStartup> LauncherStartupService::launchers() const {
    std::vector<LauncherStartup> out;
    for (auto& entry : entries_.list()) {
        if (const auto platform = launcherOf(entry.command)) {
            out.push_back({*platform, std::move(entry)});
        }
    }
    return out;
}

std::vector<std::string> LauncherStartupService::disabledByHurbex() const {
    std::vector<std::string> ids;
    const std::string text = storage_.setting(std::string(kDisabledSetting)).value_or("");
    std::size_t start = 0;
    while (start < text.size()) {
        const auto end = text.find('\n', start);
        const auto line = text.substr(start, end == std::string::npos ? std::string::npos : end - start);
        if (!line.empty()) {
            ids.push_back(line);
        }
        start = end == std::string::npos ? text.size() : end + 1;
    }
    return ids;
}

void LauncherStartupService::saveDisabled(const std::vector<std::string>& ids) {
    std::string text;
    for (const auto& id : ids) {
        text += id + "\n";
    }
    storage_.setSetting(std::string(kDisabledSetting), text);
}

bool LauncherStartupService::disable(const std::string& entryId) {
    const auto all = launchers();
    const auto it = std::ranges::find_if(all, [&](const LauncherStartup& l) { return l.entry.id == entryId; });
    if (it == all.end() || !it->entry.canChange) {
        return false; // only launchers, and only what can be put back
    }
    if (!it->entry.enabled) {
        return true; // already off (by the player): not recorded as Hurbex's doing
    }
    if (!entries_.setEnabled(entryId, false)) {
        return false;
    }
    auto ids = disabledByHurbex();
    if (std::ranges::find(ids, entryId) == ids.end()) {
        ids.push_back(entryId);
    }
    saveDisabled(ids);
    return true;
}

bool LauncherStartupService::restore(const std::string& entryId) {
    if (!entries_.setEnabled(entryId, true)) {
        return false;
    }
    auto ids = disabledByHurbex();
    std::erase(ids, entryId);
    saveDisabled(ids);
    return true;
}

int LauncherStartupService::restoreAll() {
    int restored = 0;
    auto ids = disabledByHurbex();
    std::vector<std::string> left;
    for (const auto& id : ids) {
        if (entries_.setEnabled(id, true)) {
            ++restored;
        } else {
            left.push_back(id); // keep it: maybe possible later
        }
    }
    saveDisabled(left);
    return restored;
}

} // namespace hurbex
