#pragma once
// Une copie des sauvegardes d'un jeu, faite par Hurbex.

#include "hurbex/core/Types.h"

#include <chrono>
#include <cstdint>
#include <filesystem>

namespace hurbex {

struct SaveCopy {
    GameId game;
    std::chrono::system_clock::time_point createdAt{};
    std::filesystem::path location; // dossier de la copie
    std::uint64_t sizeBytes = 0;
    bool automatic = true;          // après une session (true) ou à la main (false)
};

} // namespace hurbex
