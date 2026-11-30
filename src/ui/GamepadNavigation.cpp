#include "hurbex/ui/GamepadNavigation.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/ElementDocument.h>

#include <vector>

namespace hurbex {
namespace {

using Clock = std::chrono::steady_clock;
constexpr auto kInitialRepeatDelay = std::chrono::milliseconds(320);
constexpr auto kRepeatInterval = std::chrono::milliseconds(125);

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

void focusCandidate(Candidate& candidate) {
    candidate.element->ScrollIntoView();
    candidate.element->Focus(true);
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

} // namespace

bool GamepadNavigation::update(Rml::Context& context, const GamepadButtons& buttons, Clock::time_point now,
                               Rml::ElementDocument* header, Rml::ElementDocument* currentScreen,
                               const std::function<void()>& back) {
    bool changed = false;
    if (buttons.back && !previousBack_) {
        Rml::Element* focused = context.GetFocusElement();
        if (focused != nullptr && isTextControl(*focused)) {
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
                nextRepeat_ = now + kRepeatInterval;
                moveFocus(context, *nextDirection, header, currentScreen);
                changed = true;
            }
        } else {
            heldDirection_.reset();
        }

        if (buttons.confirm && !previousConfirm_) {
            activate(context, header, currentScreen);
            changed = true;
        }
    }

    previousConfirm_ = buttons.confirm;
    previousBack_ = buttons.back;
    return changed;
}

void GamepadNavigation::moveFocus(Rml::Context& context, FocusDirection direction, Rml::ElementDocument* header,
                                 Rml::ElementDocument* currentScreen) {
    Rml::Element* focused = context.GetFocusElement();
    if (focused != nullptr && isTextControl(*focused)) {
        sendDirectionKey(context, direction);
        return;
    }

    std::vector<Candidate> candidates;
    for (Rml::ElementDocument* document : activeDocuments(context, header, currentScreen, lastContentDocument_)) {
        if (document != nullptr) {
            collectCandidates(*document, candidates);
        }
    }
    if (candidates.empty()) {
        return;
    }

    std::vector<FocusRect> rects;
    rects.reserve(candidates.size());
    for (const Candidate& candidate : candidates) {
        rects.push_back(candidate.rect);
    }
    const auto current = focusedCandidate(context.GetFocusElement(), candidates);
    const auto target = nextFocusTarget(rects, current, direction);
    if (target.has_value()) {
        focusCandidate(candidates[*target]);
    }
}

void GamepadNavigation::activate(Rml::Context& context, Rml::ElementDocument* header,
                                 Rml::ElementDocument* currentScreen) {
    std::vector<Candidate> candidates;
    for (Rml::ElementDocument* document : activeDocuments(context, header, currentScreen, lastContentDocument_)) {
        if (document != nullptr) {
            collectCandidates(*document, candidates);
        }
    }
    if (candidates.empty()) {
        return;
    }

    const auto current = focusedCandidate(context.GetFocusElement(), candidates);
    if (!current.has_value()) {
        std::vector<FocusRect> rects;
        rects.reserve(candidates.size());
        for (const Candidate& candidate : candidates) {
            rects.push_back(candidate.rect);
        }
        const auto target = nextFocusTarget(rects, std::nullopt, FocusDirection::Down);
        if (target.has_value()) {
            focusCandidate(candidates[*target]);
        }
        return;
    }

    Rml::Element* focused = context.GetFocusElement();
    if (focused != nullptr && isTextControl(*focused)) {
        return;
    }
    focused = candidates[*current].element;
    if (focused->HasAttribute("data-event-click") || focused->GetTagName() == "button") {
        focused->Click();
    }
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
