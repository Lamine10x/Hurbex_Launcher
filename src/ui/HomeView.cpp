#include "hurbex/ui/HomeView.h"

#include "hurbex/ui/MenuPlacement.h"

#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/Core.h>
#include <RmlUi/Core/SystemInterface.h>
#include <RmlUi/Core/ElementDocument.h>
#include <RmlUi/Core/Property.h>
#include <RmlUi/Core/ScrollTypes.h>
#include <RmlUi/Core/Tween.h>

#include <algorithm>
#include <cmath>
#include <format>

namespace hurbex {
namespace {

// Opacity of the ambient glow (0-255). The shade on top of it (home.rcss) keeps
// the edges black, so the screen stays mostly black and white.
constexpr Rml::byte kAmbientAlpha = 150;

// Width of the carousel in the mockup (#cards in home.rcss), in dp.
constexpr float kCarouselWidth = 980.0F;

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

void HomeView::later(float seconds, std::function<void()> work) {
    const double at = Rml::GetSystemInterface()->GetElapsedTime() + seconds;
    const auto place = std::ranges::upper_bound(timed_, at, {}, &Timed::at);
    timed_.insert(place, Timed{at, std::move(work)});
}

void HomeView::fitCarousel() {
    // The cards keep the mockup's places; in a narrower stage the whole carousel is scaled
    // down so that the side cards stay inside it.
    Rml::Element* stage = document_.GetElementById("stage");
    Rml::Element* cards = document_.GetElementById("cards");
    if (stage == nullptr || cards == nullptr) {
        cardsScale_ = 0;
        return;
    }
    const float ratio = document_.GetContext()->GetDensityIndependentPixelRatio();
    const float width = stage->GetClientWidth() / ratio;
    const float scale = width > 0 ? std::min(1.0F, width / kCarouselWidth) : 1.0F;
    if (std::abs(scale - cardsScale_) < 0.005F) {
        return;
    }
    cardsScale_ = scale;
    cards->SetProperty("transform", std::format("scale({:.3f})", scale)); // std::format: always a dot
    document_.GetContext()->Update();
}

void HomeView::afterUpdate() {
    fitCarousel();
    // Timed work that is due (several at once when a frame came late), oldest first.
    const double now = Rml::GetSystemInterface()->GetElapsedTime();
    const auto due = std::ranges::upper_bound(timed_, now, {}, &Timed::at);
    if (due != timed_.begin()) {
        std::vector<Timed> work(std::make_move_iterator(timed_.begin()), std::make_move_iterator(due));
        timed_.erase(timed_.begin(), due);
        for (auto& w : work) {
            later_.push_back(std::move(w.work));
        }
    }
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
                Rml::Element* card = document_.QuerySelector("#stage .cv.selected");
                if (card == nullptr) {
                    card = document_.QuerySelector("#grid .tile.selected");
                }
                if (card != nullptr) {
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
    if (focusSearchPending_) {
        focusSearchPending_ = false; // the box exists only once the search is open (data-if)
        if (Rml::Element* input = document_.GetElementById("search-input")) {
            input->Focus();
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
    if (Rml::Element* card = document_.QuerySelector("#grid .tile.selected")) {
        card->ScrollIntoView(Rml::ScrollIntoViewOptions(Rml::ScrollAlignment::Nearest, Rml::ScrollAlignment::Nearest));
    }
}

void HomeView::focusSearch(bool focus) {
    focusSearchPending_ = focus;
    if (focus) {
        return; // after the next update (afterUpdate), when the box exists
    }
    if (Rml::Element* input = document_.GetElementById("search-input")) {
        input->Blur();
    }
    document_.Focus(); // the keyboard goes back to the screen (arrows, letters…)
}

} // namespace hurbex
