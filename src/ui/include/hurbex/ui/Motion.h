#pragma once
// The motion language of Hurbex (design/captures/Animations.png), for what CSS cannot do alone:
//   - a screen or a panel that is shown fades in (and slides a little with Full animations);
//   - "cascade": the items of every element with the class "cascade" enter one by one.
// Elements created by data-if use RCSS keyframes instead (base.rcss: .rise, .pop).
// Only opacity and transform are animated, never the layout (60 fps on a modest PC).
// The "animations" setting (Full / Reduced / None) is applied here and as a class on every
// document (anim-reduced, anim-none), which base.rcss uses to shorten or stop the transitions.

#include "hurbex/ui/AnimationLevel.h"

#include <RmlUi/Core/Element.h>

#include <vector>

namespace Rml {
class Context;
class ElementDocument;
} // namespace Rml

namespace hurbex {

class Motion {
public:
    enum class Entrance {
        Page,  // a screen: fade + rises 14 dp, 260 ms
        Panel, // a side panel: fade + slides 28 dp from the right, 600 ms
        Pop,   // a dialog (command palette): fade + grows from 96 %, 260 ms with a small rebound
    };

    void setLevel(AnimationLevel level) { level_ = level; }
    [[nodiscard]] AnimationLevel level() const { return level_; }
    // Puts the anim-reduced / anim-none class on every document of the context.
    void applyClasses(Rml::Context& context) const;

    // A document that was just shown. Its ".cascade" lists are played after the next update
    // (their items may not exist yet: data bindings create them during Context::Update).
    void enter(Rml::ElementDocument& document, Entrance kind);

    // To call after Rml::Context::Update(): starts the waiting cascades and removes the
    // inline values of finished animations (so hover and selection styles work again).
    void afterUpdate(Rml::Context& context);

private:
    struct Running {
        Rml::ObserverPtr<Rml::Element> element;
        double endsAt = 0;
    };
    void animateIn(Rml::Element& element, Entrance kind, float delay);

    AnimationLevel level_ = AnimationLevel::Full;
    std::vector<Rml::ObserverPtr<Rml::Element>> cascades_; // documents whose cascade waits
    std::vector<Running> running_;
};

} // namespace hurbex
