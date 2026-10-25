#pragma once
// Dossier local : chaque sous-dossier d'un dossier choisi par le joueur est un jeu.
// L'exécutable retenu est le plus gros .exe qui n'est pas un installateur ou un outil.

#include "hurbex/platforms/ExecutablePlatform.h"

#include <filesystem>
#include <vector>

namespace hurbex {

class LocalPlatform final : public ExecutablePlatform {
public:
    LocalPlatform(ISystem& system, std::vector<std::filesystem::path> folders);

    [[nodiscard]] bool isInstalled() const override { return !folders_.empty(); }
    [[nodiscard]] std::vector<Game> detect() const override;
    [[nodiscard]] bool needsUpdate(const Game&) const override { return false; } // jamais pour le dossier local

    void setFolders(std::vector<std::filesystem::path> folders) { folders_ = std::move(folders); }

    static std::filesystem::path pickExecutable(const std::filesystem::path& gameDir);

private:
    std::vector<std::filesystem::path> folders_;
};

} // namespace hurbex
