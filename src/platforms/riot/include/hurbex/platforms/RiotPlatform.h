#pragma once
// Riot Client.
// Détection : C:\\ProgramData\\Riot Games\\RiotClientInstalls.json et Metadata\\<produit>.live\\*.yaml.
//   RiotClientInstalls.json: "rc_default" = path of RiotClientServices.exe.
//   Metadata\<product>.live\<product>.live.product_settings.yaml: the line
//   "product_install_full_path: ..." = the game folder (a missing folder = not installed).
// Lancement : Commande officielle : RiotClientServices.exe --launch-product=<produit> --launch-patchline=live. Vanguard reste géré par Riot.
//   Fallback "open the launcher": RiotClientServices.exe without arguments.

#include "hurbex/platforms/ExecutablePlatform.h"

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace hurbex {

class RiotPlatform final : public ExecutablePlatform {
public:
    // riotData: C:\ProgramData\Riot Games (a TempDir in the tests).
    RiotPlatform(ISystem& system, std::filesystem::path riotData);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;

    // Value of "product_install_full_path" in a product_settings.yaml (public for the tests).
    [[nodiscard]] static std::optional<std::string> installPath(std::string_view yaml);
    // "rc_default" in RiotClientInstalls.json.
    [[nodiscard]] static std::optional<std::string> clientPath(std::string_view json);

    // A Riot product id: "valorant", "league_of_legends" (lowercase letters, digits, "_").
    [[nodiscard]] static bool isProductId(std::string_view product);

private:
    // rc_default, only when it is named RiotClientServices.exe.
    [[nodiscard]] std::optional<std::filesystem::path> clientExe() const;
    // C:\ProgramData lets every account of the PC create files: another account could write a
    // RiotClientInstalls.json pointing to its own program. Only a program signed by Riot Games
    // is started (checked by Windows at each launch).
    [[nodiscard]] bool isTrustedClient(const std::filesystem::path& exe) const;
    std::filesystem::path riotData_;
};

} // namespace hurbex
