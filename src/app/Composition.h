#pragma once
// « Racine de composition » : crée chaque module, branche les interfaces sur leurs
// implémentations, et inscrit les plateformes. C'est ici, et seulement ici, qu'on
// écrit les noms concrets (SqliteStorage, SteamPlatform…).

#include "UiDispatcher.h"

#include <functional>
#include "hurbex/adapters/FolderWatcher.h"
#include "hurbex/adapters/ProcessWatcher.h"
#include "hurbex/adapters/SqliteStorage.h"
#include "hurbex/adapters/WindowsSystem.h"
#include "hurbex/core/EventBus.h"
#include "hurbex/core/PlatformRegistry.h"
#include "hurbex/launch/GameProcessTracker.h"
#include "hurbex/launch/LaunchService.h"
#include "hurbex/library/LibraryService.h"
#include "hurbex/notifications/NotificationService.h"
#include "hurbex/saves/SaveService.h"
#include "hurbex/sessions/SessionService.h"

#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>

namespace hurbex {

struct App {
    // demo = true (hurbex.exe --demo) : base séparée demo.db et seulement les jeux fictifs.
    // Throws when the library file cannot be opened (SqliteStorage): main.cpp asks the player.
    App(UiDispatcher& dispatcher, bool demo);
    // The library file: hurbex.db, or demo.db for the demo.
    [[nodiscard]] static std::filesystem::path databaseFile(bool demo);
    ~App();
    App(const App&) = delete;
    App& operator=(const App&) = delete;

    // Analyse les plateformes sur un fil à part ; onDone est appelé sur le fil de l'interface.
    void refreshLibraryInBackground(std::function<void()> onDone);

    // Rescans the library each time the local games folders change (copy, delete, rename).
    // onDone is called on the UI thread after each rescan.
    void watchLocalFolders(std::function<void()> onDone);

    // Settings > Library: new list of local games folders (saved by the caller), then a rescan.
    void setLocalFolders(const std::vector<std::filesystem::path>& folders);
    // Keys of the stores installed on this PC ("steam", "epic"…). Reads files: call off the UI thread.
    [[nodiscard]] std::vector<std::string> installedPlatforms() const;
    // Called on the UI thread before and after every scan of the library (set by main).
    std::function<void()> beforeEveryScan;
    std::function<void()> afterEveryScan;

    UiDispatcher& dispatcher;
    EventBus bus;
    WindowsSystem system;
    std::unique_ptr<SqliteStorage> storage;
    PlatformRegistry platforms;
    std::unique_ptr<LibraryService> library;
    std::unique_ptr<LaunchService> launch;
    std::unique_ptr<SessionService> sessions;
    std::unique_ptr<SaveService> saves;
    std::unique_ptr<NotificationService> notifications;
    ProcessWatcher watcher;
    FolderWatcher folderWatcher;
    GameProcessTracker tracker; // games started by their platform (no process id known)

private:
    void registerPlatforms(bool demo);
    bool refreshLibrary(); // library->refresh() on a worker thread; false after a database error
    class LocalPlatform* local_ = nullptr; // owned by `platforms`; null in demo mode
    std::function<void()> afterLocalScan_; // UI refresh after a local folders rescan

    // Process tracking of platform launches (GameProcessTracker.h). The thread polls every
    // 2 s ONLY while a game is being searched; otherwise it sleeps until woken up.
    void startTrackerThread();
    void wakeTracker();
    void handle(const GameProcessTracker::Update& update);
    void watchTracked(const GameId& id, std::uint32_t pid);
    std::mutex trackerMutex_;
    std::condition_variable_any trackerWake_;
    bool trackerWakeRequested_ = false;

    std::jthread worker_;
    std::jthread trackerThread_; // last member: stopped and joined first
};

} // namespace hurbex
