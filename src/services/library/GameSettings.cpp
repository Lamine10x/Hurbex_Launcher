#include "hurbex/library/GameSettings.h"

#include "hurbex/core/Utf8Path.h"

namespace hurbex {

std::string GameSettings::key(const GameId& id, const char* name) { return "game." + id + "." + name; }

GameProperties GameSettings::load(const GameId& id) const {
    GameProperties p;
    p.arguments = storage_.setting(key(id, "arguments")).value_or("");
    p.runAsAdministrator = storage_.setting(key(id, "admin")).value_or("0") == "1";
    p.saveFolder = pathFromUtf8(storage_.setting(key(id, "save_folder")).value_or(""));
    p.executable = pathFromUtf8(storage_.setting(key(id, "executable")).value_or(""));
    return p;
}

void GameSettings::save(const GameId& id, const GameProperties& properties) {
    storage_.setSetting(key(id, "arguments"), properties.arguments);
    storage_.setSetting(key(id, "admin"), properties.runAsAdministrator ? "1" : "0");
    storage_.setSetting(key(id, "save_folder"), pathToUtf8(properties.saveFolder));
    storage_.setSetting(key(id, "executable"), pathToUtf8(properties.executable));
}

LaunchOptions GameSettings::launchOptions(const GameId& id, bool openPlatformLauncher) const {
    const GameProperties p = load(id);
    LaunchOptions options;
    options.extraArguments = p.arguments;
    options.runAsAdministrator = p.runAsAdministrator;
    options.executable = p.executable;
    options.openPlatformLauncher = openPlatformLauncher;
    return options;
}

} // namespace hurbex
