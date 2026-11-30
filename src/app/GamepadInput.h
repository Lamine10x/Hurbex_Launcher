#pragma once

#include "hurbex/core/ports/ISystem.h"
#include "hurbex/ui/GamepadNavigation.h"

#include <chrono>
#include <functional>
#include <optional>
#include <string_view>

namespace hurbex::app {

class GamepadInput final {
public:
    using Notice = std::function<void(std::string_view)>;

    GamepadInput(ISystem& system, Notice notice);

    [[nodiscard]] GamepadButtons poll();

private:
    void checkPlayStationController();

    ISystem& system_;
    Notice notice_;
    std::chrono::steady_clock::time_point nextDeviceScan_{};
    bool ds4LaunchAttempted_ = false;
    bool deviceScanFailureReported_ = false;
};

} // namespace hurbex::app
