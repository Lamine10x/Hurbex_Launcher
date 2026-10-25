#pragma once
// Rockstar Games Launcher.
// Détection : Registre HKLM\\SOFTWARE\\WOW6432Node\\Rockstar Games\\<titre> : InstallFolder.
// Lancement : Lancer l'exécutable du jeu ; il ouvre lui-même le launcher Rockstar (obligatoire), qu'on referme après la partie.

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class RockstarPlatform final : public ExecutablePlatform {
public:
    explicit RockstarPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
