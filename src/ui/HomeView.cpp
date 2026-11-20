#include "hurbex/ui/HomeView.h"

#include "hurbex/ui/MenuPlacement.h"

#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/ElementDocument.h>
#include <RmlUi/Core/Property.h>
#include <RmlUi/Core/ScrollTypes.h>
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

void HomeView::revealSelected() { revealPending_ = true; }

void HomeView::focusNewCollection() { focusCollectionPending_ = true; }

void HomeView::placeMenu(float x, float y, bool atSelectedCard) {
    menuPending_ = true;
    menuX_ = x;
    menuY_ = y;
    menuAtSelected_ = atSelectedCard;
}

void HomeView::afterUpdate() {
    if (!later_.empty()) {
        auto work = std::move(later_);
        later_.clear();
        for (auto& w : work) {
            w();
        }
        document_.GetContext()->Update(); // shows the result in this very frame
    }
    if (menuPending_) {
        // The menu exists and has its size only after the update: place it now, then update
        // again so that this very frame shows it at the right place.
        menuPending_ = false;
        Rml::Element* menu = document_.GetElementById("card-menu");
        if (menu != nullptr) {
            if (menuAtSelected_) {
                if (Rml::Element* card = document_.QuerySelector(".card.selected")) {
                    const auto at = card->GetAbsoluteOffset(Rml::BoxArea::Border);
                    const auto cardSize = card->GetBox().GetSize(Rml::BoxArea::Border);
                    menuX_ = at.x + cardSize.x * 0.5F;
                    menuY_ = at.y + cardSize.y * 0.3F;
                }
            }
            const auto size = menu->GetBox().GetSize(Rml::BoxArea::Border);
            const auto window = document_.GetContext()->GetDimensions();
            const MenuBox placed = hurbex::placeMenu({menuX_, menuY_, size.x, size.y},
                                                     {0, 0, static_cast<float>(window.x), static_cast<float>(window.y)},
                                                     8.0F * document_.GetContext()->GetDensityIndependentPixelRatio());
            menu->SetProperty(Rml::PropertyId::Left, Rml::Property(placed.x, Rml::Unit::PX));
            menu->SetProperty(Rml::PropertyId::Top, Rml::Property(placed.y, Rml::Unit::PX));
            document_.GetContext()->Update();
        }
    }
    if (focusCollectionPending_) {
        focusCollectionPending_ = false;
        if (Rml::Element* input = document_.GetElementById("new-collection")) {
            input->Focus();
        }
    }
    if (!revealPending_) {
        return;
    }
    revealPending_ = false;
    if (Rml::Element* card = document_.QuerySelector("#grid .card.selected")) {
        card->ScrollIntoView(Rml::ScrollIntoViewOptions(Rml::ScrollAlignment::Nearest, Rml::ScrollAlignment::Nearest));
    }
}

void HomeView::focusSearch(bool focus) {
    Rml::Element* input = document_.GetElementById("search-input");
    if (input == nullptr) {
        return;
    }
    if (focus) {
        input->Focus();
    } else {
        input->Blur();
        document_.Focus(); // the keyboard goes back to the screen (arrows, letters…)
    }
}

} // namespace hurbex
