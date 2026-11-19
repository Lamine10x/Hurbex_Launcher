#pragma once
// The few things of the home screen that data bindings cannot do on their own:
// animating the ambient colour, scrolling the grid to the selected card, and
// giving the keyboard focus to the search box.
//
// It is still the View (MVVM): it only touches RmlUi elements, never a service.
// HomeViewModel calls it through the IHomeView interface, so the view-model
// stays independent from the elements of home.rml.

#include "hurbex/ui/HomeViewModel.h"

namespace Rml {
class ElementDocument;
}

namespace hurbex {

class HomeView final : public IHomeView {
public:
    explicit HomeView(Rml::ElementDocument& document);

    void showAmbient(Rgb colour, float seconds) override;

private:
    Rml::ElementDocument& document_;
};

} // namespace hurbex
