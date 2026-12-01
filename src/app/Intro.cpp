#include "Intro.h"

#include "GamepadWaker.h"
#include "RmlUi_Backend.h"
#include "hurbex/ui/ElementVideo.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/ElementDocument.h>
#include <RmlUi/Core/EventListener.h>

#include <Windows.h>
#include <Xinput.h>

#include <chrono>
#include <thread>

namespace hurbex::app {
namespace {

using Clock = std::chrono::steady_clock;
constexpr auto kLongest = std::chrono::seconds(30);       // a safety: the intro never holds Hurbex longer
constexpr auto kNoPicture = std::chrono::seconds(3);      // no new picture for that long: the video is stuck
constexpr WORD kSkipButtons = XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B | XINPUT_GAMEPAD_START | XINPUT_GAMEPAD_BACK;

// A key or a click on the intro skips it.
class SkipOnPress final : public Rml::EventListener {
public:
    void ProcessEvent(Rml::Event&) override { pressed = true; }
    bool pressed = false;
};

// The controller buttons held now (any of the four slots).
WORD heldButtons() {
    WORD held = 0;
    for (DWORD slot = 0; slot < XUSER_MAX_COUNT; ++slot) {
        XINPUT_STATE state{};
        if (XInputGetState(slot, &state) == ERROR_SUCCESS) {
            held |= state.Gamepad.wButtons;
        }
    }
    return held;
}

void drawFrame(Rml::Context& context) {
    context.Update();
    Backend::BeginFrame();
    context.Render();
    Backend::PresentFrame();
}

} // namespace

bool playIntro(Rml::Context& context, const std::string& screenFile, const std::filesystem::path& video, bool sound,
               IVideoPlayer& player) {
    std::error_code error;
    if (!std::filesystem::exists(video, error)) {
        return true; // no intro shipped: straight to the logo
    }
    Rml::ElementDocument* doc = context.LoadDocument(screenFile);
    if (doc == nullptr) {
        return true;
    }
    auto* picture = dynamic_cast<ElementVideo*>(doc->GetElementById("intro-video"));
    SkipOnPress skip;
    doc->AddEventListener(Rml::EventId::Keydown, &skip);
    doc->AddEventListener(Rml::EventId::Mousedown, &skip);
    doc->Show();
    bool windowOpen = Backend::ProcessEvents(&context, nullptr, false); // the window's real size first
    drawFrame(context); // black at once: the first frame comes before the video is decoded

    if (picture != nullptr && windowOpen && player.play(video, sound)) {
        // A button already held when Hurbex starts (launched from a controller) does not skip it:
        // only a new press does.
        WORD before = heldButtons();
        const auto start = Clock::now();
        auto lastPicture = start;
        VideoFrame frame;
        while (true) {
            windowOpen = Backend::ProcessEvents(&context, nullptr, false);
            if (!windowOpen || skip.pressed) {
                break;
            }
            const WORD held = ownsForegroundWindow() ? heldButtons() : WORD{0};
            if ((held & ~before & kSkipButtons) != 0) {
                break;
            }
            before = held;
            const auto now = Clock::now();
            if (player.nextFrame(frame)) {
                picture->setFrame(frame);
                lastPicture = now;
                drawFrame(context);
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(4)); // between two pictures (24 a second)
            }
            if (player.finished() || now - lastPicture > kNoPicture || now - start > kLongest) {
                break;
            }
        }
    }
    player.stop();
    doc->RemoveEventListener(Rml::EventId::Keydown, &skip);
    doc->RemoveEventListener(Rml::EventId::Mousedown, &skip);
    doc->Close();
    context.Update(); // the document leaves now, before the logo comes
    return windowOpen;
}

} // namespace hurbex::app
