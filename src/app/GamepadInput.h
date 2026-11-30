#pragma once

#include "hurbex/core/GamepadBinding.h"
#include "hurbex/core/ports/ISystem.h"
#include "hurbex/ui/GamepadNavigation.h"

#include <chrono>
#include <functional>
#include <optional>
#include <string_view>
#include <vector>

namespace hurbex::app {

class GamepadInput final {
public:
    using Notice = std::function<void(std::string_view)>;

    GamepadInput(ISystem& system, Notice notice,
                 std::vector<hurbex::core::GamepadBinding> bindings = hurbex::core::defaultGamepadBindings());

    [[nodiscard]] GamepadButtons poll();

    void setBindings(std::vector<hurbex::core::GamepadBinding> bindings);

private:
    void checkPlayStationController();

    ISystem& system_;
    Notice notice_;
    std::vector<hurbex::core::GamepadBinding> bindings_;
    std::chrono::steady_clock::time_point nextDeviceScan_{};
    bool ds4LaunchAttempted_ = false;
    bool deviceScanFailureReported_ = false;
    bool xinputDeviceReported_ = false;
};

} // namespace hurbex::app
