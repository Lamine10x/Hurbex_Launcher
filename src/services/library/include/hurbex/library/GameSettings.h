#pragma once
// Properties of one game chosen by the player (game page, "Properties" tab):
// extra launch arguments, run as administrator, folder of its saves.
// Stored in the local database as settings "game.<id>.<name>".
// The launch options of a game always come from here (home screen and game page alike).

#include "hurbex/core/Types.h"
#include "hurbex/core/ports/IPlatform.h"
#include "hurbex/core/ports/IStorage.h"

#include <filesystem>
#include <string>

namespace hurbex {

struct GameProperties {
    std::string arguments;
    bool runAsAdministrator = false;
    std::filesystem::path saveFolder; // empty = unknown (the Ludusavi manifest fills it in week 6)
    std::filesystem::path executable; // chosen by the player; empty = the detected one
};

class GameSettings {
public:
    explicit GameSettings(IStorage& storage) : storage_(storage) {}

    [[nodiscard]] GameProperties load(const GameId& id) const;
    void save(const GameId& id, const GameProperties& properties);

    // What LaunchService::play needs for this game.
    [[nodiscard]] LaunchOptions launchOptions(const GameId& id, bool openPlatformLauncher = false) const;

    [[nodiscard]] static std::string key(const GameId& id, const char* name);

private:
    IStorage& storage_;
};

} // namespace hurbex
