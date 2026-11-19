#pragma once
// The "Apps & features" list of Windows, read from the registry (read only).
// Many stores (EA app, Battle.net, Ubisoft…) register each installed game there,
// with its name, its folder and its publisher.
//   HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\<key>             (64-bit programs)
//   HKLM\SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\<key> (32-bit programs)
//   HKCU\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\<key>             (installed for one user)

#include "hurbex/core/ports/ISystem.h"

#include <string>
#include <vector>

namespace hurbex {

struct UninstallEntry {
    RegistryRoot root = RegistryRoot::LocalMachine;
    std::string key;            // full key path
    std::string name;           // last part of the key ("Uplay Install 5595", "Overwatch")
    std::string displayName;    // DisplayName
    std::string publisher;      // Publisher
    std::string installLocation;// InstallLocation
    std::string displayIcon;    // DisplayIcon (often the game's .exe, sometimes "exe,0")
    std::string uninstallString;// UninstallString
};

inline constexpr const char* kUninstallKey = "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall";
inline constexpr const char* kUninstallKey32 = "SOFTWARE\\WOW6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall";

// Every entry of the three lists.
[[nodiscard]] std::vector<UninstallEntry> readUninstallEntries(const ISystem& system);

// DisplayIcon without its ",0" icon index and quotes: "C:\Game\game.exe,0" -> "C:\Game\game.exe".
[[nodiscard]] std::string iconPath(const std::string& displayIcon);

} // namespace hurbex
