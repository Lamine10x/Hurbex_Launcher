#include "hurbex/platforms/UbisoftPlatform.h"

namespace hurbex {

UbisoftPlatform::UbisoftPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Ubisoft, "UbisoftConnect.exe") {}

bool UbisoftPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de Ubisoft Connect (voir l'en-tête).
    return false;
}

std::vector<Game> UbisoftPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de Ubisoft Connect (voir l'en-tête).
    return {};
}

} // namespace hurbex
