#pragma once
// Starting a game while another one runs: the player is asked first (what is not saved in the
// first game would be lost), the first game is asked to close, and the second one starts once it
// is really gone. This class only decides (tested); src/app closes and starts the games.

#include "hurbex/core/Game.h"
#include "hurbex/core/ports/IPlatform.h"

#include <cstdint>
#include <optional>

namespace hurbex {

class SwitchGame {
public:
    enum class State : std::uint8_t {
        Hidden,
        Ask,     // "Close A and start B?"
        Closing, // A was asked to close: waiting for it
        Stuck,   // A is still there: go back to it, force it, or give up
    };
    // What to start once the running game is closed.
    struct Wanted {
        Game game;
        LaunchOptions options;
    };

    void ask(GameId running, Wanted wanted);
    // The player said yes (close it) or, when stuck, "force it". The number names this wait: it
    // comes back with timeUp(), so that an old timer changes nothing. Empty: nothing to confirm.
    [[nodiscard]] std::optional<std::uint64_t> confirm();
    // The wait `attempt` is over and the game is still there.
    void timeUp(std::uint64_t attempt);
    // This game has ended. Gives what to start, only when it is the one being closed.
    [[nodiscard]] std::optional<Wanted> ended(const GameId& id);
    // The player gives up: nothing will start.
    void cancel();

    [[nodiscard]] State state() const { return state_; }
    [[nodiscard]] const GameId& running() const { return running_; }
    [[nodiscard]] const Wanted& wanted() const { return wanted_; }
    // Is this game closing to leave its place? (its end shows no recap)
    [[nodiscard]] bool isClosing(const GameId& id) const {
        return (state_ == State::Closing || state_ == State::Stuck) && id == running_;
    }

private:
    State state_ = State::Hidden;
    GameId running_;
    Wanted wanted_;
    std::uint64_t attempt_ = 0;
};

} // namespace hurbex
