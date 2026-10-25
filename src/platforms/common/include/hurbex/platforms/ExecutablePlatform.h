#pragma once
// Base commune aux plateformes dont les jeux se lancent par leur exécutable.
// Une plateforme dérive de cette classe et écrit seulement detect().

#include "hurbex/core/ports/IPlatform.h"
#include "hurbex/core/ports/ISystem.h"

#include <optional>
#include <string>

namespace hurbex {

class ExecutablePlatform : public IPlatform {
public:
    ExecutablePlatform(ISystem& system, PlatformId id, std::optional<std::string> launcherExe);

    [[nodiscard]] PlatformId id() const override { return id_; }
    LaunchResult launch(const Game& game, const LaunchOptions& options) override;
    [[nodiscard]] bool needsUpdate(const Game& game) const override { return game.needsUpdate; }
    [[nodiscard]] std::optional<std::string> launcherProcess() const override { return launcherExe_; }
    bool closeLauncher() override;

protected:
    ISystem& system_;

private:
    PlatformId id_;
    std::optional<std::string> launcherExe_;
};

} // namespace hurbex
