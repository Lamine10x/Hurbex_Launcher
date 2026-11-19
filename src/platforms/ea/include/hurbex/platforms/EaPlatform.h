#pragma once
// EA app.
// Détection : Fichiers d'installation de l'EA app dans C:\\ProgramData\\EA Desktop et clés de désinstallation du registre (à vérifier).
//   Done here with the documented part only: the "Apps & features" entries whose publisher is
//   Electronic Arts AND whose folder holds "__Installer\installerdata.xml" (written by the EA
//   installer: content ids and the game's executable). The EA app's own database in
//   ProgramData is encrypted: it is not read.
// Lancement : Lancer l'exécutable du jeu ; le jeu appelle l'EA app réduite si elle est obligatoire.
//   Fallback "open the launcher": origin2://library/open (the EA app still answers the Origin links).

#include "hurbex/platforms/ExecutablePlatform.h"

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

class EaPlatform final : public ExecutablePlatform {
public:
    explicit EaPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;

    // What installerdata.xml says (public for the tests).
    struct InstallerData {
        std::vector<std::string> contentIds;
        std::string launcherPath; // relative to the game folder ("Game\\Game.exe")
    };
    [[nodiscard]] static InstallerData parseInstallerData(std::string_view xml);
};

} // namespace hurbex
