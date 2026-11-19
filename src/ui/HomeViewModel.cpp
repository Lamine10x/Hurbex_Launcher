#include "hurbex/ui/HomeViewModel.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Input.h>

#include <chrono>
#include <format>

namespace hurbex {
namespace {

int argIndex(const Rml::VariantList& args) { return args.empty() ? -1 : args[0].Get<int>(-1); }

// Duration of the ambient colour change (base.rcss: 600 ms is the "slow" duration).
constexpr float kAmbientSeconds = 0.6F;

// RCSS decorator of a card: a diagonal gradient from the game's light colour to its dark colour.
Rml::String cardArt(const GameId& id) {
    const GameColors colours = gameColors(id);
    return std::format("linear-gradient(160deg, {} 0%, {} 100%)", toHex(colours.accent), toHex(colours.deep));
}

} // namespace

HomeViewModel::HomeViewModel(LibraryService& library, LaunchService& launch, SessionService& sessions,
                             const Translator& tr)
    : library_(library), launch_(launch), sessions_(sessions), tr_(tr) {}

bool HomeViewModel::bind(Rml::Context& context) {
    Rml::DataModelConstructor ctor = context.CreateDataModel("home");
    if (!ctor) {
        return false;
    }
    if (auto card = ctor.RegisterStruct<GameCardVM>()) {
        card.RegisterMember("id", &GameCardVM::id);
        card.RegisterMember("name", &GameCardVM::name);
        card.RegisterMember("platform", &GameCardVM::platform);
        card.RegisterMember("playtime", &GameCardVM::playtime);
        card.RegisterMember("needs_update", &GameCardVM::needsUpdate);
        card.RegisterMember("favorite", &GameCardVM::favorite);
        card.RegisterMember("art", &GameCardVM::art);
    }
    ctor.RegisterArray<std::vector<GameCardVM>>();
    ctor.Bind("games", &games_);
    ctor.Bind("selected", &selected_);
    ctor.Bind("current", &current_);
    ctor.Bind("grid_view", &gridView_);
    ctor.Bind("status", &status_);
    ctor.BindEventCallback("play", &HomeViewModel::onPlay, this);
    ctor.BindEventCallback("select", &HomeViewModel::onSelect, this);
    ctor.BindEventCallback("toggle_favorite", &HomeViewModel::onToggleFavorite, this);
    ctor.BindEventCallback("toggle_view", &HomeViewModel::onToggleView, this);
    ctor.BindEventCallback("key_down", &HomeViewModel::onKeyDown, this);
    model_ = ctor.GetModelHandle();
    refresh();
    return true;
}

void HomeViewModel::refresh() {
    games_.clear();
    for (const auto& g : library_.games({.favoritesOnly = false, .showHidden = false, .sort = LibrarySort::MyLayout})) {
        const auto hours = std::chrono::duration_cast<std::chrono::hours>(sessions_.totalPlaytime(g.id)).count();
        games_.push_back(GameCardVM{g.id, g.name, tr_.tr("platform." + std::string(toKey(g.platform))),
                                    std::to_string(hours) + " h", g.needsUpdate, g.favorite, cardArt(g.id)});
    }
    if (selected_ >= static_cast<int>(games_.size())) {
        selected_ = games_.empty() ? 0 : static_cast<int>(games_.size()) - 1;
    }
    updateCurrent();
    showCurrentColour(kAmbientSeconds);
    if (model_) {
        model_.DirtyAllVariables();
    }
}

void HomeViewModel::setView(IHomeView* view) {
    view_ = view;
    shownColourOf_.clear();
    showCurrentColour(0.0F); // first display: no animation from black
}

void HomeViewModel::showCurrentColour(float seconds) {
    if (view_ == nullptr || current_.id.empty() || current_.id == shownColourOf_) {
        return;
    }
    shownColourOf_ = current_.id;
    view_->showAmbient(gameColors(current_.id).accent, seconds);
}

void HomeViewModel::onPlay(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    play(args.empty() ? selected_ : argIndex(args));
}

void HomeViewModel::play(int index) {
    if (index < 0 || index >= static_cast<int>(games_.size())) {
        return;
    }
    if (const auto game = library_.find(games_[static_cast<std::size_t>(index)].id)) {
        const auto result = launch_.play(*game);
        status_ = result.ok ? tr_.tr("home.launching") : tr_.tr(result.error);
        model_.DirtyVariable("status");
    }
}

void HomeViewModel::onSelect(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    select(argIndex(args));
}

void HomeViewModel::select(int index) {
    if (index < 0 || index >= static_cast<int>(games_.size()) || index == selected_) {
        return;
    }
    selected_ = index;
    status_.clear(); // le message « Lancement… » concernait le jeu d'avant
    updateCurrent();
    showCurrentColour(kAmbientSeconds);
    model_.DirtyVariable("selected");
    model_.DirtyVariable("current");
    model_.DirtyVariable("status");
}

void HomeViewModel::onKeyDown(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    switch (args.empty() ? Rml::Input::KI_UNKNOWN : args[0].Get<int>(Rml::Input::KI_UNKNOWN)) {
    case Rml::Input::KI_V: toggleView(); break;
    case Rml::Input::KI_LEFT: select(selected_ - 1); break;
    case Rml::Input::KI_RIGHT: select(selected_ + 1); break;
    case Rml::Input::KI_RETURN: play(selected_); break;
    default: break;
    }
}

void HomeViewModel::onToggleFavorite(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    const int index = args.empty() ? selected_ : argIndex(args);
    if (index < 0 || index >= static_cast<int>(games_.size())) {
        return;
    }
    auto& card = games_[static_cast<std::size_t>(index)];
    library_.setFavorite(card.id, !card.favorite);
    card.favorite = !card.favorite;
    updateCurrent();
    model_.DirtyVariable("games");
    model_.DirtyVariable("current");
}

void HomeViewModel::updateCurrent() {
    current_ = games_.empty() ? GameCardVM{} : games_[static_cast<std::size_t>(selected_)];
}

void HomeViewModel::onToggleView(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    toggleView();
}

void HomeViewModel::toggleView() {
    gridView_ = !gridView_;
    model_.DirtyVariable("grid_view");
}

} // namespace hurbex
