#pragma once
// GOG Galaxy.
// Détection : Registre HKLM\\SOFTWARE\\WOW6432Node\\GOG.com\\Games\\<id> : valeurs path, exe, gameName.
// Lancement : Lancer directement l'exécutable (la plupart des jeux GOG n'ont pas besoin de Galaxy).

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class GogPlatform final : public ExecutablePlatform {
public:
    explicit GogPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
