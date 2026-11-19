#pragma once
// Windows folder watcher (implements IFolderWatcher).
// One thread waits on ReadDirectoryChangesW for every folder (and its sub-folders) and
// on a "stop" event: no polling, 0 % CPU while nothing changes. After a change it waits
// until no new change arrives for `quiet` (1.5 s by default), then calls onChange once.

#include "hurbex/core/ports/IFolderWatcher.h"

#include <chrono>
#include <thread>

namespace hurbex {

class FolderWatcher final : public IFolderWatcher {
public:
    explicit FolderWatcher(std::chrono::milliseconds quiet = std::chrono::milliseconds(1500));
    ~FolderWatcher() override;
    FolderWatcher(const FolderWatcher&) = delete;
    FolderWatcher& operator=(const FolderWatcher&) = delete;

    void watch(std::vector<std::filesystem::path> folders, std::function<void()> onChange) override;
    void stop() override;

private:
    std::chrono::milliseconds quiet_;
    void* stopEvent_ = nullptr; // HANDLE (kept as void* so this header does not include <windows.h>)
    std::jthread thread_;
};

} // namespace hurbex
