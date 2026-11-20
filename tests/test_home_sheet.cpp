// Tests of the small rules of the home screen (src/ui/logic/HomeSheet.cpp).
#include "hurbex/ui/HomeSheet.h"

#include <array>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Home counter: two digits, counted from 1, empty list") {
    CHECK(formatCounter(3, 28) == "03 / 28");
    CHECK(formatCounter(120, 150) == "120 / 150");
    CHECK(formatCounter(1, 0) == "00 / 00");
    CHECK(formatCounter(40, 12) == "12 / 12"); // never past the end
}

TEST_CASE("Home sheet: last session steady when the 1 % lows stay near the average") {
    CHECK(steadyFrames(73.0, 60.0));
    CHECK(steadyFrames(73.0, std::nullopt));
    CHECK_FALSE(steadyFrames(73.0, 30.0));
    CHECK(steadyFrames(0.0, 0.0)); // nothing measured: nothing to complain about
}

TEST_CASE("Dice: lands on another game, every one reachable, at least 8 moves") {
    for (unsigned r = 0; r < 200; ++r) {
        const int moves = diceMoves(28, r);
        CHECK(moves >= 8);
        CHECK(moves % 28 != 0); // never back on the same game
    }
    CHECK(diceMoves(28, 26) == 27); // the game just before the current one
    CHECK(diceMoves(28, 0) == 29);  // the next game, after one more lap
    CHECK(diceMoves(2, 7) == 9);    // two games: always the other one
    CHECK(diceMoves(1, 5) == 0);
    CHECK(diceMoves(0, 5) == 0);
}

TEST_CASE("Dice: fast at first, slower on the last moves, about 3 s for 50 games") {
    CHECK(diceMoveTime(0, 49) == 0.0);
    CHECK(diceMoveTime(1, 49) == Catch::Approx(0.035));
    const double lastStep = diceMoveTime(49, 49) - diceMoveTime(48, 49);
    CHECK(lastStep == Catch::Approx(0.035 + 0.384));
    CHECK(lastStep > diceMoveTime(45, 49) - diceMoveTime(44, 49));
    CHECK(diceMoveTime(49, 49) < 3.5);
}

TEST_CASE("Card tilt: leans toward the mouse, 7 degrees at most, spot under the mouse") {
    const auto centre = cardTilt(0.5F, 0.5F, 250);
    CHECK(centre.rotateX == 0.0F);
    CHECK(centre.rotateY == 0.0F);
    const auto corner = cardTilt(1.0F, 0.0F, 250); // top right
    CHECK(corner.rotateX == Catch::Approx(7.0));
    CHECK(corner.rotateY == Catch::Approx(7.0));
    CHECK(corner.spotX == Catch::Approx(100.0));
    CHECK(corner.spotY == Catch::Approx(0.0));
    CHECK(cardTilt(1.0F, 0.5F, 640).rotateY == Catch::Approx(3.5)); // a wide card leans less
    CHECK(cardTilt(3.0F, -2.0F, 250).rotateX == Catch::Approx(7.0)); // outside: kept at the edge
}

TEST_CASE("Konami code: the ten keys in a row, a wrong key starts again") {
    using K = KonamiKey;
    KonamiCode code;
    const std::array keys = {K::Up, K::Up, K::Down, K::Down, K::Left, K::Right, K::Left, K::Right, K::B, K::A};
    for (std::size_t i = 0; i + 1 < keys.size(); ++i) {
        CHECK_FALSE(code.feed(keys[i]));
    }
    CHECK(code.feed(K::A));
    CHECK(code.progress() == 0);

    CHECK_FALSE(code.feed(K::Up));
    CHECK_FALSE(code.feed(K::Left)); // wrong: back to the start
    CHECK(code.progress() == 0);
    // "up up up down down…" still works: the third up keeps two ups.
    for (const K k : {K::Up, K::Up, K::Up}) {
        CHECK_FALSE(code.feed(k));
    }
    CHECK(code.progress() == 2);
    bool done = false;
    for (std::size_t i = 2; i < keys.size(); ++i) {
        done = code.feed(keys[i]);
    }
    CHECK(done);
}

TEST_CASE("Short text: cut at the end of a word, with an ellipsis, accents kept whole") {
    CHECK(shortText("Court.", 40) == "Court.");
    CHECK(shortText("Une aventure dans la vallée des rois oubliés", 25) == "Une aventure dans la\xE2\x80\xA6");
    CHECK(shortText("Été éternel", 3) == "Été\xE2\x80\xA6");
}
