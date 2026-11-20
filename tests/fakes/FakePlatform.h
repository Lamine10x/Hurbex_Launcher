#pragma once
// Fausse plateforme : renvoie la liste de jeux qu'on lui donne.

#include "hurbex/core/ports/IPlatform.h"

namespace hurbex::test {

class FakePlatform final : public IPlatform {
public:
    explicit FakePlatform(PlatformId id) : id_(id) {}

    std::vector<Game> games;
    int launches = 0;
    bool failDirect = false;                // the direct launch fails (to test the fallback)
    std::vector<LaunchOptions> launchCalls; // every launch request, in order
    std::vector<Game> launchedGames;        // the game of every launch request
    int closes = 0;
    std::optional<std::string> launcher;

    [[nodiscard]] PlatformId id() const override { return id_; }
    [[nodiscard]] bool isInstalled() const override { return true; }
    [[nodiscard]] std::vector<Game> detect() const override { return games; }
    LaunchResult launch(const Game& game, const LaunchOptions& options) override {
        ++launches;
        launchedGames.push_back(game);
        launchCalls.push_back(options);
        if (failDirect && !options.openPlatformLauncher) {
            return {.ok = false, .processId = std::nullopt, .error = "error.launch_failed"};
        }
        if (options.openPlatformLauncher) {
            return {.ok = true, .processId = std::nullopt, .error = {}};
        }
        return {.ok = true, .processId = 7, .error = {}};
    }
    [[nodiscard]] bool needsUpdate(const Game& g) const override { return g.needsUpdate; }
    [[nodiscard]] std::optional<std::string> launcherProcess() const override { return launcher; }
    bool closeLauncher() override {
        ++closes;
        return true;
    }

    static Game game(PlatformId p, const std::string& pid, const std::string& name) {
        Game g;
        g.platform = p;
        g.platformGameId = pid;
        g.id = makeGameId(p, pid);
        g.name = name;
        return g;
    }

private:
    PlatformId id_;
};

} // namespace hurbex::test
