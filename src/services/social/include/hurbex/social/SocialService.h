#pragma once
// Social (v1.1) : connexion avec son compte DISCORD, amis, présence, chat, invitations,
// wishlist avec meilleure offre LÉGALE (GG.deals, cité avec lien).
// Tout passe par Supabase ; jamais de mot de passe dans Hurbex : la connexion se fait
// sur la page officielle de Discord, dans le navigateur.

#include "hurbex/core/EventBus.h"
#include "hurbex/core/ports/INetwork.h"

#include <string>

namespace hurbex {

class SocialService {
public:
    SocialService(INetwork& network, EventBus& bus, std::string supabaseUrl);

    // Étape 1 de la connexion : adresse de la page « Se connecter avec Discord »
    // (fournisseur Discord de Supabase Auth). L'application l'ouvre dans le navigateur ;
    // Discord renvoie ensuite vers hurbex://auth-callback.
    // withFriends = true ajoute le scope relationships.read (liste d'amis), qui n'est
    // utilisable que si Discord a accordé l'accès Social SDK à l'application.
    [[nodiscard]] std::string discordSignInUrl(bool withFriends = false) const;

private:
    INetwork& network_;
    EventBus& bus_;
    std::string url_;
};

} // namespace hurbex
