#include "hurbex/library/LibraryService.h"

#include "hurbex/core/Events.h"

#include <algorithm>
#include <unordered_map>

namespace hurbex {

LibraryService::LibraryService(PlatformRegistry& platforms, IStorage& storage, EventBus& bus)
    : platforms_(platforms), storage_(storage), bus_(bus) {}

void LibraryService::loadFromStorage() {
    auto loaded = storage_.loadGames();
    std::scoped_lock lock(mutex_);
    games_ = std::move(loaded);
}

void LibraryService::refresh() {
    std::scoped_lock scan(refreshMutex_);
    // 1. Ce que les plateformes voient maintenant (lecture des fichiers locaux).
    std::vector<Game> detected;
    for (const auto& platform : platforms_.all()) {
        if (!platform->isInstalled()) {
            continue;
        }
        auto found = platform->detect();
        detected.insert(detected.end(), std::make_move_iterator(found.begin()),
                        std::make_move_iterator(found.end()));
    }

    std::vector<Game> added;
    std::vector<GameId> removed;
    std::vector<GameId> needUpdate;
    std::vector<Game> toSave;
    {
        std::scoped_lock lock(mutex_);
        std::unordered_map<GameId, const Game*> previous;
        for (const auto& g : games_) {
            previous.emplace(g.id, &g);
        }

        std::vector<Game> merged;
        merged.reserve(detected.size());
        for (auto& g : detected) {
            if (const auto it = previous.find(g.id); it != previous.end()) {
                // Le jeu existait : on garde les choix du joueur.
                const Game& old = *it->second;
                g.favorite = old.favorite;
                g.hidden = old.hidden;
                g.customOrder = old.customOrder;
                if (g.name.empty()) {
                    g.name = old.name;
                }
                if (g.needsUpdate && !old.needsUpdate) {
                    needUpdate.push_back(g.id);
                }
                previous.erase(it);
            } else {
                added.push_back(g);
                if (g.needsUpdate) {
                    needUpdate.push_back(g.id);
                }
            }
            merged.push_back(g);
        }
        for (const auto& [id, game] : previous) {
            removed.push_back(id);
        }
        games_ = std::move(merged);
        toSave = games_;
    }

    // 2. Base locale et événements, hors du verrou.
    for (const auto& g : toSave) {
        storage_.upsertGame(g);
    }
    for (const auto& id : removed) {
        storage_.removeGame(id); // les sessions restent : le temps de jeu est gardé
        bus_.publish(events::JeuRetire{id});
    }
    for (auto& g : added) {
        bus_.publish(events::JeuDetecte{std::move(g)});
    }
    for (auto& id : needUpdate) {
        bus_.publish(events::MiseAJourRequise{std::move(id)});
    }
}

std::vector<Game> LibraryService::games(const LibraryFilter& filter) const {
    std::vector<Game> out;
    {
        std::scoped_lock lock(mutex_);
        for (const auto& g : games_) {
            if (g.hidden != filter.showHidden) {
                continue;
            }
            if (filter.favoritesOnly && !g.favorite) {
                continue;
            }
            if (!filter.allPlatforms && std::ranges::find(excluded_, g.platform) != excluded_.end()) {
                continue;
            }
            out.push_back(g);
        }
    }
    static const GameStatsById kNoStats;
    sortGames(out, filter.sort, filter.stats != nullptr ? *filter.stats : kNoStats);
    if (!filter.search.empty()) {
        out = filterByName(std::move(out), filter.search);
    }
    return out;
}

std::optional<Game> LibraryService::find(const GameId& id) const {
    std::scoped_lock lock(mutex_);
    for (const auto& g : games_) {
        if (g.id == id) {
            return g;
        }
    }
    return std::nullopt;
}

void LibraryService::setExcludedPlatforms(std::vector<PlatformId> platforms) {
    std::scoped_lock lock(mutex_);
    excluded_ = std::move(platforms);
}

std::vector<PlatformId> LibraryService::excludedPlatforms() const {
    std::scoped_lock lock(mutex_);
    return excluded_;
}

std::size_t LibraryService::hiddenCount() const {
    std::scoped_lock lock(mutex_);
    return static_cast<std::size_t>(std::ranges::count_if(games_, [](const Game& g) { return g.hidden; }));
}

Game* LibraryService::findLocked(const GameId& id) {
    for (auto& g : games_) {
        if (g.id == id) {
            return &g;
        }
    }
    return nullptr;
}

void LibraryService::setFavorite(const GameId& id, bool favorite) {
    std::optional<Game> changed;
    {
        std::scoped_lock lock(mutex_);
        if (Game* g = findLocked(id)) {
            g->favorite = favorite;
            changed = *g;
        }
    }
    if (changed) {
        storage_.upsertGame(*changed);
    }
}

void LibraryService::setHidden(const GameId& id, bool hidden) {
    std::optional<Game> changed;
    {
        std::scoped_lock lock(mutex_);
        if (Game* g = findLocked(id)) {
            g->hidden = hidden;
            changed = *g;
        }
    }
    if (changed) {
        storage_.upsertGame(*changed);
    }
}

std::vector<Game*> LibraryService::layoutOrderLocked() {
    // Current "My layout" order of the visible games: placed games first, then by name.
    std::vector<Game*> order;
    for (auto& g : games_) {
        if (!g.hidden) {
            order.push_back(&g);
        }
    }
    std::ranges::stable_sort(order, [](const Game* a, const Game* b) {
        const bool aPlaced = a->customOrder >= 0;
        const bool bPlaced = b->customOrder >= 0;
        if (aPlaced != bPlaced) {
            return aPlaced;
        }
        if (aPlaced && a->customOrder != b->customOrder) {
            return a->customOrder < b->customOrder;
        }
        return a->name < b->name;
    });
    return order;
}

void LibraryService::placeLocked(std::vector<Game*>& order, const GameId& id, std::size_t newIndex,
                                 std::vector<Game>& changed) {
    const auto it = std::ranges::find_if(order, [&](const Game* g) { return g->id == id; });
    if (it == order.end()) {
        return;
    }
    Game* moving = *it;
    order.erase(it);
    newIndex = std::min(newIndex, order.size());
    order.insert(order.begin() + static_cast<std::ptrdiff_t>(newIndex), moving);
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (order[i]->customOrder != static_cast<int>(i)) {
            order[i]->customOrder = static_cast<int>(i);
            changed.push_back(*order[i]);
        }
    }
}

void LibraryService::moveTo(const GameId& id, std::size_t newIndex) {
    std::vector<Game> changed;
    {
        std::scoped_lock lock(mutex_);
        auto order = layoutOrderLocked();
        placeLocked(order, id, newIndex, changed);
    }
    for (const auto& g : changed) {
        storage_.upsertGame(g);
    }
}

void LibraryService::moveToPlaceOf(const GameId& id, const GameId& target) {
    std::vector<Game> changed;
    {
        std::scoped_lock lock(mutex_);
        auto order = layoutOrderLocked();
        const auto it = std::ranges::find_if(order, [&](const Game* g) { return g->id == target; });
        if (it == order.end() || id == target) {
            return;
        }
        placeLocked(order, id, static_cast<std::size_t>(it - order.begin()), changed);
    }
    for (const auto& g : changed) {
        storage_.upsertGame(g);
    }
}

} // namespace hurbex
