#include "hurbex/ui/HomeView.h"

#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/ElementDocument.h>
#include <RmlUi/Core/Property.h>
#include <RmlUi/Core/Tween.h>

namespace hurbex {
namespace {

// Opacity of the ambient glow (0-255). The shade on top of it (home.rcss) keeps
// the edges black, so the screen stays mostly black and white.
constexpr Rml::byte kAmbientAlpha = 150;

} // namespace

HomeView::HomeView(Rml::ElementDocument& document) : document_(document) {}

void HomeView::showAmbient(Rgb colour, float seconds) {
    Rml::Element* ambient = document_.GetElementById("ambient");
    if (ambient == nullptr) {
        return;
    }
    const Rml::Property target(Rml::Colourb(colour.r, colour.g, colour.b, kAmbientAlpha), Rml::Unit::COLOUR);
    if (seconds <= 0.0F) {
        ambient->SetProperty(Rml::PropertyId::BackgroundColor, target);
        return;
    }
    // Starts from the current colour, even in the middle of another animation.
    ambient->Animate("background-color", target, seconds, Rml::Tween{Rml::Tween::Cubic, Rml::Tween::Out});
}

} // namespace hurbex
