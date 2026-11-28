#pragma once
// Updates of Hurbex itself (not of the games).
//
// 1. check(): asks GitHub for the latest release of the project (the public API, nothing about
//    the player is sent) and says whether it is newer than this copy of Hurbex.
// 2. The header offers it ("Hurbex 1.0.1 is available": Install or Later). Never during a game.
// 3. download(): downloads the installer and its signature, checks the signature with the
//    project's public key (ISignatureCheck), and only then keeps the installer on disk.
// 4. src/app starts the installer (silent, per user) and closes Hurbex; the installer opens the
//    new version.
//
// The releases are made by .github/workflows/release.yml: each one carries
// Hurbex-<version>-setup.exe and Hurbex-<version>-setup.exe.sig (ECDSA P-256 over SHA-256, signed
// with the private key kept in the repository's secrets).
//
// Threads: the callbacks run on the network thread (INetwork); src/app brings them back.

#include "hurbex/core/ports/INetwork.h"
#include "hurbex/core/ports/ISignatureCheck.h"
#include "hurbex/core/ports/IStorage.h"

#include <compare>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace hurbex {

struct Version {
    int major = 0;
    int minor = 0;
    int patch = 0;
    friend auto operator<=>(const Version&, const Version&) = default;
};

// "1.2.3" or "v1.2.3" (a git tag); anything else: empty.
[[nodiscard]] std::optional<Version> parseVersion(std::string_view text);
[[nodiscard]] std::string toString(const Version& version);

struct Release {
    Version version;
    std::string installerUrl; // Hurbex-<version>-setup.exe
    std::string signatureUrl; // Hurbex-<version>-setup.exe.sig
    std::string page;         // the release page on GitHub (its notes)
};

// The answer of GitHub's "latest release" API. Empty when it is not a usable release: a draft,
// a pre-release, a tag that is not a version, or no installer with its signature.
[[nodiscard]] std::optional<Release> parseLatestRelease(const std::string& json);

// An ECDSA signature as OpenSSL writes it (DER: SEQUENCE of two INTEGERs) -> 64 bytes (r, s),
// the form Windows reads. Empty when it is not such a signature.
[[nodiscard]] std::optional<std::string> derSignatureToRaw(std::string_view der);

class UpdateService {
public:
    // `latestUrl`: https://api.github.com/repos/<owner>/<repo>/releases/latest.
    // `downloads`: where the checked installer is written.
    UpdateService(INetwork& network, IStorage& storage, const ISignatureCheck& signatures, Version current,
                  std::string latestUrl, std::filesystem::path downloads);

    // The setting "update.check" (Settings): on unless the player turned it off.
    [[nodiscard]] bool checkEnabled();

    // Asks for the latest release; done(the release) only when it is newer than this Hurbex and
    // the check is on. done(nothing) otherwise, also offline. Always called once.
    void check(std::function<void(std::optional<Release>)> done);

    // Downloads the installer and its signature; done(path of the installer) only when the
    // signature is right. A wrong or missing signature: done(nothing), nothing kept on disk.
    void download(const Release& release, std::function<void(std::optional<std::filesystem::path>)> done);

    [[nodiscard]] const Version& current() const { return current_; }

    static constexpr std::string_view kCheckSettingKey = "update.check";

private:
    INetwork& network_;
    IStorage& storage_;
    const ISignatureCheck& signatures_;
    Version current_;
    std::string latestUrl_;
    std::filesystem::path downloads_;
};

} // namespace hurbex
