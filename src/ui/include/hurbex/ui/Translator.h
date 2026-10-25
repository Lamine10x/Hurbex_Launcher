#pragma once
// Traductions : charge ui/i18n/<langue>.json et transforme une clé ("home.play")
// en texte ("Jouer"). Aucun texte n'est écrit en dur dans le code ou les écrans.

#include <filesystem>
#include <string>
#include <unordered_map>

namespace hurbex {

class Translator {
public:
    bool load(const std::filesystem::path& jsonFile);

    // Renvoie la traduction, ou la clé elle-même si elle manque (visible à l'écran : facile à repérer).
    [[nodiscard]] std::string tr(const std::string& key) const;
    [[nodiscard]] bool has(const std::string& key) const { return strings_.contains(key); }

private:
    std::unordered_map<std::string, std::string> strings_;
};

} // namespace hurbex
