#pragma once
// What the view-models may ask about screens: "show the statistics", "open this game's page".
// Implemented by ScreenHost (the View, which shows and hides the RML documents).
// A view-model never touches another screen's document: it asks the navigator.

#include "hurbex/core/Types.h"
#include "hurbex/ui/Screen.h"

#include <functional>

namespace hurbex {

class INavigator {
public:
    virtual ~INavigator() = default;

    virtual void show(Screen screen) = 0;
    [[nodiscard]] virtual Screen current() const = 0;
    // Game page of this game.
    virtual void openGame(const GameId& id) = 0;
    // Called each time the visible screen changes (the header highlights it).
    virtual void onScreenChanged(std::function<void(Screen)> listener) = 0;
};

} // namespace hurbex
