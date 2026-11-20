// The UI sounds of assets/sfx are real Vorbis files that miniaudio + stb_vorbis can decode.
// Skipped when the PC (or the CI machine) has no audio device.
#include "hurbex/adapters/SoundPlayer.h"

#include <catch2/catch_test_macros.hpp>

#include <array>

#ifndef HURBEX_SOURCE_DIR
#  error "HURBEX_SOURCE_DIR must be defined by tests/CMakeLists.txt"
#endif

TEST_CASE("Sounds: every UI sound can be decoded") {
    hurbex::SoundPlayer player(std::filesystem::path(HURBEX_SOURCE_DIR) / "assets" / "sfx");
    if (!player.isReady()) {
        SKIP("no audio device on this machine");
    }
    constexpr std::array kSounds = {"ui/click.ogg",     "ui/scroll.ogg",    "ui/select.ogg",  "ui/back.ogg",
                                    "ui/open.ogg",      "ui/close.ogg",     "ui/toggle.ogg",  "ui/error.ogg",
                                    "launch/start.ogg", "launch/sleep.ogg", "launch/wake.ogg", "notify/badge.ogg",
                                    "notify/notification.ogg"};
    for (const char* name : kSounds) {
        INFO(name);
        CHECK(player.load(name));
    }
    CHECK_FALSE(player.load("ui/does-not-exist.ogg"));
}
