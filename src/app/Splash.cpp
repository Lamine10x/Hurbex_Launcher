#include "Splash.h"

#include "RmlUi_Backend.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/ElementDocument.h>

#include <thread>

namespace hurbex {
namespace {

// How long the logo takes to appear and to disappear (ui/styles/splash.rcss has the same values).
float fadeSeconds(AnimationLevel level) {
    switch (level) {
    case AnimationLevel::Full: return 0.30F;
    case AnimationLevel::Reduced: return 0.14F;
    case AnimationLevel::None: return 0.0F;
    }
    return 0.0F;
}

void drawFrame(Rml::Context& context) {
    context.Update();
    Backend::BeginFrame();
    context.Render();
    Backend::PresentFrame();
}

} // namespace

void Splash::show(Rml::Context& context, const std::string& file, AnimationLevel level) {
    level_ = level;
    doc_ = context.LoadDocument(file);
    if (doc_ == nullptr) {
        return; // no start-up screen: Hurbex still starts
    }
    doc_->SetClass("anim-reduced", level == AnimationLevel::Reduced);
    doc_->SetClass("anim-none", level == AnimationLevel::None);
    doc_->Show();
    // The window was just maximised: its real size reaches the context through the messages.
    Backend::ProcessEvents(&context, nullptr, false);
    drawFrame(context); // the logo, still transparent: the fade-in starts from here
    doc_->SetClass("in", true);
    const auto start = Clock::now();
    const auto length = std::chrono::duration<float>(fadeSeconds(level));
    do {
        Backend::ProcessEvents(&context, nullptr, false); // Windows must see the window respond
        drawFrame(context);
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    } while (Clock::now() - start < length);
    drawFrame(context); // the last frame, fully visible, stays on screen while Hurbex loads
}

void Splash::finish() {
    if (doc_ == nullptr) {
        return;
    }
    if (level_ == AnimationLevel::None) {
        doc_->Close();
        doc_ = nullptr;
        return;
    }
    doc_->PullToFront(); // the screens were loaded after it: back above them for the fade-out
    doc_->SetClass("out", true);
    fading_ = true;
    fadeStart_ = Clock::now();
}

void Splash::afterUpdate() {
    if (doc_ == nullptr || !fading_) {
        return;
    }
    const auto over = std::chrono::duration<float>(fadeSeconds(level_) + 0.15F);
    if (Clock::now() - fadeStart_ >= over) {
        doc_->Close(); // removed at the next update of the context
        doc_ = nullptr;
        fading_ = false;
    }
}

} // namespace hurbex
