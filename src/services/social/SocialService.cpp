#include "hurbex/social/SocialService.h"

#include <utility>

namespace hurbex {

SocialService::SocialService(INetwork& network, EventBus& bus, std::string supabaseUrl)
    : network_(network), bus_(bus), url_(std::move(supabaseUrl)) {}

void SocialService::requestEmailCode(const std::string& email) {
    // TODO (v1.1) : POST {url_}/auth/v1/otp avec la clé publique « anon » (pas secrète).
    (void)email;
    (void)bus_;
    (void)network_;
}

} // namespace hurbex
