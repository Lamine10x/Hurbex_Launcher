#include "hurbex/ui/GamepadNavigation.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/ComputedValues.h>
#include <RmlUi/Core/ElementDocument.h>

#include <algorithm>
#include <utility>
#include <vector>

namespace hurbex {
namespace {

using Clock = std::chrono::steady_clock;
constexpr auto kInitialRepeatDelay = std::chrono::milliseconds(320);
constexpr auto kRepeatInterval = std::chrono::milliseconds(125);
// In the carousel, the row and the grid a held D-pad moves one game every 170 ms: the cards finish
// their move instead of piling up (Home switches to its short "fast" motion under 150 ms).
constexpr auto kZoneRepeatInterval = std::chrono::milliseconds(170);
constexpr auto kPageRepeatInterval = std::chrono::milliseconds(250);
constexpr float kScrollSpeed = 1400.0f;                       // pixels per second, right stick held
constexpr std::chrono::duration<float> kMaxScrollStep{0.05f}; // a late frame does not jump the page
constexpr float kPageFraction = 0.85f;                        // a page keeps a little of the previous one

bool canScroll(Rml::Element& element) {
    const auto overflow = element.GetComputedValues().overflow_y();
    return (overflow == Rml::Style::Overflow::Auto || overflow == Rml::Style::Overflow::Scroll) &&
           element.GetScrollHeight() > element.GetClientHeight() + 1.0f && element.IsVisible(true);
}

// The biggest scrollable element of a document (the screen's main list or page).
Rml::Element* largestScrollable(Rml::Element& root, Rml::Element* best = nullptr) {
    if (!root.IsVisible(true)) {
        return best;
    }
    if (canScroll(root) && (best == nullptr || root.GetClientHeight() * root.GetClientWidth() >
                                                   best->GetClientHeight() * best->GetClientWidth())) {
        best = &root;
    }
    for (int i = 0; i < root.GetNumChildren(); ++i) {
        if (Rml::Element* child = root.GetChild(i)) {
            best = largestScrollable(*child, best);
        }
    }
    return best;
}

// What the right stick and the triggers scroll: the scrollable box around the focus, else the
// biggest one of the screen.
Rml::Element* scrollTarget(Rml::Element* focused, Rml::ElementDocument* currentScreen) {
    for (Rml::Element* element = focused; element != nullptr; element = element->GetParentNode()) {
        if (canScroll(*element)) {
            return element;
        }
    }
    return currentScreen != nullptr ? largestScrollable(*currentScreen) : nullptr;
}

bool isTextControl(const Rml::Element& element) {
    const Rml::String& tag = element.GetTagName();
    return tag == "input" || tag == "textarea" || tag == "select";
}

bool isCandidate(const Rml::Element& element) {
    const Rml::String& tag = element.GetTagName();
    return element.HasAttribute("data-event-click") || tag == "input" || tag == "textarea" ||
           tag == "select" || tag == "button";
}

struct Candidate {
    Rml::Element* element;
    FocusRect rect;
};

void collectCandidates(Rml::Element& root, std::vector<Candidate>& candidates) {
    if (isCandidate(root) && root.GetId() != "backdrop" && root.IsVisible(true)) {
        const float width = root.GetOffsetWidth();
        const float height = root.GetOffsetHeight();
        if (width > 1.0f && height > 1.0f) {
            if (!root.HasAttribute("tabindex")) {
                root.SetAttribute("tabindex", 0);
            }
            candidates.push_back({&root, {root.GetAbsoluteLeft(), root.GetAbsoluteTop(), width, height}});
        }
    }

    for (int i = 0; i < root.GetNumChildren(); ++i) {
        if (Rml::Element* child = root.GetChild(i)) {
            collectCandidates(*child, candidates);
        }
    }
}

std::vector<Rml::ElementDocument*> activeDocuments(Rml::Context& context, Rml::ElementDocument* header,
                                                   Rml::ElementDocument* currentScreen,
                                                   Rml::ElementDocument*& lastContentDocument) {
    Rml::ElementDocument* modal = nullptr;
    for (int i = 0; i < context.GetNumDocuments(); ++i) {
        Rml::ElementDocument* document = context.GetDocument(i);
        if (document != nullptr && document->IsModal() && document->IsVisible(true)) {
            modal = document;
        }
    }
    if (modal != nullptr) {
        return {modal};
    }

    Rml::Element* focused = context.GetFocusElement();
    Rml::ElementDocument* focusedDocument = focused != nullptr ? focused->GetOwnerDocument() : nullptr;
    if (focusedDocument != nullptr && focusedDocument != header && focusedDocument->IsVisible(true) &&
        !focusedDocument->IsModal()) {
        lastContentDocument = focusedDocument;
    }
    if (lastContentDocument == nullptr || !lastContentDocument->IsVisible(true)) {
        lastContentDocument = currentScreen != nullptr && currentScreen->IsVisible(true) ? currentScreen : nullptr;
    }
    // A document that covers the others (the session recap, the notifications panel) keeps the
    // controller to itself: the header behind it cannot be reached.
    if (lastContentDocument != nullptr && lastContentDocument->HasAttribute("data-gamepad-exclusive")) {
        return {lastContentDocument};
    }

    std::vector<Rml::ElementDocument*> documents;
    if (lastContentDocument != nullptr) {
        documents.push_back(lastContentDocument);
    }
    if (header != nullptr && header->IsVisible(true) && header != lastContentDocument) {
        documents.push_back(header);
    }
    return documents;
}

std::optional<std::size_t> focusedCandidate(const Rml::Element* focused, const std::vector<Candidate>& candidates) {
    for (const Rml::Element* element = focused; element != nullptr; element = element->GetParentNode()) {
        for (std::size_t i = 0; i < candidates.size(); ++i) {
            if (candidates[i].element == element) {
                return i;
            }
        }
    }
    return std::nullopt;
}

// Where the controller starts on a screen where nothing is chosen yet: the control marked
// data-gamepad-start, else the first one of the screen itself (top left), the header last.
std::optional<std::size_t> startCandidate(const std::vector<Candidate>& candidates, const Rml::ElementDocument* header,
                                          FocusDirection direction) {
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        if (candidates[i].element->HasAttribute("data-gamepad-start")) {
            return i;
        }
    }
    std::vector<FocusRect> rects;
    std::vector<std::size_t> indexes;
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        if (candidates[i].element->GetOwnerDocument() != header) {
            rects.push_back(candidates[i].rect);
            indexes.push_back(i);
        }
    }
    if (rects.empty()) {
        std::vector<FocusRect> all;
        for (const Candidate& candidate : candidates) {
            all.push_back(candidate.rect);
        }
        return nextFocusTarget(all, std::nullopt, direction);
    }
    const auto first = nextFocusTarget(rects, std::nullopt, direction);
    return first ? std::optional<std::size_t>(indexes[*first]) : std::nullopt;
}

void sendDirectionKey(Rml::Context& context, FocusDirection direction) {
    Rml::Input::KeyIdentifier key = Rml::Input::KI_UP;
    switch (direction) {
    case FocusDirection::Up:
        key = Rml::Input::KI_UP;
        break;
    case FocusDirection::Down:
        key = Rml::Input::KI_DOWN;
        break;
    case FocusDirection::Left:
        key = Rml::Input::KI_LEFT;
        break;
    case FocusDirection::Right:
        key = Rml::Input::KI_RIGHT;
        break;
    }
    context.ProcessKeyDown(key, 0);
    context.ProcessKeyUp(key, 0);
}

// What a screen declares in its RML for the controller (home.rml):
// - data-gamepad-arrows="line" or "grid": a part that moves its own selection with the arrow keys
//   (carousel, row, grid). Its items carry data-gamepad-item; the selected one has the class
//   "selected". There the D-pad moves the selection and A plays, as with the keyboard.
// - data-gamepad-trap: an open menu or panel; the controller stays inside it while it is shown.
bool isShown(Rml::Element& element) {
    return element.IsVisible(true) && element.GetOffsetWidth() > 1.0f && element.GetOffsetHeight() > 1.0f;
}

Rml::Element* firstShown(Rml::Element* root, const char* selector) {
    if (root == nullptr) {
        return nullptr;
    }
    Rml::ElementList found;
    root->QuerySelectorAll(found, selector);
    for (Rml::Element* element : found) {
        if (isShown(*element)) {
            return element;
        }
    }
    return nullptr;
}

bool insideItem(const Rml::Element* element) {
    for (; element != nullptr; element = element->GetParentNode()) {
        if (element->HasAttribute("data-gamepad-item")) {
            return true;
        }
    }
    return false;
}

bool modalShown(Rml::Context& context) {
    for (int i = 0; i < context.GetNumDocuments(); ++i) {
        Rml::ElementDocument* document = context.GetDocument(i);
        if (document != nullptr && document->IsModal() && document->IsVisible(true)) {
            return true;
        }
    }
    return false;
}

struct Zone {
    ArrowZone kind = ArrowZone::Line;
    std::vector<FocusRect> rects; // its items, in the screen's order
    std::size_t selected = 0;
};

FocusRect rectOf(Rml::Element& element) {
    return {element.GetAbsoluteLeft(), element.GetAbsoluteTop(), element.GetOffsetWidth(), element.GetOffsetHeight()};
}

// The arrow zone the controller is in, if any: the screen has one, no menu nor modal window is
// open, and the focus is on the screen itself or on one of the zone's items (not on a button).
std::optional<Zone> arrowZone(Rml::Context& context, Rml::ElementDocument* screen) {
    if (screen == nullptr || !screen->IsVisible(true) || modalShown(context) ||
        firstShown(screen, "[data-gamepad-trap]") != nullptr) {
        return std::nullopt;
    }
    Rml::Element* zoneElement = firstShown(screen, "[data-gamepad-arrows]");
    if (zoneElement == nullptr) {
        return std::nullopt;
    }
    const Rml::Element* focused = context.GetFocusElement();
    // Not when a panel or the session screen over it has the focus (its keys are its own).
    const bool onScreen = focused == nullptr || focused == context.GetRootElement() || focused == screen ||
                          (insideItem(focused) && focused->GetOwnerDocument() == screen);
    if (!onScreen) {
        return std::nullopt;
    }
    Zone zone;
    zone.kind = zoneElement->GetAttribute<Rml::String>("data-gamepad-arrows", "line") == "grid" ? ArrowZone::Grid
                                                                                                : ArrowZone::Line;
    Rml::ElementList items;
    zoneElement->QuerySelectorAll(items, "[data-gamepad-item]");
    std::optional<std::size_t> selected;
    for (Rml::Element* item : items) {
        if (!isShown(*item)) {
            continue;
        }
        if (item->IsClassSet("selected")) {
            selected = zone.rects.size();
        }
        zone.rects.push_back(rectOf(*item));
    }
    if (!selected) {
        return std::nullopt; // nothing selected: the controller moves the focus as usual
    }
    zone.selected = *selected;
    return zone;
}

// The controls the controller can reach now: those of an open menu of the screen, else those of
// the active documents (a modal window, else the screen and the header).
std::vector<Candidate> collectActive(Rml::Context& context, Rml::ElementDocument* header,
                                     Rml::ElementDocument* currentScreen, Rml::ElementDocument*& lastContentDocument) {
    std::vector<Candidate> candidates;
    const auto documents = activeDocuments(context, header, currentScreen, lastContentDocument);
    // An open menu or panel of the screen keeps the controller inside it (not over a modal window).
    if (!modalShown(context)) {
        if (Rml::Element* trap = firstShown(currentScreen, "[data-gamepad-trap]")) {
            collectCandidates(*trap, candidates);
            return candidates;
        }
    }
    for (Rml::ElementDocument* document : documents) {
        if (document != nullptr) {
            collectCandidates(*document, candidates);
        }
    }
    return candidates;
}

// The keys of an arrow zone go to the screen's document (its key handler), not to the header.
void focusScreen(Rml::Context& context, Rml::ElementDocument* screen) {
    const Rml::Element* focused = context.GetFocusElement();
    if (screen != nullptr && (focused == nullptr || focused->GetOwnerDocument() != screen)) {
        screen->Focus();
    }
}

} // namespace

bool GamepadNavigation::update(Rml::Context& context, const GamepadButtons& buttons, Clock::time_point now,
                               Rml::ElementDocument* header, Rml::ElementDocument* currentScreen,
                               const std::function<void()>& back) {
    bool changed = false;
    // The focus went elsewhere (a click, another screen, a text box left with B): the glass edge
    // leaves the control the controller had chosen. lastFocus_ is kept: navigation goes on from it.
    if (Rml::Element* chosen = lastFocus_.get(); chosen != nullptr && chosen->IsClassSet("pad-focus") &&
                                                 context.GetFocusElement() != chosen) {
        chosen->SetClass("pad-focus", false);
        changed = true;
    }
    if (buttons.back && !previous_.back) {
        Rml::Element* focused = context.GetFocusElement();
        if (focused != nullptr && isTextControl(*focused)) {
            lastFocus_ = focused->GetObserverPtr(); // the next D-pad press goes on from this box
            focused->Blur();
        } else if (back) {
            back();
        }
        changed = true;
    } else {
        const std::optional<FocusDirection> nextDirection = direction(buttons);
        if (nextDirection.has_value()) {
            if (heldDirection_ != nextDirection) {
                heldDirection_ = nextDirection;
                nextRepeat_ = now + kInitialRepeatDelay;
                moveFocus(context, *nextDirection, header, currentScreen);
                changed = true;
            } else if (now >= nextRepeat_) {
                nextRepeat_ = now + (arrowZone(context, currentScreen) ? kZoneRepeatInterval : kRepeatInterval);
                moveFocus(context, *nextDirection, header, currentScreen);
                changed = true;
            }
        } else {
            heldDirection_.reset();
        }

        if (buttons.confirm && !previous_.confirm) {
            activate(context, header, currentScreen);
            changed = true;
        }
        changed = scroll(context, buttons, now, currentScreen) || changed;
        changed = runCommands(buttons) || changed; // last: a command may change the screen
    }

    previous_ = buttons;
    return changed;
}

bool GamepadNavigation::runCommands(const GamepadButtons& buttons) {
    // One action per press (on the press, not while held).
    const std::pair<bool GamepadButtons::*, std::function<void()> GamepadCommands::*> oneShots[] = {
        {&GamepadButtons::menu, &GamepadCommands::menu},
        {&GamepadButtons::share, &GamepadCommands::notifications},
        {&GamepadButtons::options, &GamepadCommands::settings},
        {&GamepadButtons::search, &GamepadCommands::search},
        {&GamepadButtons::prevScreen, &GamepadCommands::prevScreen},
        {&GamepadButtons::nextScreen, &GamepadCommands::nextScreen},
        {&GamepadButtons::home, &GamepadCommands::home},
        {&GamepadButtons::profile, &GamepadCommands::profile},
    };
    for (const auto& [button, command] : oneShots) {
        if (buttons.*button && !(previous_.*button) && commands_.*command) {
            (commands_.*command)();
            return true; // one command per update: the next may target a screen that no longer exists
        }
    }
    return false;
}

bool GamepadNavigation::scroll(Rml::Context& context, const GamepadButtons& buttons, Clock::time_point now,
                               Rml::ElementDocument* currentScreen) {
    // Right stick: smooth scroll, speed in pixels per second (time based: the loop does not tick at a fixed rate).
    // LT / RT: one page per press, repeated while held.
    const int stick = (buttons.scrollDown ? 1 : 0) - (buttons.scrollUp ? 1 : 0);
    const int page = (buttons.pageDown ? 1 : 0) - (buttons.pageUp ? 1 : 0);
    if (stick == 0) {
        lastScroll_.reset();
    }
    if (page == 0) {
        heldPage_.reset();
    }
    if (stick == 0 && page == 0) {
        return false;
    }

    Rml::Element* target = scrollTarget(context.GetFocusElement(), currentScreen);
    if (target == nullptr) {
        return false;
    }

    float delta = 0.0f;
    if (stick != 0) {
        const auto elapsed = lastScroll_.has_value() ? now - *lastScroll_ : std::chrono::milliseconds(16);
        const float seconds =
            std::min(std::chrono::duration<float>(elapsed).count(), kMaxScrollStep.count());
        delta += static_cast<float>(stick) * kScrollSpeed * seconds;
        lastScroll_ = now;
    }
    if (page != 0 && (heldPage_ != page || now >= nextPageRepeat_)) {
        nextPageRepeat_ = now + (heldPage_ != page ? kInitialRepeatDelay : kPageRepeatInterval);
        heldPage_ = page;
        delta += static_cast<float>(page) * target->GetClientHeight() * kPageFraction;
    }
    if (delta == 0.0f) {
        return stick != 0; // keep the frames coming while the stick is held
    }
    target->SetScrollTop(target->GetScrollTop() + delta);
    return true;
}

void GamepadNavigation::moveFocus(Rml::Context& context, FocusDirection direction, Rml::ElementDocument* header,
                                 Rml::ElementDocument* currentScreen) {
    Rml::Element* focused = context.GetFocusElement();
    if (focused != nullptr && isTextControl(*focused)) {
        // In a text box the arrows move the caret; a slider takes Left / Right. Up and Down leave a
        // one-line box or a slider (a text area keeps them for its lines: B leaves it).
        const bool vertical = direction == FocusDirection::Up || direction == FocusDirection::Down;
        if (focused->GetTagName() == "textarea" || !vertical) {
            sendDirectionKey(context, direction);
            return;
        }
    }

    // In the carousel, the row or the grid: the D-pad moves the selection, like the arrow keys;
    // at the zone's edge it leaves it, toward the nearest control (toolbar, Play button...).
    if (const auto zone = arrowZone(context, currentScreen)) {
        if (arrowStaysInZone(zone->kind, zone->rects, zone->selected, direction)) {
            focusScreen(context, currentScreen);
            sendDirectionKey(context, direction);
            return;
        }
        std::vector<Candidate> outside;
        for (Candidate& candidate : collectActive(context, header, currentScreen, lastContentDocument_)) {
            if (!insideItem(candidate.element)) {
                outside.push_back(candidate);
            }
        }
        std::vector<FocusRect> rects;
        rects.reserve(outside.size() + 1);
        for (const Candidate& candidate : outside) {
            rects.push_back(candidate.rect);
        }
        rects.push_back(zone->rects[zone->selected]); // start from the selected game
        const auto target = nextFocusTarget(rects, rects.size() - 1, direction);
        if (target.has_value() && *target < outside.size()) {
            focusOn(*outside[*target].element);
        }
        return;
    }

    std::vector<Candidate> candidates = collectActive(context, header, currentScreen, lastContentDocument_);
    if (candidates.empty()) {
        return;
    }
    auto current = focusedCandidate(context.GetFocusElement(), candidates);
    if (!current.has_value()) {
        current = focusedCandidate(lastFocus_.get(), candidates); // the focus was lost: go on from there
    }
    if (!current.has_value()) {
        // Nothing chosen yet on this screen: start inside it, not on the header.
        if (const auto start = startCandidate(candidates, header, direction)) {
            focusOn(*candidates[*start].element);
        }
        return;
    }

    std::vector<FocusRect> rects;
    rects.reserve(candidates.size());
    for (const Candidate& candidate : candidates) {
        rects.push_back(candidate.rect);
    }
    const auto target = nextFocusTarget(rects, current, direction);
    if (target.has_value()) {
        focusOn(*candidates[*target].element);
    }
}

void GamepadNavigation::activate(Rml::Context& context, Rml::ElementDocument* header,
                                 Rml::ElementDocument* currentScreen) {
    // On a game of the carousel, the row or the grid: A plays it (Enter), as on a console.
    if (arrowZone(context, currentScreen)) {
        focusScreen(context, currentScreen);
        context.ProcessKeyDown(Rml::Input::KI_RETURN, 0);
        context.ProcessKeyUp(Rml::Input::KI_RETURN, 0);
        return;
    }
    // In a one-line text box (search, palette, new collection, a name): A confirms it, like Enter.
    if (Rml::Element* focused = context.GetFocusElement(); focused != nullptr && isTextControl(*focused)) {
        if (focused->GetTagName() == "input" && focused->GetAttribute<Rml::String>("type", "text") == "text") {
            context.ProcessKeyDown(Rml::Input::KI_RETURN, 0);
            context.ProcessKeyUp(Rml::Input::KI_RETURN, 0);
        }
        return;
    }
    std::vector<Candidate> candidates = collectActive(context, header, currentScreen, lastContentDocument_);
    if (candidates.empty()) {
        return;
    }

    auto current = focusedCandidate(context.GetFocusElement(), candidates);
    if (!current.has_value()) {
        current = focusedCandidate(lastFocus_.get(), candidates);
        if (current.has_value()) {
            focusOn(*candidates[*current].element); // shown again first: the next A acts on it
            return;
        }
        if (const auto start = startCandidate(candidates, header, FocusDirection::Down)) {
            focusOn(*candidates[*start].element);
        }
        return;
    }

    Rml::Element* chosen = candidates[*current].element;
    if (chosen->HasAttribute("data-event-click") || chosen->GetTagName() == "button") {
        chosen->Click();
    }
}

void GamepadNavigation::focusOn(Rml::Element& element) {
    // Scrolled just enough to be seen, smoothly: a long page (Settings, Statistics) does not jump.
    element.ScrollIntoView(Rml::ScrollIntoViewOptions(Rml::ScrollAlignment::Nearest, Rml::ScrollAlignment::Nearest,
                                                      Rml::ScrollBehavior::Smooth));
    element.Focus(true);
    // The glass edge (class "pad-focus", base.rcss) goes on this element only. Not :focus-visible:
    // RmlUi also gives it to every element around (toolbar, column, page), whose edges then
    // covered the whole interface.
    if (Rml::Element* previous = lastFocus_.get()) {
        previous->SetClass("pad-focus", false);
    }
    element.SetClass("pad-focus", true);
    lastFocus_ = element.GetObserverPtr();
}

std::optional<FocusDirection> GamepadNavigation::direction(const GamepadButtons& buttons) const {
    if (buttons.up) {
        return FocusDirection::Up;
    }
    if (buttons.down) {
        return FocusDirection::Down;
    }
    if (buttons.left) {
        return FocusDirection::Left;
    }
    if (buttons.right) {
        return FocusDirection::Right;
    }
    return std::nullopt;
}

} // namespace hurbex
