#include "hurbex/platforms/UninstallRegistry.h"

#include <array>
#include <utility>

namespace hurbex {

std::vector<UninstallEntry> readUninstallEntries(const ISystem& system) {
    const std::array<std::pair<RegistryRoot, const char*>, 3> lists = {{
        {RegistryRoot::LocalMachine, kUninstallKey},
        {RegistryRoot::LocalMachine, kUninstallKey32},
        {RegistryRoot::CurrentUser, kUninstallKey},
    }};
    std::vector<UninstallEntry> entries;
    for (const auto& [root, base] : lists) {
        for (const auto& name : system.registrySubkeys(root, base)) {
            UninstallEntry e;
            e.root = root;
            e.key = std::string(base) + "\\" + name;
            e.name = name;
            const auto value = [&](const char* v) { return system.registryString(root, e.key, v).value_or(""); };
            e.displayName = value("DisplayName");
            e.publisher = value("Publisher");
            e.installLocation = value("InstallLocation");
            e.displayIcon = value("DisplayIcon");
            e.uninstallString = value("UninstallString");
            entries.push_back(std::move(e));
        }
    }
    return entries;
}

std::string iconPath(const std::string& displayIcon) {
    std::string path = displayIcon;
    if (const auto comma = path.rfind(','); comma != std::string::npos && path.find(".exe", 0) < comma) {
        path.resize(comma); // "game.exe,0" -> "game.exe"
    }
    if (path.size() >= 2 && path.front() == '"' && path.back() == '"') {
        path = path.substr(1, path.size() - 2);
    }
    return path;
}

} // namespace hurbex
