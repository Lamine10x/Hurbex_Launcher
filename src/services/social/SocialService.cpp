#include "hurbex/social/SocialService.h"

#include <utility>

namespace hurbex {

SocialService::SocialService(INetwork& network, EventBus& bus, std::string supabaseUrl)
    : network_(network), bus_(bus), url_(std::move(supabaseUrl)) {}

std::string SocialService::discordSignInUrl(bool withFriends) const {
    // identify : pseudo et avatar ; guilds : serveurs (pour suggérer des amis Hurbex).
    std::string scopes = withFriends ? "identify%20guilds%20relationships.read" : "identify%20guilds";
    // TODO (v1.1) : ajouter le flux PKCE (code_challenge) et traiter hurbex://auth-callback
    // pour récupérer la session Supabase ; puis remplir le profil depuis Discord.
    (void)network_;
    (void)bus_;
    return url_ + "/auth/v1/authorize?provider=discord&scopes=" + scopes +
           "&redirect_to=hurbex%3A%2F%2Fauth-callback";
}

} // namespace hurbex
