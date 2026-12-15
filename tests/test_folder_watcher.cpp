// Tests of the Windows folder watcher (src/adapters/windows/FolderWatcher.cpp) on a real
// temporary folder: Windows really sends the change notifications.
#include "TempDir.h"
#include "hurbex/adapters/FolderWatcher.h"

#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <chrono>
#include <string>
#include <thread>

using namespace hurbex;
using namespace std::chrono_literals;

namespace {

// Waits until `count` reaches `expected` (or the time is up).
bool waitFor(const std::atomic<int>& count, int expected, std::chrono::milliseconds timeout) {
    const auto end = std::chrono::steady_clock::now() + timeout;
    while (count.load() < expected && std::chrono::steady_clock::now() < end) {
        std::this_thread::sleep_for(10ms);
    }
    return count.load() >= expected;
}

} // namespace

TEST_CASE("Folder watcher: a burst of changes gives one call") {
    const test::TempDir dir;
    std::atomic<int> calls{0};
    FolderWatcher watcher(200ms);
    watcher.watch({dir.path()}, [&calls] { ++calls; });
    // The thread starts watching a little after watch() returns, later on a busy PC: create a
    // new file (a name change; an edited file is not watched) until a first call shows it is
    // watching, let that group end, then count from zero.
    for (int i = 0; i < 20 && calls.load() == 0; ++i) {
        dir.write("warm-up-" + std::to_string(i) + ".txt", "x");
        waitFor(calls, 1, 500ms);
    }
    REQUIRE(calls.load() >= 1);
    std::this_thread::sleep_for(400ms);
    calls = 0;

    dir.write("New Game/game.exe", "MZ");    // a folder and a file
    dir.write("New Game/data/level1.pak", "x");
    dir.write("Other Game/other.exe", "MZ");
    REQUIRE(waitFor(calls, 1, 3s));
    std::this_thread::sleep_for(400ms);
    CHECK(calls.load() == 1); // grouped: one rescan, not one per file

    std::filesystem::remove_all(dir.path() / "Other Game"); // a game deleted later: a new call
    CHECK(waitFor(calls, 2, 3s));
}

TEST_CASE("Folder watcher: stop, missing folder, nothing to watch") {
    const test::TempDir dir;
    std::atomic<int> calls{0};
    FolderWatcher watcher(100ms);
    watcher.watch({dir.path() / "does-not-exist"}, [&calls] { ++calls; });
    watcher.watch({}, [&calls] { ++calls; });
    watcher.watch({dir.path()}, [&calls] { ++calls; });
    watcher.stop();
    watcher.stop(); // twice: no problem
    dir.write("After/stop.exe", "MZ");
    std::this_thread::sleep_for(300ms);
    CHECK(calls.load() == 0); // stopped: no call
}
