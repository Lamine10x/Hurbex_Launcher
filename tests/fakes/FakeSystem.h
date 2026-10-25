#pragma once
// Faux « système » pour les tests : retient ce qu'on lui demande au lieu de le faire.

#include "hurbex/core/ports/ISystem.h"

#include <map>
#include <set>
#include <string>
#include <vector>

namespace hurbex::test {

class FakeSystem final : public ISystem {
public:
    std::vector<std::string> openedUris;
    std::vector<std::filesystem::path> startedExes;
    std::set<std::string> running;
    std::vector<std::string> closeRequests;
    std::map<std::string, std::string> registry;

    bool openUri(const std::string& uri) override {
        openedUris.push_back(uri);
        return true;
    }
    std::optional<std::uint32_t> startProcess(const std::filesystem::path& exe, const std::string&,
                                              const std::filesystem::path&, bool) override {
        startedExes.push_back(exe);
        return 4242;
    }
    [[nodiscard]] bool isProcessRunning(const std::string& exe) const override { return running.contains(exe); }
    bool requestClose(const std::string& exe) override {
        closeRequests.push_back(exe);
        return running.erase(exe) > 0;
    }
    [[nodiscard]] std::optional<std::string> registryString(RegistryRoot, const std::string& key,
                                                            const std::string& value) const override {
        const auto it = registry.find(key + "|" + value);
        return it == registry.end() ? std::nullopt : std::optional<std::string>(it->second);
    }
};

} // namespace hurbex::test
