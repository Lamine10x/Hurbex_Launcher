#include "hurbex/ui/HomeView.h"

#include "hurbex/ui/HomeSheet.h"
#include "hurbex/ui/MenuPlacement.h"

#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/Core.h>
#include <RmlUi/Core/SystemInterface.h>
#include <RmlUi/Core/ElementDocument.h>
#include <RmlUi/Core/Event.h>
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

// Transform of a card's face (.in in the carousel, .cover in the grid). Always the same list of
// transforms as in home.rcss, so that RmlUi can interpolate between them.
std::string faceTransform(bool carousel, float rotateX, float rotateY) {
    return carousel ? std::format("rotateX({:.2f}deg) rotateY({:.2f}deg) translateY(-8dp)", rotateX, rotateY)
                    : std::format("rotateX({:.2f}deg) rotateY({:.2f}deg) translateY(-6dp) rotate(-1deg)",
                                  rotateX, rotateY);
}

// The card (.cv or .tile) that contains this element, if any.
Rml::Element* cardOf(Rml::Element* element) {
    for (; element != nullptr; element = element->GetParentNode()) {
        if (element->IsClassSet("cv") || element->IsClassSet("tile")) {
            return element;
        }
    }
    return nullptr;
}

} // namespace

HomeView::HomeView(Rml::ElementDocument& document) : document_(document) {
    document_.AddEventListener(Rml::EventId::Mousemove, this);
    document_.AddEventListener(Rml::EventId::Mouseout, this);
}

HomeView::~HomeView() { detach(); }

void HomeView::detach() {
    if (!attached_) {
        return;
    }
    attached_ = false;
    tilted_.reset();
    document_.RemoveEventListener(Rml::EventId::Mousemove, this);
    document_.RemoveEventListener(Rml::EventId::Mouseout, this);
}

void HomeView::untilt() {
    if (Rml::Element* card = tilted_.get()) {
        // The face (.in, .cover) only loses the tilt. Its decorator is the cover itself, given
        // by the data binding: removing it emptied the card (the cover "disappeared").
        for (const char* part : {".in", ".cover"}) {
            if (Rml::Element* face = card->QuerySelector(part)) {
                face->RemoveProperty(Rml::PropertyId::Transform);
            }
        }
        // The light spot is drawn only while the card leans.
        if (Rml::Element* spot = card->QuerySelector(".spot")) {
            spot->RemoveProperty(Rml::PropertyId::Decorator);
        }
    }
    tilted_.reset();
}

void HomeView::ProcessEvent(Rml::Event& event) {
    Rml::Context* context = document_.GetContext();
    // Only with "Full" animations, and not while a card is being dragged.
    if (context == nullptr || document_.IsClassSet("anim-reduced") || document_.IsClassSet("anim-none") ||
        document_.IsClassSet("settling")) {
        untilt();
        return;
    }
    Rml::Element* card = cardOf(context->GetHoverElement());
    if (card != tilted_.get()) {
        untilt();
    }
    if (card == nullptr || event.GetId() != Rml::EventId::Mousemove) {
        return;
    }
    const bool carousel = card->IsClassSet("cv");
    Rml::Element* face = card->QuerySelector(carousel ? ".in" : ".cover");
    if (face == nullptr) {
        return;
    }
    // The mouse on the card's own plane (the cards of the carousel are turned in 3D).
    Rml::Vector2f point(event.GetParameter<float>("mouse_x", 0.0F), event.GetParameter<float>("mouse_y", 0.0F));
    if (!face->Project(point)) {
        return;
    }
    const Rml::Vector2f origin = face->GetAbsoluteOffset(Rml::BoxArea::Border);
    const Rml::Vector2f size = face->GetBox().GetSize(Rml::BoxArea::Border);
    if (size.x <= 0 || size.y <= 0) {
        return;
    }
    const float ratio = context->GetDensityIndependentPixelRatio();
    const CardTilt tilt = cardTilt((point.x - origin.x) / size.x, (point.y - origin.y) / size.y, size.x / ratio);
    face->SetProperty("transform", faceTransform(carousel, tilt.rotateX, tilt.rotateY));
    if (Rml::Element* spot = face->QuerySelector(".spot")) {
        spot->SetProperty("decorator", std::format("radial-gradient(circle at {:.0f}% {:.0f}%, #ffffff38 0%, #ffffff00 45%)",
                                                   tilt.spotX, tilt.spotY));
    }
    tilted_ = card->GetObserverPtr();
}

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

bool HomeView::fitToolbar() {
    // When the toolbar would take two lines (many collections, a box open, a narrow window),
    // the dice keeps only its icon and the counter steps aside (class "tight", home.rcss).
    Rml::Element* bar = document_.GetElementById("toolbar");
    if (bar == nullptr || bar->GetNumChildren() == 0) {
        return false;
    }
    const float width = bar->GetClientWidth();
    float content = 0; // width of what comes and goes on the left: chips, collection box, search
    bool wrapped = false;
    float firstBottom = -1; // a child starting below the first one's bottom is on a second line
    for (int i = 0; i < bar->GetNumChildren(); ++i) {
        Rml::Element* child = bar->GetChild(i);
        if (!child->IsVisible() || child->GetOffsetWidth() <= 0) {
            continue;
        }
        if (child->IsClassSet("seg") || child->IsClassSet("find") || child->IsClassSet("field") || child->IsClassSet("activity")) {
            content += child->GetOffsetWidth();
        }
        const float top = child->GetAbsoluteTop();
        if (firstBottom < 0) {
            firstBottom = top + child->GetOffsetHeight();
        } else if (top >= firstBottom) {
            wrapped = true;
        }
    }
    if (!tight_ && wrapped) {
        tight_ = true;
        tightWidth_ = width;
        tightContent_ = content;
        bar->SetClass("tight", true);
        return true;
    }
    if (tight_ && (width > tightWidth_ + 1.0F || content < tightContent_ - 1.0F)) {
        tight_ = false; // more room now: try the full toolbar again (tightened back if needed)
        bar->SetClass("tight", false);
        return true;
    }
    return false;
}

void HomeView::afterUpdate() {
    fitCarousel();
    // A change is laid out at once (this frame), then checked again: un-tightened but still
    // too long, it is tightened back before anything is drawn.
    for (int pass = 0; pass < 2 && fitToolbar(); ++pass) {
        document_.UpdateDocument();
    }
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

int HomeView::gridColumns() const {
    // The cards of the first row share the same top: count them.
    Rml::Element* grid = document_.GetElementById("grid");
    if (grid == nullptr) {
        return 1;
    }
    int columns = 0;
    float firstTop = 0;
    for (int i = 0; i < grid->GetNumChildren(); ++i) {
        Rml::Element* tile = grid->GetChild(i);
        if (!tile->IsClassSet("tile")) {
            continue;
        }
        const float top = tile->GetAbsoluteTop();
        if (columns == 0) {
            firstTop = top;
        } else if (top > firstTop + 1.0F) {
            break;
        }
        ++columns;
    }
    return std::max(columns, 1);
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
