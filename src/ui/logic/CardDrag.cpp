#include "hurbex/ui/CardDrag.h"

#include <algorithm>
#include <format>

namespace hurbex {

CarouselSlot carouselSlot(int pos) {
    // pos 0: in front; then each side, further and turned toward the centre.
    constexpr float kX[] = {0.0F, 240.0F, 340.0F, 440.0F, 540.0F};
    constexpr float kZ[] = {120.0F, -100.0F, -160.0F, -220.0F, -280.0F};
    const int place = std::min(pos < 0 ? -pos : pos, 4);
    const float side = pos < 0 ? -1.0F : 1.0F;
    return CarouselSlot{side * kX[place], kZ[place], place == 0 ? 0.0F : -side * 55.0F};
}

float dragLean(float dx) { return std::clamp(dx / 40.0F, -5.0F, 5.0F); }

HeldCard heldCard(int startPos, float dx, float dy) {
    // On screen, a point at depth z moves P / (P - z) times its offset (P: perspective).
    const CarouselSlot slot = carouselSlot(startPos);
    const float from = kCarouselPerspective / (kCarouselPerspective - slot.z);
    const float held = kCarouselPerspective / (kCarouselPerspective - kHeldZ);
    return HeldCard{(slot.x * from + dx) / held, dy / held, dragLean(dx)};
}

std::string carouselTransform(float x, float y, float z, float rotateY, float rotateZ, float scale) {
    // std::format: always a dot for decimals (RCSS), whatever the language of Windows.
    return std::format("translateX({:.1f}dp) translateY({:.1f}dp) translateZ({:.1f}dp) rotateY({:.1f}deg) "
                       "rotateZ({:.1f}deg) scale({:.3f})",
                       x, y, z, rotateY, rotateZ, scale);
}

std::string slotTransform(int pos) {
    const CarouselSlot slot = carouselSlot(pos);
    return carouselTransform(slot.x, 0.0F, slot.z, slot.rotateY, 0.0F, 1.0F);
}

std::string heldTransform(const HeldCard& card) {
    return carouselTransform(card.x, card.y, kHeldZ, 0.0F, card.lean, kHeldScale);
}

float carouselScale(float stageWidth, float stageHeight) {
    if (stageWidth <= 0 || stageHeight <= 0) {
        return 1.0F;
    }
    return std::min({stageWidth / kCarouselWidth, stageHeight / kCarouselHeight, kMaxCarouselScale});
}

std::string tileTransform(float x, float y, float rotate, float scale) {
    return std::format("translateX({:.1f}dp) translateY({:.1f}dp) rotate({:.1f}deg) scale({:.3f})", x, y, rotate, scale);
}

} // namespace hurbex
