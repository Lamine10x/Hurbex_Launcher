#pragma once
// Port "programs started with Windows" (the Startup tab of the Task Manager).
// Implemented by src/adapters/windows (registry Run keys + StartupApproved), faked in tests.
//
// Turning an entry off works like the Task Manager: the entry stays where it is and is
// only marked "disabled", so it can always be turned back on. Nothing is ever deleted.

#include <string>
#include <vector>

namespace hurbex {

struct StartupEntry {
    std::string id;       // stable id, e.g. "HKCU\\Run\\Steam"
    std::string name;     // value name in the Run key ("Steam")
    std::string command;  // what Windows runs ("C:\...\steam.exe" -silent)
    bool enabled = true;
    bool canChange = true; // false for entries of all users (need administrator rights: Hurbex never asks)
};

class IStartupEntries {
public:
    virtual ~IStartupEntries() = default;

    [[nodiscard]] virtual std::vector<StartupEntry> list() const = 0;

    // Turns an entry on or off. Returns false if it does not exist or cannot be changed.
    virtual bool setEnabled(const std::string& id, bool enabled) = 0;
};

} // namespace hurbex
