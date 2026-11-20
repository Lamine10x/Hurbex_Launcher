#pragma once
// Small rules of the home screen (design/ecrans/Main.dc.html): the "03 / 28" counter, the
// frame rate verdict of the last session, and the timing of the "Random" dice.
// Pure functions (no RmlUi, no Windows), unit-tested in tests/test_home_sheet.cpp.

#include <optional>
#include <string>

namespace hurbex {

// "03 / 28": the position of the selected game (counted from 1) and the number of games,
// each on at least two digits. An empty list gives "00 / 00".
[[nodiscard]] std::string formatCounter(int position, int total);

// Was the last session smooth? Yes when the 1 % lows stay at 60 % or more of the average
// frame rate (no big stutters). Without the 1 % lows, the average alone cannot tell: steady.
[[nodiscard]] bool steadyFrames(double averageFps, std::optional<double> onePercentLowFps);

// The dice moves the selection one game at a time, fast, then slows down like a wheel and
// stops on another game. Every other game has the same chance; with few games the wheel
// goes round once more, so it always makes at least 8 moves. `random` is any random number;
// a list of fewer than 2 games gives 0 (nothing to choose).
[[nodiscard]] int diceMoves(int gameCount, unsigned random);
// Time in seconds from the start of the roll to move number `move` (counted from 1) out of
// `moves`: 35 ms per move, plus a slow-down on the last 8 moves (6 ms × 8², 7², … 1²).
// About 3 seconds for 50 games.
[[nodiscard]] double diceMoveTime(int move, int moves);

// A card under the mouse leans toward it (mockup: up to 7 degrees) and a light spot follows
// the mouse. `x` and `y` are the mouse position on the card, from 0 to 1 (0.5 = centre);
// wide cards lean less sideways (factor 320 / width). Angles in degrees, spot in percent.
struct CardTilt {
    float rotateX = 0; // top toward the viewer when the mouse is at the top
    float rotateY = 0;
    float spotX = 50;
    float spotY = 50;
};
[[nodiscard]] CardTilt cardTilt(float x, float y, float widthDp);

// A long description cut for the home sheet: at most `maxChars` characters (UTF-8 safe), at the
// end of a word, with "…" when something was cut.
[[nodiscard]] std::string shortText(const std::string& text, std::size_t maxChars);

// Easter egg: the Konami code (up up down down left right left right B A) on the home screen.
enum class KonamiKey { Up, Down, Left, Right, B, A, Other };
class KonamiCode {
public:
    // Gives the next key; true when it completes the code (then it starts again).
    bool feed(KonamiKey key);
    // Keys of the code already typed in a row (0 to 9).
    [[nodiscard]] int progress() const { return progress_; }

private:
    int progress_ = 0;
};

} // namespace hurbex
