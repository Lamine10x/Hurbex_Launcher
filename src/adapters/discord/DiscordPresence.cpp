#include "hurbex/adapters/DiscordPresence.h"

#include <utility>

namespace hurbex {

DiscordPresence::DiscordPresence(std::string applicationId) : applicationId_(std::move(applicationId)) {}

void DiscordPresence::setPlaying(const std::string& gameName) {
    (void)gameName; // TODO (semaine 7) : handshake + SET_ACTIVITY sur le tube discord-ipc-0
}

void DiscordPresence::clear() {}

} // namespace hurbex
