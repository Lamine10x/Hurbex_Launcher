#include "hurbex/ui/GameColor.h"

#include <algorithm>
#include <cmath>
#include <format>

namespace hurbex {

std::uint32_t stableHash(std::string_view text) {
    std::uint32_t hash = 2166136261U; // FNV offset basis
    for (const char c : text) {
        hash ^= static_cast<std::uint8_t>(c);
        hash *= 16777619U; // FNV prime
    }
    return hash;
}

Rgb hslToRgb(double hue, double saturation, double lightness) {
    // Standard formula (CSS Color Module Level 3, "HSL colors").
    hue = std::fmod(std::fmod(hue, 360.0) + 360.0, 360.0);
    saturation = std::clamp(saturation, 0.0, 1.0);
    lightness = std::clamp(lightness, 0.0, 1.0);
    const double chroma = (1.0 - std::abs(2.0 * lightness - 1.0)) * saturation;
    const double sector = hue / 60.0;
    const double x = chroma * (1.0 - std::abs(std::fmod(sector, 2.0) - 1.0));
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
    if (sector < 1.0) {
        r = chroma;
        g = x;
    } else if (sector < 2.0) {
        r = x;
        g = chroma;
    } else if (sector < 3.0) {
        g = chroma;
        b = x;
    } else if (sector < 4.0) {
        g = x;
        b = chroma;
    } else if (sector < 5.0) {
        r = x;
        b = chroma;
    } else {
        r = chroma;
        b = x;
    }
    const double m = lightness - chroma / 2.0;
    const auto channel = [m](double v) { return static_cast<std::uint8_t>(std::lround((v + m) * 255.0)); };
    return Rgb{channel(r), channel(g), channel(b)};
}

GameColors gameColors(std::string_view gameId) {
    const std::uint32_t hash = stableHash(gameId);
    // Hue: anywhere on the colour wheel. Saturation stays low (0.30 to 0.44) so the
    // colours look calm and "muted", like in the mockup (design/captures/Main.png).
    const double hue = static_cast<double>(hash % 360U);
    const double saturation = 0.30 + static_cast<double>((hash >> 9U) % 15U) / 100.0;
    return GameColors{
        .accent = hslToRgb(hue, saturation, 0.42),
        .deep = hslToRgb(hue + 18.0, saturation, 0.11),
    };
}

std::string toHex(Rgb colour) { return std::format("#{:02x}{:02x}{:02x}", colour.r, colour.g, colour.b); }

std::string cardDecorator(std::string_view gameId, const std::string& coverUtf8) {
    if (!coverUtf8.empty()) {
        std::string path = coverUtf8;
        std::ranges::replace(path, '\\', '/'); // RCSS reads forward slashes
        return std::format("image(\"{}\" cover)", path);
    }
    const GameColors colours = gameColors(gameId);
    return std::format("linear-gradient(160deg, {} 0%, {} 100%)", toHex(colours.accent), toHex(colours.deep));
}

double luminance(Rgb colour) { return 0.2126 * colour.r + 0.7152 * colour.g + 0.0722 * colour.b; }

} // namespace hurbex
