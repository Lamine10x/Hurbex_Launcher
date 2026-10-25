#include "hurbex/platforms/XboxPlatform.h"

namespace hurbex {

XboxPlatform::XboxPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Xbox, "XboxPcApp.exe") {}

bool XboxPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de Xbox / Microsoft Store (voir l'en-tête).
    return false;
}

std::vector<Game> XboxPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de Xbox / Microsoft Store (voir l'en-tête).
    return {};
}

} // namespace hurbex
