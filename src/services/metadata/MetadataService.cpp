#include "hurbex/metadata/MetadataService.h"

#include <cstdio>
#include <utility>

namespace hurbex {

std::string urlEncode(const std::string& text) {
    std::string out;
    for (const unsigned char c : text) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_' ||
            c == '.' || c == '~') {
            out += static_cast<char>(c);
        } else {
            char buf[4];
            std::snprintf(buf, sizeof(buf), "%%%02X", c);
            out += buf;
        }
    }
    return out;
}

MetadataService::MetadataService(INetwork& network, IStorage& storage, std::string endpoint)
    : network_(network), storage_(storage), endpoint_(std::move(endpoint)) {}

void MetadataService::fetch(const Game& game, std::function<void(std::optional<GameMetadata>)> onDone) {
    const std::string cacheKey = "metadata." + game.id;
    if (auto cached = storage_.setting(cacheKey)) {
        onDone(GameMetadata{{}, {}, {}, std::move(*cached)});
        return;
    }
    if (endpoint_.empty() || !network_.isOnline()) {
        onDone(std::nullopt); // hors ligne : jaquette générée localement
        return;
    }
    const std::string url = endpoint_ + "?name=" + urlEncode(game.name) + "&platform=" + std::string(toKey(game.platform)) +
                            "&id=" + urlEncode(game.platformGameId);
    network_.get(url, {}, [this, cacheKey, done = std::move(onDone)](HttpResponse r) {
        if (r.status != 200) {
            done(std::nullopt);
            return;
        }
        // TODO (semaine 5) : lire le JSON avec yyjson (description, genres, jaquette).
        storage_.setSetting(cacheKey, r.body);
        done(GameMetadata{{}, {}, {}, std::move(r.body)});
    });
}

} // namespace hurbex
