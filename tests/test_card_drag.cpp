#include "hurbex/ui/CardDrag.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Card drag: the places of the carousel, as in home.rcss") {
    CHECK(carouselSlot(0).x == 0.0F);
    CHECK(carouselSlot(0).z == 120.0F);
    CHECK(carouselSlot(1).x == 240.0F);
    CHECK(carouselSlot(1).rotateY == -55.0F);
    CHECK(carouselSlot(-2).x == -340.0F);
    CHECK(carouselSlot(-2).rotateY == 55.0F);
    CHECK(carouselSlot(9).x == carouselSlot(4).x); // beyond the last place: the last place
    CHECK(slotTransform(-1) == "translateX(-240.0dp) translateY(0.0dp) translateZ(-100.0dp) rotateY(55.0deg) "
                               "rotateZ(0.0deg) scale(1.000)");
}

TEST_CASE("Card drag: the held card follows the mouse and leans at most 5 degrees") {
    const HeldCard still = heldCard(0, 0.0F, 0.0F);
    CHECK(still.x == Catch::Approx(0.0F));
    CHECK(still.lean == 0.0F);
    // Lifted toward the player, the card moves more on screen: the offset is made smaller.
    const HeldCard moved = heldCard(0, 126.0F, 63.0F);
    CHECK(moved.x == Catch::Approx(113.4F));
    CHECK(moved.y == Catch::Approx(56.7F));
    CHECK(dragLean(80.0F) == 2.0F);
    CHECK(dragLean(900.0F) == 5.0F);
    CHECK(dragLean(-900.0F) == -5.0F);
    // A side card picked up stays where it was on screen.
    CHECK(heldCard(1, 0.0F, 0.0F).x == Catch::Approx(240.0F * (1400.0F / 1500.0F) / (1400.0F / 1260.0F)));
    CHECK(heldTransform(still) == "translateX(0.0dp) translateY(0.0dp) translateZ(140.0dp) rotateY(0.0deg) "
                                  "rotateZ(0.0deg) scale(1.050)");
    CHECK(tileTransform(10.0F, -4.0F, 2.0F, 1.05F) == "translateX(10.0dp) translateY(-4.0dp) rotate(2.0deg) scale(1.050)");
}

TEST_CASE("Card drag: the carousel grows on a big screen and shrinks in a small window") {
    CHECK(carouselScale(980.0F, 560.0F) == 1.0F);       // the mockup's stage
    CHECK(carouselScale(860.0F, 620.0F) < 1.0F);        // 1280 x 800 window: narrower stage
    CHECK(carouselScale(1520.0F, 860.0F) == kMaxCarouselScale); // maximised on 1920 x 1080
    CHECK(carouselScale(2000.0F, 600.0F) == 600.0F / 560.0F);   // wide but low: the height decides
}
