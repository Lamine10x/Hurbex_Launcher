#pragma once
// The tint of a cover: the colour that stands out in the picture (red for a red cover, green
// for a green one…). Hurbex paints the background of the launch screen, the home screen and the
// profile with it, so the game "dresses" the interface.
//
// How: every vivid pixel votes for its hue (36 slices of 10 degrees), weighted by how vivid it
// is; the slice with the most votes (with its two neighbours) wins and the tint is the average
// colour of its pixels. A small bright logo on a dark cover still wins over the dark pixels,
// because dark and grey pixels do not vote. A cover with almost no colour (black and white)
// gives its average grey.
//
// Pure code (no Windows, no RmlUi): unit-tested in tests/test_cover_tint.cpp.

#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace hurbex {

struct Tint {
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
    friend bool operator==(const Tint&, const Tint&) = default;
};

// `rgba`: width * height pixels, 4 bytes each (red, green, blue, alpha). Nearly transparent
// pixels (the rounded corners) are ignored. Empty when no pixel is opaque.
[[nodiscard]] std::optional<Tint> dominantTint(std::span<const std::uint8_t> rgba, int width, int height);

// The tint of a cover file made by Hurbex: an uncompressed 32-bit TGA (ICoverImages).
// Empty when the file cannot be read.
[[nodiscard]] std::optional<Tint> tintOfTgaFile(const std::filesystem::path& file);

// "#rrggbb", the form kept in the local database, and back.
[[nodiscard]] std::string tintToText(Tint tint);
[[nodiscard]] std::optional<Tint> tintFromText(std::string_view text);

} // namespace hurbex
