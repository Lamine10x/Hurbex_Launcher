#pragma once
// Prévient quand un processus se termine (fin de partie), sans boucle d'attente :
// Windows rappelle Hurbex sur un fil du système. Repasser par le fil de l'interface ensuite.

#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <vector>

namespace hurbex {

class ProcessWatcher {
public:
    ProcessWatcher();
    ~ProcessWatcher();
    ProcessWatcher(const ProcessWatcher&) = delete;
    ProcessWatcher& operator=(const ProcessWatcher&) = delete;

    // Renvoie false si le processus n'existe plus ou n'est pas accessible.
    bool watch(std::uint32_t processId, std::function<void()> onExit);

    // TODO (semaine 3) : jeux lancés par une plateforme (pas de pid connu) :
    // retrouver le processus du jeu par son dossier d'installation toutes les 2 s.

private:
    struct Watch;
    std::mutex mutex_;
    std::vector<std::unique_ptr<Watch>> watches_;
};

} // namespace hurbex
