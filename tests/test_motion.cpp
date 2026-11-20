// Tests of the motion tokens (src/ui/logic/AnimationLevel.cpp, design/captures/Animations.png).
#include "hurbex/ui/AnimationLevel.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Motion: the four durations of the design, shorter when reduced, zero with none") {
    CHECK(motionSeconds(AnimationLevel::Full, MotionSpeed::Flash) == 0.14F);
    CHECK(motionSeconds(AnimationLevel::Full, MotionSpeed::Base) == 0.26F);
    CHECK(motionSeconds(AnimationLevel::Full, MotionSpeed::Wide) == 0.6F);
    CHECK(motionSeconds(AnimationLevel::Full, MotionSpeed::Hero) == 0.9F);
    for (const auto speed : {MotionSpeed::Flash, MotionSpeed::Base, MotionSpeed::Wide, MotionSpeed::Hero}) {
        CHECK(motionSeconds(AnimationLevel::Reduced, speed) < motionSeconds(AnimationLevel::Full, speed));
        CHECK(motionSeconds(AnimationLevel::None, speed) == 0.0F);
    }
}

TEST_CASE("Motion: a cascade waits 60 ms per item, never more than 10 steps") {
    CHECK(cascadeDelay(AnimationLevel::Full, 0) == 0.0F);
    CHECK(cascadeDelay(AnimationLevel::Full, 3) == 0.06F * 3);
    CHECK(cascadeDelay(AnimationLevel::Full, 40) == cascadeDelay(AnimationLevel::Full, 10));
    CHECK(cascadeDelay(AnimationLevel::Reduced, 3) == 0.03F * 3);
    CHECK(cascadeDelay(AnimationLevel::None, 7) == 0.0F);
    CHECK(cascadeDelay(AnimationLevel::Full, -2) == 0.0F);
}

TEST_CASE("Motion: only the full level slides and scales") {
    CHECK(motionMoves(AnimationLevel::Full));
    CHECK_FALSE(motionMoves(AnimationLevel::Reduced));
    CHECK_FALSE(motionMoves(AnimationLevel::None));
}
