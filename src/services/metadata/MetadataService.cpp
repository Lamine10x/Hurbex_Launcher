#include "hurbex/metadata/MetadataService.h"

#include <yyjson.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>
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

OnlineConfig readOnlineConfig(const std::filesystem::path& file) {
    OnlineConfig config;
    std::ifstream in(file, std::ios::binary);
    const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    yyjson_doc* doc = yyjson_read(text.c_str(), text.size(), 0);
    if (doc == nullptr) {
        return config;
    }
    yyjson_val* root = yyjson_doc_get_root(doc);
    const char* url = yyjson_get_str(yyjson_obj_get(root, "supabaseUrl"));
    const char* key = yyjson_get_str(yyjson_obj_get(root, "anonKey"));
    std::string base = url != nullptr ? url : "";
    while (!base.empty() && base.back() == '/') {
        base.pop_back();
    }
    if (base.starts_with("https://") && key != nullptr && *key != '\0') {
        config.metadataEndpoint = base + "/functions/v1/metadata";
        config.anonKey = key;
    }
    yyjson_doc_free(doc);
    return config;
}

std::optional<GameMetadata> parseMetadata(const std::string& json) {
    yyjson_doc* doc = yyjson_read(json.c_str(), json.size(), 0);
    if (doc == nullptr) {
        return std::nullopt;
    }
    yyjson_val* root = yyjson_doc_get_root(doc);
    std::optional<GameMetadata> result;
    if (yyjson_is_obj(root)) {
        GameMetadata m;
        if (const char* cover = yyjson_get_str(yyjson_obj_get(root, "cover"))) {
            // Only a web address: never a local path or another scheme.
            const std::string url = cover;
            if (url.starts_with("https://")) {
                m.coverUrl = url;
            }
        }
        if (const char* text = yyjson_get_str(yyjson_obj_get(root, "description"))) {
            m.description = text;
        }
        if (const char* name = yyjson_get_str(yyjson_obj_get(root, "name"))) {
            m.name = name;
        }
        if (const char* lang = yyjson_get_str(yyjson_obj_get(root, "descriptionLang"))) {
            m.descriptionLang = lang;
        }
        if (m.descriptionLang == "fr" && looksEnglish(m.description)) {
            m.descriptionLang = "en";
        }
        yyjson_val* genres = yyjson_obj_get(root, "genres");
        std::size_t i = 0;
        std::size_t count = 0;
        yyjson_val* g = nullptr;
        yyjson_arr_foreach(genres, i, count, g) {
            if (const char* name = yyjson_get_str(g)) {
                m.genres.emplace_back(name);
            }
        }
        result = std::move(m);
    }
    yyjson_doc_free(doc);
    return result;
}

bool looksEnglish(std::string_view text) {
    static constexpr std::array<std::string_view, 20> kEnglish = {
        "the", "and", "of", "to", "you", "your", "with", "is", "in", "for",
        "this", "that", "are", "it", "from", "into", "its", "their", "can", "be"};
    static constexpr std::array<std::string_view, 24> kFrench = {
        "le", "la", "les", "et", "de", "des", "du", "un", "une", "vous", "votre", "est",
        "dans", "pour", "avec", "sur", "au", "aux", "qui", "que", "ce", "cette", "son", "ses"};
    int english = 0;
    int french = 0;
    std::string word;
    const auto count = [&] {
        if (std::ranges::find(kEnglish, word) != kEnglish.end()) {
            ++english;
        } else if (std::ranges::find(kFrench, word) != kFrench.end()) {
            ++french;
        }
        word.clear();
    };
    for (const char ch : text) {
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            word += static_cast<char>(ch >= 'A' && ch <= 'Z' ? ch - 'A' + 'a' : ch);
        } else {
            count(); // any other character (space, accent, apostrophe…) ends the word
        }
    }
    count();
    return english >= 2 && english > french;
}

MetadataService::MetadataService(INetwork& network, IStorage& storage, MetadataLinks links,
                                 std::filesystem::path tempFolder)
    : network_(network), storage_(storage), links_(std::move(links)), tempFolder_(std::move(tempFolder)) {}

std::optional<GameMetadata> MetadataService::cached(const GameId& id) {
    const auto text = storage_.setting(cacheKey(id));
    return text ? parseMetadata(*text) : std::nullopt;
}

void MetadataService::fetch(const Game& game, std::function<void(bool)> done) {
    if (links_.endpoint.empty()) {
        done(false);
        return;
    }
    if (storage_.setting(cacheKey(game.id)).has_value()) {
        // Already asked. Only a cover that could not be downloaded last time is asked again.
        const auto retry = storage_.setting(coverRetryKey(game.id));
        if (retry && !retry->empty() && !(links_.hasCover && links_.hasCover(game.id))) {
            download(game, *retry, false, std::move(done));
            return;
        }
        done(false);
        return;
    }
    const std::string url = links_.endpoint + "?name=" + urlEncode(game.name) +
                            "&platform=" + std::string(toKey(game.platform)) + "&id=" + urlEncode(game.platformGameId) +
                            "&lang=" + urlEncode(links_.language);
    const HttpHeaders headers = {{"Authorization", "Bearer " + links_.anonKey}, {"apikey", links_.anonKey}};
    network_.get(url, headers, [this, game, done = std::move(done)](HttpResponse r) mutable {
        if (r.status != 200) {
            done(false); // no network or a server problem: asked again next time
            return;
        }
        const auto meta = parseMetadata(r.body);
        storage_.setSetting(cacheKey(game.id), r.body); // asked: not again, even when nothing was found
        const bool coverWanted = meta && !meta->coverUrl.empty() && !(links_.hasCover && links_.hasCover(game.id));
        if (!coverWanted) {
            done(meta.has_value()); // the page (description, genres) is new
            return;
        }
        download(game, meta->coverUrl, true, std::move(done));
    });
}

void MetadataService::download(const Game& game, const std::string& url, bool pageIsNew,
                               std::function<void(bool)> done) {
    network_.get(url, {}, [this, game, url, pageIsNew, done = std::move(done)](HttpResponse r) {
        if (r.status != 200 || r.body.empty() || !links_.saveCover) {
            // No network (status 0) or the image server is down (5xx): asked again next time.
            // Any other answer (404…): the picture is gone, not asked again.
            const bool tryAgain = r.status == 0 || r.status >= 500;
            storage_.setSetting(coverRetryKey(game.id), tryAgain ? url : std::string());
            done(pageIsNew); // no picture, but the page was kept
            return;
        }
        storage_.setSetting(coverRetryKey(game.id), std::string());
        std::error_code ec;
        std::filesystem::create_directories(tempFolder_, ec);
        std::string safe;
        for (const char c : game.id) {
            safe += ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) ? c : '-';
        }
        const auto file = tempFolder_ / (safe + ".download");
        {
            std::ofstream out(file, std::ios::binary | std::ios::trunc);
            out.write(r.body.data(), static_cast<std::streamsize>(r.body.size()));
        }
        // The player may have chosen a cover meanwhile: theirs wins.
        if (!(links_.hasCover && links_.hasCover(game.id))) {
            links_.saveCover(game.id, file);
        }
        std::filesystem::remove(file, ec);
        done(true);
    });
}

} // namespace hurbex
