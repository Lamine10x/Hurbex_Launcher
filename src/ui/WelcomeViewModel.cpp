#include "hurbex/ui/WelcomeViewModel.h"

#include "hurbex/ui/ProfileViewModel.h"
#include "hurbex/ui/SettingValues.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/Event.h>
#include <RmlUi/Core/Input.h>

#include <format>

namespace hurbex {
namespace {

constexpr int kLastStep = 4;
constexpr const char* kFoldersKey = "local.folders"; // same setting as LocalPlatform

} // namespace

WelcomeViewModel::WelcomeViewModel(IStorage& storage, INavigator& navigator, const Translator& tr,
                                   SettingsActions actions)
    : storage_(storage), navigator_(navigator), tr_(tr), actions_(std::move(actions)) {}

bool WelcomeViewModel::shouldShow(IStorage& storage) {
    return !settings::readSwitch(storage.setting(std::string(settings::kWelcomeDone)), false);
}

bool WelcomeViewModel::bind(Rml::Context& context) {
    Rml::DataModelConstructor ctor = context.CreateDataModel("welcome");
    if (!ctor) {
        return false;
    }
    ctor.Bind("step", &step_);
    ctor.Bind("name", &name_);
    ctor.Bind("folder", &folder_);
    ctor.Bind("platforms", &platforms_);
    ctor.Bind("animations", &animations_);
    ctor.Bind("sounds", &sounds_);
    ctor.BindEventCallback("next", &WelcomeViewModel::onNext, this);
    ctor.BindEventCallback("back", &WelcomeViewModel::onBack, this);
    ctor.BindEventCallback("name_changed", &WelcomeViewModel::onName, this);
    ctor.BindEventCallback("folder_changed", &WelcomeViewModel::onFolder, this);
    ctor.BindEventCallback("set_animations", &WelcomeViewModel::onAnimations, this);
    ctor.BindEventCallback("toggle_sounds", &WelcomeViewModel::onSounds, this);
    ctor.BindEventCallback("key", &WelcomeViewModel::onKey, this);
    model_ = ctor.GetModelHandle();
    return true;
}

void WelcomeViewModel::start() {
    step_ = 1;
    name_ = storage_.setting(ProfileViewModel::kNameSetting).value_or("");
    folder_.clear();
    animations_ = toString(parseAnimationLevel(storage_.setting(std::string(settings::kAnimations)).value_or("full")));
    sounds_ = settings::readSwitch(storage_.setting(std::string(settings::kSounds)), true);
    platforms_ = tr_.tr("settings.platforms_searching");
    if (actions_.detectPlatforms) {
        actions_.detectPlatforms([this](std::vector<std::string> names, int games) {
            std::string list;
            for (const auto& n : names) {
                list += (list.empty() ? "" : ", ") + tr_.tr("platform." + n);
            }
            platforms_ = names.empty() ? tr_.tr("welcome.no_platform")
                                       : std::format("{} ({} {})", list, games, tr_.tr("settings.games"));
            model_.DirtyVariable("platforms");
        });
    }
    if (model_) {
        model_.DirtyAllVariables();
    }
}

void WelcomeViewModel::onNext(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    if (step_ == 2 && !name_.empty()) {
        storage_.setSetting(ProfileViewModel::kNameSetting, name_);
        if (onName_) {
            onName_();
        }
    }
    if (step_ == 3 && !folder_.empty()) {
        // Added to the existing folders (the player may come back to this screen later).
        auto folders = storage_.setting(kFoldersKey).value_or("");
        if (folders.find(folder_) == std::string::npos) {
            folders += (folders.empty() ? "" : "\n") + folder_;
            storage_.setSetting(kFoldersKey, folders);
            if (actions_.applyFolders) {
                std::vector<std::string> list;
                std::size_t start = 0;
                while (start < folders.size()) {
                    const auto end = folders.find('\n', start);
                    list.push_back(folders.substr(start, end == std::string::npos ? std::string::npos : end - start));
                    start = end == std::string::npos ? folders.size() : end + 1;
                }
                actions_.applyFolders(list);
            }
        }
    }
    if (step_ >= kLastStep) {
        finish();
        return;
    }
    ++step_;
    model_.DirtyVariable("step");
}

void WelcomeViewModel::onBack(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    if (step_ > 1) {
        --step_;
        model_.DirtyVariable("step");
    }
}

void WelcomeViewModel::finish() {
    storage_.setSetting(std::string(settings::kWelcomeDone), settings::writeSwitch(true));
    navigator_.show(Screen::Home);
}

void WelcomeViewModel::onName(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    name_ = args.empty() ? Rml::String() : args[0].Get<Rml::String>();
}

void WelcomeViewModel::onFolder(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    folder_ = args.empty() ? Rml::String() : args[0].Get<Rml::String>();
    while (!folder_.empty() && (folder_.back() == ' ' || folder_.back() == '\\' || folder_.back() == '/')) {
        folder_.pop_back();
    }
}

void WelcomeViewModel::onAnimations(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    const auto level = parseAnimationLevel(args.empty() ? "full" : args[0].Get<Rml::String>());
    animations_ = toString(level);
    storage_.setSetting(std::string(settings::kAnimations), animations_);
    if (actions_.applyAnimations) {
        actions_.applyAnimations(level);
    }
    model_.DirtyVariable("animations");
}

void WelcomeViewModel::onSounds(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) {
    sounds_ = !sounds_;
    storage_.setSetting(std::string(settings::kSounds), settings::writeSwitch(sounds_));
    if (actions_.applySounds) {
        actions_.applySounds(sounds_, settings::readVolume(storage_.setting(std::string(settings::kVolume))));
    }
    model_.DirtyVariable("sounds");
}

void WelcomeViewModel::onKey(Rml::DataModelHandle, Rml::Event& event, const Rml::VariantList& args) {
    const int key = args.empty() ? 0 : args[0].Get<int>(0);
    if (key == Rml::Input::KI_RETURN || key == Rml::Input::KI_NUMPADENTER) {
        // Enter validates the text box too (name, folder): the value comes with the change event first.
        if (event.GetTargetElement() != nullptr && event.GetTargetElement()->GetTagName() == "input") {
            event.GetTargetElement()->Blur();
        }
        Rml::VariantList none;
        onNext(model_, event, none);
    } else if (key == Rml::Input::KI_ESCAPE) {
        // Esc: one step back; on the first step it leaves the welcome (opened again from the
        // Settings by mistake, or skipped on the first start: the defaults stay).
        if (step_ > 1) {
            --step_;
            model_.DirtyVariable("step");
        } else {
            finish();
        }
    }
}

} // namespace hurbex
