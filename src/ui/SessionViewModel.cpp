#include "hurbex/ui/SessionViewModel.h"

#include "hurbex/ui/GameColor.h"

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/Event.h>
#include <RmlUi/Core/Input.h>

#include <format>

namespace hurbex {

SessionViewModel::SessionViewModel(LibraryService& library, SessionService& sessions, IStorage& storage,
                                   const Translator& tr)
    : library_(library), sessions_(sessions), storage_(storage), tr_(tr) {}

bool SessionViewModel::bind(Rml::Context& context) {
    Rml::DataModelConstructor ctor = context.CreateDataModel("session");
    if (!ctor) {
        return false;
    }
    ctor.Bind("state", &state_);
    ctor.Bind("name", &name_);
    ctor.Bind("art", &art_);
    ctor.Bind("note", &note_);
    ctor.Bind("started_at", &startedAt_);
    ctor.Bind("duration", &duration_);
    ctor.Bind("total", &total_);
    ctor.Bind("session_count", &sessionCount_);
    ctor.Bind("fps", &fps_);
    ctor.Bind("extra", &extra_);
    ctor.BindEventCallback("skip", &SessionViewModel::onSkip, this);
    ctor.BindEventCallback("close", &SessionViewModel::onClose, this);
    ctor.BindEventCallback("note_changed", &SessionViewModel::onNote, this);
    ctor.BindEventCallback("key", &SessionViewModel::onKey, this);
    model_ = ctor.GetModelHandle();
    return true;
}

Units SessionViewModel::units() const {
    return Units{tr_.tr("units.hour"), tr_.tr("units.minute"), tr_.tr("units.gigabyte"), tr_.tr("units.megabyte")};
}

void SessionViewModel::show(const Rml::String& state) {
    state_ = state;
    visible_ = true;
    if (model_) {
        model_.DirtyAllVariables();
    }
    if (setVisible_) {
        setVisible_(true);
    }
}

void SessionViewModel::close() {
    state_ = "none";
    visible_ = false;
    if (setVisible_) {
        setVisible_(false);
    }
}

void SessionViewModel::gameStarted(const GameId& id, Clock::time_point at) {
    gameId_ = id;
    const auto game = library_.find(id);
    name_ = game ? game->name : id;
    const auto c = gameColors(id);
    art_ = toHex(c.accent); // plain colour under the pre-drawn vignette (a full-screen gradient is too slow)
    note_ = storage_.note(id);
    startedAt_ = formatDateTime(at, tr_.tr("app.locale")).substr(11); // "21:05"
    extra_.clear();
    show("launching");
}

void SessionViewModel::finishLaunch() {
    if (state_ != "launching") {
        return;
    }
    state_ = "playing";
    visible_ = false;
    if (setVisible_) {
        setVisible_(false);
    }
    if (launchDone_) {
        launchDone_();
    }
}

void SessionViewModel::launchTimeUp() { finishLaunch(); }

void SessionViewModel::windowShownDuringGame() {
    if (state_ == "playing" && !visible_) {
        show("playing");
    }
}

void SessionViewModel::gameEnded(const Session& session) {
    if (session.game != gameId_) {
        gameStarted(session.game, session.start); // ended without a launching screen: still show the recap
    }
    const Units u = units();
    duration_ = formatDuration(session.duration(), u);
    total_ = formatDuration(sessions_.totalPlaytime(session.game), u);
    sessionCount_ = std::to_string(storage_.sessionsFor(session.game).size());
    fps_ = session.averageFps ? std::format("{:.0f}", *session.averageFps) : Rml::String();
    show("recap");
}

void SessionViewModel::setRecapExtra(const Rml::String& text) {
    extra_ = text;
    if (model_) {
        model_.DirtyVariable("extra");
    }
}

void SessionViewModel::onSkip(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) { finishLaunch(); }

void SessionViewModel::onClose(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList&) { close(); }

void SessionViewModel::onNote(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args) {
    note_ = args.empty() ? Rml::String() : args[0].Get<Rml::String>();
    if (!gameId_.empty()) {
        storage_.setNote(gameId_, note_);
    }
}

void SessionViewModel::onKey(Rml::DataModelHandle, Rml::Event& event, const Rml::VariantList& args) {
    if (event.GetTargetElement() != nullptr && event.GetTargetElement()->GetTagName() == "textarea") {
        return; // typing the note
    }
    const int key = args.empty() ? Rml::Input::KI_UNKNOWN : args[0].Get<int>(Rml::Input::KI_UNKNOWN);
    if (state_ == "launching" && (key == Rml::Input::KI_SPACE || key == Rml::Input::KI_ESCAPE)) {
        finishLaunch();
    } else if (state_ != "launching" && (key == Rml::Input::KI_ESCAPE || key == Rml::Input::KI_RETURN)) {
        close();
    }
}

} // namespace hurbex
