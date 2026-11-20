#include "hurbex/ui/AnimationLevel.h"

namespace hurbex {

AnimationLevel parseAnimationLevel(std::string_view text) {
    if (text == "reduced") {
        return AnimationLevel::Reduced;
    }
    if (text == "none") {
        return AnimationLevel::None;
    }
    return AnimationLevel::Full;
}

std::string toString(AnimationLevel level) {
    switch (level) {
    case AnimationLevel::Full: return "full";
    case AnimationLevel::Reduced: return "reduced";
    case AnimationLevel::None: return "none";
    }
    return "full";
}

AnimationLevel nextAnimationLevel(AnimationLevel level) {
    switch (level) {
    case AnimationLevel::Full: return AnimationLevel::Reduced;
    case AnimationLevel::Reduced: return AnimationLevel::None;
    case AnimationLevel::None: return AnimationLevel::Full;
    }
    return AnimationLevel::Full;
}

float ambientSeconds(AnimationLevel level) {
    switch (level) {
    case AnimationLevel::Full: return 0.6F;    // the "slow" duration of base.rcss
    case AnimationLevel::Reduced: return 0.26F; // the "normal" duration
    case AnimationLevel::None: return 0.0F;
    }
    return 0.6F;
}

} // namespace hurbex

namespace hurbex {

float motionSeconds(AnimationLevel level, MotionSpeed speed) {
    constexpr float kFull[] = {0.14F, 0.26F, 0.6F, 0.9F};
    constexpr float kReduced[] = {0.1F, 0.14F, 0.26F, 0.4F};
    const auto i = static_cast<int>(speed);
    switch (level) {
    case AnimationLevel::Full: return kFull[i];
    case AnimationLevel::Reduced: return kReduced[i];
    case AnimationLevel::None: return 0.0F;
    }
    return 0.0F;
}

float cascadeDelay(AnimationLevel level, int index) {
    constexpr int kLastStaggered = 10;
    const int step = index < 0 ? 0 : (index > kLastStaggered ? kLastStaggered : index);
    switch (level) {
    case AnimationLevel::Full: return 0.06F * static_cast<float>(step);
    case AnimationLevel::Reduced: return 0.03F * static_cast<float>(step);
    case AnimationLevel::None: return 0.0F;
    }
    return 0.0F;
}

bool motionMoves(AnimationLevel level) { return level == AnimationLevel::Full; }

} // namespace hurbex
