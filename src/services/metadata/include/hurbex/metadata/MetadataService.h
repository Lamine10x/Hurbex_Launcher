#pragma once
// Metadata: the cover (SteamGridDB) and, later, the page (IGDB) of a game, through the
// Supabase function "metadata" that KEEPS THE API KEYS (supabase/functions/metadata). Hurbex
// only sends the public "anon" key of the project.
//
// For each game: asked once (the answer is kept in the database as "metadata.<id>", even when
// there is no cover), never when the player already has a cover. The picture is downloaded
// and handed to `saveCover` (CoverService, wired by src/app). Network errors are not kept:
// the next scan asks again.
//
// Threads: the callbacks of INetwork run on the network thread; so do `saveCover` and `done`.

#include "hurbex/core/Game.h"
#include "hurbex/core/ports/INetwork.h"
#include "hurbex/core/ports/IStorage.h"

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace hurbex {

struct GameMetadata {
    std::string coverUrl;               // empty: no cover found
    std::string description;            // IGDB, when configured
    std::vector<std::string> genres;
};

// Reads the function's answer ({"cover": …, "description": …, "genres": […]}).
[[nodiscard]] std::optional<GameMetadata> parseMetadata(const std::string& json);

std::string urlEncode(const std::string& text);

// Reads assets/online.json ({"supabaseUrl": …, "anonKey": …}): the function's address
// (<supabaseUrl>/functions/v1/metadata) and the anon key. Empty strings when not configured.
struct OnlineConfig {
    std::string metadataEndpoint;
    std::string anonKey;
};
[[nodiscard]] OnlineConfig readOnlineConfig(const std::filesystem::path& file);

struct MetadataLinks {
    std::string endpoint; // https://<project>.supabase.co/functions/v1/metadata; empty = offline only
    std::string anonKey;  // public key of the project (may ship in the app)
    std::function<bool(const GameId&)> hasCover;
    std::function<bool(const GameId&, const std::filesystem::path& picture)> saveCover;
};

class MetadataService {
public:
    // `tempFolder`: where a downloaded picture waits to become a cover (then removed).
    MetadataService(INetwork& network, IStorage& storage, MetadataLinks links, std::filesystem::path tempFolder);

    // Asks for this game's cover if it has none and was never asked. done(coverAdded) is always
    // called once (on the network thread, or at once when there is nothing to do).
    void fetchCover(const Game& game, std::function<void(bool)> done);

    [[nodiscard]] static std::string cacheKey(const GameId& id) { return "metadata." + id; }

private:
    void download(const Game& game, const std::string& url, std::function<void(bool)> done);

    INetwork& network_;
    IStorage& storage_;
    MetadataLinks links_;
    std::filesystem::path tempFolder_;
};

} // namespace hurbex
