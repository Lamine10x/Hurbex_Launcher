#include "hurbex/update/UpdateService.h"

#include <yyjson.h>

#include <charconv>
#include <format>
#include <fstream>
#include <memory>

namespace hurbex {
namespace {

bool endsWith(std::string_view text, std::string_view end) {
    return text.size() >= end.size() && text.substr(text.size() - end.size()) == end;
}

// One DER INTEGER at `pos` -> exactly 32 bytes (big-endian, left-padded); advances `pos`.
std::optional<std::string> readInteger(std::string_view der, std::size_t& pos) {
    if (pos + 2 > der.size() || static_cast<unsigned char>(der[pos]) != 0x02) {
        return std::nullopt;
    }
    const auto length = static_cast<unsigned char>(der[pos + 1]);
    pos += 2;
    if (length == 0 || length > 33 || pos + length > der.size()) {
        return std::nullopt;
    }
    std::string_view value = der.substr(pos, length);
    pos += length;
    while (value.size() > 32 && value.front() == '\0') {
        value.remove_prefix(1); // the 0x00 added when the high bit is set
    }
    if (value.size() > 32) {
        return std::nullopt;
    }
    return std::string(32 - value.size(), '\0') + std::string(value);
}

} // namespace

std::optional<Version> parseVersion(std::string_view text) {
    if (!text.empty() && (text.front() == 'v' || text.front() == 'V')) {
        text.remove_prefix(1);
    }
    Version v;
    int* parts[] = {&v.major, &v.minor, &v.patch};
    const char* p = text.data();
    const char* end = text.data() + text.size();
    for (int i = 0; i < 3; ++i) {
        const auto [next, error] = std::from_chars(p, end, *parts[i]);
        if (error != std::errc() || next == p || *parts[i] < 0) {
            return std::nullopt;
        }
        p = next;
        if (i < 2) {
            if (p == end || *p != '.') {
                return std::nullopt;
            }
            ++p;
        }
    }
    return p == end ? std::optional(v) : std::nullopt;
}

std::string toString(const Version& version) {
    return std::format("{}.{}.{}", version.major, version.minor, version.patch);
}

std::optional<Release> parseLatestRelease(const std::string& json) {
    std::unique_ptr<yyjson_doc, decltype(&yyjson_doc_free)> doc(yyjson_read(json.c_str(), json.size(), 0),
                                                               &yyjson_doc_free);
    if (!doc) {
        return std::nullopt;
    }
    yyjson_val* root = yyjson_doc_get_root(doc.get());
    if (!yyjson_is_obj(root) || yyjson_get_bool(yyjson_obj_get(root, "draft")) ||
        yyjson_get_bool(yyjson_obj_get(root, "prerelease"))) {
        return std::nullopt;
    }
    const char* tag = yyjson_get_str(yyjson_obj_get(root, "tag_name"));
    const auto version = tag != nullptr ? parseVersion(tag) : std::nullopt;
    if (!version) {
        return std::nullopt;
    }
    Release release;
    release.version = *version;
    if (const char* page = yyjson_get_str(yyjson_obj_get(root, "html_url"))) {
        release.page = page;
    }
    const std::string installer = std::format("Hurbex-{}-setup.exe", toString(*version));
    yyjson_val* assets = yyjson_obj_get(root, "assets");
    std::size_t i = 0;
    std::size_t count = 0;
    yyjson_val* asset = nullptr;
    yyjson_arr_foreach(assets, i, count, asset) {
        const char* name = yyjson_get_str(yyjson_obj_get(asset, "name"));
        const char* url = yyjson_get_str(yyjson_obj_get(asset, "browser_download_url"));
        if (name == nullptr || url == nullptr || !std::string_view(url).starts_with("https://")) {
            continue;
        }
        if (installer == name) {
            release.installerUrl = url;
        } else if (installer + ".sig" == name) {
            release.signatureUrl = url;
        }
    }
    if (release.installerUrl.empty() || release.signatureUrl.empty()) {
        return std::nullopt;
    }
    return release;
}

std::optional<std::string> derSignatureToRaw(std::string_view der) {
    if (der.size() < 8 || static_cast<unsigned char>(der[0]) != 0x30 ||
        static_cast<std::size_t>(static_cast<unsigned char>(der[1])) != der.size() - 2) {
        return std::nullopt;
    }
    std::size_t pos = 2;
    const auto r = readInteger(der, pos);
    const auto s = r ? readInteger(der, pos) : std::nullopt;
    if (!s || pos != der.size()) {
        return std::nullopt;
    }
    return *r + *s;
}

UpdateService::UpdateService(INetwork& network, IStorage& storage, const ISignatureCheck& signatures, Version current,
                             std::string latestUrl, std::filesystem::path downloads)
    : network_(network), storage_(storage), signatures_(signatures), current_(current),
      latestUrl_(std::move(latestUrl)), downloads_(std::move(downloads)) {}

bool UpdateService::checkEnabled() {
    const auto value = storage_.setting(std::string(kCheckSettingKey));
    return !(value && (*value == "off" || *value == "0" || *value == "false"));
}

void UpdateService::check(std::function<void(std::optional<Release>)> done) {
    if (latestUrl_.empty() || !checkEnabled()) {
        done(std::nullopt);
        return;
    }
    const HttpHeaders headers = {{"Accept", "application/vnd.github+json"}};
    network_.get(latestUrl_, headers, [this, done = std::move(done)](HttpResponse r) {
        const auto release = r.status == 200 ? parseLatestRelease(r.body) : std::nullopt;
        done(release && release->version > current_ ? release : std::nullopt);
    });
}

void UpdateService::download(const Release& release, std::function<void(std::optional<std::filesystem::path>)> done) {
    network_.get(release.signatureUrl, {}, [this, release, done = std::move(done)](HttpResponse sig) mutable {
        const auto raw = sig.status == 200 ? derSignatureToRaw(sig.body) : std::nullopt;
        if (!raw) {
            done(std::nullopt);
            return;
        }
        network_.get(release.installerUrl, {}, [this, release, raw = *raw, done = std::move(done)](HttpResponse file) {
            if (file.status != 200 || file.body.empty() || !signatures_.verify(file.body, raw)) {
                done(std::nullopt); // not the project's installer: never kept, never started
                return;
            }
            std::error_code ec;
            std::filesystem::create_directories(downloads_, ec);
            const auto target = downloads_ / std::format("Hurbex-{}-setup.exe", toString(release.version));
            {
                std::ofstream out(target, std::ios::binary | std::ios::trunc);
                out.write(file.body.data(), static_cast<std::streamsize>(file.body.size()));
                if (!out) {
                    done(std::nullopt);
                    return;
                }
            }
            done(target);
        });
    });
}

} // namespace hurbex
