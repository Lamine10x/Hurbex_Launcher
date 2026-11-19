#pragma once
// « Racine de composition » : crée chaque module, branche les interfaces sur leurs
// implémentations, et inscrit les plateformes. C'est ici, et seulement ici, qu'on
// écrit les noms concrets (SqliteStorage, SteamPlatform…).

#include "UiDispatcher.h"
#include "hurbex/adapters/FolderWatcher.h"
#include "hurbex/adapters/ProcessWatcher.h"
#include "hurbex/adapters/SqliteStorage.h"
#include "hurbex/adapters/WindowsSystem.h"
#include "hurbex/core/EventBus.h"
#include "hurbex/core/PlatformRegistry.h"
#include "hurbex/launch/LaunchService.h"
#include "hurbex/library/LibraryService.h"
#include "hurbex/saves/SaveService.h"
#include "hurbex/sessions/SessionService.h"

#include <memory>
#include <thread>

namespace hurbex {

struct App {
    // demo = true (hurbex.exe --demo) : base séparée demo.db et seulement les jeux fictifs.
    App(UiDispatcher& dispatcher, bool demo);
    ~App();
    App(const App&) = delete;
    App& operator=(const App&) = delete;

    // Analyse les plateformes sur un fil à part ; onDone est appelé sur le fil de l'interface.
    void refreshLibraryInBackground(std::function<void()> onDone);

    // Rescans the library each time the local games folders change (copy, delete, rename).
    // onDone is called on the UI thread after each rescan.
    void watchLocalFolders(std::function<void()> onDone);

    UiDispatcher& dispatcher;
    EventBus bus;
    WindowsSystem system;
    std::unique_ptr<SqliteStorage> storage;
    PlatformRegistry platforms;
    std::unique_ptr<LibraryService> library;
    std::unique_ptr<LaunchService> launch;
    std::unique_ptr<SessionService> sessions;
    std::unique_ptr<SaveService> saves;
    ProcessWatcher watcher;
    FolderWatcher folderWatcher;

private:
    void registerPlatforms(bool demo);
    class LocalPlatform* local_ = nullptr; // owned by `platforms`; null in demo mode
    std::jthread worker_;
};

} // namespace hurbex
