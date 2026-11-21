#pragma once
// View-model of the Statistics screen (ui/screens/stats.rml, data model "stats").
// The numbers come from computeStats (sessions service); this class only formats them.

#include "hurbex/core/ports/IStorage.h"
#include "hurbex/library/LibraryService.h"
#include "hurbex/sessions/PlayStats.h"
#include "hurbex/ui/Format.h"
#include "hurbex/ui/Navigator.h"
#include "hurbex/ui/Translator.h"

#include <functional>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Types.h>

#include <vector>

namespace Rml {
class Context;
}

namespace hurbex {

struct CalendarDayVM {
    int level = 0;   // 0 = not played … 4 = a lot; -1 = outside the period (padding)
    Rml::String number; // day of the month ("14"), shown in the week and month views
};
struct CalendarWeekVM {
    std::vector<CalendarDayVM> days; // 7 days, Monday first
    Rml::String month;               // month name on the first week of a month, else empty
};
struct TopGameVM {
    Rml::String name;
    Rml::String hours;
    Rml::String width; // bar length, "73%"
    Rml::String art;
};

class StatsViewModel {
public:
    StatsViewModel(IStorage& storage, LibraryService& library, const Translator& tr);

    bool bind(Rml::Context& context);
    void refresh(); // reads the sessions again (when the screen is shown, after a session)
    // The cover file of a game (empty: none), for the small pictures of the most played games.
    void setCoverLookup(std::function<std::string(const GameId&)> lookup) { coverLookup_ = std::move(lookup); }

private:
    std::function<std::string(const GameId&)> coverLookup_;
    void onPeriod(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args);

    IStorage& storage_;
    LibraryService& library_;
    const Translator& tr_;
    Rml::DataModelHandle model_;
    StatsPeriod period_ = StatsPeriod::Year;

    Rml::String periodKey_ = "year", playtime_, sessions_, days_, favoriteDay_, streak_, longest_;
    std::vector<CalendarWeekVM> weeks_;
    std::vector<TopGameVM> top_;
    bool empty_ = true;
};

} // namespace hurbex
