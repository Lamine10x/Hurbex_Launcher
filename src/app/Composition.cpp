#include "Composition.h"

#include "hurbex/adapters/AppPaths.h"
#include "hurbex/core/Events.h"
#include "hurbex/platforms/BattleNetPlatform.h"
#include "hurbex/platforms/DemoPlatform.h"
#include "hurbex/platforms/EaPlatform.h"
#include "hurbex/platforms/EpicPlatform.h"
#include "hurbex/platforms/GogPlatform.h"
#include "hurbex/platforms/HoYoPlayPlatform.h"
#include "hurbex/platforms/LocalPlatform.h"
#include "hurbex/platforms/RiotPlatform.h"
#include "hurbex/platforms/RockstarPlatform.h"
#include "hurbex/platforms/SteamPlatform.h"
#include "hurbex/platforms/UbisoftPlatform.h"
#include "hurbex/platforms/XboxPlatform.h"

namespace hurbex {

App::App(UiDispatcher& d, bool demo) : dispatcher(d) {
    const auto data = paths::dataDir();
    // Le mode démo a sa propre base : la vraie bibliothèque (hurbex.db) n'est jamais touchée.
    storage = std::make_unique<SqliteStorage>(data / (demo ? "demo.db" : "hurbex.db"));
    registerPlatforms(demo);

    library = std::make_unique<LibraryService>(platforms, *storage, bus);
    launch = std::make_unique<LaunchService>(platforms, system, bus);
    sessions = std::make_unique<SessionService>(*storage, bus);
    saves = std::make_unique<SaveService>(*storage, bus, data / "saves");

    // Quand un jeu lancé directement démarre, on surveille sa fin.
    bus.subscribe<events::PartieCommencee>([this](const events::PartieCommencee& e) {
        if (e.processId == 0) {
            return; // lancé par la plateforme : voir ProcessWatcher (TODO semaine 3)
        }
        watcher.watch(e.processId, [this, id = e.game] {
            dispatcher.post([this, id] { launch->onGameExited(id); });
        });
    });

    library->loadFromStorage(); // instantané : l'écran s'affiche avec les jeux connus
}

App::~App() {
    folderWatcher.stop(); // before the library it calls goes away
}

void App::registerPlatforms(bool demo) {
    if (demo) {
        platforms.add(std::make_unique<DemoPlatform>());
        return; // aucune vraie plateforme en mode démo
    }
    platforms.add(std::make_unique<SteamPlatform>(system));
    platforms.add(std::make_unique<EpicPlatform>(
        system, paths::programData() / "Epic" / "EpicGamesLauncher" / "Data" / "Manifests"));
    platforms.add(std::make_unique<GogPlatform>(system));
    platforms.add(std::make_unique<UbisoftPlatform>(system));
    platforms.add(std::make_unique<EaPlatform>(system));
    platforms.add(std::make_unique<BattleNetPlatform>(system));
    platforms.add(std::make_unique<XboxPlatform>(system));
    platforms.add(std::make_unique<RiotPlatform>(system));
    platforms.add(std::make_unique<HoYoPlayPlatform>(system));
    platforms.add(std::make_unique<RockstarPlatform>(system));
    // Local games folders: setting "local.folders" (one folder per line). The first-launch
    // screen that lets the player choose them comes in week 7; until then the setting can be
    // written with DB Browser for SQLite.
    auto local = std::make_unique<LocalPlatform>(
        system, LocalPlatform::parseFolders(storage->setting(std::string(LocalPlatform::kFoldersSetting)).value_or("")));
    local_ = local.get();
    platforms.add(std::move(local));
}

void App::watchLocalFolders(std::function<void()> onDone) {
    if (local_ == nullptr) {
        return;
    }
    // Called on the watcher's thread, once per burst of changes: rescan there (not on the UI thread).
    folderWatcher.watch(local_->folders(), [this, done = std::move(onDone)] {
        library->refresh();
        dispatcher.post(done);
    });
}

void App::refreshLibraryInBackground(std::function<void()> onDone) {
    worker_ = std::jthread([this, done = std::move(onDone)] {
        library->refresh();
        dispatcher.post(done);
    });
}

} // namespace hurbex
