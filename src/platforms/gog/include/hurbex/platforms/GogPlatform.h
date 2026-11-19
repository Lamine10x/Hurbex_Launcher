#pragma once
// GOG (GOG Galaxy or the offline installers of GOG).
// Détection : Registre HKLM\\SOFTWARE\\WOW6432Node\\GOG.com\\Games\\<id> : valeurs path, exe, gameName.
//   Both GOG Galaxy and the offline installers write this key. A DLC has a "dependsOn"
//   value: it is not a game of its own. A game whose executable is missing on disk is
//   not installed (only owned, or deleted by hand): it is ignored.
// Lancement : Lancer directement l'exécutable (la plupart des jeux GOG n'ont pas besoin de Galaxy).
//   Working folder = "workingDir" (or the game folder), arguments = "launchParam".

#include "hurbex/platforms/ExecutablePlatform.h"

#include <optional>
#include <string>

namespace hurbex {

class GogPlatform final : public ExecutablePlatform {
public:
    static constexpr const char* kGamesKey = "SOFTWARE\\WOW6432Node\\GOG.com\\Games";
    static constexpr const char* kGalaxyKey = "SOFTWARE\\WOW6432Node\\GOG.com\\GalaxyClient\\paths";

    explicit GogPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;

private:
    // Reads one game of the registry; nothing if it is a DLC or not really installed.
    [[nodiscard]] std::optional<Game> readGame(const std::string& gogId) const;
};

} // namespace hurbex
