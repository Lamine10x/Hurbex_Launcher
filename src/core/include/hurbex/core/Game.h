#pragma once
// Un jeu installé, tel que Hurbex le connaît.

#include "hurbex/core/Types.h"

#include <filesystem>
#include <string>

namespace hurbex {

struct Game {
    GameId id;                       // "steam:570"
    PlatformId platform = PlatformId::Local;
    std::string platformGameId;      // identifiant chez la plateforme ("570")
    std::string name;                // nom affiché
    std::filesystem::path installDir;
    std::filesystem::path executable; // vide si la plateforme lance elle-même le jeu
    bool needsUpdate = false;         // badge « MISE À JOUR » (plateformes reconnues seulement)

    // Choix du joueur, gardés dans la base locale.
    bool favorite = false;
    bool hidden = false;
    int customOrder = -1; // ordre « Ma disposition » ; -1 = pas encore placé
};

} // namespace hurbex
