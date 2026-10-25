#include "hurbex/platforms/GogPlatform.h"

namespace hurbex {

GogPlatform::GogPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::Gog, "GalaxyClient.exe") {}

bool GogPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de GOG Galaxy (voir l'en-tête).
    return false;
}

std::vector<Game> GogPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de GOG Galaxy (voir l'en-tête).
    return {};
}

} // namespace hurbex
