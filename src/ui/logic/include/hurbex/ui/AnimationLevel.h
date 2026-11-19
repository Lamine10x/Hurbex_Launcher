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

} // namespace hurbex
