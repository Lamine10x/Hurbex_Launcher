#pragma once
// Metadata: the cover (SteamGridDB) and, later, the page (IGDB) of a game, through the
// Supabase function "metadata" that KEEPS THE API KEYS (supabase/functions/metadata). Hurbex
// only sends the public "anon" key of the project.
//
// For each game: asked once (the answer is kept in the database as "metadata.v3.<id>", even
// when nothing was found): description and genres (IGDB), and a cover (SteamGridDB) that is
// downloaded and handed to `saveCover` (CoverService, wired by src/app) only when the game has
// no cover yet, so a cover chosen by the player always stays. Network errors are not kept:
// the next scan asks again. When the page arrived but the picture did not (the connection
// dropped, the image server was down), the picture alone is asked again at the next scan.
// Everything kept (page in the database, cover file on disk) stays usable offline.
//
// Threads: the callbacks of INetwork run on the network thread; so do `saveCover` and `done`.

#include "hurbex/core/Game.h"
#include "hurbex/core/ports/INetwork.h"
#include "hurbex/core/ports/IStorage.h"

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace hurbex {

struct GameMetadata {
    std::string name;                   // proper name (Steam store or IGDB), empty when unknown
    std::string descriptionLang;        // "fr" or "en"
    std::string coverUrl;               // empty: no cover found
    std::string description;            // IGDB, when configured
    std::vector<std::string> genres;
};

// Reads the function's answer ({"cover": …, "description": …, "genres": […]}).
// A description announced in French but written in English (the Steam store gives the English
// text when a game has no French one) is marked "en".
[[nodiscard]] std::optional<GameMetadata> parseMetadata(const std::string& json);

// Is this text English rather than French? Counts the small common words of each language
// ("the", "and", "you"… against "le", "et", "vous"…). Enough for a game description.
[[nodiscard]] bool looksEnglish(std::string_view text);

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
    std::string language = "en"; // "fr": the Steam store's French texts when they exist
};

class MetadataService {
public:
    // `tempFolder`: where a downloaded picture waits to become a cover (then removed).
    MetadataService(INetwork& network, IStorage& storage, MetadataLinks links, std::filesystem::path tempFolder);

    // Asks for this game's page and cover if it was never asked. done(changed) is always called
    // once (on the network thread, or at once when there is nothing to do); changed = a new
    // answer was kept (description, genres or cover).
    void fetch(const Game& game, std::function<void(bool)> done);

    // What was kept for this game (description, genres), if it was asked already. Reads the
    // database: call it when the screen needs it, not in a loop.
    [[nodiscard]] std::optional<GameMetadata> cached(const GameId& id);

    // Version 3: the answers before it had no proper name nor French text: asked again once.
    [[nodiscard]] static std::string cacheKey(const GameId& id) { return "metadata.v3." + id; }
    // The address of a cover whose download failed for lack of network (empty: nothing to retry).
    [[nodiscard]] static std::string coverRetryKey(const GameId& id) { return "metadata.cover_retry." + id; }

private:
    // pageIsNew: what done() says when no picture could be saved (the page itself is new).
    void download(const Game& game, const std::string& url, bool pageIsNew, std::function<void(bool)> done);

    INetwork& network_;
    IStorage& storage_;
    MetadataLinks links_;
    std::filesystem::path tempFolder_;
};

} // namespace hurbex
