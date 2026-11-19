#pragma once
// Ubisoft Connect.
// Détection : Registre HKLM\\SOFTWARE\\WOW6432Node\\Ubisoft\\Launcher\\Installs\\<id> : InstallDir.
//   The name comes from the "Apps & features" entry "Uplay Install <id>" (DisplayName),
//   or from the folder name. A folder that does not exist any more is not installed.
// Lancement : URI officielle uplay://launch/<id>/0 ; certains jeux ouvrent Ubisoft Connect eux-mêmes (réduit).
//   Ubisoft Connect is required by the games (login, DRM): Hurbex never bypasses it.
//   Fallback "open the launcher": uplay:// opens Ubisoft Connect.

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class UbisoftPlatform final : public ExecutablePlatform {
public:
    static constexpr const char* kLauncherKey = "SOFTWARE\\WOW6432Node\\Ubisoft\\Launcher";
    static constexpr const char* kInstallsKey = "SOFTWARE\\WOW6432Node\\Ubisoft\\Launcher\\Installs";

    explicit UbisoftPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;
};

} // namespace hurbex
