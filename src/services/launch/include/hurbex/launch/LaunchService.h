#pragma once
// Lancement : demande à la bonne plateforme de lancer le jeu, retient l'heure
// de début, puis à la fin de la partie publie PartieTerminee et referme le
// launcher que Hurbex a ouvert (jamais un launcher ouvert par le joueur).

#include "hurbex/core/EventBus.h"
#include "hurbex/core/Game.h"
#include "hurbex/core/PlatformRegistry.h"
#include "hurbex/core/Session.h"
#include "hurbex/core/ports/IPlatform.h"
#include "hurbex/core/ports/ISystem.h"

#include <functional>
#include <mutex>
#include <unordered_map>

namespace hurbex {

struct LaunchSettings {
    bool closeLauncherAfterGame = true; // Paramètres > Jeu
};

class LaunchService {
public:
    using Now = std::function<Clock::time_point()>;

    LaunchService(PlatformRegistry& platforms, ISystem& system, EventBus& bus, Now now = Clock::now);

    LaunchResult play(const Game& game, const LaunchOptions& options = {});

    // Appelé par le surveillant de processus quand le jeu se ferme.
    void onGameExited(const GameId& id);

    void setSettings(const LaunchSettings& settings) { settings_ = settings; }
    [[nodiscard]] bool isRunning(const GameId& id) const;

private:
    struct Running {
        Game game;
        Clock::time_point start;
        bool launcherWasOpenBefore = false;
    };

    PlatformRegistry& platforms_;
    ISystem& system_;
    EventBus& bus_;
    Now now_;
    LaunchSettings settings_;
    mutable std::mutex mutex_;
    std::unordered_map<GameId, Running> running_;
};

} // namespace hurbex
