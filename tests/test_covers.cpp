// Tests of the covers chosen by the player (src/services/library/CoverService.cpp).
#include "MemoryStorage.h"
#include "TempDir.h"
#include "hurbex/core/Utf8Path.h"
#include "hurbex/library/CoverService.h"

#include <catch2/catch_test_macros.hpp>

#include <fstream>

using namespace hurbex;
using hurbex::test::TempDir;

namespace {

// Writes a small file instead of a real image; "broken.png" cannot be read.
class FakeCoverImages final : public ICoverImages {
public:
    bool makeCover(const std::filesystem::path& picture, const std::filesystem::path& target) override {
        ++calls;
        if (picture.filename() == "broken.png") {
            return false;
        }
        std::ofstream(target, std::ios::binary) << "TGA";
        return true;
    }
    bool makeBanner(const std::filesystem::path& picture, const std::filesystem::path& target) override {
        return makeCover(picture, target);
    }
    bool makeThumbnail(const std::filesystem::path& picture, const std::filesystem::path& target) override {
        return makeCover(picture, target);
    }
    int calls = 0;
};

} // namespace

TEST_CASE("Covers: none at first, then the imported one, kept in the database") {
    TempDir dir;
    test::MemoryStorage storage;
    FakeCoverImages images;
    CoverService covers(storage, images, dir.path() / "covers");

    CHECK_FALSE(covers.cover("steam:620").has_value());
    REQUIRE(covers.importCover("steam:620", dir.path() / "box.jpg"));
    const auto file = covers.cover("steam:620");
    REQUIRE(file.has_value());
    CHECK(std::filesystem::exists(*file));
    CHECK(file->parent_path() == dir.path() / "covers");
    CHECK(storage.settings["game.steam:620.cover"] == pathToUtf8(*file));

    // A new service (Hurbex restarted) finds it again.
    CoverService again(storage, images, dir.path() / "covers");
    CHECK(again.cover("steam:620") == file);
}

TEST_CASE("Covers: a new import gets a new file and removes the old one") {
    TempDir dir;
    test::MemoryStorage storage;
    FakeCoverImages images;
    CoverService covers(storage, images, dir.path() / "covers");

    REQUIRE(covers.importCover("epic:fn", dir.path() / "a.png"));
    const auto first = *covers.cover("epic:fn");
    REQUIRE(covers.importCover("epic:fn", dir.path() / "b.png"));
    const auto second = *covers.cover("epic:fn");
    CHECK(first != second);
    CHECK_FALSE(std::filesystem::exists(first));
    CHECK(std::filesystem::exists(second));
}

TEST_CASE("Covers: an unreadable picture keeps the old cover; reset brings the gradient back") {
    TempDir dir;
    test::MemoryStorage storage;
    FakeCoverImages images;
    CoverService covers(storage, images, dir.path() / "covers");

    REQUIRE(covers.importCover("local:game", dir.path() / "good.png"));
    const auto kept = *covers.cover("local:game");
    CHECK_FALSE(covers.importCover("local:game", dir.path() / "broken.png"));
    CHECK(covers.cover("local:game") == kept);

    covers.resetCover("local:game");
    CHECK_FALSE(covers.cover("local:game").has_value());
    CHECK_FALSE(std::filesystem::exists(kept));
}

TEST_CASE("Covers: the player's own picture is never removed, a file deleted by hand is forgotten") {
    TempDir dir;
    dir.write("pictures/mine.tga", "mine");
    test::MemoryStorage storage;
    storage.settings["game.gog:1.cover"] = pathToUtf8(dir.path() / "pictures" / "mine.tga");
    FakeCoverImages images;
    CoverService covers(storage, images, dir.path() / "covers");

    covers.resetCover("gog:1"); // the file is outside the covers folder: it stays
    CHECK(std::filesystem::exists(dir.path() / "pictures" / "mine.tga"));

    REQUIRE(covers.importCover("gog:2", dir.path() / "x.png"));
    std::filesystem::remove(*covers.cover("gog:2"));
    CHECK_FALSE(covers.cover("gog:2").has_value());
}

TEST_CASE("Covers: file names keep only letters and digits of the game id") {
    CHECK(CoverService::fileName("steam:620", 42) == "steam-620-42.tga");
    CHECK(CoverService::fileName("local:D:/Jeux/Été/x.exe", 1).find_first_of(":/\\") == std::string::npos);
}

TEST_CASE("Covers: a banner is kept apart from the cover, a new one replaces the old file") {
    TempDir dir;
    test::MemoryStorage storage;
    FakeCoverImages images;
    CoverService covers(storage, images, dir.path() / "covers");

    CHECK_FALSE(covers.banner("steam:620").has_value());
    REQUIRE(covers.importBanner("steam:620", dir.path() / "hero.png"));
    const auto first = covers.banner("steam:620");
    REQUIRE(first.has_value());
    CHECK(first->filename().string().starts_with("banner-"));
    CHECK_FALSE(covers.cover("steam:620").has_value()); // the banner is not a cover
    CHECK(storage.settings["game.steam:620.banner"] == pathToUtf8(*first));

    REQUIRE(covers.importBanner("steam:620", dir.path() / "hero2.png"));
    const auto second = covers.banner("steam:620");
    REQUIRE(second.has_value());
    CHECK(*second != *first);
    CHECK_FALSE(std::filesystem::exists(*first)); // the old banner file is gone

    CHECK_FALSE(covers.importBanner("steam:620", dir.path() / "broken.png")); // unreadable: kept
    CHECK(covers.banner("steam:620") == second);
}

TEST_CASE("Covers: the downloaded cover and the chosen one are kept apart") {
    TempDir dir;
    test::MemoryStorage storage;
    FakeCoverImages images;
    CoverService covers(storage, images, dir.path() / "covers");

    REQUIRE(covers.importOnlineCover("steam:620", dir.path() / "grid.png"));
    const auto online = covers.cover("steam:620");
    REQUIRE(online.has_value());
    CHECK(covers.hasOnlineCover("steam:620"));
    CHECK_FALSE(covers.hasChosenCover("steam:620")); // nothing to undo: no "Original cover"

    REQUIRE(covers.importCover("steam:620", dir.path() / "mine.png"));
    const auto chosen = covers.cover("steam:620");
    REQUIRE(chosen.has_value());
    CHECK(*chosen != *online); // the player's choice is shown
    CHECK(covers.hasChosenCover("steam:620"));
    CHECK(std::filesystem::exists(*online)); // the downloaded one is still there

    // A new download never replaces the player's choice on screen.
    REQUIRE(covers.importOnlineCover("steam:620", dir.path() / "grid2.png"));
    CHECK(covers.cover("steam:620") == chosen);

    // "Original cover": the player's file goes, the downloaded cover comes back.
    covers.resetCover("steam:620");
    CHECK_FALSE(covers.hasChosenCover("steam:620"));
    CHECK_FALSE(std::filesystem::exists(*chosen));
    const auto back = covers.cover("steam:620");
    REQUIRE(back.has_value());
    CHECK(back->filename().string().starts_with("steam-620-"));
    CHECK(storage.settings["game.steam:620.cover"].empty());
    CHECK_FALSE(storage.settings["game.steam:620.cover_online"].empty());
}
