#pragma once
// The reflection of a cover on Home's floor, drawn in advance: the bottom of the cover upside
// down, half size, fading out towards the bottom in its own pixels (alpha).
// Why a file: fading it with an RCSS mask-image makes the graphics card draw every card twice
// more at every frame (a third of the frames per second on a modest PC, bench/README.md).
//
// Pure code (no Windows, no RmlUi): unit-tested in tests/test_cover_reflection.cpp.

#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

namespace hurbex {

// Height of the reflection, as a share of the card's height (home.rcss: 100dp under a 350dp card).
inline constexpr double kReflectionShare = 100.0 / 350.0;
// Where it has faded out completely, as a share of its own height.
inline constexpr double kReflectionFadeEnd = 0.85;

// `pixels`: width * height pixels of 4 bytes (3 colours, then alpha), rows from the top.
// Returns (width / 2) * (rows / 2) pixels, rows from the top: the last `rows` rows of the picture
// upside down (its bottom row first), each block of 2 x 2 pixels averaged, its alpha faded from
// full at the top to nothing at kReflectionFadeEnd of its height.
[[nodiscard]] std::vector<std::uint8_t> mirrorFade(std::span<const std::uint8_t> pixels, int width, int height, int rows);

// Reads a cover file made by Hurbex (uncompressed 32-bit TGA) and writes its reflection to
// `target` (TGA). False when the cover cannot be read: nothing written. Slow (disk): worker thread.
bool makeCoverReflection(const std::filesystem::path& coverTga, const std::filesystem::path& target);

} // namespace hurbex
