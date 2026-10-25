#pragma once
// Métadonnées : fiche (IGDB) et jaquettes (SteamGridDB), via une fonction serveur
// Supabase qui GARDE LES CLÉS. Le client n'a jamais de clé secrète.
// Tout est mis en cache : une fiche n'est téléchargée qu'une fois. (Semaine 5)

#include "hurbex/core/Game.h"
#include "hurbex/core/ports/INetwork.h"
#include "hurbex/core/ports/IStorage.h"

#include <functional>
#include <optional>
#include <string>

namespace hurbex {

struct GameMetadata {
    std::string description;
    std::string genres;     // « Action · RPG »
    std::string coverUrl;
    std::string rawJson;    // réponse complète, gardée en cache
};

class MetadataService {
public:
    // endpoint : adresse publique de la fonction serveur, ex. https://<projet>.supabase.co/functions/v1/metadata
    MetadataService(INetwork& network, IStorage& storage, std::string endpoint);

    void fetch(const Game& game, std::function<void(std::optional<GameMetadata>)> onDone);

private:
    INetwork& network_;
    IStorage& storage_;
    std::string endpoint_;
};

std::string urlEncode(const std::string& text);

} // namespace hurbex
