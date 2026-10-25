#pragma once
// Réseau par WinHTTP (TLS de Windows, rien à embarquer). Implémente INetwork.
// Les requêtes partent sur un fil dédié ; la réponse revient dans un rappel. (Semaine 5)

#include "hurbex/core/ports/INetwork.h"

namespace hurbex {

class WinHttpNetwork final : public INetwork {
public:
    WinHttpNetwork();
    ~WinHttpNetwork() override;

    void get(const std::string& url, const HttpHeaders& headers, std::function<void(HttpResponse)> onDone) override;
    void post(const std::string& url, const HttpHeaders& headers, const std::string& body,
              std::function<void(HttpResponse)> onDone) override;
    [[nodiscard]] bool isOnline() const override;

private:
    void* session_ = nullptr; // HINTERNET
};

} // namespace hurbex
