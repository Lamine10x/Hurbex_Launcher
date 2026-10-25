#pragma once
// Base locale SQLite (mode WAL) dans %LOCALAPPDATA%\Hurbex\hurbex.db.
// Implémente IStorage. Un seul objet, utilisé depuis le fil « base de données ».

#include "hurbex/core/ports/IStorage.h"

#include <filesystem>
#include <memory>
#include <mutex>

struct sqlite3;

namespace hurbex {

class SqliteStorage final : public IStorage {
public:
    // ":memory:" pour les tests.
    explicit SqliteStorage(const std::filesystem::path& file);
    ~SqliteStorage() override;
    SqliteStorage(const SqliteStorage&) = delete;
    SqliteStorage& operator=(const SqliteStorage&) = delete;

    std::vector<Game> loadGames() override;
    void upsertGame(const Game& game) override;
    void removeGame(const GameId& id) override;

    void addSession(const Session& session) override;
    std::vector<Session> sessionsFor(const GameId& id) override;

    void addSaveCopy(const SaveCopy& copy) override;
    std::vector<SaveCopy> saveCopiesFor(const GameId& id) override;

    std::optional<std::string> setting(const std::string& key) override;
    void setSetting(const std::string& key, const std::string& value) override;

private:
    void exec(const char* sql);
    void migrate();

    struct Closer {
        void operator()(sqlite3* db) const;
    };
    std::unique_ptr<sqlite3, Closer> db_;
    std::mutex mutex_;
};

} // namespace hurbex
