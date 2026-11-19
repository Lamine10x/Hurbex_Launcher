#pragma once
// Port "folder watcher": tells Hurbex when something changes inside some folders
// (a game folder copied into the local games folder, a game deleted…).
// Implemented by src/adapters/windows (ReadDirectoryChangesW, on its own thread).

#include <filesystem>
#include <functional>
#include <vector>

namespace hurbex {

class IFolderWatcher {
public:
    virtual ~IFolderWatcher() = default;

    // Starts watching (replaces the previous folders). `onChange` is called on the
    // watcher's thread, ONCE per burst of changes (copying a game makes hundreds of
    // events: they are grouped until the folders stay quiet for a moment).
    virtual void watch(std::vector<std::filesystem::path> folders, std::function<void()> onChange) = 0;

    // Stops watching. Safe to call twice.
    virtual void stop() = 0;
};

} // namespace hurbex
