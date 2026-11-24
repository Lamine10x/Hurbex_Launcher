#pragma once
// Cards moved with the mouse (design/ecrans/Main.dc.html, "dnd"): while it is held, a card
// follows the mouse, a little bigger and leaning with the move; after the drop every card
// glides to its new place. This file only computes the transforms; HomeView applies them.
//
// RmlUi can only animate between two lists of the same transforms in the same order, so every
// carousel card always uses these six: translateX translateY translateZ rotateY rotateZ scale
// (home.rcss writes the places .cv[pos] the same way), and every grid tile these four:
// translateX translateY rotate scale.
//
// Pure logic, no RmlUi: tested in tests/test_card_drag.cpp.

#include <string>

namespace hurbex {

// A place of the carousel (pos = place from the centre, -4 to 4), in dp. The same numbers as
// .cv[pos] in ui/styles/home.rcss: change both together.
struct CarouselSlot {
    float x = 0;
    float z = 0;
    float rotateY = 0;
};
[[nodiscard]] CarouselSlot carouselSlot(int pos);

// A carousel card held under the mouse: its centre (dp from the carousel's middle), how much it
// leans. It faces the player, lifted toward them (kHeldZ), 5 % bigger.
struct HeldCard {
    float x = 0;
    float y = 0;
    float lean = 0; // degrees, at most 5 either way
};
inline constexpr float kHeldZ = 140.0F;
inline constexpr float kHeldScale = 1.05F;
// Depth of the carousel (perspective of #cards in home.rcss): a card nearer the player looks
// bigger and moves more on screen, so the mouse move is divided accordingly.
inline constexpr float kCarouselPerspective = 1400.0F;

// `startPos`: the card's place when it was picked up; dx, dy: how far the mouse went since, in
// dp of the carousel. The card stays under the mouse.
[[nodiscard]] HeldCard heldCard(int startPos, float dx, float dy);

// How much a held card leans for a horizontal move of `dx` dp (as in the mockup: dx / 40,
// at most 5 degrees).
[[nodiscard]] float dragLean(float dx);

// The transform texts.
[[nodiscard]] std::string carouselTransform(float x, float y, float z, float rotateY, float rotateZ, float scale);
[[nodiscard]] std::string slotTransform(int pos);
[[nodiscard]] std::string heldTransform(const HeldCard& card);
[[nodiscard]] std::string tileTransform(float x, float y, float rotate, float scale);

// Size of the whole carousel for a stage of width x height dp. At 1 the carousel is as in the
// mockup (980 x 560 dp); smaller in a small window (the side cards stay inside the stage),
// bigger on a big screen (up to kMaxCarouselScale), so that the cards fill the space.
inline constexpr float kCarouselWidth = 980.0F;
inline constexpr float kCarouselHeight = 560.0F;
inline constexpr float kMaxCarouselScale = 1.45F;
[[nodiscard]] float carouselScale(float stageWidth, float stageHeight);

} // namespace hurbex
