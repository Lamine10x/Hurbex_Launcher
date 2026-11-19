#pragma once
// Permet aux autres fils (analyse des jeux, fin de partie, réseau) de demander
// un travail au fil de l'interface, qui est le SEUL à toucher RmlUi.

#include <cstdint>
#include <functional>
#include <mutex>
#include <vector>

namespace hurbex {

class UiDispatcher {
public:
    UiDispatcher();

    // Depuis n'importe quel fil : met le travail en file et réveille la boucle.
    void post(std::function<void()> work);

    // Depuis le fil de l'interface, à chaque tour de boucle.
    // Returns true if some work was run (then the screen may have changed).
    bool drain();

private:
    std::uint32_t uiThreadId_;
    std::mutex mutex_;
    std::vector<std::function<void()>> queue_;
};

} // namespace hurbex
