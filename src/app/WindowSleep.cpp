#include "WindowSleep.h"

#include <RmlUi/Core/Core.h>
#include <windows.h>
// psapi.h after windows.h; K32EmptyWorkingSet is in kernel32 (no extra library).
#include <psapi.h>

namespace hurbex {

void WindowSleep::sleep() {
    if (window_ == nullptr) {
        return;
    }
    ShowWindow(static_cast<HWND>(window_), SW_MINIMIZE);
    Rml::ReleaseTextures();      // card art, shadows… made again when the window is shown
    Rml::ReleaseFontResources(); // glyph textures
    // Moves the pages Hurbex does not use to the standby list: the game gets the RAM.
    K32EmptyWorkingSet(GetCurrentProcess());
}

void WindowSleep::wake() {
    if (window_ == nullptr) {
        return;
    }
    const auto hwnd = static_cast<HWND>(window_);
    ShowWindow(hwnd, SW_RESTORE);
    SetForegroundWindow(hwnd);
}

bool WindowSleep::minimised() const { return window_ != nullptr && IsIconic(static_cast<HWND>(window_)) != FALSE; }

} // namespace hurbex
