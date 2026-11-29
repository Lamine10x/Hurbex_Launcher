#include "hurbex/platforms/Vdf.h"

#include <cctype>

namespace hurbex::vdf {
namespace {

// Steam's files have 3 or 4 levels. A deeper text is broken (or made to crash Hurbex: each
// level is one more call, and thousands of them overflow the stack): rejected.
constexpr int kMaxDepth = 32;

class Parser {
public:
    explicit Parser(std::string_view text) : s_(text) {}

    bool parseBlock(Node& node, bool topLevel, int depth = 0) {
        if (depth > kMaxDepth) {
            return false;
        }
        while (true) {
            skipSpaceAndComments();
            if (pos_ >= s_.size()) {
                return topLevel; // fin du texte : correct seulement au premier niveau
            }
            if (s_[pos_] == '}') {
                ++pos_;
                return !topLevel;
            }
            auto key = readString();
            if (!key) {
                return false;
            }
            for (auto& c : *key) {
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            }
            skipSpaceAndComments();
            if (pos_ < s_.size() && s_[pos_] == '{') {
                ++pos_;
                if (!parseBlock(node.children[*key], false, depth + 1)) {
                    return false;
                }
            } else {
                auto val = readString();
                if (!val) {
                    return false;
                }
                node.values[*key] = std::move(*val);
            }
        }
    }

private:
    void skipSpaceAndComments() {
        while (pos_ < s_.size()) {
            if (std::isspace(static_cast<unsigned char>(s_[pos_])) != 0) {
                ++pos_;
            } else if (s_.substr(pos_, 2) == "//") {
                while (pos_ < s_.size() && s_[pos_] != '\n') {
                    ++pos_;
                }
            } else {
                break;
            }
        }
    }

    std::optional<std::string> readString() {
        if (pos_ >= s_.size() || s_[pos_] != '"') {
            return std::nullopt;
        }
        ++pos_;
        std::string out;
        while (pos_ < s_.size() && s_[pos_] != '"') {
            if (s_[pos_] == '\\' && pos_ + 1 < s_.size()) {
                ++pos_;
                const char c = s_[pos_];
                out += (c == 'n') ? '\n' : (c == 't') ? '\t' : c;
            } else {
                out += s_[pos_];
            }
            ++pos_;
        }
        if (pos_ >= s_.size()) {
            return std::nullopt;
        }
        ++pos_; // guillemet fermant
        return out;
    }

    std::string_view s_;
    std::size_t pos_ = 0;
};

} // namespace

const Node* Node::child(const std::string& key) const {
    const auto it = children.find(key);
    return it == children.end() ? nullptr : &it->second;
}

std::optional<std::string> Node::value(const std::string& key) const {
    const auto it = values.find(key);
    if (it == values.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::optional<Node> parse(std::string_view text) {
    Node root;
    Parser parser(text);
    if (!parser.parseBlock(root, true)) {
        return std::nullopt;
    }
    return root;
}

} // namespace hurbex::vdf
