#pragma once
// Bibliothèque : réunit les jeux installés de toutes les plateformes,
// garde les choix du joueur (favori, masqué, ordre) et prévient quand un jeu
// apparaît ou disparaît.

#include "hurbex/core/EventBus.h"
#include "hurbex/core/Game.h"
#include "hurbex/core/PlatformRegistry.h"
#include "hurbex/core/ports/IStorage.h"
#include "hurbex/library/LibraryQuery.h"

#include <cstddef>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace hurbex {

struct LibraryFilter {
    bool favoritesOnly = false;
    bool showHidden = false; // filtre « Masqués · N »
    LibrarySort sort = LibrarySort::AToZ;
    std::string search;                  // name contains this text (case and accents ignored)
    const GameStatsById* stats = nullptr; // needed by the Playtime and LastPlayed sorts
    bool allPlatforms = false; // also the games of the platforms excluded by the player
};

class LibraryService {
public:
    LibraryService(PlatformRegistry& platforms, IStorage& storage, EventBus& bus);

    // Charge la base locale (instantané, au démarrage).
    void loadFromStorage();

    // Relit les fichiers des plateformes. À appeler hors du fil de l'interface.
    void refresh();

    [[nodiscard]] std::vector<Game> games(const LibraryFilter& filter = {}) const;
    [[nodiscard]] std::optional<Game> find(const GameId& id) const;
    [[nodiscard]] std::size_t hiddenCount() const;

    void setFavorite(const GameId& id, bool favorite);
    void setHidden(const GameId& id, bool hidden);
    // Glisser-déposer d'une carte : place le jeu à la position donnée (« Ma disposition »).
    void moveTo(const GameId& id, std::size_t newIndex);
    // A card dropped on another one: the game takes the place of `target` (the games in
    // between shift by one). Works with any filter: the order is the one of all visible games.
    void moveToPlaceOf(const GameId& id, const GameId& target);

    // Platforms the player removed from the library (Platforms screen, "include in my library").
    // Their games stay known (page, sessions, notes) but are left out of games().
    void setExcludedPlatforms(std::vector<PlatformId> platforms);
    [[nodiscard]] std::vector<PlatformId> excludedPlatforms() const;

private:
    Game* findLocked(const GameId& id);
    std::vector<Game*> layoutOrderLocked();
    static void placeLocked(std::vector<Game*>& order, const GameId& id, std::size_t newIndex,
                            std::vector<Game>& changed);

    PlatformRegistry& platforms_;
    IStorage& storage_;
    EventBus& bus_;
    mutable std::mutex mutex_;
    std::mutex refreshMutex_; // two scans (start-up + folder watcher) never run at the same time
    std::vector<Game> games_;
    std::vector<PlatformId> excluded_;
};

} // namespace hurbex
