#pragma once
// Registre des plateformes : src/app y inscrit chaque plateforme au démarrage.
// Le reste du code parcourt le registre sans connaître le nom des plateformes.

#include "hurbex/core/ports/IPlatform.h"

#include <memory>
#include <vector>

namespace hurbex {

class PlatformRegistry {
public:
    void add(std::unique_ptr<IPlatform> platform);

    [[nodiscard]] IPlatform* find(PlatformId id) const;
    [[nodiscard]] const std::vector<std::unique_ptr<IPlatform>>& all() const { return platforms_; }
    [[nodiscard]] std::size_t size() const { return platforms_.size(); }

private:
    std::vector<std::unique_ptr<IPlatform>> platforms_;
};

} // namespace hurbex
