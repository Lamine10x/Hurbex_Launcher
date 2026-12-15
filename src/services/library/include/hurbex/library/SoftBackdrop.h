#pragma once
// The cover as a background behind Home ("Edit the visuals" > Home background > Cover):
// the middle of the cover, cut to the shape of a 16:9 window, shrunk to a small picture by
// averaging blocks of pixels, then blurred once (three box blurs: close to a Gaussian blur).
// The graphics card stretches it over the whole window with smooth filtering: a soft picture,
// for free at every frame (a blur filter in RCSS would be computed again at every frame: too
// slow on a modest PC). Not smaller: a tiny picture stretched that much shows diamond shapes.
//
// Pure code (no Windows, no RmlUi): unit-tested in tests/test_soft_backdrop.cpp.

#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

namespace hurbex {

// Size of the soft picture (16:9) and the radius of each of its three box blurs, in its pixels.
inline constexpr int kSoftWidth = 160;
inline constexpr int kSoftHeight = 90;
inline constexpr int kSoftBlurRadius = 3;

// `pixels`: width * height pixels of 4 bytes (3 colours, then alpha), kept in the same order.
// Returns outWidth * outHeight pixels: each the average of the opaque pixels of its block in
// the middle of the picture (cut to the outWidth:outHeight shape), fully opaque; black when the
// block has no opaque pixel (the rounded corners of a cover).
[[nodiscard]] std::vector<std::uint8_t> shrinkMiddle(std::span<const std::uint8_t> pixels, int width, int height,
                                                     int outWidth, int outHeight);

// Blurs `pixels` (width * height, 4 bytes each, alpha untouched) in place: `passes` box blurs of
// this radius, across then down; the edges repeat their last pixel.
void boxBlur(std::vector<std::uint8_t>& pixels, int width, int height, int radius, int passes);

// Reads a cover file made by Hurbex (uncompressed 32-bit TGA) and writes its soft picture to
// `target` (TGA, kSoftWidth x kSoftHeight). False when the cover cannot be read: nothing written.
// Slow (disk): never call it on the UI thread.
bool makeSoftBackdrop(const std::filesystem::path& coverTga, const std::filesystem::path& target);

} // namespace hurbex
