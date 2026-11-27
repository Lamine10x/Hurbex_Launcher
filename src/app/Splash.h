#pragma once
// The start-up screen: the Hurbex logo on black, shown as soon as the window opens, while the
// fonts, the screens and the library load (about a second). Without it, the window stayed white
// for that time, as if Hurbex had frozen.
//
//   1. show():   loads ui/screens/splash.rml and draws a few frames so the logo fades in
//                (blocking, 0.3 s at most: nothing else is ready yet anyway);
//   2. the rest of WinMain loads everything; the last frame (the logo) stays on screen;
//   3. finish(): Hurbex is ready, the logo document fades out above the first screen;
//   4. afterUpdate(), every frame: closes the document once the fade-out is over.
//
// The "animations" setting is followed: Reduced = shorter fades, None = no fade at all.

#include "hurbex/ui/AnimationLevel.h"

#include <chrono>
#include <string>

namespace Rml {
class Context;
class ElementDocument;
} // namespace Rml

namespace hurbex {

class Splash {
public:
    void show(Rml::Context& context, const std::string& file, AnimationLevel level);
    void finish();
    void afterUpdate();

private:
    using Clock = std::chrono::steady_clock;
    Rml::ElementDocument* doc_ = nullptr;
    AnimationLevel level_ = AnimationLevel::Full;
    bool fading_ = false;
    Clock::time_point fadeStart_;
};

} // namespace hurbex
