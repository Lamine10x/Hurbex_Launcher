#pragma once
// Where a context menu opens (right-click on a game card): at the mouse, but moved back
// inside the window when it would go past the right or bottom edge. Pure function, tested.

namespace hurbex {

struct MenuBox {
    float x = 0;
    float y = 0;
    float width = 0;
    float height = 0;
};

// `menu` holds the wanted position (the mouse) and the menu size; `window` the window size
// (x and y ignored). Keeps `margin` pixels away from the edges.
[[nodiscard]] MenuBox placeMenu(MenuBox menu, MenuBox window, float margin);

} // namespace hurbex
