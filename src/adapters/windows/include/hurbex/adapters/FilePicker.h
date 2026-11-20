#pragma once
// The Windows "Open" window (IFileOpenDialog, part of Windows), for the core port IFilePicker.
// It must be used on the UI thread: the window belongs to Hurbex's window and waits for the
// player like every Windows "Open" window.

#include "hurbex/core/ports/IFilePicker.h"

#include <string>

namespace hurbex {

class FilePicker final : public IFilePicker {
public:
    // `owner`: the HWND of the Hurbex window (the "Open" window stays in front of it).
    // `pictures` / `programs`: the translated names of the two file filters.
    FilePicker(void* owner, std::wstring pictures, std::wstring programs);

    std::optional<std::filesystem::path> pickFile(FileKind kind, const std::filesystem::path& startFolder) override;

private:
    void* owner_;
    std::wstring pictures_;
    std::wstring programs_;
};

} // namespace hurbex
