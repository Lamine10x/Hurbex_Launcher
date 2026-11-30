#include "hurbex/ui/SettingValues.h"

#include <algorithm>
#include <charconv>
#include <cctype>

#include "hurbex/core/GamepadBinding.h"
namespace hurbex::settings {

using namespace hurbex::core;

namespace {

[[nodiscard]] std::optional<GamepadAction> parseAction(std::string_view token) {
    if (token == "up") return GamepadAction::Up;
    if (token == "down") return GamepadAction::Down;
    if (token == "left") return GamepadAction::Left;
    if (token == "right") return GamepadAction::Right;
    if (token == "confirm") return GamepadAction::Confirm;
    if (token == "back") return GamepadAction::Back;
    if (token == "menu") return GamepadAction::Menu;
    if (token == "share") return GamepadAction::Share;
    if (token == "options") return GamepadAction::Options;
    return std::nullopt;
}

[[nodiscard]] std::optional<GamepadInputCode::Type> parseType(std::string_view token) {
    if (token == "button") return GamepadInputCode::Type::Button;
    if (token == "axis") return GamepadInputCode::Type::Axis;
    if (token == "dpad") return GamepadInputCode::Type::Dpad;
    if (token == "touchpad") return GamepadInputCode::Type::Touchpad;
    return std::nullopt;
}

[[nodiscard]] std::string actionToken(GamepadAction action) {
    switch (action) {
    case GamepadAction::Up: return "up";
    case GamepadAction::Down: return "down";
    case GamepadAction::Left: return "left";
    case GamepadAction::Right: return "right";
    case GamepadAction::Confirm: return "confirm";
    case GamepadAction::Back: return "back";
    case GamepadAction::Menu: return "menu";
    case GamepadAction::Share: return "share";
    case GamepadAction::Options: return "options";
    default: return "up";
    }
}

[[nodiscard]] std::string typeToken(GamepadInputCode::Type type) {
    switch (type) {
    case GamepadInputCode::Type::Button: return "button";
    case GamepadInputCode::Type::Axis: return "axis";
    case GamepadInputCode::Type::Dpad: return "dpad";
    case GamepadInputCode::Type::Touchpad: return "touchpad";
    default: return "button";
    }
}

[[nodiscard]] std::uint16_t parseU16(std::string_view token, std::uint16_t fallback) {
    std::uint16_t value = 0;
    const auto [end, error] = std::from_chars(token.data(), token.data() + token.size(), value);
    if (error != std::errc{} || end != token.data() + token.size()) {
        return fallback;
    }
    return value;
}

[[nodiscard]] int parseInt(std::string_view token, int fallback) {
    int value = 0;
    const auto [end, error] = std::from_chars(token.data(), token.data() + token.size(), value);
    if (error != std::errc{} || end != token.data() + token.size()) {
        return fallback;
    }
    return value;
}

std::vector<std::string_view> split(std::string_view text, char separator) {
    std::vector<std::string_view> parts;
    std::size_t start = 0;
    while (start < text.size()) {
        const auto sep = text.find(separator, start);
        if (sep == std::string_view::npos) {
            parts.emplace_back(text.substr(start));
            break;
        }
        parts.emplace_back(text.substr(start, sep - start));
        start = sep + 1;
    }
    return parts;
}

} // namespace

bool readSwitch(const std::optional<std::string>& value, bool fallback) {
    if (!value) {
        return fallback;
    }
    if (*value == "on" || *value == "1" || *value == "true") {
        return true;
    }
    if (*value == "off" || *value == "0" || *value == "false") {
        return false;
    }
    return fallback;
}

std::string writeSwitch(bool on) { return on ? "on" : "off"; }

bool validWallpaperId(std::string_view id) {
    if (id.empty() || id.size() > 24) {
        return false;
    }
    for (const char c : id) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

int readVolume(const std::optional<std::string>& value) {
    if (!value) {
        return 50;
    }
    int volume = 0;
    const auto [end, error] = std::from_chars(value->data(), value->data() + value->size(), volume);
    if (error != std::errc{} || end != value->data() + value->size()) {
        return 50;
    }
    return std::clamp(volume, 0, 100);
}

std::string readLanguage(const std::optional<std::string>& value, std::string_view fallback) {
    if (value && (*value == "fr" || *value == "en")) {
        return *value;
    }
    return std::string(fallback);
}

std::vector<::hurbex::core::GamepadBinding> readGamepadBindings(
    const std::optional<std::string>& value) {
    if (!value || value->empty()) {
        return ::hurbex::core::defaultGamepadBindings();
    }
    std::vector<::hurbex::core::GamepadBinding> bindings;
    for (const auto& entry : split(*value, ';')) {
        if (entry.empty()) continue;
        const auto fields = split(entry, ':');
        if (fields.size() != 2) continue;
        const auto action = parseAction(fields[0]);
        if (!action) continue;
        const auto cfg = split(fields[1], ',');
        if (cfg.size() < 3 || cfg.size() > 4) continue;
        const auto type = parseType(cfg[0]);
        if (!type) continue;
        ::hurbex::core::GamepadInputCode code;
        code.type = *type;
        code.index = parseU16(cfg[1], 0);
        code.direction = parseInt(cfg[2], 1);
        code.threshold = parseU16(cfg.size() > 3 ? cfg[3] : "8000", 8000);
        bindings.push_back({*action, code});
    }
    if (bindings.empty()) {
        return ::hurbex::core::defaultGamepadBindings();
    }
    return bindings;
}

std::string writeGamepadBindings(
    const std::vector<::hurbex::core::GamepadBinding>& bindings) {
    std::string out;
    for (std::size_t i = 0; i < bindings.size(); ++i) {
        const auto& b = bindings[i];
        out += actionToken(b.action);
        out += ':';
        out += typeToken(b.code.type);
        out += ',';
        out += std::to_string(b.code.index);
        out += ',';
        out += std::to_string(b.code.direction);
        out += ',';
        out += std::to_string(b.code.threshold);
        if (i + 1 < bindings.size()) {
            out += ';';
        }
    }
    return out;
}

} // namespace hurbex::settings
