#pragma once
// Dossier local : chaque sous-dossier d'un dossier choisi par le joueur est un jeu.
// L'exécutable retenu est le plus gros .exe qui n'est pas un installateur ou un outil.

#include "hurbex/platforms/ExecutablePlatform.h"

#include <filesystem>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

class LocalPlatform final : public ExecutablePlatform {
public:
    LocalPlatform(ISystem& system, std::vector<std::filesystem::path> folders);

    // Setting "local.folders" of the database: one folder per line, UTF-8.
    static constexpr std::string_view kFoldersSetting = "local.folders";
    [[nodiscard]] static std::vector<std::filesystem::path> parseFolders(std::string_view setting);
    [[nodiscard]] static std::string formatFolders(const std::vector<std::filesystem::path>& folders);
    // A readable game name from its folder name: "Balatro.v1.0.1N" -> "Balatro",
    // "Have a Nice Death [Repack]" -> "Have a Nice Death". Dots and underscores become spaces;
    // versions, builds, text in brackets and packaging words (x64, portable, setup…) go away.
    // When nothing is left, the folder name is kept as it is.
    [[nodiscard]] static std::string cleanFolderName(const std::string& folder);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    [[nodiscard]] bool needsUpdate(const Game&) const override { return false; } // jamais pour le dossier local

    // Thread-safe: the scan runs on a worker thread, the folders are changed from the UI.
    void setFolders(std::vector<std::filesystem::path> folders);
    [[nodiscard]] std::vector<std::filesystem::path> folders() const;

    static std::filesystem::path pickExecutable(const std::filesystem::path& gameDir);

private:
    mutable std::mutex mutex_;
    std::vector<std::filesystem::path> folders_;
};

} // namespace hurbex
