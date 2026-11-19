#pragma once
// Fake list of programs started with Windows: changes stay in memory (never the real registry).

#include "hurbex/core/ports/IStartupEntries.h"

#include <algorithm>

namespace hurbex::test {

class FakeStartupEntries final : public IStartupEntries {
public:
    std::vector<StartupEntry> entries;
    int changes = 0;

    [[nodiscard]] std::vector<StartupEntry> list() const override { return entries; }
    bool setEnabled(const std::string& id, bool enabled) override {
        const auto it = std::ranges::find_if(entries, [&](const StartupEntry& e) { return e.id == id; });
        if (it == entries.end() || !it->canChange) {
            return false;
        }
        it->enabled = enabled;
        ++changes;
        return true;
    }
};

} // namespace hurbex::test
