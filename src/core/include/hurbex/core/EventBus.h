#pragma once
// Bus d'événements : publier / s'abonner, sans que les modules se connaissent.
//
//   bus.subscribe<events::PartieTerminee>([](const auto& e) { ... });
//   bus.publish(events::PartieTerminee{session});
//
// Les abonnés sont appelés sur le fil qui publie. Un service qui travaille sur
// un autre fil doit repasser par le fil de l'interface avant de toucher l'écran.

#include <cstdint>
#include <functional>
#include <mutex>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

namespace hurbex {

class EventBus {
public:
    using SubscriptionId = std::uint64_t;

    template <typename Event>
    SubscriptionId subscribe(std::function<void(const Event&)> handler) {
        std::scoped_lock lock(mutex_);
        const SubscriptionId id = nextId_++;
        handlers_[std::type_index(typeid(Event))].push_back(
            {id, [h = std::move(handler)](const void* e) { h(*static_cast<const Event*>(e)); }});
        return id;
    }

    void unsubscribe(SubscriptionId id) {
        std::scoped_lock lock(mutex_);
        for (auto& [type, list] : handlers_) {
            std::erase_if(list, [id](const Entry& entry) { return entry.id == id; });
        }
    }

    template <typename Event>
    void publish(const Event& event) const {
        std::vector<Entry> copy; // copie : un abonné peut s'abonner/désabonner pendant l'appel
        {
            std::scoped_lock lock(mutex_);
            const auto it = handlers_.find(std::type_index(typeid(Event)));
            if (it == handlers_.end()) {
                return;
            }
            copy = it->second;
        }
        for (const auto& entry : copy) {
            entry.call(&event);
        }
    }

private:
    struct Entry {
        SubscriptionId id;
        std::function<void(const void*)> call;
    };

    mutable std::mutex mutex_;
    std::unordered_map<std::type_index, std::vector<Entry>> handlers_;
    SubscriptionId nextId_ = 1;
};

} // namespace hurbex
