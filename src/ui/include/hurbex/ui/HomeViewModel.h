#pragma once
// Modèle de vue de l'accueil (ui/screens/home.rml) : la liste des jeux affichés,
// le jeu choisi, et les actions (jouer, favori, changer de vue).
// Il ne contient AUCUNE règle métier : il transforme les données des services
// en données d'écran, et transmet les actions aux services.

#include "hurbex/launch/LaunchService.h"
#include "hurbex/library/LibraryService.h"
#include "hurbex/sessions/SessionService.h"
#include "hurbex/ui/GameColor.h"
#include "hurbex/ui/Translator.h"

#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/Types.h>

#include <string>
#include <vector>

namespace Rml {
class Context;
}

namespace hurbex {

// Une carte de jeu telle que l'écran la voit (que des textes et des booléens).
struct GameCardVM {
    Rml::String id;
    Rml::String name;
    Rml::String platform;  // nom traduit (« Steam », « Dossier local »)
    Rml::String playtime;  // « 12 h »
    bool needsUpdate = false;
    bool favorite = false;
    Rml::String art;       // card gradient in the game's colour (RCSS decorator)
};

// What the view-model asks from the View (implemented by HomeView, faked in tests).
class IHomeView {
public:
    virtual ~IHomeView() = default;
    // The ambient background takes the colour of the selected game.
    virtual void showAmbient(Rgb colour, float seconds) = 0;
};

class HomeViewModel {
public:
    HomeViewModel(LibraryService& library, LaunchService& launch, SessionService& sessions, const Translator& tr);

    // Crée le data-model "home". À appeler AVANT de charger home.rml.
    bool bind(Rml::Context& context);

    // Relit la bibliothèque (après une analyse, une partie…) et met l'écran à jour.
    void refresh();

    // Connects the View once home.rml is loaded (may stay null, e.g. before loading).
    void setView(IHomeView* view);

private:
    void onPlay(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args);
    void onSelect(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args);
    void onToggleFavorite(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args);
    void onToggleView(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args);
    void onKeyDown(Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& args); // V, ←, →, Entrée
    void play(int index);
    void select(int index);
    void toggleView();
    void updateCurrent();
    void showCurrentColour(float seconds);

    LibraryService& library_;
    LaunchService& launch_;
    SessionService& sessions_;
    const Translator& tr_;

    Rml::DataModelHandle model_;
    std::vector<GameCardVM> games_;
    GameCardVM current_;        // copie du jeu choisi (affiché en grand)
    int selected_ = 0;
    bool gridView_ = false;     // V : carrousel <-> grille
    Rml::String status_;        // message bref (« Lancement de… »)
    IHomeView* view_ = nullptr;
    GameId shownColourOf_;      // game whose colour is currently on the ambient background
};

} // namespace hurbex
