#include "hurbex/ui/CoverRetry.h"

#include <algorithm>

namespace hurbex {

namespace {
constexpr std::string_view kWarning = "Could not load texture: ";
}

std::string CoverRetry::failedFile(std::string_view logMessage) {
    if (!logMessage.starts_with(kWarning)) {
        return {};
    }
    std::string file(logMessage.substr(kWarning.size()));
    while (!file.empty() && (file.back() == '\n' || file.back() == '\r' || file.back() == ' ')) {
        file.pop_back();
    }
    return file;
}

std::string CoverRetry::plain(std::string_view file) {
    std::string text(file);
    std::ranges::replace(text, '\\', '/');
    for (auto at = text.find("/./"); at != std::string::npos; at = text.find("/./")) {
        text.erase(at, 2);
    }
    return text;
}

bool CoverRetry::failed(std::string_view file) {
    int& count = retries_[plain(file)];
    if (count >= kMaxRetries) {
        return false;
    }
    ++count;
    return true;
}

int CoverRetry::waitMilliseconds(std::string_view file) const {
    const auto it = retries_.find(plain(file));
    const int count = it == retries_.end() ? 0 : it->second;
    return count <= 1 ? 1000 : count == 2 ? 4000 : 15000;
}

std::string CoverRetry::pathFor(const std::string& file) const {
    const std::string key = plain(file);
    const auto it = retries_.find(key);
    if (it == retries_.end() || it->second == 0) {
        return file;
    }
    // "C:/x/covers/a.tga" -> "C:/x/covers/./a.tga" (one "./" per retry): the same file for
    // Windows, a new name for RmlUi.
    const auto slash = key.find_last_of('/');
    if (slash == std::string::npos) {
        return file;
    }
    std::string extra;
    for (int i = 0; i < it->second; ++i) {
        extra += "./";
    }
    return key.substr(0, slash + 1) + extra + key.substr(slash + 1);
}

} // namespace hurbex
