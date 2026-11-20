#pragma once
// The few things of the home screen that data bindings cannot do on their own:
// animating the ambient colour, scrolling the grid to the selected card, and
// giving the keyboard focus to the search box.
//
// It is still the View (MVVM): it only touches RmlUi elements, never a service.
// HomeViewModel calls it through the IHomeView interface, so the view-model
// stays independent from the elements of home.rml.

#include "hurbex/ui/HomeViewModel.h"

#include <functional>
#include <vector>

namespace Rml {
class ElementDocument;
}

namespace hurbex {

class HomeView final : public IHomeView {
public:
    explicit HomeView(Rml::ElementDocument& document);

    void showAmbient(Rgb colour, float seconds) override;
    void revealSelected() override;
    void focusSearch(bool focus) override;
    void focusNewCollection() override;
    void placeMenu(float x, float y, bool atSelectedCard) override;
    void afterNextUpdate(std::function<void()> work) override { later_.push_back(std::move(work)); }

    // To call after Rml::Context::Update(): the cards created by the data bindings
    // exist only from then on, so the scrolling asked by revealSelected() happens here.
    void afterUpdate();

private:
    Rml::ElementDocument& document_;
    bool revealPending_ = false;
    bool focusCollectionPending_ = false;
    bool menuPending_ = false, menuAtSelected_ = false;
    float menuX_ = 0, menuY_ = 0;
    std::vector<std::function<void()>> later_;
};

} // namespace hurbex
