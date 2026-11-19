#pragma once
// HoYoPlay.
// Détection : Fichiers de configuration de HoYoPlay (dossier d'installation de chaque jeu) — à vérifier jeu par jeu.
//   Done with the registry HoYoPlay writes for the current user (to be confirmed on a real PC):
//   HKCU\Software\Cognosphere\HYP\1_0\<game id>  value GameInstallPath (global version)
//   HKCU\Software\miHoYo\HYP\1_0\<game id>       value GameInstallPath (Chinese version)
//   HKCU\Software\Cognosphere\HYP\1_0            value InstallPath = HoYoPlay's own folder.
//   A game counts only if its executable is in its folder (known names in HoYoPlayPlatform.cpp).
// Lancement : Lancer l'exécutable du jeu (ex. GenshinImpact.exe) quand il démarre seul ; sinon ouvrir HoYoPlay.
//   Fallback "open the launcher": launcher.exe of HoYoPlay.

#include "hurbex/platforms/ExecutablePlatform.h"

#include <filesystem>
#include <optional>

namespace hurbex {

class HoYoPlayPlatform final : public ExecutablePlatform {
public:
    static constexpr const char* kGlobalKey = "Software\\Cognosphere\\HYP\\1_0";
    static constexpr const char* kChinaKey = "Software\\miHoYo\\HYP\\1_0";

    explicit HoYoPlayPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;

private:
    [[nodiscard]] std::optional<std::filesystem::path> launcherExe() const;
};

} // namespace hurbex
