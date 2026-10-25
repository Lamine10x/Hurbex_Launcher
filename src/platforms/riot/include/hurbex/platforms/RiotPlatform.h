#pragma once
// Riot Client.
// Détection : C:\\ProgramData\\Riot Games\\RiotClientInstalls.json et Metadata\\<produit>.live\\*.yaml.
// Lancement : Commande officielle : RiotClientServices.exe --launch-product=<produit> --launch-patchline=live. Vanguard reste géré par Riot.

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class RiotPlatform final : public ExecutablePlatform {
public:
    explicit RiotPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
