#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace hurbex::core {

// Un rôle qu'un bouton ou un axe de manette peut jouer dans l'interface Hurbex.
enum class GamepadAction : std::uint8_t {
    Up,        // monter dans une liste / menu
    Down,      // descendre
    Left,      // aller à gauche / page précédente
    Right,     // aller à droite / page suivante
    Confirm,   // valider / ouvrir (croix sur PS, A sur Xbox)
    Back,      // revenir / fermer (rond sur PS, B sur Xbox)
    Menu,      // ouvrir le menu contextuel / options
    Share,     // partager / voir plus (bouton Share sur PS)
    Options,   // options / pause (bouton Options sur PS)
    Count      // nombre d'actions (sentinelle)
};

// Une entrée physique de manette, lisible sans dépendre de Windows.
struct GamepadInputCode {
    enum class Type : std::uint8_t {
        Button,   // bouton numérique (appuyé / relâché)
        Axis,     // axe analogique avec un seuil et une direction
        Dpad,     // croix directionnelle (haut/bas/gauche/droite)
        Touchpad  // pavé tactile (zone ou clic)
    };

    Type type = Type::Button;
    // Pour un bouton : index du bouton (XInput 0..14, ou autre selon backend).
    // Pour un axe : index de l'axe.
    // Pour le D-pad : direction (0=haut,1=bas,2=gauche,3=droite).
    std::uint16_t index = 0;
    // Pour un axe : 1 = positif, -1 = négatif. Ignoré pour les autres types.
    int direction = 1;
    // Seuil pour considérer un axe comme activé (0..32767). Ignoré hors Axis.
    std::uint16_t threshold = 8000;

    [[nodiscard]] bool operator==(const GamepadInputCode&) const = default;
};

// Une affectation : une action de l'interface déclenchée par une entrée physique.
struct GamepadBinding {
    GamepadAction action = GamepadAction::Up;
    GamepadInputCode code;

    [[nodiscard]] bool operator==(const GamepadBinding&) const = default;
};

// Mapping par défaut pour une manette Xbox/XInput : D-pad et stick gauche pour la
// navigation, A pour valider, B pour revenir.
inline std::vector<GamepadBinding> defaultGamepadBindings() {
    return {
        {GamepadAction::Up,    {GamepadInputCode::Type::Dpad, 0, 1, 0}},
        {GamepadAction::Down,  {GamepadInputCode::Type::Dpad, 1, 1, 0}},
        {GamepadAction::Left,  {GamepadInputCode::Type::Dpad, 2, 1, 0}},
        {GamepadAction::Right, {GamepadInputCode::Type::Dpad, 3, 1, 0}},
        {GamepadAction::Confirm, {GamepadInputCode::Type::Button, 0, 1, 0}}, // A / croix
        {GamepadAction::Back,      {GamepadInputCode::Type::Button, 1, 1, 0}}, // B / rond
        {GamepadAction::Menu,      {GamepadInputCode::Type::Button, 3, 1, 0}}, // X / carré
        {GamepadAction::Share,     {GamepadInputCode::Type::Button, 6, 1, 0}}, // Share / back
        {GamepadAction::Options,   {GamepadInputCode::Type::Button, 7, 1, 0}}, // Options / start
    };
}

} // namespace hurbex::core
