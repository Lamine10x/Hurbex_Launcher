#pragma once
// Battle.net.
// Détection : Clés de désinstallation du registre (Publisher = Blizzard Entertainment) ; codes produit (WTCG, Pro, OSI…).
// Lancement : Commande officielle : Battle.net.exe --exec="launch <code>" (Battle.net reste en arrière-plan).

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class BattleNetPlatform final : public ExecutablePlatform {
public:
    explicit BattleNetPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
