#pragma once
// The single "animations" setting of Hurbex (specification: one setting, no per-effect switches).
//   Full    : every effect (3D tilt of the carousel, 600 ms colour fade, transitions).
//   Reduced : shorter transitions, the ambient colour changes faster.
//   None    : no tilt and no transition; everything changes at once.
// Stored in the local database under the key "ui.animations" ("full", "reduced", "none").

#include <string>
#include <string_view>

namespace hurbex {

enum class AnimationLevel { Full, Reduced, None };

inline constexpr std::string_view kAnimationSettingKey = "ui.animations";

// Unknown or empty text gives Full (the default of a new installation).
[[nodiscard]] AnimationLevel parseAnimationLevel(std::string_view text);
[[nodiscard]] std::string toString(AnimationLevel level);
// Full -> Reduced -> None -> Full (debug shortcut F11, until the Settings screen exists).
[[nodiscard]] AnimationLevel nextAnimationLevel(AnimationLevel level);
// Duration of the ambient colour change for this level, in seconds.
[[nodiscard]] float ambientSeconds(AnimationLevel level);

// Motion tokens of design/captures/Animations.png: Flash 140 ms (hover, press, switches),
// Base 260 ms (appearing, tabs, menus), Wide 600 ms (carousel, panels, ambience),
// Hero 900 ms (game launch, recap, badge unlocked).
enum class MotionSpeed { Flash, Base, Wide, Hero };
// Duration in seconds for this level: Full = the token, Reduced = shorter, None = 0 (no motion).
[[nodiscard]] float motionSeconds(AnimationLevel level, MotionSpeed speed);
// "Cascade": the items of a list enter one by one, 60 ms apart (30 ms when reduced, all at
// once with None). After 10 items the rest enter together, so a long list never waits.
[[nodiscard]] float cascadeDelay(AnimationLevel level, int index);
// Full: things slide and grow while they fade in. Reduced: they only fade in.
[[nodiscard]] bool motionMoves(AnimationLevel level);

} // namespace hurbex
