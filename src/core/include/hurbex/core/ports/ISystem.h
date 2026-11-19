#pragma once
// Port « système » : ce dont les plateformes ont besoin de Windows.
// Implémenté par src/adapters/windows ; remplacé par un faux dans les tests.

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace hurbex {

enum class RegistryRoot : std::uint8_t { CurrentUser, LocalMachine };

class ISystem {
public:
    virtual ~ISystem() = default;

    // Ouvre une adresse (steam://rungameid/570, com.epicgames.launcher://…).
    virtual bool openUri(const std::string& uri) = 0;

    // Démarre un exécutable ; renvoie l'identifiant du processus.
    virtual std::optional<std::uint32_t> startProcess(const std::filesystem::path& exe,
                                                      const std::string& arguments,
                                                      const std::filesystem::path& workingDir,
                                                      bool elevated) = 0;

    [[nodiscard]] virtual bool isProcessRunning(const std::string& exeName) const = 0;

    // Demande poliment à un programme de se fermer (WM_CLOSE), sans le tuer.
    virtual bool requestClose(const std::string& exeName) = 0;

    [[nodiscard]] virtual std::optional<std::string> registryString(RegistryRoot root, const std::string& key,
                                                                    const std::string& value) const = 0;

    // Names of the sub-keys of a registry key (GOG.com\Games\<id>…). Empty if the key does not exist.
    [[nodiscard]] virtual std::vector<std::string> registrySubkeys(RegistryRoot root, const std::string& key) const = 0;
};

} // namespace hurbex
