#pragma once
// Mesure des FPS du jeu lancé par les traces ETW de Windows (PresentMon), SANS injection.
// Demande d'être dans le groupe « Utilisateurs du journal de performances » : proposé une
// seule fois avec l'accord du joueur ; sinon pas de FPS. (Semaine 6)

#include <cstdint>
#include <optional>

namespace hurbex {

struct FpsStats {
    double average = 0.0;
    double onePercentLow = 0.0;
};

class FpsMonitor {
public:
    bool start(std::uint32_t processId); // false si les droits manquent
    std::optional<FpsStats> stop();       // résultats de la session
    [[nodiscard]] std::optional<double> current() const; // pour le HUD (Maj+F1)
};

} // namespace hurbex
