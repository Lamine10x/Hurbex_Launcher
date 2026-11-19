#pragma once
// Xbox / Microsoft Store.
// Détection : Dossiers XboxGames (fichier .GamingRoot à la racine des disques) + paquets installés (PackageManager, WinRT).
//   Done without WinRT:
//   1. "<drive>\.GamingRoot" lists the Xbox games folders of that drive ("XboxGames").
//   2. Each game folder holds "Content\MicrosoftGame.config" (XML): package name
//      (<Identity Name=…>), display name (<ShellVisuals DefaultDisplayName=…>) and the
//      executable and its application id (<Executable Name=… Id=…>).
//   3. The package family name (needed to launch) = name + publisher id; the publisher id is
//      read from the list of installed packages of the user (registry, read only):
//      HKCU\Software\Classes\Local Settings\Software\Microsoft\Windows\CurrentVersion\AppModel\Repository\Packages\<full name>
//   Only games that are really installed for this user (package registered) are listed.
// Lancement : Activation de l'application par son AUMID (shell:AppsFolder\\<AUMID>). La plus délicate : peut passer en semaine 8.
//   AUMID = <package family name>!<application id>. Fallback "open the launcher": xbox:// (Xbox app).

#include "hurbex/platforms/ExecutablePlatform.h"

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

class XboxPlatform final : public ExecutablePlatform {
public:
    static constexpr const char* kPackagesKey =
        "Software\\Classes\\Local Settings\\Software\\Microsoft\\Windows\\CurrentVersion\\AppModel\\Repository\\Packages";

    // drives: the disk roots to look at ("C:\", "D:\"…; TempDirs in the tests).
    XboxPlatform(ISystem& system, std::vector<std::filesystem::path> drives);

    [[nodiscard]] bool isInstalled() const override;
    [[nodiscard]] std::vector<Game> detect() const override;
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;

    // Public for the tests.
    struct GameConfig {
        std::string packageName; // Identity Name
        std::string displayName; // ShellVisuals DefaultDisplayName
        std::string executable;  // Executable Name (relative to Content)
        std::string appId;       // Executable Id
    };
    [[nodiscard]] static std::optional<GameConfig> parseGameConfig(std::string_view xml);
    // Folders listed in a .GamingRoot file (UTF-16 text after an 8-byte header).
    [[nodiscard]] static std::vector<std::string> parseGamingRoot(std::string_view bytes);
    // "Name_1.2.3.0_x64__8wekyb3d8bbwe" -> "Name_8wekyb3d8bbwe" if it belongs to `packageName`.
    [[nodiscard]] static std::optional<std::string> familyName(std::string_view fullName, std::string_view packageName);

private:
    [[nodiscard]] std::vector<std::filesystem::path> libraries() const;
    std::vector<std::filesystem::path> drives_;
};

} // namespace hurbex
