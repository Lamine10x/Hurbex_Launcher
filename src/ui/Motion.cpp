#include "hurbex/ui/Motion.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/ElementDocument.h>
#include <RmlUi/Core/PropertyDictionary.h>
#include <RmlUi/Core/StyleSheetSpecification.h>
#include <RmlUi/Core/SystemInterface.h>
#include <RmlUi/Core/Core.h>
#include <RmlUi/Core/Tween.h>

#include <algorithm>

namespace hurbex {
namespace {

// A property value written as in RCSS ("translateY(14dp)").
Rml::Property parseProperty(const char* name, const char* value) {
    Rml::PropertyDictionary dictionary;
    Rml::StyleSheetSpecification::ParsePropertyDeclaration(dictionary, name, value);
    const Rml::PropertyId id = Rml::StyleSheetSpecification::GetPropertyId(name);
    if (const Rml::Property* p = dictionary.GetProperty(id)) {
        return *p;
    }
    return {};
}

double now() { return Rml::GetSystemInterface()->GetElapsedTime(); }

} // namespace

void Motion::applyClasses(Rml::Context& context) const {
    for (int i = 0; i < context.GetNumDocuments(); ++i) {
        Rml::ElementDocument* document = context.GetDocument(i);
        document->SetClass("anim-reduced", level_ == AnimationLevel::Reduced);
        document->SetClass("anim-none", level_ == AnimationLevel::None);
    }
}

void Motion::animateIn(Rml::Element& element, Entrance kind, float delay) {
    const MotionSpeed speed = kind == Entrance::Panel ? MotionSpeed::Wide : MotionSpeed::Base;
    const float seconds = motionSeconds(level_, speed);
    if (seconds <= 0.0F) {
        return;
    }
    // Soft exit curve for what moves; a small rebound for what pops (Animations.png).
    const Rml::Tween soft{Rml::Tween::Cubic, Rml::Tween::Out};
    const Rml::Tween rebound{Rml::Tween::Back, Rml::Tween::Out};

    // The start values are set at once: during the delay of a cascade the item stays invisible.
    const Rml::Property transparent(0.0F, Rml::Unit::NUMBER);
    element.SetProperty(Rml::PropertyId::Opacity, transparent);
    element.Animate("opacity", Rml::Property(1.0F, Rml::Unit::NUMBER), seconds, soft, 1, true, delay, &transparent);
    if (motionMoves(level_)) {
        const char* from = kind == Entrance::Panel ? "translateX(28dp)"
                           : kind == Entrance::Pop ? "scale(0.96)"
                                                   : "translateY(14dp)";
        const char* to = kind == Entrance::Panel ? "translateX(0dp)" : kind == Entrance::Pop ? "scale(1)" : "translateY(0dp)";
        const Rml::Property start = parseProperty("transform", from);
        element.SetProperty(Rml::PropertyId::Transform, start);
        element.Animate("transform", parseProperty("transform", to), seconds, kind == Entrance::Pop ? rebound : soft, 1,
                        true, delay, &start);
    }
    running_.push_back(Running{element.GetObserverPtr(), now() + delay + seconds + 0.05});
}

void Motion::enter(Rml::ElementDocument& document, Entrance kind) {
    if (level_ == AnimationLevel::None) {
        return;
    }
    animateIn(document, kind, 0.0F);
    cascades_.push_back(document.GetObserverPtr());
}

void Motion::afterUpdate(Rml::Context& context) {
    bool started = false;
    for (const auto& root : cascades_) {
        if (!root) {
            continue;
        }
        Rml::ElementList lists;
        root->QuerySelectorAll(lists, ".cascade");
        for (Rml::Element* list : lists) {
            int shown = 0;
            for (int i = 0; i < list->GetNumChildren(); ++i) {
                Rml::Element* item = list->GetChild(i);
                if (!item->IsVisible()) {
                    continue; // data-if hidden, data-for template
                }
                animateIn(*item, Entrance::Page, cascadeDelay(level_, shown));
                ++shown;
                started = true;
            }
        }
    }
    cascades_.clear();

    // Finished: give the properties back to the style sheet (hover, :active, selection).
    const double t = now();
    std::erase_if(running_, [t](const Running& r) {
        if (!r.element) {
            return true; // the element was removed meanwhile
        }
        if (t < r.endsAt) {
            return false;
        }
        r.element->RemoveProperty(Rml::PropertyId::Opacity);
        r.element->RemoveProperty(Rml::PropertyId::Transform);
        return true;
    });
    if (started) {
        context.Update(); // this frame already shows the items at their start values
    }
}

} // namespace hurbex
