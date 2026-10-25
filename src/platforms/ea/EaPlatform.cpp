#include "hurbex/platforms/EaPlatform.h"

namespace hurbex {

EaPlatform::EaPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Ea, "EADesktop.exe") {}

bool EaPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de EA app (voir l'en-tête).
    return false;
}

std::vector<Game> EaPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de EA app (voir l'en-tête).
    return {};
}

} // namespace hurbex
