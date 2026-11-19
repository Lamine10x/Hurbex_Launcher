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
