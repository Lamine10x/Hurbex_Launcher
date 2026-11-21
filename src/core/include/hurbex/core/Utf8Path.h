#pragma once
// Paths and UTF-8 text.
// Windows paths can contain accents ("C:/Jeux/Élan"). Registry values and JSON files
// give them as UTF-8 text; std::filesystem::path must be told so, otherwise the
// accents are read with the wrong code page. (std::filesystem::u8path does that but
// is deprecated in C++20, hence these two small functions.)

#include <filesystem>
#include <string>
#include <string_view>

namespace hurbex {

[[nodiscard]] inline std::filesystem::path pathFromUtf8(std::string_view utf8) {
    return std::filesystem::path(std::u8string(utf8.begin(), utf8.end()));
}

[[nodiscard]] inline std::string pathToUtf8(const std::filesystem::path& path) {
    const std::u8string text = path.u8string();
    return std::string(text.begin(), text.end());
}

// Paths saved as text (database, game ids), with "/" between folders, always in UTF-8.
// (generic_string() gives the same text in Hurbex, whose manifest asks Windows for UTF-8,
// but throws on a Japanese name in a program without that manifest, such as the tests.)
[[nodiscard]] inline std::string pathToGenericUtf8(const std::filesystem::path& path) {
    const std::u8string text = path.generic_u8string();
    return std::string(text.begin(), text.end());
}

} // namespace hurbex
