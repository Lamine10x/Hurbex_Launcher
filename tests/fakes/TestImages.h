#pragma once
// Small pictures written by the tests (no image library needed): WIC reads them like any cover.

#include <filesystem>
#include <fstream>
#include <vector>

namespace hurbex::test {

// A tiny all-red BMP (24 bits, rows from the bottom): WIC reads it like any cover.
inline void writeRedBmp(const std::filesystem::path& file, int width, int height) {
    const int rowSize = (width * 3 + 3) / 4 * 4;
    const int dataSize = rowSize * height;
    std::vector<unsigned char> bytes(54 + static_cast<std::size_t>(dataSize), 0);
    const auto put32 = [&](std::size_t at, int value) {
        for (int i = 0; i < 4; ++i) {
            bytes[at + i] = static_cast<unsigned char>((value >> (8 * i)) & 0xFF);
        }
    };
    bytes[0] = 'B';
    bytes[1] = 'M';
    put32(2, 54 + dataSize);
    put32(10, 54);
    put32(14, 40);
    put32(18, width);
    put32(22, height);
    bytes[26] = 1;  // planes
    bytes[28] = 24; // bits per pixel
    put32(34, dataSize);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            bytes[54 + static_cast<std::size_t>(y * rowSize + x * 3 + 2)] = 0xFF; // B, G, R: red only
        }
    }
    std::ofstream out(file, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
}


} // namespace hurbex::test
