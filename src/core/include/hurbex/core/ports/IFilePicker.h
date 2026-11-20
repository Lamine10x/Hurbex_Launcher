#pragma once
// Port: the Windows "Open" window, to let the player choose a file on the PC (a picture for a
// cover, the program of a game). Implemented by src/adapters/windows (IFileOpenDialog).

#include <filesystem>
#include <optional>

namespace hurbex {

enum class FileKind {
    Picture, // PNG, JPEG, BMP, GIF, TIFF
    Program, // .exe
};

class IFilePicker {
public:
    virtual ~IFilePicker() = default;

    // Opens the window (it waits for the player, like every Windows "Open" window) and returns
    // the chosen file, or nothing when the player cancels. `startFolder` may be empty.
    virtual std::optional<std::filesystem::path> pickFile(FileKind kind, const std::filesystem::path& startFolder) = 0;
};

} // namespace hurbex
