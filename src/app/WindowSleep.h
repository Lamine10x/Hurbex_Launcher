#pragma once
// The Windows side of "sleep during a game" (policy: hurbex/ui/GameSleep.h).
// sleep(): minimise the window, free the RmlUi textures and font glyphs (they are made
//          again on the next frame) and give the unused memory back to Windows.
// wake():  restore the window and bring it to the front.

namespace hurbex {

class WindowSleep {
public:
    explicit WindowSleep(void* window) : window_(window) {} // HWND
    void sleep();
    void wake();
    [[nodiscard]] bool minimised() const;

private:
    void* window_;
};

} // namespace hurbex
