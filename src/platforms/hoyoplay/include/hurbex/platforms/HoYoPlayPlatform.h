#pragma once
// HoYoPlay.
// Détection : Fichiers de configuration de HoYoPlay (dossier d'installation de chaque jeu) — à vérifier jeu par jeu.
// Lancement : Lancer l'exécutable du jeu (ex. GenshinImpact.exe) quand il démarre seul ; sinon ouvrir HoYoPlay.

#include "hurbex/platforms/ExecutablePlatform.h"

namespace hurbex {

class HoYoPlayPlatform final : public ExecutablePlatform {
public:
    explicit HoYoPlayPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
};

} // namespace hurbex
