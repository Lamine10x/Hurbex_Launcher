#pragma once
// Xbox / Microsoft Store.
// Détection : Dossiers XboxGames (fichier .GamingRoot à la racine des disques) + paquets installés (PackageManager, WinRT).
// Lancement : Activation de l'application par son AUMID (shell:AppsFolder\\<AUMID>). La plus délicate : peut passer en semaine 8.

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class XboxPlatform final : public ExecutablePlatform {
public:
    explicit XboxPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
