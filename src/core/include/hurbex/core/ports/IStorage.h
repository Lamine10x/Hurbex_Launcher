#pragma once
// Port « stockage » : la base locale. Implémenté par src/adapters/sqlite.

#include "hurbex/core/Game.h"
#include "hurbex/core/SaveCopy.h"
#include "hurbex/core/Session.h"

#include <optional>
#include <string>
#include <vector>

namespace hurbex {

class IStorage {
public:
    virtual ~IStorage() = default;

    virtual std::vector<Game> loadGames() = 0;
    virtual void upsertGame(const Game& game) = 0;
    virtual void removeGame(const GameId& id) = 0;

    virtual void addSession(const Session& session) = 0;
    virtual std::vector<Session> sessionsFor(const GameId& id) = 0;

    virtual void addSaveCopy(const SaveCopy& copy) = 0;
    virtual std::vector<SaveCopy> saveCopiesFor(const GameId& id) = 0;

    virtual std::optional<std::string> setting(const std::string& key) = 0;
    virtual void setSetting(const std::string& key, const std::string& value) = 0;
};

} // namespace hurbex
