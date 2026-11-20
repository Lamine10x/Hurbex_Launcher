#include "hurbex/ui/MenuPlacement.h"

#include <algorithm>

namespace hurbex {

MenuBox placeMenu(MenuBox menu, MenuBox window, float margin) {
    // Past the right edge: open to the left of the mouse; past the bottom: open above it.
    if (menu.x + menu.width + margin > window.width) {
        menu.x -= menu.width;
    }
    if (menu.y + menu.height + margin > window.height) {
        menu.y -= menu.height;
    }
    // A window smaller than the menu: stick to the top-left margin.
    menu.x = std::max(margin, std::min(menu.x, window.width - menu.width - margin));
    menu.y = std::max(margin, std::min(menu.y, window.height - menu.height - margin));
    return menu;
}

} // namespace hurbex
