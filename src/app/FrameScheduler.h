#pragma once
// Render on demand: Hurbex draws a frame ONLY when something may have changed on screen.
//
// Budget (AGENTS.md): window open and idle = 0 % CPU and no frame drawn.
// The RmlUi backend already sleeps while there is no Windows message, but it wakes up
// every 10 s (its own timer) and it used to draw a frame each time it woke up.
//
// A frame is needed when:
//   1. a Windows message arrived for Hurbex (mouse, keyboard, window shown/resized, a
//      result posted by another thread through UiDispatcher);
//   2. or an animation / transition is running (RmlUi asks to be updated again soon);
//   3. or the window changed size or display scale (maximised, snapped, restored, moved to
//      another screen): Windows SENDS WM_SIZE / WM_DPICHANGED, the hook never sees them, so
//      the size of the RmlUi context is compared with the one of the last frame drawn;
//   4. or it is the very first frame.
// The 10 s wake-up timer of the backend is NOT a reason to draw.
//
// To see the messages, a WH_GETMESSAGE hook is installed on OUR thread only
// (never on another program): Windows calls it each time our loop takes a message.

#include <cstdint>

namespace Rml {
class Context;
}

namespace hurbex {

class FrameScheduler {
public:
    FrameScheduler();
    ~FrameScheduler();
    FrameScheduler(const FrameScheduler&) = delete;
    FrameScheduler& operator=(const FrameScheduler&) = delete;

    // After Backend::ProcessEvents(): should this turn of the loop draw a frame?
    // `uiWork` = UiDispatcher ran some work (a scan finished, a game ended…).
    [[nodiscard]] bool needsFrame(bool uiWork, const Rml::Context& context);

    // After drawing: remembers whether RmlUi still has something moving.
    void frameDrawn(const Rml::Context& context);
    // Same, when the window is minimised and nothing was drawn.
    void frameSkipped(const Rml::Context& context);

    [[nodiscard]] std::uint64_t framesDrawn() const { return frames_; }
    // The Hurbex window (HWND), found when the scheduler is created.
    [[nodiscard]] void* window() const;
    // True while an animation runs (the next frame is expected one screen refresh later).
    [[nodiscard]] bool animating() const { return pending_ && frames_ > 0; }

private:
    void* hook_ = nullptr; // HHOOK, kept as void* so this header does not include <windows.h>
    bool pending_ = true;  // first frame, or an animation still running
    std::uint64_t frames_ = 0;
    int drawnWidth_ = 0, drawnHeight_ = 0; // size of the context when the last frame was drawn
    float drawnRatio_ = 0;                 // and its dp ratio (display scale)
};

} // namespace hurbex
