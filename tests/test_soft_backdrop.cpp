// Tests of the soft background made from a cover (src/services/library/SoftBackdrop.cpp).
#include "TempDir.h"
#include "hurbex/library/SoftBackdrop.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <fstream>
#include <iterator>
#include <vector>

using namespace hurbex;
using hurbex::test::TempDir;

namespace {
// One pixel, 4 bytes, in the order of the picture (TGA: blue, green, red, alpha).
std::vector<std::uint8_t> px(std::uint8_t c0, std::uint8_t c1, std::uint8_t c2, std::uint8_t a = 255) { return {c0, c1, c2, a}; }
void add(std::vector<std::uint8_t>& image, const std::vector<std::uint8_t>& pixel) { image.insert(image.end(), pixel.begin(), pixel.end()); }
} // namespace

TEST_CASE("Soft background: a wide picture is shrunk by averaging each block") {
    // 4 x 2, shrunk to 2 x 1 (same 2:1 shape): left half black and white, right half red.
    std::vector<std::uint8_t> image;
    add(image, px(0, 0, 0)); add(image, px(200, 200, 200)); add(image, px(0, 0, 100)); add(image, px(0, 0, 100));
    add(image, px(0, 0, 0)); add(image, px(200, 200, 200)); add(image, px(0, 0, 100)); add(image, px(0, 0, 100));
    const auto out = shrinkMiddle(image, 4, 2, 2, 1);
    REQUIRE(out.size() == 8);
    CHECK(out[0] == 100);
    CHECK(out[1] == 100);
    CHECK(out[2] == 100);
    CHECK(out[3] == 255);
    CHECK(out[6] == 100);
}

TEST_CASE("Soft background: a tall cover keeps its middle band; transparent corners do not darken it") {
    // 2 x 4, shrunk to 2 x 1: only row 1 (the middle) is kept.
    std::vector<std::uint8_t> image;
    add(image, px(9, 9, 9)); add(image, px(9, 9, 9));
    add(image, px(50, 60, 70)); add(image, px(0, 0, 0, 0)); // a see-through pixel is left out
    add(image, px(9, 9, 9)); add(image, px(9, 9, 9));
    add(image, px(9, 9, 9)); add(image, px(9, 9, 9));
    const auto out = shrinkMiddle(image, 2, 4, 2, 1);
    REQUIRE(out.size() == 8);
    CHECK(out[0] == 50);
    CHECK(out[1] == 60);
    CHECK(out[2] == 70);
    CHECK(out[3] == 255);
    CHECK(out[4] == 0); // nothing opaque in that block: black
    CHECK(out[7] == 255);
}

TEST_CASE("Soft background: the blur spreads a bright pixel, an even picture stays the same") {
    std::vector<std::uint8_t> image(5 * 1 * 4, 0);
    image[2 * 4] = 250; // one bright pixel in the middle of a line of 5
    boxBlur(image, 5, 1, 1, 1);
    CHECK(image[1 * 4] == 83);
    CHECK(image[2 * 4] == 83);
    CHECK(image[3 * 4] == 83);
    CHECK(image[0] == 0);

    std::vector<std::uint8_t> even(4 * 3 * 4, 77);
    boxBlur(even, 4, 3, 2, 3);
    CHECK(even == std::vector<std::uint8_t>(4 * 3 * 4, 77));
}

TEST_CASE("Soft background: from a cover file to a small TGA file, nothing from a broken file") {
    TempDir dir;
    const auto cover = dir.path() / "cover.tga";
    {
        std::ofstream out(cover, std::ios::binary);
        const unsigned char header[18] = {0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0, 140, 0, 32, 0x28};
        out.write(reinterpret_cast<const char*>(header), sizeof header);
        for (int i = 0; i < 100 * 140; ++i) {
            out.put(static_cast<char>(10)).put(static_cast<char>(20)).put(static_cast<char>(30)).put(static_cast<char>(255));
        }
    }
    const auto soft = dir.path() / "soft.tga";
    REQUIRE(makeSoftBackdrop(cover, soft));
    std::ifstream in(soft, std::ios::binary);
    const std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    REQUIRE(bytes.size() == 18 + static_cast<std::size_t>(kSoftWidth) * kSoftHeight * 4);
    CHECK((bytes[12] | (bytes[13] << 8)) == kSoftWidth);
    CHECK((bytes[14] | (bytes[15] << 8)) == kSoftHeight);
    CHECK(bytes[18] == 10);
    CHECK(bytes[19] == 20);
    CHECK(bytes[20] == 30);

    std::ofstream(dir.path() / "broken.tga", std::ios::binary) << "TGA";
    CHECK_FALSE(makeSoftBackdrop(dir.path() / "broken.tga", dir.path() / "never.tga"));
    CHECK_FALSE(std::filesystem::exists(dir.path() / "never.tga"));
}
