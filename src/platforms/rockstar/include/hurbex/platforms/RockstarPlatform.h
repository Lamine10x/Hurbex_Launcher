#pragma once
// Rockstar Games Launcher.
// Détection : Registre HKLM\\SOFTWARE\\WOW6432Node\\Rockstar Games\\<titre> : InstallFolder.
//   The sub-keys "Launcher" and "Rockstar Games Social Club" are the launcher itself.
//   Executable: the "Play*.exe" starter when the game has one (PlayGTAV.exe, PlayRDR2.exe),
//   otherwise the biggest .exe of the folder that is not a tool or an installer.
// Lancement : Lancer l'exécutable du jeu ; il ouvre lui-même le launcher Rockstar (obligatoire), qu'on referme après la partie.
//   Fallback "open the launcher": Launcher.exe in the folder of the "Launcher" key.

#include "hurbex/platforms/ExecutablePlatform.h"

#include <filesystem>
#include <optional>

namespace hurbex {

class RockstarPlatform final : public ExecutablePlatform {
public:
    static constexpr const char* kRootKey = "SOFTWARE\\WOW6432Node\\Rockstar Games";

    explicit RockstarPlatform(ISystem& system);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;

    // The executable to start in a game folder (empty if none). Public for the tests.
    [[nodiscard]] static std::filesystem::path pickExecutable(const std::filesystem::path& folder);

private:
    [[nodiscard]] std::optional<std::filesystem::path> launcherExe() const;
};

} // namespace hurbex
