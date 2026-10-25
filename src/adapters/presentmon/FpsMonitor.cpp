#include "hurbex/adapters/FpsMonitor.h"

namespace hurbex {

// TODO (semaine 6) : intégrer PresentMon (MIT) comme session ETW « temps réel » filtrée sur le processus.

bool FpsMonitor::start(std::uint32_t processId) {
    (void)processId;
    return false;
}

std::optional<FpsStats> FpsMonitor::stop() { return std::nullopt; }

std::optional<double> FpsMonitor::current() const { return std::nullopt; }

} // namespace hurbex
