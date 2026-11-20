#include "hurbex/ui/Trouble.h"

namespace hurbex {

std::filesystem::path pathToCheck(const Game& game) {
    if (!game.executable.empty()) {
        return game.executable;
    }
    return game.installDir;
}

bool closedRightAway(const Session& session) {
    const auto length = session.duration();
    return length >= std::chrono::seconds(0) && length < kQuickExitLimit;
}

} // namespace hurbex
