#include "hurbex/ui/PlatformsViewModel.h"

#include "hurbex/core/Utf8Path.h"
#include "hurbex/ui/PlatformInfo.h"
#include "hurbex/ui/Screen.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Event.h>
#include <RmlUi/Core/Input.h>

#include <algorithm>

namespace hurbex {

PlatformsViewModel::PlatformsViewModel(LibraryService& library, IStorage& storage, INavigator& navigator,
                                       const Translator& tr, PlatformsActions actions)
    : library_(library), storage_(storage), navigator_(navigator), tr_(tr), actions_(std::move(actions)) {}

void PlatformsViewModel::applyExcluded(LibraryService& library, IStorage& storage) {
    library.setExcludedPlatforms(
        parsePlatformKeys(storage.setting(std::string(kExcludedPlatformsSetting)).value_or("")));
}

bool PlatformsViewModel::bind(Rml::Context& context) {
    Rml::DataModelConstructor ctor = context.CreateDataModel("platforms");
    if (!ctor) {
        return false;
    }
    if (auto card = ctor.RegisterStruct<PlatformCardVM>()) {
        card.RegisterMember("index", &PlatformCardVM::index);
        card.RegisterMember("key", &PlatformCardVM::key);
        card.RegisterMember("name", &PlatformCardVM::name);
        card.RegisterMember("badge", &PlatformCardVM::badge);
        card.RegisterMember("subtitle", &PlatformCardVM::subtitle);
        card.RegisterMember("folder", &PlatformCardVM::folder);
        card.RegisterMember("games", &PlatformCardVM::games);
        card.RegisterMember("detected", &PlatformCardVM::detected);
        card.RegisterMember("included", &PlatformCardVM::included);
    }
    ctor.RegisterArray<std::vector<PlatformCardVM>>();
    ctor.Bind("cards", &cards_);
    ctor.Bind("game_count", &gameCount_);
    ctor.Bind("detected_count", &detectedCount_);
    ctor.Bind("excluded_count", &excludedCount_);
    ctor.Bind("scanning", &scanning_);
    ctor.Bind("status", &status_);
    ctor.BindEventCallback("back", &PlatformsViewModel::onBack, this);
    ctor.BindEventCallback("toggle", &PlatformsViewModel::onToggle, this);
    ctor.BindEventCallback("rescan", &PlatformsViewModel::onRescan, this);
    ctor.BindEventCallback("key", &PlatformsViewModel::onKey, this);
    model_ = ctor.GetModelHandle();
    return true;
}

void PlatformsViewModel::refresh() {
    status_.clear();
    rebuild();
    if (actions_.installed) {
        actions_.installed([this](std::vector<PlatformId> ids) {
            installed_ = std::move(ids);
            known_ = true;
            rebuild();
        });
    }
}

void PlatformsViewModel::rebuild() {
    const auto all = library_.games({.showHidden = false, .allPlatforms = true});
    const auto excluded = library_.excludedPlatforms();

    // The demo platform has a card only in demo mode (it is then the only "installed" one).
    auto ids = listedPlatforms();
    if (std::ranges::find(installed_, PlatformId::Demo) != installed_.end()) {
        ids.insert(ids.begin(), PlatformId::Demo);
    }

    cards_.clear();
    detectedCount_ = 0;
    for (const auto id : ids) {
        PlatformCardVM card;
        card.index = static_cast<int>(cards_.size());
        card.key = std::string(toKey(id));
        card.name = tr_.tr("platform." + card.key);
        card.badge = monogram(id);
        std::vector<Game> games;
        std::ranges::copy_if(all, std::back_inserter(games), [id](const Game& g) { return g.platform == id; });
        card.games = static_cast<int>(games.size());
        card.folder = pathToUtf8(mainFolder(games));
        // Games already in the library prove the platform is there, even before the check ends.
        card.detected = card.games > 0 || std::ranges::find(installed_, id) != installed_.end();
        card.included = std::ranges::find(excluded, id) == excluded.end();
        if (card.detected) {
            card.subtitle = tr_.tr(id == PlatformId::Local ? "platforms.local_folder" : "platforms.detected_here");
            ++detectedCount_;
        } else {
            card.subtitle = tr_.tr(known_ ? "platforms.not_found" : "platforms.checking");
        }
        cards_.push_back(std::move(card));
    }
    // Detected platforms first, the others after (same order as the design inside each group).
    std::ranges::stable_partition(cards_, [](const PlatformCardVM& c) { return c.detected; });
    for (std::size_t i = 0; i < cards_.size(); ++i) {
        cards_[i].index = static_cast<int>(i);
    }
    gameCount_ = static_cast<int>(library_.games().size());
    excludedCount_ = static_cast<int>(excluded.size());
    if (model_) {
        model_.DirtyAllVariables();
    }
}

void PlatformsViewModel::onBack(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    navigator_.show(parentScreen(Screen::Platforms));
}

void PlatformsViewModel::onToggle(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    const int i = args.empty() ? -1 : args[0].Get<int>(-1);
    if (i < 0 || i >= static_cast<int>(cards_.size())) {
        return;
    }
    const auto id = platformFromKey(cards_[static_cast<std::size_t>(i)].key);
    if (!id) {
        return;
    }
    auto excluded = library_.excludedPlatforms();
    if (const auto it = std::ranges::find(excluded, *id); it != excluded.end()) {
        excluded.erase(it);
    } else {
        excluded.push_back(*id);
    }
    storage_.setSetting(std::string(kExcludedPlatformsSetting), joinPlatformKeys(excluded));
    library_.setExcludedPlatforms(excluded);
    rebuild();
    if (actions_.libraryChanged) {
        actions_.libraryChanged();
    }
}

void PlatformsViewModel::onRescan(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    if (scanning_ || !actions_.rescan) {
        return;
    }
    scanning_ = true;
    status_ = tr_.tr("trouble.searching");
    model_.DirtyVariable("scanning");
    model_.DirtyVariable("status");
    actions_.rescan([this] {
        scanning_ = false;
        refresh();
        status_ = tr_.tr("trouble.search_done");
        model_.DirtyVariable("status");
    });
}

void PlatformsViewModel::onKey(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    const int key = args.empty() ? Rml::Input::KI_UNKNOWN : args[0].Get<int>(Rml::Input::KI_UNKNOWN);
    if (key == Rml::Input::KI_ESCAPE || key == Rml::Input::KI_BACK) {
        navigator_.show(parentScreen(Screen::Platforms));
    }
}

} // namespace hurbex
