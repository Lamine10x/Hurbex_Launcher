#pragma once
// Plateforme de démonstration (hurbex.exe --demo).
// Détection : 50 jeux fictifs aux noms inventés, toujours les mêmes ("demo:001"…"demo:050").
// Lancement : ne lance rien ; sert à travailler l'accueil sur un PC sans jeu installé.

#include "hurbex/core/Session.h"
#include "hurbex/core/ports/IPlatform.h"

namespace hurbex {

class DemoPlatform final : public IPlatform {
public:
    static constexpr int kGameCount = 50;

    // About a year of fake sessions for the demo games (always the same for the same `now`),
    // so that the statistics and the profile have something to show in --demo.
    [[nodiscard]] static std::vector<Session> demoSessions(Clock::time_point now);

    [[nodiscard]] PlatformId id() const override { return PlatformId::Demo; }
    [[nodiscard]] bool isInstalled() const override { return true; }
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;
    [[nodiscard]] bool needsUpdate(const Game& game) const override { return game.needsUpdate; }
    [[nodiscard]] std::optional<std::string> launcherProcess() const override { return std::nullopt; }
    bool closeLauncher() override { return true; }
};

} // namespace hurbex
