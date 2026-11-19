#include "hurbex/adapters/FolderWatcher.h"

#include <windows.h>

#include <array>
#include <memory>

namespace hurbex {
namespace {

// One watched folder: its handle, its pending read and the buffer Windows fills.
struct WatchedFolder {
    HANDLE handle = INVALID_HANDLE_VALUE;
    OVERLAPPED overlapped{};
    std::array<DWORD, 4096> buffer{}; // 16 KiB, DWORD-aligned as ReadDirectoryChangesW requires

    WatchedFolder() = default;
    WatchedFolder(const WatchedFolder&) = delete;
    WatchedFolder& operator=(const WatchedFolder&) = delete;
    ~WatchedFolder() {
        if (handle != INVALID_HANDLE_VALUE) {
            CancelIoEx(handle, &overlapped);
            DWORD ignored = 0;
            GetOverlappedResult(handle, &overlapped, &ignored, TRUE); // wait for the cancel before freeing the buffer
            CloseHandle(handle);
        }
        if (overlapped.hEvent != nullptr) {
            CloseHandle(overlapped.hEvent);
        }
    }

    // Asks Windows to tell us about the next changes (files and folders created, deleted, renamed).
    bool arm() {
        ResetEvent(overlapped.hEvent);
        return ReadDirectoryChangesW(handle, buffer.data(), static_cast<DWORD>(sizeof(buffer)), TRUE,
                                     FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME, nullptr, &overlapped,
                                     nullptr) != FALSE;
    }
};

std::unique_ptr<WatchedFolder> open(const std::filesystem::path& folder) {
    auto watched = std::make_unique<WatchedFolder>();
    watched->handle = CreateFileW(folder.c_str(), FILE_LIST_DIRECTORY,
                                  FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                  FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);
    watched->overlapped.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (watched->handle == INVALID_HANDLE_VALUE || watched->overlapped.hEvent == nullptr || !watched->arm()) {
        return nullptr; // folder missing or not readable: skipped
    }
    return watched;
}

} // namespace

FolderWatcher::FolderWatcher(std::chrono::milliseconds quiet)
    : quiet_(quiet), stopEvent_(CreateEventW(nullptr, TRUE, FALSE, nullptr)) {}

FolderWatcher::~FolderWatcher() {
    stop();
    if (stopEvent_ != nullptr) {
        CloseHandle(static_cast<HANDLE>(stopEvent_));
    }
}

void FolderWatcher::stop() {
    if (thread_.joinable()) {
        SetEvent(static_cast<HANDLE>(stopEvent_));
        thread_.join();
    }
    ResetEvent(static_cast<HANDLE>(stopEvent_));
}

void FolderWatcher::watch(std::vector<std::filesystem::path> folders, std::function<void()> onChange) {
    stop();
    if (folders.empty() || stopEvent_ == nullptr) {
        return;
    }
    thread_ = std::jthread([this, folders = std::move(folders), onChange = std::move(onChange)] {
        std::vector<std::unique_ptr<WatchedFolder>> watched;
        std::vector<HANDLE> events{static_cast<HANDLE>(stopEvent_)}; // index 0 = stop
        for (const auto& folder : folders) {
            // WaitForMultipleObjects accepts 64 handles: 1 stop event + 63 folders.
            if (events.size() >= MAXIMUM_WAIT_OBJECTS) {
                break;
            }
            if (auto w = open(folder)) {
                events.push_back(w->overlapped.hEvent);
                watched.push_back(std::move(w));
            }
        }
        if (watched.empty()) {
            return;
        }

        bool pending = false; // a change arrived and onChange was not called yet
        auto lastChange = std::chrono::steady_clock::now();
        for (;;) {
            DWORD timeout = INFINITE;
            if (pending) {
                const auto elapsed = std::chrono::steady_clock::now() - lastChange;
                const auto left = std::chrono::duration_cast<std::chrono::milliseconds>(quiet_ - elapsed);
                timeout = left.count() > 0 ? static_cast<DWORD>(left.count()) : 0;
            }
            const DWORD result = WaitForMultipleObjects(static_cast<DWORD>(events.size()), events.data(), FALSE, timeout);
            if (result == WAIT_OBJECT_0) {
                return; // stop(): the WatchedFolder destructors cancel the reads
            }
            if (result == WAIT_TIMEOUT) {
                pending = false;
                onChange(); // the folders have been quiet for `quiet_`: one rescan
                continue;
            }
            if (result > WAIT_OBJECT_0 && result < WAIT_OBJECT_0 + events.size()) {
                WatchedFolder& w = *watched[result - WAIT_OBJECT_0 - 1];
                DWORD bytes = 0;
                GetOverlappedResult(w.handle, &w.overlapped, &bytes, FALSE);
                // bytes == 0 means "too many changes to list them": still a change.
                pending = true;
                lastChange = std::chrono::steady_clock::now();
                if (!w.arm()) {
                    return; // the folder was deleted: stop watching
                }
                continue;
            }
            return; // WAIT_FAILED: give up quietly (Hurbex still rescans at start-up)
        }
    });
}

} // namespace hurbex
