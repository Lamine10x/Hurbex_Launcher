#include "hurbex/library/CoverReflection.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iterator>

namespace hurbex {

std::vector<std::uint8_t> mirrorFade(std::span<const std::uint8_t> pixels, int width, int height, int rows) {
    rows = std::min(rows, height);
    const int outWidth = width / 2;
    const int outHeight = rows / 2;
    std::vector<std::uint8_t> out(static_cast<std::size_t>(std::max(outWidth, 0)) * std::max(outHeight, 0) * 4, 0);
    if (outWidth <= 0 || outHeight <= 0 || pixels.size() < static_cast<std::size_t>(width) * height * 4) {
        return out;
    }
    const double fadeRows = kReflectionFadeEnd * outHeight;
    for (int oy = 0; oy < outHeight; ++oy) {
        // Row oy of the reflection: the picture's rows counted from its bottom.
        const int y0 = height - 1 - 2 * oy;
        const int y1 = y0 - 1;
        const double fade = std::clamp(1.0 - (oy + 0.5) / fadeRows, 0.0, 1.0);
        for (int ox = 0; ox < outWidth; ++ox) {
            std::array<unsigned, 4> sum{};
            for (const int y : {y0, y1}) {
                for (const int x : {2 * ox, 2 * ox + 1}) {
                    const std::size_t i = (static_cast<std::size_t>(y) * width + x) * 4;
                    for (std::size_t c = 0; c < 4; ++c) {
                        sum[c] += pixels[i + c];
                    }
                }
            }
            const std::size_t o = (static_cast<std::size_t>(oy) * outWidth + ox) * 4;
            for (std::size_t c = 0; c < 3; ++c) {
                out[o + c] = static_cast<std::uint8_t>(sum[c] / 4);
            }
            out[o + 3] = static_cast<std::uint8_t>(std::lround(sum[3] / 4.0 * fade));
        }
    }
    return out;
}

bool makeCoverReflection(const std::filesystem::path& coverTga, const std::filesystem::path& target) {
    std::ifstream in(coverTga, std::ios::binary);
    if (!in) {
        return false;
    }
    const std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    // Header (18 bytes): byte 2 = 2 (uncompressed colour), byte 16 = 32 bits per pixel,
    // bytes 12-15 = width and height, bit 0x20 of byte 17 = rows stored from the top.
    if (bytes.size() < 18 || bytes[2] != 2 || bytes[16] != 32) {
        return false;
    }
    const int width = bytes[12] | (bytes[13] << 8);
    const int height = bytes[14] | (bytes[15] << 8);
    const std::size_t rowBytes = static_cast<std::size_t>(width) * 4;
    if (width < 2 || height < 2 || bytes.size() < 18 + rowBytes * height) {
        return false;
    }
    // Rows from the top, whatever the file's order (byte order kept: blue, green, red, alpha).
    std::vector<std::uint8_t> pixels(rowBytes * height);
    const bool fromTop = (bytes[17] & 0x20) != 0;
    for (int y = 0; y < height; ++y) {
        const int stored = fromTop ? y : height - 1 - y;
        std::copy_n(bytes.begin() + static_cast<std::ptrdiff_t>(18 + rowBytes * stored), rowBytes,
                    pixels.begin() + static_cast<std::ptrdiff_t>(rowBytes * y));
    }
    const int rows = static_cast<int>(std::lround(height * kReflectionShare));
    const auto image = mirrorFade(pixels, width, height, rows);
    const int outWidth = width / 2;
    const int outHeight = rows / 2;
    std::array<std::uint8_t, 18> header{};
    header[2] = 2;
    header[12] = static_cast<std::uint8_t>(outWidth & 0xff);
    header[13] = static_cast<std::uint8_t>(outWidth >> 8);
    header[14] = static_cast<std::uint8_t>(outHeight & 0xff);
    header[15] = static_cast<std::uint8_t>(outHeight >> 8);
    header[16] = 32;
    header[17] = 0x28; // 8 bits of alpha, rows from the top
    std::ofstream out(target, std::ios::binary);
    out.write(reinterpret_cast<const char*>(header.data()), static_cast<std::streamsize>(header.size()));
    out.write(reinterpret_cast<const char*>(image.data()), static_cast<std::streamsize>(image.size()));
    return static_cast<bool>(out);
}

} // namespace hurbex
