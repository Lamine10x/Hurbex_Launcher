#include "hurbex/ui/HomeViewModel.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/Event.h>
#include <RmlUi/Core/Input.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <format>

namespace hurbex {
namespace {

int argIndex(const Rml::VariantList& args) { return args.empty() ? -1 : args[0].Get<int>(-1); }

// RCSS decorator of a card: a diagonal gradient from the game's light colour to its dark colour.
Rml::String cardArt(const GameId& id) {
    const GameColors colours = gameColors(id);
    return std::format("linear-gradient(160deg, {} 0%, {} 100%)", toHex(colours.accent), toHex(colours.deep));
}

// Translation key of each sort, in the order of the "sort" chip.
constexpr std::array kSortOrder = {LibrarySort::MyLayout, LibrarySort::AToZ, LibrarySort::Playtime,
                                   LibrarySort::LastPlayed};
std::string sortKey(LibrarySort sort) {
    switch (sort) {
    case LibrarySort::AToZ: return "home.sort.a_z";
    case LibrarySort::MyLayout: return "home.sort.my_layout";
    case LibrarySort::Playtime: return "home.sort.playtime";
    case LibrarySort::LastPlayed: return "home.sort.last_played";
    }
    return "home.sort.a_z";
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
    if (auto chip = ctor.RegisterStruct<FilterChipVM>()) {
        chip.RegisterMember("key", &FilterChipVM::key);
        chip.RegisterMember("name", &FilterChipVM::name);
    }
    ctor.RegisterArray<std::vector<FilterChipVM>>();
    ctor.Bind("chips", &chips_);
    ctor.Bind("filter", &filterKey_);
    ctor.Bind("hidden_count", &hiddenCount_);
    ctor.Bind("adding_collection", &addingCollection_);
    ctor.Bind("new_collection_placeholder", &newCollectionPlaceholder_);
    ctor.Bind("new_name", &newName_);
    ctor.Bind("confirm_delete", &confirmDelete_);
    ctor.Bind("games", &games_);
    ctor.Bind("selected", &selected_);
    ctor.Bind("current", &current_);
    ctor.Bind("grid_view", &gridView_);
    ctor.Bind("status", &status_);
    ctor.Bind("sort_label", &sortLabel_);
    ctor.Bind("search_open", &searchOpen_);
    ctor.Bind("query", &query_);
    ctor.Bind("search_placeholder", &searchPlaceholder_);
    ctor.Bind("animations", &animations_);
    ctor.BindEventCallback("play", &HomeViewModel::onPlay, this);
    ctor.BindEventCallback("select", &HomeViewModel::onSelect, this);
    ctor.BindEventCallback("toggle_favorite", &HomeViewModel::onToggleFavorite, this);
    ctor.BindEventCallback("toggle_view", &HomeViewModel::onToggleView, this);
    ctor.BindEventCallback("key_down", &HomeViewModel::onKeyDown, this);
    ctor.BindEventCallback("text_input", &HomeViewModel::onTextInput, this);
    ctor.BindEventCallback("cycle_sort", &HomeViewModel::onCycleSort, this);
    ctor.BindEventCallback("search_focus", &HomeViewModel::onSearchFocus, this);
    ctor.BindEventCallback("search_blur", &HomeViewModel::onSearchBlur, this);
    ctor.BindEventCallback("search_changed", &HomeViewModel::onSearchChanged, this);
    ctor.BindEventCallback("search_key", &HomeViewModel::onSearchKey, this);
    ctor.BindEventCallback("open_page", &HomeViewModel::onOpenPage, this);
    ctor.BindEventCallback("show_screen", &HomeViewModel::onShowScreen, this);
    ctor.BindEventCallback("set_filter", &HomeViewModel::onSetFilter, this);
    ctor.BindEventCallback("start_new_collection", &HomeViewModel::onStartNewCollection, this);
    ctor.BindEventCallback("delete_collection", &HomeViewModel::onDeleteCollection, this);
    ctor.BindEventCallback("new_collection_blur", [this](Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
        stopAddingCollection();
    });
    ctor.BindEventCallback("new_collection_key", &HomeViewModel::onNewCollectionKey, this);
    model_ = ctor.GetModelHandle();
    searchPlaceholder_ = tr_.tr("nav.search");
    newCollectionPlaceholder_ = tr_.tr("home.new_collection");
    refresh();
    return true;
}

void HomeViewModel::refresh() {
    // Playtime and last session of every game, for the "Playtime" / "Last played" sorts.
    stats_.clear();
    for (const bool hidden : {false, true}) {
        for (const auto& g : library_.games({.showHidden = hidden})) {
            GameStats s;
            s.playtime = sessions_.totalPlaytime(g.id);
            if (const auto last = sessions_.lastSession(g.id)) {
                s.lastPlayed = last->end;
            }
            stats_.emplace(g.id, s);
        }
    }
    readCollections();
    rebuildList(current_.id);
}

void HomeViewModel::rebuildList(const GameId& keepSelected) {
    list_ = library_.games({.favoritesOnly = filter_.kind == HomeFilterKind::Favorites,
                            .showHidden = filter_.kind == HomeFilterKind::Hidden,
                            .sort = sort_,
                            .search = query_,
                            .stats = &stats_});
    if (filter_.kind == HomeFilterKind::Collection && storage_ != nullptr) {
        list_ = onlyMembers(std::move(list_), storage_->gamesInCollection(filter_.collection));
    }
    games_.clear();
    games_.reserve(list_.size());
    for (const auto& g : list_) {
        const auto hours = std::chrono::duration_cast<std::chrono::hours>(stats_[g.id].playtime).count();
        games_.push_back(GameCardVM{g.id, g.name, tr_.tr("platform." + std::string(toKey(g.platform))),
                                    std::to_string(hours) + " h", g.needsUpdate, g.favorite, cardArt(g.id)});
    }
    // The same game stays selected after a new sort or a new scan, when it is still in the list.
    const auto it = std::ranges::find(list_, keepSelected, &Game::id);
    if (it != list_.end()) {
        selected_ = static_cast<int>(it - list_.begin());
    } else if (selected_ >= static_cast<int>(games_.size())) {
        selected_ = games_.empty() ? 0 : static_cast<int>(games_.size()) - 1;
    }
    sortLabel_ = tr_.tr(sortKey(sort_));
    updateCurrent();
    showCurrentColour(ambientSeconds(animationLevel_));
    if (gridView_ && view_ != nullptr) {
        view_->revealSelected();
    }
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
        const auto result = launch_.play(*game, settings_ != nullptr ? settings_->launchOptions(game->id) : LaunchOptions{});
        if (!result.ok) {
            playSound("ui/error.ogg");
        }
        status_ = !result.ok              ? tr_.tr(result.error)
                  : result.openedLauncher ? tr_.tr("home.launcher_opened")
                                          : tr_.tr("home.launching");
        model_.DirtyVariable("status");
    }
}

void HomeViewModel::onSelect(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    const int index = argIndex(args);
    if (index == selected_ && navigator_ != nullptr && !games_.empty()) {
        navigator_->openGame(games_[static_cast<std::size_t>(index)].id); // click on the chosen card: its page
        return;
    }
    select(index);
}

void HomeViewModel::onShowScreen(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    // Buttons of the empty library: the detected platforms, or the folders in Settings.
    const Rml::String name = args.empty() ? Rml::String() : args[0].Get<Rml::String>();
    if (navigator_ != nullptr) {
        navigator_->show(name == "platforms" ? Screen::Platforms : Screen::Settings);
    }
}

void HomeViewModel::readCollections() {
    chips_.clear();
    if (storage_ != nullptr) {
        for (const auto& c : storage_->collections()) {
            chips_.push_back(FilterChipVM{toKey(HomeFilter{HomeFilterKind::Collection, c.id}), c.name});
        }
    }
    hiddenCount_ = static_cast<int>(library_.games({.showHidden = true}).size());
    // The chosen collection was deleted, or nothing is hidden any more: back to All.
    const bool gone = (filter_.kind == HomeFilterKind::Collection &&
                       std::ranges::find(chips_, toKey(filter_), &FilterChipVM::key) == chips_.end()) ||
                      (filter_.kind == HomeFilterKind::Hidden && hiddenCount_ == 0);
    if (gone) {
        filter_ = {};
        filterKey_ = "all";
    }
}

void HomeViewModel::setFilter(const HomeFilter& filter) {
    filter_ = filter;
    confirmDelete_.clear();
    filterKey_ = toKey(filter);
    playSound("ui/click.ogg");
    selected_ = 0;
    rebuildList(current_.id); // the chosen game stays selected when it is in the new list
}

void HomeViewModel::onSetFilter(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    setFilter(parseHomeFilter(args.empty() ? "all" : args[0].Get<Rml::String>()));
}

void HomeViewModel::onStartNewCollection(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    if (storage_ == nullptr) {
        return;
    }
    addingCollection_ = true;
    model_.DirtyVariable("adding_collection");
    if (view_ != nullptr) {
        view_->focusNewCollection();
    }
}

void HomeViewModel::stopAddingCollection() {
    if (!addingCollection_) {
        return;
    }
    addingCollection_ = false;
    newName_.clear();
    model_.DirtyVariable("adding_collection");
    model_.DirtyVariable("new_name");
}

void HomeViewModel::createCollection() {
    // The box sends a change event at every letter: the collection is created on Enter only.
    Rml::String name = newName_;
    while (!name.empty() && name.back() == ' ') {
        name.pop_back();
    }
    stopAddingCollection();
    if (name.empty() || storage_ == nullptr) {
        return;
    }
    const auto created = storage_->createCollection(name);
    readCollections();
    setFilter(HomeFilter{HomeFilterKind::Collection, created.id});
}

void HomeViewModel::onDeleteCollection(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    // Two clicks: the first one asks "Delete?", the second deletes the list (the games stay).
    const Rml::String key = args.empty() ? Rml::String() : args[0].Get<Rml::String>();
    const HomeFilter filter = parseHomeFilter(key);
    if (filter.kind != HomeFilterKind::Collection || storage_ == nullptr) {
        return;
    }
    if (confirmDelete_ != key) {
        confirmDelete_ = key;
        model_.DirtyVariable("confirm_delete");
        return;
    }
    confirmDelete_.clear();
    storage_->deleteCollection(filter.collection);
    readCollections(); // the filter goes back to All
    setFilter(filter_);
}

void HomeViewModel::onNewCollectionKey(Rml::DataModelHandle, Rml::Event& event, const Rml::VariantList& args) {
    const int key = args.empty() ? Rml::Input::KI_UNKNOWN : args[0].Get<int>(Rml::Input::KI_UNKNOWN);
    if (key == Rml::Input::KI_ESCAPE) {
        stopAddingCollection();
        event.StopPropagation();
    } else if (key == Rml::Input::KI_RETURN || key == Rml::Input::KI_NUMPADENTER) {
        createCollection();
        event.StopPropagation();
    }
}

void HomeViewModel::onOpenPage(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    if (navigator_ != nullptr && !games_.empty()) {
        navigator_->openGame(games_[static_cast<std::size_t>(selected_)].id);
    }
}

void HomeViewModel::select(int index) {
    if (games_.empty()) {
        return;
    }
    index = std::clamp(index, 0, static_cast<int>(games_.size()) - 1);
    if (index == selected_) {
        return;
    }
    selected_ = index;
    playSound("ui/scroll.ogg");
    status_.clear(); // le message « Lancement… » concernait le jeu d'avant
    updateCurrent();
    showCurrentColour(ambientSeconds(animationLevel_));
    dirtySelection();
}

void HomeViewModel::moveSelection(int delta) { select(selected_ + delta); }

void HomeViewModel::setAnimationLevel(AnimationLevel level) {
    animationLevel_ = level;
    animations_ = toString(level);
    if (model_) {
        model_.DirtyVariable("animations");
    }
}

void HomeViewModel::dirtySelection() {
    if (gridView_ && view_ != nullptr) {
        view_->revealSelected();
    }
    if (model_) {
        model_.DirtyVariable("selected");
        model_.DirtyVariable("current");
        model_.DirtyVariable("status");
    }
}

void HomeViewModel::onKeyDown(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    switch (args.empty() ? Rml::Input::KI_UNKNOWN : args[0].Get<int>(Rml::Input::KI_UNKNOWN)) {
    case Rml::Input::KI_V:
        if (!searchOpen_) { // while searching, V is a letter of the query
            toggleView();
        }
        break;
    case Rml::Input::KI_LEFT: moveSelection(-1); break;
    case Rml::Input::KI_RIGHT: moveSelection(+1); break;
    case Rml::Input::KI_HOME:
        if (!searchOpen_) {
            select(0);
        }
        break;
    case Rml::Input::KI_END:
        if (!searchOpen_) {
            select(static_cast<int>(games_.size()) - 1);
        }
        break;
    case Rml::Input::KI_RETURN:
    case Rml::Input::KI_NUMPADENTER:
        if (!searchOpen_) { // in the search box, Enter is handled by onSearchKey
            play(selected_);
        }
        break;
    default: break;
    }
}

// Keys typed in the search box. The text box of RmlUi stops most keys there,
// so Esc and Enter never reach the body: they are handled here.
void HomeViewModel::onSearchKey(Rml::DataModelHandle, Rml::Event& event, const Rml::VariantList& args) {
    switch (args.empty() ? Rml::Input::KI_UNKNOWN : args[0].Get<int>(Rml::Input::KI_UNKNOWN)) {
    case Rml::Input::KI_ESCAPE:
        closeSearch();
        event.StopPropagation();
        break;
    case Rml::Input::KI_RETURN:
    case Rml::Input::KI_NUMPADENTER:
        play(selected_);
        closeSearch();
        event.StopPropagation();
        break;
    case Rml::Input::KI_UP: moveSelection(-1); event.StopPropagation(); break;
    case Rml::Input::KI_DOWN: moveSelection(+1); event.StopPropagation(); break;
    default: break;
    }
}

void HomeViewModel::onTextInput(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    if (searchOpen_ || args.empty()) {
        return; // the text goes to the search box
    }
    const auto text = args[0].Get<Rml::String>();
    if (text == "/") {
        openSearch();
        return;
    }
    // A letter (with or without accent) jumps to a game. "v" is kept for carousel/grid.
    const std::string letter = foldForSearch(text);
    if (letter.size() != 1 || letter[0] < 'a' || letter[0] > 'z' || letter == "v") {
        return;
    }
    const std::optional<std::size_t> current =
        selected_ < static_cast<int>(list_.size()) ? std::optional<std::size_t>(selected_) : std::nullopt;
    if (const auto index = jumpToLetter(list_, letter, current)) {
        select(static_cast<int>(*index));
    }
}

void HomeViewModel::onCycleSort(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    const auto it = std::ranges::find(kSortOrder, sort_);
    const auto next = (it == kSortOrder.end() || it + 1 == kSortOrder.end()) ? kSortOrder.begin() : it + 1;
    sort_ = *next;
    playSound("ui/click.ogg");
    rebuildList(current_.id);
}

void HomeViewModel::openSearch() {
    if (searchOpen_) {
        return;
    }
    searchOpen_ = true;
    if (model_) {
        model_.DirtyVariable("search_open");
    }
    if (view_ != nullptr) {
        view_->focusSearch(true);
    }
}

void HomeViewModel::closeSearch() {
    const bool hadQuery = !query_.empty();
    searchOpen_ = false;
    query_.clear();
    if (model_) {
        model_.DirtyVariable("search_open");
        model_.DirtyVariable("query");
    }
    if (view_ != nullptr) {
        view_->focusSearch(false);
    }
    if (hadQuery) {
        rebuildList(current_.id); // all the games come back, the chosen one stays selected
    }
}

void HomeViewModel::onSearchFocus(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) { openSearch(); }

void HomeViewModel::onSearchBlur(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    if (query_.empty() && searchOpen_) {
        searchOpen_ = false;
        model_.DirtyVariable("search_open");
    }
}

void HomeViewModel::onSearchChanged(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    const auto value = args.empty() ? Rml::String() : args[0].Get<Rml::String>();
    if (value == query_) {
        return; // e.g. the box was cleared by Esc: nothing new to search
    }
    query_ = value;
    selected_ = 0; // the best match first
    rebuildList({});
}

void HomeViewModel::onToggleFavorite(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    const int index = args.empty() ? selected_ : argIndex(args);
    if (index < 0 || index >= static_cast<int>(games_.size())) {
        return;
    }
    auto& card = games_[static_cast<std::size_t>(index)];
    library_.setFavorite(card.id, !card.favorite);
    card.favorite = !card.favorite;
    list_[static_cast<std::size_t>(index)].favorite = card.favorite;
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
    playSound("ui/toggle.ogg");
    if (gridView_ && view_ != nullptr) {
        view_->revealSelected();
    }
    model_.DirtyVariable("grid_view");
}

} // namespace hurbex
