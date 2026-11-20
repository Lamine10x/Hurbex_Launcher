// End-to-end check of the covers with the real network (hidden: needs the Internet and the
// configured project in assets/online.json). Run it by hand:
//   build\debug\tests\hurbex_tests.exe "[online]"
#include "MemoryStorage.h"
#include "TempDir.h"
#include "hurbex/adapters/WicImageDecoder.h"
#include "hurbex/adapters/WinHttpNetwork.h"
#include "hurbex/library/CoverService.h"
#include "hurbex/metadata/MetadataService.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <future>

using namespace hurbex;

TEST_CASE("Online: a real cover from SteamGridDB becomes a 400 x 560 cover", "[.][online]") {
    const auto config = readOnlineConfig(std::filesystem::path(HURBEX_SOURCE_DIR) / "assets" / "online.json");
    REQUIRE_FALSE(config.metadataEndpoint.empty());

    test::TempDir dir;
    test::MemoryStorage storage;
    WicCoverImages images;
    CoverService covers(storage, images, dir.path() / "covers");
    WinHttpNetwork network;
    MetadataService metadata(network, storage,
                             MetadataLinks{config.metadataEndpoint, config.anonKey,
                                           [&](const GameId& id) { return covers.cover(id).has_value(); },
                                           [&](const GameId& id, const std::filesystem::path& p) {
                                               return covers.importCover(id, p);
                                           }},
                             dir.path() / "downloads");
    Game game;
    game.id = "steam:620";
    game.platform = PlatformId::Steam;
    game.platformGameId = "620";
    game.name = "Portal 2";

    std::promise<bool> added;
    metadata.fetchCover(game, [&](bool ok) { added.set_value(ok); });
    auto result = added.get_future();
    REQUIRE(result.wait_for(std::chrono::seconds(60)) == std::future_status::ready);
    CHECK(result.get());
    const auto file = covers.cover("steam:620");
    REQUIRE(file.has_value());
    CHECK(std::filesystem::file_size(*file) == 18 + 400 * 560 * 4);
}
