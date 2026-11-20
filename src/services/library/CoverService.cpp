#include "hurbex/library/CoverService.h"

#include "hurbex/core/Utf8Path.h"

#include <chrono>
#include <format>

namespace hurbex {
namespace {

std::string key(const GameId& id) { return "game." + id + ".cover"; }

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

bool CoverService::importCover(const GameId& id, const std::filesystem::path& picture) {
    std::error_code ec;
    std::filesystem::create_directories(folder_, ec);
    std::uint64_t number = 0;
    {
        std::scoped_lock lock(mutex_);
        // Time + counter: a new name every time, even for two imports in the same millisecond.
        number = static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                                std::chrono::system_clock::now().time_since_epoch())
                                                .count()) *
                     10 +
                 (counter_++ % 10);
    }
    const auto target = folder_ / fileName(id, number);
    if (!images_.makeCover(picture, target)) {
        return false;
    }
    const auto previous = cover(id);
    {
        std::scoped_lock lock(mutex_);
        storage_.setSetting(key(id), pathToUtf8(target));
        cache_[id] = target;
    }
    if (previous) {
        removeOwnFile(*previous);
    }
    return true;
}

void CoverService::resetCover(const GameId& id) {
    const auto previous = cover(id);
    {
        std::scoped_lock lock(mutex_);
        storage_.setSetting(key(id), "");
        cache_[id] = std::nullopt;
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
