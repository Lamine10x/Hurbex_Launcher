#include "GamepadInput.h"

#include "hurbex/ui/logic/GamepadFocus.h"

#include <Windows.h>
#include <Xinput.h>

#include <cstdlib>
#include <filesystem>
#include <memory>
#include <system_error>
#include <utility>
#include <vector>

namespace hurbex::app {
namespace {

using Clock = std::chrono::steady_clock;
constexpr auto kDeviceScanInterval = std::chrono::seconds(1);

std::optional<std::filesystem::path> environmentPath(const wchar_t* name) {
    wchar_t* value = nullptr;
    std::size_t length = 0;
    const errno_t result = _wdupenv_s(&value, &length, name);
    std::unique_ptr<wchar_t, decltype(&std::free)> ownedValue(value, &std::free);
    if (result != 0 || ownedValue == nullptr || *ownedValue == L'\0') {
        return std::nullopt;
    }
    return std::filesystem::path(ownedValue.get());
}

std::optional<bool> hasSonyGamepad() {
    constexpr UINT error = static_cast<UINT>(-1);
    UINT deviceCount = 0;
    if (GetRawInputDeviceList(nullptr, &deviceCount, static_cast<UINT>(sizeof(RAWINPUTDEVICELIST))) == error) {
        return std::nullopt;
    }
    if (deviceCount == 0) {
        return false;
    }

    std::vector<RAWINPUTDEVICELIST> devices(deviceCount);
    const UINT actualCount =
        GetRawInputDeviceList(devices.data(), &deviceCount, static_cast<UINT>(sizeof(RAWINPUTDEVICELIST)));
    if (actualCount == error) {
        return std::nullopt;
    }

    for (UINT i = 0; i < actualCount; ++i) {
        if (devices[i].dwType != RIM_TYPEHID) {
            continue;
        }
        RID_DEVICE_INFO info{};
        info.cbSize = sizeof(info);
        UINT size = static_cast<UINT>(sizeof(info));
        if (GetRawInputDeviceInfoW(devices[i].hDevice, RIDI_DEVICEINFO, &info, &size) == error ||
            info.dwType != RIM_TYPEHID) {
            continue;
        }
        if (hurbex::isSonyGamepad(static_cast<std::uint16_t>(info.hid.dwVendorId), info.hid.usUsagePage,
                                  info.hid.usUsage)) {
            return true;
        }
    }
    return false;
}

std::optional<std::filesystem::path> findDs4Windows() {
    std::vector<std::filesystem::path> candidates;
    if (const auto localAppData = environmentPath(L"LOCALAPPDATA"); localAppData.has_value()) {
        candidates.emplace_back(*localAppData / L"DS4Windows" / L"DS4Windows.exe");
    }
    if (const auto programFiles = environmentPath(L"ProgramFiles"); programFiles.has_value()) {
        candidates.emplace_back(*programFiles / L"DS4Windows" / L"DS4Windows.exe");
    }
    if (const auto programFilesX86 = environmentPath(L"ProgramFiles(x86)"); programFilesX86.has_value()) {
        candidates.emplace_back(*programFilesX86 / L"DS4Windows" / L"DS4Windows.exe");
    }

    std::error_code error;
    for (const auto& candidate : candidates) {
        if (std::filesystem::is_regular_file(candidate, error)) {
            return candidate;
        }
        error.clear();
    }
    return std::nullopt;
}

} // namespace

GamepadInput::GamepadInput(ISystem& system, Notice notice,
                           std::vector<hurbex::core::GamepadBinding> bindings)
    : system_(system), notice_(std::move(notice)), bindings_(std::move(bindings)) {}

GamepadButtons GamepadInput::poll() {
    checkPlayStationController();

    GamepadButtons result{};

    for (DWORD userIndex = 0; userIndex < XUSER_MAX_COUNT; ++userIndex) {
        XINPUT_STATE state{};
        if (XInputGetState(userIndex, &state) != ERROR_SUCCESS) {
            continue;
        }

        const WORD buttons = state.Gamepad.wButtons;

        const auto xinputButtonMask = [](std::uint16_t index) -> std::optional<WORD> {
            switch (index) {
                case 0: return XINPUT_GAMEPAD_A;
                case 1: return XINPUT_GAMEPAD_B;
                case 2: return XINPUT_GAMEPAD_X;
                case 3: return XINPUT_GAMEPAD_Y;
                case 4: return XINPUT_GAMEPAD_LEFT_SHOULDER;
                case 5: return XINPUT_GAMEPAD_RIGHT_SHOULDER;
                case 6: return XINPUT_GAMEPAD_BACK;
                case 7: return XINPUT_GAMEPAD_START;
                case 9: return XINPUT_GAMEPAD_LEFT_THUMB;
                case 10: return XINPUT_GAMEPAD_RIGHT_THUMB;
                default: return std::nullopt;
            }
        };

        const auto xinputDpadMask = [](std::uint16_t index) -> std::optional<WORD> {
            switch (index) {
                case 0: return XINPUT_GAMEPAD_DPAD_UP;
                case 1: return XINPUT_GAMEPAD_DPAD_DOWN;
                case 2: return XINPUT_GAMEPAD_DPAD_LEFT;
                case 3: return XINPUT_GAMEPAD_DPAD_RIGHT;
                default: return std::nullopt;
            }
        };

        const auto axisValue = [&](std::uint16_t index) -> int {
            switch (index) {
                case 0: return state.Gamepad.sThumbLX;
                case 1: return state.Gamepad.sThumbLY;
                case 2: return state.Gamepad.sThumbRX;
                case 3: return state.Gamepad.sThumbRY;
                case 4: return static_cast<int>(state.Gamepad.bLeftTrigger);
                case 5: return static_cast<int>(state.Gamepad.bRightTrigger);
                default: return 0;
            }
        };

        for (const auto& binding : bindings_) {
            bool pressed = false;
            switch (binding.code.type) {
                case hurbex::core::GamepadInputCode::Type::Button: {
                    const auto mask = xinputButtonMask(binding.code.index);
                    pressed = mask.has_value() && (buttons & *mask) != 0;
                    break;
                }
                case hurbex::core::GamepadInputCode::Type::Dpad: {
                    const auto mask = xinputDpadMask(binding.code.index);
                    pressed = mask.has_value() && (buttons & *mask) != 0;
                    break;
                }
                case hurbex::core::GamepadInputCode::Type::Axis: {
                    const int value = axisValue(binding.code.index) * binding.code.direction;
                    pressed = value > static_cast<int>(binding.code.threshold);
                    break;
                }
                case hurbex::core::GamepadInputCode::Type::Touchpad:
                    // XInput ne lit pas le pavé tactile nativement ; le pavé DS4/DualSense
                    // est exposé par DS4Windows (étape ultérieure : lecture RawInput dédiée).
                    pressed = false;
                    break;
            }
            if (!pressed) {
                continue;
            }

            switch (binding.action) {
                case hurbex::core::GamepadAction::Up: result.up = true; break;
                case hurbex::core::GamepadAction::Down: result.down = true; break;
                case hurbex::core::GamepadAction::Left: result.left = true; break;
                case hurbex::core::GamepadAction::Right: result.right = true; break;
                case hurbex::core::GamepadAction::Confirm: result.confirm = true; break;
                case hurbex::core::GamepadAction::Back: result.back = true; break;
                case hurbex::core::GamepadAction::Menu: result.menu = true; break;
                case hurbex::core::GamepadAction::Share: result.share = true; break;
                case hurbex::core::GamepadAction::Options: result.options = true; break;
                default: break;
            }
        }

        if (result.up || result.down || result.left || result.right || result.confirm ||
            result.back || result.menu || result.share || result.options) {
            if (!xinputDeviceReported_ && notice_) {
                notice_("controller.xinput_detected");
                xinputDeviceReported_ = true;
            }
            return result;
        }
    }
    return {};
}

void GamepadInput::setBindings(std::vector<hurbex::core::GamepadBinding> bindings) {
    bindings_ = std::move(bindings);
}

void GamepadInput::checkPlayStationController() {
    const auto now = Clock::now();
    if (now < nextDeviceScan_) {
        return;
    }
    nextDeviceScan_ = now + kDeviceScanInterval;

    const std::optional<bool> detected = hasSonyGamepad();
    if (!detected.has_value()) {
        if (!deviceScanFailureReported_ && notice_) {
            notice_("controller.device_detection_failed");
        }
        deviceScanFailureReported_ = true;
        return;
    }
    deviceScanFailureReported_ = false;
    if (!*detected) {
        ds4LaunchAttempted_ = false;
        return;
    }
    if (system_.isProcessRunning("DS4Windows.exe")) {
        ds4LaunchAttempted_ = true;
        return;
    }
    if (ds4LaunchAttempted_) {
        return;
    }

    ds4LaunchAttempted_ = true;
    const auto executable = findDs4Windows();
    if (!executable.has_value()) {
        if (notice_) {
            notice_("controller.ds4windows_missing");
        }
        return;
    }

    if (!system_.startProcess(*executable, "", executable->parent_path(), false).has_value() && notice_) {
        notice_("controller.ds4windows_launch_failed");
    }
}

} // namespace hurbex::app
