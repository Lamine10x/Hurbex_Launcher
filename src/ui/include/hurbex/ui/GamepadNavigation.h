#pragma once

#include "hurbex/ui/logic/GamepadFocus.h"

#include <chrono>
#include <functional>
#include <optional>

namespace Rml {
class Context;
class ElementDocument;
}

namespace hurbex {

struct GamepadButtons {
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
    bool confirm = false;
    bool back = false;
    bool menu = false;
    bool share = false;
    bool options = false;
};

class GamepadNavigation final {
public:
    [[nodiscard]] bool update(Rml::Context& context, const GamepadButtons& buttons,
                              std::chrono::steady_clock::time_point now, Rml::ElementDocument* header,
                              Rml::ElementDocument* currentScreen, const std::function<void()>& back);

private:
    void moveFocus(Rml::Context& context, FocusDirection direction, Rml::ElementDocument* header,
                   Rml::ElementDocument* currentScreen);
    void activate(Rml::Context& context, Rml::ElementDocument* header, Rml::ElementDocument* currentScreen);
    [[nodiscard]] std::optional<FocusDirection> direction(const GamepadButtons& buttons) const;

    Rml::ElementDocument* lastContentDocument_ = nullptr;
    std::optional<FocusDirection> heldDirection_;
    std::chrono::steady_clock::time_point nextRepeat_{};
    bool previousConfirm_ = false;
    bool previousBack_ = false;
};

} // namespace hurbex
