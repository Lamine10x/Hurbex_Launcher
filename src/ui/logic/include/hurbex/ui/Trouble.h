#pragma once
// Rules of the "difficult cases" (design/captures/Etats.png): when Hurbex shows a help card
// instead of failing silently. Pure functions (no disk access): the view-models ask the
// disk on a worker thread and use these rules to decide what to show.

#include "hurbex/core/Game.h"
#include "hurbex/core/Session.h"

#include <chrono>
#include <filesystem>

namespace hurbex {

// A session shorter than this probably means the game crashed at start-up.
inline constexpr std::chrono::seconds kQuickExitLimit{30};

// The file or folder whose absence means "executable not found": the executable when Hurbex
// starts it itself, otherwise the install folder. Empty when there is nothing to check
// (games started through a store link without a known folder, demo games).
[[nodiscard]] std::filesystem::path pathToCheck(const Game& game);

// True when the game closed so fast that it probably did not start correctly.
[[nodiscard]] bool closedRightAway(const Session& session);

} // namespace hurbex
