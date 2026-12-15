// Tests of the reflection drawn in advance under each cover (src/services/library/CoverReflection.cpp).
#include "TempDir.h"
#include "hurbex/library/CoverReflection.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <vector>

using namespace hurbex;
using hurbex::test::TempDir;

namespace {
// A 2-pixel-wide picture whose rows all have one grey level, given from the top.
std::vector<std::uint8_t> rowsOf(const std::vector<std::uint8_t>& greys) {
    std::vector<std::uint8_t> image;
    for (const std::uint8_t g : greys) {
        for (int x = 0; x < 2; ++x) {
            image.insert(image.end(), {g, g, g, 255});
        }
    }
    return image;
}
} // namespace

TEST_CASE("Cover reflection: the bottom upside down, half size, fading out") {
    // 2 x 8: rows 0..7 from the top. Its last 8 rows (all of it), reflected: 1 x 4.
    const auto out = mirrorFade(rowsOf({0, 0, 0, 0, 40, 40, 100, 200}), 2, 8, 8);
    REQUIRE(out.size() == 4 * 4);
    CHECK(out[0] == 150); // rows 7 and 6 (the bottom of the cover) come first, averaged
    CHECK(out[4] == 40);  // then rows 5 and 4
    CHECK(out[8] == 0);
    // Alpha goes down row after row, nothing left at the bottom.
    CHECK(out[3] > out[7]);
    CHECK(out[7] > out[11]);
    CHECK(out[15] == 0);
}

TEST_CASE("Cover reflection: only the last rows are kept") {
    const auto out = mirrorFade(rowsOf({9, 9, 9, 9, 60, 80}), 2, 6, 2);
    REQUIRE(out.size() == 4);
    CHECK(out[0] == 70);
}

TEST_CASE("Cover reflection: from a cover file to a small TGA, nothing from a broken file") {
    TempDir dir;
    const auto cover = dir.path() / "cover.tga";
    {
        std::ofstream out(cover, std::ios::binary);
        const unsigned char header[18] = {0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 0, 56, 0, 32, 0x28};
        out.write(reinterpret_cast<const char*>(header), sizeof header);
        for (int i = 0; i < 40 * 56; ++i) {
            out.put(static_cast<char>(10)).put(static_cast<char>(20)).put(static_cast<char>(30)).put(static_cast<char>(255));
        }
    }
    const auto reflection = dir.path() / "reflection.tga";
    REQUIRE(makeCoverReflection(cover, reflection));
    std::ifstream in(reflection, std::ios::binary);
    const std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    const int rows = static_cast<int>(std::lround(56 * kReflectionShare)) / 2; // 8
    REQUIRE(bytes.size() == 18 + static_cast<std::size_t>(20) * rows * 4);
    CHECK((bytes[12] | (bytes[13] << 8)) == 20);
    CHECK((bytes[14] | (bytes[15] << 8)) == rows);
    CHECK(bytes[18] == 10);
    CHECK(bytes[19] == 20);
    CHECK(bytes[20] == 30);

    std::ofstream(dir.path() / "broken.tga", std::ios::binary) << "TGA";
    CHECK_FALSE(makeCoverReflection(dir.path() / "broken.tga", dir.path() / "never.tga"));
}
