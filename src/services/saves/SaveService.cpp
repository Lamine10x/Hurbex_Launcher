#include "hurbex/saves/SaveService.h"

#include "hurbex/core/Events.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <format>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

namespace hurbex {
namespace {

// "steam:570" -> "steam_570" : utilisable comme nom de dossier.
std::string folderName(const GameId& id) {
    std::string out = id;
    std::ranges::replace_if(out, [](char c) { return c == ':' || c == '/' || c == '\\' || c == '*' || c == '?' ||
                                                     c == '"' || c == '<' || c == '>' || c == '|'; }, '_');
    return out;
}

// "20261120-001502": folder name of a copy, in local time. Written by hand on purpose:
// std::format("{:%Y%m%d-%H%M%S}") on a system_clock time also looks up the time-zone
// database of the C++ library, and that failed ("string too long") for a few minutes
// after midnight on the development PC (2026-11-20, test "Saves: backup…").
std::string folderStamp(std::chrono::system_clock::time_point when) {
    const std::time_t t = std::chrono::system_clock::to_time_t(when);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &t);
#else
    localtime_r(&t, &local);
#endif
    return std::format("{:04}{:02}{:02}-{:02}{:02}{:02}", local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
                       local.tm_hour, local.tm_min, local.tm_sec);
}

std::uint64_t folderSize(const fs::path& dir) {
    std::uint64_t total = 0;
    std::error_code ec;
    for (const auto& entry : fs::recursive_directory_iterator(dir, ec)) {
        if (entry.is_regular_file(ec)) {
            total += entry.file_size(ec);
        }
    }
    return total;
}

} // namespace

SaveService::SaveService(IStorage& storage, EventBus& bus, fs::path backupRoot)
    : storage_(storage), bus_(bus), root_(std::move(backupRoot)) {}

std::optional<SaveCopy> SaveService::backup(const GameId& game, const fs::path& saveDir, bool automatic) {
    std::error_code ec;
    if (!fs::is_directory(saveDir, ec)) {
        return std::nullopt;
    }
    const auto now = std::chrono::system_clock::now();
    const auto stamp = folderStamp(now);
    fs::path target = root_ / folderName(game) / stamp;
    for (int n = 2; fs::exists(target, ec); ++n) {
        target = root_ / folderName(game) / std::format("{}-{}", stamp, n);
    }
    fs::create_directories(target, ec);
    if (ec) {
        return std::nullopt;
    }
    fs::copy(saveDir, target, fs::copy_options::recursive, ec);
    if (ec) {
        fs::remove_all(target, ec);
        return std::nullopt;
    }

    SaveCopy copy{game, now, target, folderSize(target), automatic};
    storage_.addSaveCopy(copy);
    bus_.publish(events::SauvegardeCopiee{copy});
    prune(game);
    return copy;
}

bool SaveService::restore(const SaveCopy& copy, const fs::path& saveDir) {
    std::error_code ec;
    if (!fs::is_directory(copy.location, ec)) {
        return false;
    }
    // 1. Copie de sécurité de l'état actuel (obligatoire).
    if (fs::exists(saveDir, ec) && !fs::is_empty(saveDir, ec)) {
        if (!backup(copy.game, saveDir, /*automatic=*/false)) {
            return false; // pas de copie de sécurité = pas de restauration
        }
    }
    // 2. Remplacement par la copie choisie.
    fs::remove_all(saveDir, ec);
    fs::create_directories(saveDir, ec);
    fs::copy(copy.location, saveDir, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
    return !ec;
}

void SaveService::prune(const GameId& game) {
    auto copies = storage_.saveCopiesFor(game);
    std::vector<SaveCopy> automatic;
    for (auto& c : copies) {
        if (c.automatic) {
            automatic.push_back(std::move(c));
        }
    }
    if (automatic.size() <= keepCount_) {
        return;
    }
    std::ranges::sort(automatic, [](const SaveCopy& a, const SaveCopy& b) { return a.createdAt > b.createdAt; });
    std::error_code ec;
    for (std::size_t i = keepCount_; i < automatic.size(); ++i) {
        // Les copies manuelles et les copies de sécurité ne sont jamais supprimées ici.
        fs::remove_all(automatic[i].location, ec);
    }
    // TODO (semaine 6) : retirer aussi ces copies de la base (IStorage::removeSaveCopy).
}

} // namespace hurbex
