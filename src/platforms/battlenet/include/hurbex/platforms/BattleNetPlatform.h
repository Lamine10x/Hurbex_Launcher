#pragma once
// Battle.net.
// Détection : Clés de désinstallation du registre (Publisher = Blizzard Entertainment) ; codes produit (WTCG, Pro, OSI…).
//   Each Blizzard game has an "Apps & features" entry whose UninstallString contains
//   "--uid=<uid>" (prometheus, hs_beta…). The uid gives the product code that Battle.net
//   understands (table in BattleNetPlatform.cpp).
// Lancement : Commande officielle : Battle.net.exe --exec="launch <code>" (Battle.net reste en arrière-plan).
//   Battle.net is required (login): never bypassed. Fallback "open the launcher" and unknown
//   codes: battlenet://<code> (or battlenet://) opens Battle.net.

#include "hurbex/platforms/ExecutablePlatform.h"

#include <optional>
#include <string>
#include <string_view>

namespace hurbex {

class BattleNetPlatform final : public ExecutablePlatform {
public:
    explicit BattleNetPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;

    // "--uid=prometheus" in an uninstall command -> "prometheus" (public for the tests).
    [[nodiscard]] static std::optional<std::string> uidOf(std::string_view uninstallString);
    // "prometheus" -> "Pro"; nothing if the game is not in the table.
    [[nodiscard]] static std::optional<std::string> productCode(std::string_view uid);

private:
    [[nodiscard]] std::optional<std::filesystem::path> battleNetExe() const;
};

} // namespace hurbex
