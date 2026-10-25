#pragma once
// Statut Discord « Joue à X · via Hurbex » (F-NO-06), désactivable.
// Par le tube local de Discord (\\.\pipe\discord-ipc-0) avec l'identifiant PUBLIC de
// l'application Discord : aucune clé secrète. (Semaine 7)

#include <string>

namespace hurbex {

class DiscordPresence {
public:
    explicit DiscordPresence(std::string applicationId);
    void setPlaying(const std::string& gameName);
    void clear();

private:
    std::string applicationId_;
};

} // namespace hurbex
