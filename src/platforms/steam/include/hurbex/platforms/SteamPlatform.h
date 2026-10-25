#pragma once
// Steam : lit libraryfolders.vdf et les appmanifest_*.acf (aucun compte, aucune connexion).
// Lancement direct par steam://rungameid/<id> : Steam reste en arrière-plan sans fenêtre.

#include "hurbex/core/ports/IPlatform.h"
#include "hurbex/core/ports/ISystem.h"

#include <filesystem>
#include <optional>

namespace hurbex {

class SteamPlatform final : public IPlatform {
public:
    // steamRoot : dossier de Steam ; s'il est vide, il est lu dans le registre (HKCU\Software\Valve\Steam).
    explicit SteamPlatform(ISystem& system, std::filesystem::path steamRoot = {});

    [[nodiscard]] PlatformId id() const override { return PlatformId::Steam; }
    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;
    [[nodiscard]] bool needsUpdate(const Game& game) const override { return game.needsUpdate; }
    [[nodiscard]] std::optional<std::string> launcherProcess() const override { return "steam.exe"; }
    bool closeLauncher() override;

    // Lecture d'un appmanifest (public pour les tests).
    static std::optional<Game> parseAppManifest(std::string_view text, const std::filesystem::path& libraryDir);

private:
    [[nodiscard]] std::filesystem::path root() const;

    ISystem& system_;
    std::filesystem::path steamRoot_;
};

} // namespace hurbex
