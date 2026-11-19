#include "hurbex/adapters/ProcessStats.h"

#include <windows.h>
// psapi.h after windows.h (it needs its types). K32GetProcessMemoryInfo lives in kernel32: no extra library.
#include <psapi.h>

namespace hurbex {
namespace {

double toSeconds(const FILETIME& t) {
    ULARGE_INTEGER v;
    v.LowPart = t.dwLowDateTime;
    v.HighPart = t.dwHighDateTime;
    return static_cast<double>(v.QuadPart) / 1e7; // FILETIME counts 100-nanosecond steps
}

} // namespace

ProcessSnapshot currentProcessSnapshot() {
    ProcessSnapshot snapshot;
    PROCESS_MEMORY_COUNTERS_EX memory{};
    memory.cb = sizeof(memory);
    if (K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory),
                                sizeof(memory)) != FALSE) {
        snapshot.workingSetBytes = memory.WorkingSetSize;
        snapshot.peakWorkingSetBytes = memory.PeakWorkingSetSize;
        snapshot.privateBytes = memory.PrivateUsage;
    }
    FILETIME created{};
    FILETIME exited{};
    FILETIME kernel{};
    FILETIME user{};
    if (GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user) != FALSE) {
        snapshot.cpuSeconds = toSeconds(kernel) + toSeconds(user);
    }
    return snapshot;
}

unsigned logicalProcessorCount() {
    SYSTEM_INFO info{};
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors > 0 ? info.dwNumberOfProcessors : 1U;
}

int screenRefreshRate() {
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &mode) != FALSE && mode.dmDisplayFrequency > 1) {
        return static_cast<int>(mode.dmDisplayFrequency);
    }
    return 60;
}

} // namespace hurbex
