#pragma once
// Fake network for the tests: answers from a table (address -> status and body), at once,
// and remembers every request.

#include "hurbex/core/ports/INetwork.h"

#include <map>
#include <string>
#include <vector>

namespace hurbex::test {

class FakeNetwork final : public INetwork {
public:
    std::map<std::string, HttpResponse> answers; // by exact address; missing = status 0 (no network)
    std::vector<std::string> asked;
    std::vector<HttpHeaders> headersSent;

    void get(const std::string& url, const HttpHeaders& headers, std::function<void(HttpResponse)> onDone) override {
        asked.push_back(url);
        headersSent.push_back(headers);
        const auto it = answers.find(url);
        onDone(it != answers.end() ? it->second : HttpResponse{});
    }
    void post(const std::string& url, const HttpHeaders& headers, const std::string&,
              std::function<void(HttpResponse)> onDone) override {
        get(url, headers, std::move(onDone));
    }
    [[nodiscard]] bool isOnline() const override { return true; }
};

} // namespace hurbex::test
