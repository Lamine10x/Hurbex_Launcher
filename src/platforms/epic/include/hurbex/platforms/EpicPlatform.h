#pragma once
// Epic Games : lit les manifestes JSON (*.item) de
// C:\ProgramData\Epic\EpicGamesLauncher\Data\Manifests. Aucun compte requis.
// Lancement : com.epicgames.launcher://apps/<ns>%3A<item>%3A<app>?action=launch&silent=true

#include "hurbex/core/ports/IPlatform.h"
#include "hurbex/core/ports/ISystem.h"

#include <filesystem>
#include <optional>

namespace hurbex {

class EpicPlatform final : public IPlatform {
public:
    EpicPlatform(ISystem& system, std::filesystem::path manifestsDir);

    [[nodiscard]] PlatformId id() const override { return PlatformId::Epic; }
    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;
    [[nodiscard]] bool needsUpdate(const Game& game) const override { return game.needsUpdate; }
    [[nodiscard]] std::optional<std::string> launcherProcess() const override { return "EpicGamesLauncher.exe"; }
    bool closeLauncher() override;

    static std::optional<Game> parseManifest(std::string_view json);

private:
    ISystem& system_;
    std::filesystem::path manifestsDir_;
};

} // namespace hurbex
