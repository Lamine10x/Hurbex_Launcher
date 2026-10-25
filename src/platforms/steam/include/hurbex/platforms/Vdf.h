#pragma once
// Lecteur du format texte « VDF / KeyValues » de Valve (libraryfolders.vdf, appmanifest_*.acf).
//
//   "AppState" { "appid" "570"  "name" "Dota 2" }
//
// Les clés sont mises en minuscules (Steam ne respecte pas toujours la casse).

#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace hurbex::vdf {

struct Node {
    std::map<std::string, std::string> values;
    std::map<std::string, Node> children;

    [[nodiscard]] const Node* child(const std::string& key) const;
    [[nodiscard]] std::optional<std::string> value(const std::string& key) const;
};

// Renvoie la racine (qui contient le premier bloc, ex. children["appstate"]), ou rien si le texte est invalide.
std::optional<Node> parse(std::string_view text);

} // namespace hurbex::vdf
