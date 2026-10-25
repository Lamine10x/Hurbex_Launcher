#pragma once
// Social (v1.1) : compte par code e-mail, amis, présence, chat, invitations,
// wishlist avec meilleure offre LÉGALE (GG.deals, cité avec lien).
// Tout passe par Supabase ; jamais de mot de passe de plateforme dans Hurbex.

#include "hurbex/core/EventBus.h"
#include "hurbex/core/ports/INetwork.h"

#include <string>

namespace hurbex {

class SocialService {
public:
    SocialService(INetwork& network, EventBus& bus, std::string supabaseUrl);

    // Étape 1 de la connexion : envoie un code à 6 chiffres par e-mail.
    void requestEmailCode(const std::string& email);

private:
    INetwork& network_;
    EventBus& bus_;
    std::string url_;
};

} // namespace hurbex
