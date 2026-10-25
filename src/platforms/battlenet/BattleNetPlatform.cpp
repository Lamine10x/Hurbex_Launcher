#include "hurbex/platforms/BattleNetPlatform.h"

namespace hurbex {

BattleNetPlatform::BattleNetPlatform(ISystem& system) : ExecutablePlatform(system, PlatformId::BattleNet, "Battle.net.exe") {}

bool BattleNetPlatform::isInstalled() const {
    // TODO (semaine 4) : vérifier la présence de Battle.net (voir l'en-tête).
    return false;
}

std::vector<Game> BattleNetPlatform::detect() const {
    // TODO (semaine 4) : lire les jeux installés de Battle.net (voir l'en-tête).
    return {};
}

} // namespace hurbex
