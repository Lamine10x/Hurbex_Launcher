#pragma once
// Memory and CPU used by the Hurbex process itself, read from Windows.
// Used by the benchmark (hurbex.exe --demo --bench) to check the budgets of AGENTS.md.

#include <cstdint>

namespace hurbex {

struct ProcessSnapshot {
    std::uint64_t workingSetBytes = 0;     // RAM really in use now ("Memory" column of the Task Manager)
    std::uint64_t peakWorkingSetBytes = 0; // highest working set since the start
    std::uint64_t privateBytes = 0;        // memory reserved for Hurbex only (commit charge)
    double cpuSeconds = 0.0;               // CPU time used since the start (user + kernel, all threads)
};

[[nodiscard]] ProcessSnapshot currentProcessSnapshot();

// Number of logical processors: CPU % of the Task Manager = CPU time / (wall time × this number).
[[nodiscard]] unsigned logicalProcessorCount();

// Refresh rate of the main screen in Hz (60 if Windows does not say).
[[nodiscard]] int screenRefreshRate();

} // namespace hurbex
