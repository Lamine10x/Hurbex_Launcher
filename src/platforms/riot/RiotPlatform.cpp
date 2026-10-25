#include "hurbex/platforms/RiotPlatform.h"

namespace hurbex {

RiotPlatform::RiotPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Riot, "RiotClientServices.exe") {}

bool RiotPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de Riot Client (voir l'en-tête).
    return false;
}

std::vector<Game> RiotPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de Riot Client (voir l'en-tête).
    return {};
}

} // namespace hurbex
