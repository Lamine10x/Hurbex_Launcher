#include "hurbex/adapters/WinHttpNetwork.h"

#include <windows.h>
#include <winhttp.h>

namespace hurbex {

WinHttpNetwork::WinHttpNetwork() {
    session_ = WinHttpOpen(L"Hurbex/0.1", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                           WINHTTP_NO_PROXY_BYPASS, WINHTTP_FLAG_ASYNC);
}

WinHttpNetwork::~WinHttpNetwork() {
    if (session_ != nullptr) {
        WinHttpCloseHandle(static_cast<HINTERNET>(session_));
    }
}

void WinHttpNetwork::get(const std::string& url, const HttpHeaders& headers, std::function<void(HttpResponse)> onDone) {
    // TODO (semaine 5) : WinHttpCrackUrl, WinHttpConnect, WinHttpOpenRequest, envoi asynchrone,
    // lecture du corps, puis onDone({status, body}). En attendant : « pas de réseau ».
    (void)url;
    (void)headers;
    onDone(HttpResponse{});
}

void WinHttpNetwork::post(const std::string& url, const HttpHeaders& headers, const std::string& body,
                          std::function<void(HttpResponse)> onDone) {
    (void)url;
    (void)headers;
    (void)body;
    onDone(HttpResponse{}); // TODO (semaine 5)
}

bool WinHttpNetwork::isOnline() const {
    return false; // TODO (semaine 5) : INetworkListManager::get_IsConnectedToInternet
}

} // namespace hurbex
