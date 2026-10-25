#pragma once
// Ubisoft Connect.
// Détection : Registre HKLM\\SOFTWARE\\WOW6432Node\\Ubisoft\\Launcher\\Installs\\<id> : InstallDir.
// Lancement : URI officielle uplay://launch/<id>/0 ; certains jeux ouvrent Ubisoft Connect eux-mêmes (réduit).

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class UbisoftPlatform final : public ExecutablePlatform {
public:
    explicit UbisoftPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
