// Tests of the updates of Hurbex (src/services/update/UpdateService.cpp): versions, GitHub's
// answer, the signature format, and the check / download with a fake network.
#include "FakeNetwork.h"
#include "MemoryStorage.h"
#include "TempDir.h"
#include "hurbex/update/UpdateService.h"

#include <catch2/catch_test_macros.hpp>

#include <fstream>

using namespace hurbex;

namespace {

const std::string kLatest = "https://api.github.com/repos/edyxem/Hurbex_Launcher/releases/latest";
const std::string kSetup = "https://github.com/edyxem/Hurbex_Launcher/releases/download/v1.0.1/Hurbex-1.0.1-setup.exe";

// GitHub's answer for a release with its installer and signature.
std::string release(const std::string& tag, bool draft = false, bool withSignature = true) {
    std::string json = R"({"tag_name":")" + tag + R"(","draft":)" + (draft ? "true" : "false") +
                       R"(,"prerelease":false,"html_url":"https://github.com/edyxem/Hurbex_Launcher/releases/tag/)" +
                       tag + R"(","assets":[{"name":"Hurbex-1.0.1-setup.exe","browser_download_url":")" + kSetup +
                       R"("})";
    if (withSignature) {
        json += R"(,{"name":"Hurbex-1.0.1-setup.exe.sig","browser_download_url":")" + kSetup + R"(.sig"})";
    }
    return json + "]}";
}

// A DER signature: SEQUENCE { INTEGER r, INTEGER s } with r = 0x00 + 32 bytes of 0xAA (high bit
// set) and s = 31 bytes of 0x11 (short: padded on the left).
std::string derSignature() {
    std::string r = std::string(1, '\0') + std::string(32, '\xAA');
    std::string s(31, '\x11');
    std::string body = std::string{'\x02', static_cast<char>(r.size())} + r + std::string{'\x02', static_cast<char>(s.size())} + s;
    return std::string{'\x30', static_cast<char>(body.size())} + body;
}

// Accepts only the expected signature of the expected data.
class FakeSignatureCheck final : public ISignatureCheck {
public:
    [[nodiscard]] bool verify(std::string_view data, std::string_view signature) const override {
        return data == "INSTALLER" && signature == std::string(32, '\xAA') + std::string(1, '\0') + std::string(31, '\x11');
    }
};

struct Setup {
    test::TempDir dir;
    test::FakeNetwork network;
    test::MemoryStorage storage;
    FakeSignatureCheck signatures;
    UpdateService service{network, storage, signatures, Version{1, 0, 0}, kLatest, dir.path() / "updates"};
};

} // namespace

TEST_CASE("Update: versions are read from tags and compared") {
    CHECK(parseVersion("1.2.3") == Version{1, 2, 3});
    CHECK(parseVersion("v10.0.12") == Version{10, 0, 12});
    CHECK_FALSE(parseVersion("1.2").has_value());
    CHECK_FALSE(parseVersion("1.2.3-beta").has_value());
    CHECK_FALSE(parseVersion("latest").has_value());
    CHECK(Version{1, 0, 1} > Version{1, 0, 0});
    CHECK(Version{1, 10, 0} > Version{1, 9, 9});
    CHECK(toString(Version{1, 0, 1}) == "1.0.1");
}

TEST_CASE("Update: GitHub's latest release, only with its installer and signature") {
    const auto found = parseLatestRelease(release("v1.0.1"));
    REQUIRE(found.has_value());
    CHECK(found->version == Version{1, 0, 1});
    CHECK(found->installerUrl == kSetup);
    CHECK(found->signatureUrl == kSetup + ".sig");
    CHECK(found->page.ends_with("/v1.0.1"));
    CHECK_FALSE(parseLatestRelease(release("v1.0.1", true)).has_value());        // a draft
    CHECK_FALSE(parseLatestRelease(release("v1.0.1", false, false)).has_value()); // no signature
    CHECK_FALSE(parseLatestRelease(release("nightly")).has_value());
    CHECK_FALSE(parseLatestRelease("not json").has_value());
}

TEST_CASE("Update: an OpenSSL signature becomes the 64 bytes Windows reads") {
    const auto raw = derSignatureToRaw(derSignature());
    REQUIRE(raw.has_value());
    CHECK(raw->size() == 64);
    CHECK(raw->substr(0, 32) == std::string(32, '\xAA'));                         // leading 0x00 removed
    CHECK(raw->substr(32) == std::string(1, '\0') + std::string(31, '\x11')); // padded on the left
    CHECK_FALSE(derSignatureToRaw("").has_value());
    CHECK_FALSE(derSignatureToRaw(derSignature().substr(0, 20)).has_value());
}

TEST_CASE("Update: offered only when newer, and only when the check is on") {
    Setup s;
    s.network.answers[kLatest] = {200, release("v1.0.1")};
    std::optional<Release> offered;
    s.service.check([&](std::optional<Release> r) { offered = r; });
    REQUIRE(offered.has_value());
    CHECK(offered->version == Version{1, 0, 1});

    // The same version as this Hurbex: nothing to offer.
    s.network.answers[kLatest] = {200, R"({"tag_name":"v1.0.0","assets":[]})"};
    bool called = false;
    s.service.check([&](std::optional<Release> r) { called = true; CHECK_FALSE(r.has_value()); });
    CHECK(called);

    // Turned off in Settings: GitHub is not even asked.
    s.storage.settings[std::string(UpdateService::kCheckSettingKey)] = "off";
    s.network.asked.clear();
    s.service.check([](std::optional<Release> r) { CHECK_FALSE(r.has_value()); });
    CHECK(s.network.asked.empty());
}

TEST_CASE("Update: the installer is kept only when its signature is right") {
    Setup s;
    const auto offered = parseLatestRelease(release("v1.0.1"));
    REQUIRE(offered.has_value());
    s.network.answers[kSetup + ".sig"] = {200, derSignature()};
    s.network.answers[kSetup] = {200, "INSTALLER"};
    std::optional<std::filesystem::path> file;
    s.service.download(*offered, [&](std::optional<std::filesystem::path> f) { file = f; });
    REQUIRE(file.has_value());
    CHECK(file->filename() == "Hurbex-1.0.1-setup.exe");
    std::ifstream in(*file, std::ios::binary);
    CHECK(std::string(std::istreambuf_iterator<char>(in), {}) == "INSTALLER");

    // Another file behind the same address (tampered): refused, nothing written.
    Setup bad;
    bad.network.answers[kSetup + ".sig"] = {200, derSignature()};
    bad.network.answers[kSetup] = {200, "SOMETHING ELSE"};
    bool called = false;
    bad.service.download(*offered, [&](std::optional<std::filesystem::path> f) { called = true; CHECK_FALSE(f.has_value()); });
    CHECK(called);
    CHECK_FALSE(std::filesystem::exists(bad.dir.path() / "updates" / "Hurbex-1.0.1-setup.exe"));
}
