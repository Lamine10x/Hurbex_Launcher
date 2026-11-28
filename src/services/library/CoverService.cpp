#include "hurbex/library/CoverService.h"

#include "hurbex/core/Utf8Path.h"

#include <chrono>
#include <format>

namespace hurbex {
namespace {

std::string key(const GameId& id) { return "game." + id + ".cover"; }
std::string tintKey(const GameId& id) { return "game." + id + ".tint"; }
std::string bannerKey(const GameId& id) { return "game." + id + ".banner"; }

} // namespace

CoverService::CoverService(IStorage& storage, ICoverImages& images, std::filesystem::path folder)
    : storage_(storage), images_(images), folder_(std::move(folder)) {}

std::string CoverService::fileName(const GameId& id, std::uint64_t number) {
    std::string name;
    for (const char c : id) {
        const bool safe = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        name += safe ? c : '-';
    }
    return std::format("{}-{}.tga", name, number);
}

std::optional<std::filesystem::path> CoverService::cover(const GameId& id) {
    std::scoped_lock lock(mutex_);
    auto it = cache_.find(id);
    if (it == cache_.end()) {
        const std::string text = storage_.setting(key(id)).value_or("");
        std::optional<std::filesystem::path> file;
        if (!text.empty()) {
            file = pathFromUtf8(text);
        }
        it = cache_.emplace(id, file).first;
    }
    std::error_code ec;
    if (it->second && !std::filesystem::exists(*it->second, ec)) {
        return std::nullopt; // deleted by hand: the gradient comes back
    }
    return it->second;
}

std::uint64_t CoverService::nextNumber() {
    std::scoped_lock lock(mutex_);
    // Time + counter: a new name every time, even for two imports in the same millisecond.
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                          std::chrono::system_clock::now().time_since_epoch())
                                          .count()) *
               10 +
           (counter_++ % 10);
}

std::optional<std::filesystem::path> CoverService::banner(const GameId& id) {
    std::scoped_lock lock(mutex_);
    auto it = banners_.find(id);
    if (it == banners_.end()) {
        const std::string text = storage_.setting(bannerKey(id)).value_or("");
        it = banners_.emplace(id, text.empty() ? std::nullopt : std::optional(pathFromUtf8(text))).first;
    }
    std::error_code ec;
    if (it->second && !std::filesystem::exists(*it->second, ec)) {
        return std::nullopt;
    }
    return it->second;
}

bool CoverService::importBanner(const GameId& id, const std::filesystem::path& picture) {
    std::error_code ec;
    std::filesystem::create_directories(folder_, ec);
    const auto target = folder_ / ("banner-" + fileName(id, nextNumber()));
    if (!images_.makeBanner(picture, target)) {
        return false;
    }
    const auto previous = banner(id);
    {
        std::scoped_lock lock(mutex_);
        storage_.setSetting(bannerKey(id), pathToUtf8(target));
        banners_[id] = target;
    }
    if (previous) {
        removeOwnFile(*previous);
    }
    return true;
}

bool CoverService::importCover(const GameId& id, const std::filesystem::path& picture) {
    std::error_code ec;
    std::filesystem::create_directories(folder_, ec);
    const auto target = folder_ / fileName(id, nextNumber());
    if (!images_.makeCover(picture, target)) {
        return false;
    }
    const auto previous = cover(id);
    {
        std::scoped_lock lock(mutex_);
        storage_.setSetting(key(id), pathToUtf8(target));
        cache_[id] = target;
    }
    keepTint(id, target);
    if (previous) {
        removeOwnFile(*previous);
    }
    return true;
}

void CoverService::keepTint(const GameId& id, const std::filesystem::path& file) {
    const auto tint = tintOfTgaFile(file);
    std::scoped_lock lock(mutex_);
    storage_.setSetting(tintKey(id), tint ? tintToText(*tint) : std::string());
    tints_[id] = tint;
}

std::optional<Tint> CoverService::tint(const GameId& id) {
    if (!cover(id)) {
        return std::nullopt; // no cover (or its file was deleted): the game's own colour
    }
    std::scoped_lock lock(mutex_);
    auto it = tints_.find(id);
    if (it == tints_.end()) {
        it = tints_.emplace(id, tintFromText(storage_.setting(tintKey(id)).value_or(""))).first;
    }
    return it->second;
}

bool CoverService::computeMissingTint(const GameId& id) {
    const auto file = cover(id);
    if (!file) {
        return false;
    }
    {
        std::scoped_lock lock(mutex_);
        if (storage_.setting(tintKey(id)).has_value()) {
            return false; // already computed (an empty value means: no colour found)
        }
    }
    keepTint(id, *file);
    return true;
}

void CoverService::resetCover(const GameId& id) {
    const auto previous = cover(id);
    {
        std::scoped_lock lock(mutex_);
        storage_.setSetting(key(id), "");
        storage_.setSetting(tintKey(id), "");
        cache_[id] = std::nullopt;
        tints_[id] = std::nullopt;
    }
    if (previous) {
        removeOwnFile(*previous);
    }
}

void CoverService::removeOwnFile(const std::filesystem::path& file) const {
    // Only a file Hurbex made itself, in its covers folder (never the player's picture).
    std::error_code ec;
    if (std::filesystem::equivalent(file.parent_path(), folder_, ec) && file.extension() == ".tga") {
        std::filesystem::remove(file, ec);
    }
}

} // namespace hurbex
