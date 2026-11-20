// Test of the share card (src/adapters/images/ShareCardRenderer.cpp): a real PNG is drawn,
// read back with WIC, and the light circle of the initials is where it should be.
#include "TempDir.h"
#include "hurbex/adapters/ShareCardRenderer.h"
#include "hurbex/adapters/WicImageDecoder.h"

#include <catch2/catch_test_macros.hpp>

#include <fstream>

using namespace hurbex;
using hurbex::test::TempDir;

TEST_CASE("Share card: a 1200 x 630 PNG with the player's circle, readable by WIC") {
    TempDir dir;
    ShareCard card;
    card.initials = "JO";
    card.name = "Joueur";
    card.levelLine = "Niveau 11 · Stratège du dimanche";
    card.figures = {{"579 h", "de jeu"}, {"371", "sessions"}, {"50", "jeux"}, {"6", "badges"}};
    card.gamesTitle = "LES PLUS JOUÉS";
    card.games = {{"Noctra Drift", "100 h", 0x3f8a3a, 0x0d200c}, {"Brisel Drift", "87 h", 0x6a3f8a, 0x170d20}};
    card.footer = "hurbex · lanceur de jeux open source";
    card.fontsFolder = dir.path() / "no-fonts"; // the system font is used: the card is still made

    ShareCardRenderer renderer;
    const auto file = dir.path() / "card.png";
    REQUIRE(renderer.savePng(card, file));

    std::ifstream in(file, std::ios::binary);
    char signature[8] = {};
    in.read(signature, 8);
    CHECK(std::string(signature + 1, 3) == "PNG");

    WicImageDecoder decoder;
    const auto image = decoder.decodeCropped(file, ShareCardRenderer::kWidth, ShareCardRenderer::kHeight);
    REQUIRE(image.has_value());
    const auto pixel = [&](int x, int y) { return image->rgba[(static_cast<std::size_t>(y) * image->width + x) * 4]; };
    CHECK(pixel(122, 190) > 200); // inside the light circle of the initials (above the letters)
    CHECK(pixel(30, 600) < 40);   // dark background in the bottom corner
}
