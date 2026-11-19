#pragma once
// Programs started with Windows, read from the registry (implements IStartupEntries).
//   HKCU\Software\Microsoft\Windows\CurrentVersion\Run                       (this user: can be changed)
//   HKLM\Software\Microsoft\Windows\CurrentVersion\Run (+ WOW6432Node)       (all users: read only)
//   ...\Explorer\StartupApproved\Run : first byte 2 = on, 3 = off (what the Task Manager writes)
// setEnabled() writes ONLY the StartupApproved value of the current user, exactly like the
// Task Manager does; the Run entry itself is never touched. It is called only when the player
// asks for it (never automatically).

#include "hurbex/core/ports/IStartupEntries.h"

namespace hurbex {

class StartupEntries final : public IStartupEntries {
public:
    [[nodiscard]] std::vector<StartupEntry> list() const override;
    bool setEnabled(const std::string& id, bool enabled) override;
};

} // namespace hurbex
