#include "hurbex/adapters/ProcessWatcher.h"

#include <windows.h>

namespace hurbex {

struct ProcessWatcher::Watch {
    HANDLE process = nullptr;
    HANDLE wait = nullptr;
    std::function<void()> onExit;

    ~Watch() {
        if (wait != nullptr) {
            UnregisterWaitEx(wait, INVALID_HANDLE_VALUE); // attend la fin d'un rappel en cours
        }
        if (process != nullptr) {
            CloseHandle(process);
        }
    }
};

ProcessWatcher::ProcessWatcher() = default;
ProcessWatcher::~ProcessWatcher() = default;

bool ProcessWatcher::watch(std::uint32_t processId, std::function<void()> onExit) {
    auto w = std::make_unique<Watch>();
    w->process = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (w->process == nullptr) {
        return false;
    }
    w->onExit = std::move(onExit);
    auto callback = [](PVOID param, BOOLEAN) { static_cast<Watch*>(param)->onExit(); };
    if (!RegisterWaitForSingleObject(&w->wait, w->process, callback, w.get(), INFINITE, WT_EXECUTEONLYONCE)) {
        return false;
    }
    std::scoped_lock lock(mutex_);
    watches_.push_back(std::move(w));
    return true;
}

} // namespace hurbex
