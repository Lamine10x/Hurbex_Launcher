#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace hurbex {

enum class FocusDirection { Up, Down, Left, Right };

struct FocusRect {
    float left = 0.0f;
    float top = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
};

[[nodiscard]] std::optional<std::size_t> nextFocusTarget(std::span<const FocusRect> items,
                                                         std::optional<std::size_t> current,
                                                         FocusDirection direction);

// A part of a screen that moves its own selection with the arrow keys (Home's carousel, row and
// grid): there the controller sends arrows to the screen instead of moving the focus.
// - Line: one game after the other (Left / Right); Up and Down always leave the zone.
// - Grid: rows and columns, by the items' places on screen.
enum class ArrowZone { Line, Grid };

// Does the selection move inside the zone that way (true: send the arrow key to the screen), or is
// it at the zone's edge (false: the focus leaves the zone toward the nearest control)?
// `items` in the screen's order, `selected` = index of the selected one.
[[nodiscard]] bool arrowStaysInZone(ArrowZone zone, std::span<const FocusRect> items, std::size_t selected,
                                    FocusDirection direction);

[[nodiscard]] bool isSonyGamepad(std::uint16_t vendorId, std::uint16_t usagePage, std::uint16_t usage);

} // namespace hurbex
