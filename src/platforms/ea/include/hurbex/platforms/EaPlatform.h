#pragma once
// EA app.
// Détection : Fichiers d'installation de l'EA app dans C:\\ProgramData\\EA Desktop et clés de désinstallation du registre (à vérifier).
// Lancement : Lancer l'exécutable du jeu ; le jeu appelle l'EA app réduite si elle est obligatoire.

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class EaPlatform final : public ExecutablePlatform {
public:
    explicit EaPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
