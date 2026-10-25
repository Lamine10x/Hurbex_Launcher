#pragma once
// Sauvegardes : copie le dossier de sauvegarde d'un jeu, et le restaure.
// RÈGLE : une sauvegarde n'est JAMAIS écrasée sans copie de sécurité.
// L'emplacement des sauvegardes de chaque jeu viendra du manifeste Ludusavi (semaine 6).

#include "hurbex/core/EventBus.h"
#include "hurbex/core/SaveCopy.h"
#include "hurbex/core/ports/IStorage.h"

#include <cstddef>
#include <filesystem>
#include <optional>

namespace hurbex {

class SaveService {
public:
    SaveService(IStorage& storage, EventBus& bus, std::filesystem::path backupRoot);

    // Copie saveDir dans <backupRoot>/<jeu>/<date>. Garde au plus keepCount copies.
    std::optional<SaveCopy> backup(const GameId& game, const std::filesystem::path& saveDir, bool automatic);

    // Restaure une copie : fait d'abord une copie de sécurité de l'état actuel.
    bool restore(const SaveCopy& copy, const std::filesystem::path& saveDir);

    void setKeepCount(std::size_t count) { keepCount_ = count; } // 5, 10 ou 20

private:
    void prune(const GameId& game);

    IStorage& storage_;
    EventBus& bus_;
    std::filesystem::path root_;
    std::size_t keepCount_ = 10;
};

} // namespace hurbex
