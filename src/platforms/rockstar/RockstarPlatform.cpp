#include "hurbex/platforms/RockstarPlatform.h"

namespace hurbex {

RockstarPlatform::RockstarPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Rockstar, "Launcher.exe") {}

bool RockstarPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de Rockstar Games Launcher (voir l'en-tête).
    return false;
}

std::vector<Game> RockstarPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de Rockstar Games Launcher (voir l'en-tête).
    return {};
}

} // namespace hurbex
