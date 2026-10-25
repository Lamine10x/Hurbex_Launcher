#include "hurbex/platforms/HoYoPlayPlatform.h"

namespace hurbex {

HoYoPlayPlatform::HoYoPlayPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::HoYoPlay, "HYP.exe") {}

bool HoYoPlayPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de HoYoPlay (voir l'en-tête).
    return false;
}

std::vector<Game> HoYoPlayPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de HoYoPlay (voir l'en-tête).
    return {};
}

} // namespace hurbex
