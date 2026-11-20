#pragma once
// View-model of the platforms screen (ui/screens/platforms.rml, data model "platforms"),
// opened from Settings > Platforms or from the empty library (design/captures/Plateformes.png).
// One card per platform: detected or not, installed games, folder, "include in my library",
// "Scan again". No account in v1: linked accounts come with the social module (v1.1).

#include "hurbex/core/Types.h"
#include "hurbex/core/ports/IStorage.h"
#include "hurbex/library/LibraryService.h"
#include "hurbex/ui/Navigator.h"
#include "hurbex/ui/Translator.h"

#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Types.h>

#include <functional>
#include <vector>

namespace Rml {
class Context;
}

namespace hurbex {

// Disk work asked by the screen; every callback is called on the UI thread.
struct PlatformsActions {
    // Which platforms are installed on this PC (reads the registry and files: worker thread).
    std::function<void(std::function<void(std::vector<PlatformId>)>)> installed;
    // Scans the platforms again; the callback comes when the library is up to date.
    std::function<void(std::function<void()>)> rescan;
    // The library changed (a platform included or excluded): the home screen reloads.
    std::function<void()> libraryChanged;
};

struct PlatformCardVM {
    int index = 0;
    Rml::String key, name, badge, subtitle, folder;
    int games = 0;
    bool detected = false;
    bool included = true;
};

class PlatformsViewModel {
public:
    PlatformsViewModel(LibraryService& library, IStorage& storage, INavigator& navigator, const Translator& tr,
                       PlatformsActions actions);

    bool bind(Rml::Context& context);
    // Reads the library and asks which platforms are installed (called when the screen is shown).
    void refresh();
    // Applies the saved "include in my library" choices to the library (at start-up).
    static void applyExcluded(LibraryService& library, IStorage& storage);

private:
    void onBack(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&);
    void onToggle(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args);
    void onRescan(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&);
    void onKey(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args);
    void rebuild();

    LibraryService& library_;
    IStorage& storage_;
    INavigator& navigator_;
    const Translator& tr_;
    PlatformsActions actions_;
    Rml::DataModelHandle model_;

    std::vector<PlatformId> installed_;
    bool known_ = false; // the installed list has arrived

    // Bound data.
    std::vector<PlatformCardVM> cards_;
    int gameCount_ = 0, detectedCount_ = 0, excludedCount_ = 0;
    bool scanning_ = false;
    Rml::String status_;
};

} // namespace hurbex
