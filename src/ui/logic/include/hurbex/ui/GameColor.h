#pragma once
// Per-game colour: every game gets its own stable colour, computed from its id.
//
// Hurbex is black and white; the only colour comes from the games. Until real
// cover art is downloaded (week 5), each card shows a gradient of this colour
// and the ambient background takes the colour of the selected game.
//
// "Stable" means: the same id always gives the same colour, on every PC and at
// every launch (no randomness, no dependency on the order of the games).
// This file has no RmlUi or Windows dependency, so it is unit-tested.

#include <cstdint>
#include <string>
#include <string_view>

namespace hurbex {

struct Rgb {
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
    friend bool operator==(const Rgb&, const Rgb&) = default;
};

struct GameColors {
    Rgb accent; // lighter colour (top of the card, ambient glow)
    Rgb deep;   // dark colour (bottom of the card)
};

// FNV-1a 32-bit hash: small, fast and identical on every compiler.
[[nodiscard]] std::uint32_t stableHash(std::string_view text);

// Converts a colour from HSL (hue 0-360, saturation and lightness 0-1) to RGB.
[[nodiscard]] Rgb hslToRgb(double hue, double saturation, double lightness);

// The two colours of a game, derived from its id ("steam:570").
[[nodiscard]] GameColors gameColors(std::string_view gameId);

// "#rrggbb", the format RCSS understands.
[[nodiscard]] std::string toHex(Rgb colour);

// RCSS decorator of a card: the game's colour gradient, or its cover file when the player
// chose one (`coverUtf8` not empty), drawn to fill the card ("cover" fit), path in quotes.
[[nodiscard]] std::string cardDecorator(std::string_view gameId, const std::string& coverUtf8);

// Perceived brightness 0-255 (used by the tests to check that "deep" is darker).
[[nodiscard]] double luminance(Rgb colour);

} // namespace hurbex
