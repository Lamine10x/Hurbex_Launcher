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

private:
    [[nodiscard]] std::optional<std::filesystem::path> clientExe() const;
    std::filesystem::path riotData_;
};

} // namespace hurbex
