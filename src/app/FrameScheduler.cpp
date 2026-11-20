#include "FrameScheduler.h"

#include <RmlUi/Core/Context.h>
#include <windows.h>

namespace hurbex {
namespace {

// Only the UI thread touches these (the hook runs on the thread that reads the message).
bool g_messageSeen = false; // a message that may change the screen was taken from the queue
HWND g_window = nullptr;    // the Hurbex window
LPARAM g_lastMouse = -1;    // last mouse position seen (WM_MOUSEMOVE)

// Does this message possibly change what Hurbex shows?
bool changesScreen(const MSG& msg) {
    if (msg.hwnd == nullptr) {
        // Thread messages: the backend's wake-up timer is not a reason to draw.
        // (UiDispatcher's WM_NULL is counted separately through its `uiWork` result.)
        return false;
    }
    if (g_window != nullptr && GetAncestor(msg.hwnd, GA_ROOT) != g_window) {
        return false; // hidden helper windows of the thread (input method, COM…)
    }
    switch (msg.message) {
    case WM_TIMER: return false;
    case WM_MOUSEMOVE:
        // Windows repeats WM_MOUSEMOVE at the same place when other windows change:
        // only a real move of the mouse counts.
        if (msg.lParam == g_lastMouse) {
            return false;
        }
        g_lastMouse = msg.lParam;
        return true;
    case WM_NCMOUSEMOVE:
    case WM_NCMOUSEHOVER:
    case WM_NCMOUSELEAVE:
        return false; // mouse over the title bar: nothing of ours changes
    default: return true;
    }
}

LRESULT CALLBACK onGetMessage(int code, WPARAM removed, LPARAM lParam) {
    if (code >= 0 && removed == PM_REMOVE && changesScreen(*reinterpret_cast<const MSG*>(lParam))) {
        g_messageSeen = true;
    }
    return CallNextHookEx(nullptr, code, removed, lParam);
}

// The Hurbex window: the visible top-level window created by this thread (Backend::Initialize).
BOOL CALLBACK findWindow(HWND hwnd, LPARAM found) {
    if (IsWindowVisible(hwnd) != FALSE) {
        *reinterpret_cast<HWND*>(found) = hwnd;
        return FALSE; // stop
    }
    return TRUE;
}

// RmlUi returns "infinity" when nothing is scheduled; anything shorter than this
// means an animation, a transition or a blinking caret is waiting for its next step.
constexpr double kNothingScheduled = 3600.0;

} // namespace

FrameScheduler::FrameScheduler()
    : hook_(SetWindowsHookExW(WH_GETMESSAGE, &onGetMessage, nullptr, GetCurrentThreadId())) {
    HWND found = nullptr;
    EnumThreadWindows(GetCurrentThreadId(), &findWindow, reinterpret_cast<LPARAM>(&found));
    g_window = found;
}

FrameScheduler::~FrameScheduler() {
    if (hook_ != nullptr) {
        UnhookWindowsHookEx(static_cast<HHOOK>(hook_));
    }
    g_window = nullptr;
}

void* FrameScheduler::window() const { return g_window; }

bool FrameScheduler::needsFrame(bool uiWork, const Rml::Context& context) {
    const bool message = g_messageSeen;
    g_messageSeen = false;
    const auto size = context.GetDimensions();
    const bool resized = size.x != drawnWidth_ || size.y != drawnHeight_ ||
                         context.GetDensityIndependentPixelRatio() != drawnRatio_;
    // Without the hook (should not happen), draw every turn like before: never a frozen screen.
    return hook_ == nullptr || pending_ || message || uiWork || resized;
}

void FrameScheduler::frameSkipped(const Rml::Context& context) {
    pending_ = context.GetNextUpdateDelay() < kNothingScheduled;
}

void FrameScheduler::frameDrawn(const Rml::Context& context) {
    ++frames_;
    drawnWidth_ = context.GetDimensions().x;
    drawnHeight_ = context.GetDimensions().y;
    drawnRatio_ = context.GetDensityIndependentPixelRatio();
    pending_ = context.GetNextUpdateDelay() < kNothingScheduled;
}

} // namespace hurbex
