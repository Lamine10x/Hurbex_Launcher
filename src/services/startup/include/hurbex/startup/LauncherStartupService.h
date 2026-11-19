#pragma once
// Store launchers started with Windows (Steam, Epic, Battle.net…).
// Hurbex only READS the list by itself. Turning a launcher off at start-up (or back on)
// happens ONLY when the player asks for it (Settings screen, week 7): there is no
// automatic call anywhere. What Hurbex turned off is remembered in the local database
// (setting "startup.disabled_by_hurbex"), so "restore everything" puts back exactly that.

#include "hurbex/core/Types.h"
#include "hurbex/core/ports/IStartupEntries.h"
#include "hurbex/core/ports/IStorage.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

struct LauncherStartup {
    PlatformId platform = PlatformId::Steam;
    StartupEntry entry;
};

class LauncherStartupService {
public:
    static constexpr std::string_view kDisabledSetting = "startup.disabled_by_hurbex";

    LauncherStartupService(IStartupEntries& entries, IStorage& storage);

    // The start-up entries that belong to a store launcher (other programs are never shown).
    [[nodiscard]] std::vector<LauncherStartup> launchers() const;

    // On the player's request only. Returns false if the entry is not a launcher or cannot change.
    bool disable(const std::string& entryId);
    bool restore(const std::string& entryId);
    // Puts back every entry Hurbex turned off. Returns how many were restored.
    int restoreAll();

    // Which store a start-up command belongs to (by its executable). Public for the tests.
    [[nodiscard]] static std::optional<PlatformId> launcherOf(std::string_view command);

private:
    [[nodiscard]] std::vector<std::string> disabledByHurbex() const;
    void saveDisabled(const std::vector<std::string>& ids);

    IStartupEntries& entries_;
    IStorage& storage_;
};

} // namespace hurbex
