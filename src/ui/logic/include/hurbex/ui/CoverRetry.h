#pragma once
// Covers that the screen could not read, asked for again.
//
// RmlUi reads a cover file the first time a card shows it. If the file cannot be read at that
// moment (the antivirus or the Windows search indexer is reading it, or it is being written),
// RmlUi writes the warning "Could not load texture: <file>" and that card stays empty until it
// is made again: the cover seems to disappear. CoverRetry remembers those files and gives
// RmlUi the same file written a little differently ("covers/./x.tga"): the card's decorator
// changes, so RmlUi reads the file again. At most kMaxRetries times per file (a damaged file
// would otherwise be asked for forever).
//
// Pure logic, no RmlUi: the warning is read by TranslatingSystemInterface, the retry is
// scheduled by src/app.

#include <map>
#include <string>
#include <string_view>

namespace hurbex {

class CoverRetry {
public:
    static constexpr int kMaxRetries = 3;

    // Reads a RmlUi log line. Returns the file when it is "Could not load texture: <file>",
    // otherwise an empty string.
    [[nodiscard]] static std::string failedFile(std::string_view logMessage);

    // A file the screen could not read. True when it should be asked for again.
    bool failed(std::string_view file);

    // How long to wait before asking again, after `failed` returned true: longer each time
    // (1 s, 4 s, 15 s), so that a file busy for a few seconds still comes back.
    [[nodiscard]] int waitMilliseconds(std::string_view file) const;

    // The path to give RmlUi for this cover file (unchanged until the file failed once).
    [[nodiscard]] std::string pathFor(const std::string& file) const;

private:
    // Without the "./" added by pathFor: the key is the real file.
    [[nodiscard]] static std::string plain(std::string_view file);
    std::map<std::string, int, std::less<>> retries_;
};

} // namespace hurbex
