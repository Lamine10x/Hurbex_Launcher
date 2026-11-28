#pragma once
// Covers chosen by the player for their games (game page, "Change the cover"), and the covers
// downloaded with the game information: both go through importCover().
//
// The picture is turned into a cover file in Hurbex's own folder (ICoverImages), and the
// file name is kept in the local database as the setting "game.<id>.cover". The original
// picture is never changed. Games without a chosen cover keep their colour gradient
// (covers from IGDB / SteamGridDB come with the metadata step).
//
// Each cover also has a tint (CoverTint.h), computed once from the cover file and kept as the
// setting "game.<id>.tint" ("#rrggbb"; empty = no colour found).
//
// Thread safety: importCover() is slow (it reads and writes files) and runs on a worker
// thread; cover() is called by the UI thread. A mutex protects the cache shared by both.

#include "hurbex/core/Types.h"
#include "hurbex/core/ports/ICoverImages.h"
#include "hurbex/core/ports/IStorage.h"
#include "hurbex/library/CoverTint.h"

#include <filesystem>
#include <map>
#include <mutex>
#include <optional>

namespace hurbex {

class CoverService {
public:
    // `folder`: where the cover files are written (created when needed).
    CoverService(IStorage& storage, ICoverImages& images, std::filesystem::path folder);

    // The cover file of this game, if the player chose one (and the file still exists).
    [[nodiscard]] std::optional<std::filesystem::path> cover(const GameId& id);

    // Makes a cover from `picture` and keeps it for this game. Each import gets a new file
    // name (RmlUi keeps images in memory by name); the previous cover file is removed.
    // Returns false when the picture cannot be read: the old cover stays.
    bool importCover(const GameId& id, const std::filesystem::path& picture);

    // The banner of this game (the wide picture of the profile), if one was downloaded.
    [[nodiscard]] std::optional<std::filesystem::path> banner(const GameId& id);
    // Makes a banner from `picture` (ICoverImages::makeBanner) and keeps it, setting
    // "game.<id>.banner". False when the picture cannot be read: the old banner stays.
    bool importBanner(const GameId& id, const std::filesystem::path& picture);

    // The tint of this game's cover, if it has a cover and its tint is known.
    [[nodiscard]] std::optional<Tint> tint(const GameId& id);

    // For a cover made before tints existed: computes and keeps its tint. Returns true when a
    // tint was computed. Slow (reads the file): never call it on the UI thread.
    bool computeMissingTint(const GameId& id);

    // Back to the original look (colour gradient): forgets the cover and removes its file.
    void resetCover(const GameId& id);

    // File name used for a cover of this game: letters and digits of the id, then a number.
    [[nodiscard]] static std::string fileName(const GameId& id, std::uint64_t number);

private:
    void removeOwnFile(const std::filesystem::path& file) const;
    void keepTint(const GameId& id, const std::filesystem::path& file);

    IStorage& storage_;
    ICoverImages& images_;
    std::filesystem::path folder_;
    std::mutex mutex_;
    std::map<GameId, std::optional<std::filesystem::path>> cache_; // read once per game
    std::map<GameId, std::optional<Tint>> tints_;                    // read once per game
    std::map<GameId, std::optional<std::filesystem::path>> banners_; // read once per game
    [[nodiscard]] std::uint64_t nextNumber();
    std::uint64_t counter_ = 0;
};

} // namespace hurbex
