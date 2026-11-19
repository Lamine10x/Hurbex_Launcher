#include "hurbex/library/LibraryQuery.h"

#include <algorithm>
#include <array>
#include <cstdint>

namespace hurbex {
namespace {

// Folded form of the Unicode characters U+00C0 to U+00FF (Latin-1 letters).
// Index 0 = U+00C0 "À". An empty entry means "keep the character as it is".
constexpr std::array<std::string_view, 64> kLatin1 = {
    "a", "a", "a", "a", "a", "a", "ae", "c", "e", "e", "e", "e", "i", "i", "i", "i", // C0-CF
    "d", "n", "o", "o", "o", "o", "o",  "",  "o", "u", "u", "u", "u", "y", "",  "ss", // D0-DF (D7 = ×)
    "a", "a", "a", "a", "a", "a", "ae", "c", "e", "e", "e", "e", "i", "i", "i", "i", // E0-EF
    "d", "n", "o", "o", "o", "o", "o",  "",  "o", "u", "u", "u", "u", "y", "",  "y",  // F0-FF (F7 = ÷)
};

// Reads one UTF-8 character starting at text[i]; moves i past it.
// Broken sequences are read byte by byte and flagged as `raw` (never throws,
// never reads past the end).
char32_t nextCodePoint(std::string_view text, std::size_t& i, bool& raw) {
    raw = false;
    const auto byte = [&](std::size_t k) { return static_cast<std::uint8_t>(text[k]); };
    const std::uint8_t first = byte(i);
    std::size_t length = 1;
    char32_t cp = first;
    if (first >= 0xF0U) {
        length = 4;
        cp = first & 0x07U;
    } else if (first >= 0xE0U) {
        length = 3;
        cp = first & 0x0FU;
    } else if (first >= 0xC0U) {
        length = 2;
        cp = first & 0x1FU;
    }
    if (length == 1 || i + length > text.size()) {
        raw = length != 1;
        ++i;
        return first;
    }
    for (std::size_t k = 1; k < length; ++k) {
        const std::uint8_t next = byte(i + k);
        if ((next & 0xC0U) != 0x80U) { // not a continuation byte: broken sequence
            raw = true;
            ++i;
            return first;
        }
        cp = (cp << 6U) | (next & 0x3FU);
    }
    i += length;
    return cp;
}

void appendUtf8(std::string& out, char32_t cp) {
    if (cp < 0x80U) {
        out += static_cast<char>(cp);
    } else if (cp < 0x800U) {
        out += static_cast<char>(0xC0U | (cp >> 6U));
        out += static_cast<char>(0x80U | (cp & 0x3FU));
    } else if (cp < 0x10000U) {
        out += static_cast<char>(0xE0U | (cp >> 12U));
        out += static_cast<char>(0x80U | ((cp >> 6U) & 0x3FU));
        out += static_cast<char>(0x80U | (cp & 0x3FU));
    } else {
        out += static_cast<char>(0xF0U | (cp >> 18U));
        out += static_cast<char>(0x80U | ((cp >> 12U) & 0x3FU));
        out += static_cast<char>(0x80U | ((cp >> 6U) & 0x3FU));
        out += static_cast<char>(0x80U | (cp & 0x3FU));
    }
}

bool alphabetical(const std::string& a, const std::string& b, const Game& ga, const Game& gb) {
    if (a != b) {
        return a < b;
    }
    return ga.id < gb.id; // same name on two platforms: always the same order
}

} // namespace

std::string foldForSearch(std::string_view utf8) {
    std::string out;
    out.reserve(utf8.size());
    std::size_t i = 0;
    while (i < utf8.size()) {
        bool raw = false;
        const char32_t cp = nextCodePoint(utf8, i, raw);
        if (raw) {
            out += static_cast<char>(cp); // broken byte: kept unchanged
        } else if (cp >= U'A' && cp <= U'Z') {
            out += static_cast<char>(cp - U'A' + U'a');
        } else if (cp >= 0xC0U && cp <= 0xFFU && !kLatin1[cp - 0xC0U].empty()) {
            out += kLatin1[cp - 0xC0U];
        } else if (cp == 0x152U || cp == 0x153U) { // Œ œ
            out += "oe";
        } else if (cp == 0x178U) { // Ÿ
            out += 'y';
        } else {
            appendUtf8(out, cp);
        }
    }
    return out;
}

void sortGames(std::vector<Game>& games, LibrarySort sort, const GameStatsById& stats) {
    // The folded names are computed once, not at every comparison.
    std::unordered_map<GameId, std::string> keys;
    for (const auto& g : games) {
        keys.emplace(g.id, foldForSearch(g.name));
    }
    const auto byName = [&](const Game& a, const Game& b) { return alphabetical(keys[a.id], keys[b.id], a, b); };
    const auto statOf = [&](const Game& g) {
        const auto it = stats.find(g.id);
        return it == stats.end() ? GameStats{} : it->second;
    };

    switch (sort) {
    case LibrarySort::AToZ:
        std::ranges::sort(games, byName);
        break;
    case LibrarySort::MyLayout:
        std::ranges::sort(games, [&](const Game& a, const Game& b) {
            const bool aPlaced = a.customOrder >= 0;
            const bool bPlaced = b.customOrder >= 0;
            if (aPlaced != bPlaced) {
                return aPlaced;
            }
            if (aPlaced && a.customOrder != b.customOrder) {
                return a.customOrder < b.customOrder;
            }
            return byName(a, b);
        });
        break;
    case LibrarySort::Playtime:
        std::ranges::sort(games, [&](const Game& a, const Game& b) {
            const auto pa = statOf(a).playtime;
            const auto pb = statOf(b).playtime;
            if (pa != pb) {
                return pa > pb;
            }
            return byName(a, b);
        });
        break;
    case LibrarySort::LastPlayed:
        std::ranges::sort(games, [&](const Game& a, const Game& b) {
            const auto la = statOf(a).lastPlayed;
            const auto lb = statOf(b).lastPlayed;
            if (la.has_value() != lb.has_value()) {
                return la.has_value();
            }
            if (la && *la != *lb) {
                return *la > *lb;
            }
            return byName(a, b);
        });
        break;
    }
}

std::vector<Game> filterByName(std::vector<Game> games, std::string_view query) {
    const std::string needle = foldForSearch(query);
    if (needle.empty()) {
        return games;
    }
    std::erase_if(games, [&](const Game& g) { return foldForSearch(g.name).find(needle) == std::string::npos; });
    return games;
}

std::optional<std::size_t> jumpToLetter(const std::vector<Game>& games, std::string_view letter,
                                        std::optional<std::size_t> current) {
    const std::string prefix = foldForSearch(letter);
    if (prefix.empty() || games.empty()) {
        return std::nullopt;
    }
    const auto startsWith = [&](std::size_t i) { return foldForSearch(games[i].name).starts_with(prefix); };

    std::size_t from = 0;
    if (current && *current < games.size() && startsWith(*current)) {
        from = *current + 1; // already on this letter: go to the next game with it
    }
    for (std::size_t k = 0; k < games.size(); ++k) {
        const std::size_t i = (from + k) % games.size();
        if (startsWith(i)) {
            return i;
        }
    }
    return std::nullopt;
}

} // namespace hurbex
