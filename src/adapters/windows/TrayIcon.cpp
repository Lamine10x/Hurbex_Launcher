#include "hurbex/adapters/TrayIcon.h"

#include <windows.h>
#include <shellapi.h>

namespace hurbex {
namespace {
constexpr UINT kTrayMessage = WM_APP + 1;
constexpr UINT kTrayId = 1;
} // namespace

TrayIcon::TrayIcon(void* windowHandle) : hwnd_(windowHandle) {}

TrayIcon::~TrayIcon() { hide(); }

void TrayIcon::show() {
    if (visible_ || hwnd_ == nullptr) {
        return;
    }
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = static_cast<HWND>(hwnd_);
    data.uID = kTrayId;
    data.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    data.uCallbackMessage = kTrayMessage;
    data.hIcon = LoadIconW(nullptr, IDI_APPLICATION); // TODO (semaine 6) : icône Hurbex (assets/icons)
    lstrcpynW(data.szTip, L"Hurbex", ARRAYSIZE(data.szTip));
    visible_ = Shell_NotifyIconW(NIM_ADD, &data) != FALSE;
    // TODO (semaine 6) : traiter kTrayMessage dans la boucle de la fenêtre (clic / clic droit).
}

void TrayIcon::hide() {
    if (!visible_) {
        return;
    }
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = static_cast<HWND>(hwnd_);
    data.uID = kTrayId;
    Shell_NotifyIconW(NIM_DELETE, &data);
    visible_ = false;
}

} // namespace hurbex
