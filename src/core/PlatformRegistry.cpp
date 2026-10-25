#include "hurbex/core/PlatformRegistry.h"

#include <stdexcept>

namespace hurbex {

void PlatformRegistry::add(std::unique_ptr<IPlatform> platform) {
    if (!platform) {
        throw std::invalid_argument("PlatformRegistry::add : plateforme nulle");
    }
    if (find(platform->id()) != nullptr) {
        throw std::logic_error("PlatformRegistry::add : plateforme déjà inscrite");
    }
    platforms_.push_back(std::move(platform));
}

IPlatform* PlatformRegistry::find(PlatformId id) const {
    for (const auto& p : platforms_) {
        if (p->id() == id) {
            return p.get();
        }
    }
    return nullptr;
}

} // namespace hurbex
