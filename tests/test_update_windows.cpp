// Test of the real signature check (src/adapters/windows/EcdsaSignatureCheck.cpp, Windows CNG)
// with a signature made by OpenSSL, as .github/workflows/release.yml makes it. The key here is a
// TEST key made for this file only: it is not the key of Hurbex's updates.
#include "TempDir.h"
#include "hurbex/adapters/EcdsaSignatureCheck.h"
#include "hurbex/adapters/WindowsSystem.h"
#include "hurbex/update/UpdateService.h"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <string>

using namespace hurbex;

namespace {

std::string fromHex(std::string_view hex) {
    std::string bytes;
    for (std::size_t i = 0; i + 1 < hex.size(); i += 2) {
        bytes.push_back(static_cast<char>(std::stoi(std::string(hex.substr(i, 2)), nullptr, 16)));
    }
    return bytes;
}

// openssl ecparam -name prime256v1 -genkey; the public key (0x04, X, Y).
const std::string kTestPublicKey = fromHex(
    "0479720d0a54c269dbf2003b39c3f3b03dea385d53d792d0e52d042023c348ed14"
    "02ad37e18552e4aefb1e747af9651ce6f68738db86fe6a7aed7342705d72baba");
// openssl dgst -sha256 -sign: the signature of "Hurbex installer test" (DER).
const std::string kTestSignature = fromHex(
    "3046022100c30caf58b3f8d1d18ad3de57b36c8cf80f3378b2f18fe127e0deafb70497d729"
    "0221009d6c15f11784e8dda8149951564ef9cb2ea2829a28432e5155b8e28a9434d56a");

} // namespace

TEST_CASE("Update signature: an OpenSSL signature is accepted by Windows, a changed file is not") {
    const EcdsaSignatureCheck check(kTestPublicKey);
    const auto raw = derSignatureToRaw(kTestSignature);
    REQUIRE(raw.has_value());
    CHECK(check.verify("Hurbex installer test", *raw));
    CHECK_FALSE(check.verify("Hurbex installer tesT", *raw)); // one letter changed
    std::string other = *raw;
    other[10] = static_cast<char>(other[10] ^ 0x01);
    CHECK_FALSE(check.verify("Hurbex installer test", other)); // signature changed
    CHECK_FALSE(EcdsaSignatureCheck("bad key").verify("Hurbex installer test", *raw));
}

TEST_CASE("Signatures: the publisher of a signed program, nothing for an unsigned file") {
    const WindowsSystem system;
    // Installed with Visual Studio, on the development PC and on the GitHub machines.
    const std::filesystem::path vswhere = "C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe";
    if (std::filesystem::exists(vswhere)) {
        const auto signer = system.signerOf(vswhere);
        REQUIRE(signer);
        CHECK(signer->starts_with("Microsoft"));
    }
    const test::TempDir dir;
    dir.write("fake/RiotClientServices.exe", "MZ not really a program");
    CHECK_FALSE(system.signerOf(dir.path() / "fake/RiotClientServices.exe"));
    CHECK_FALSE(system.signerOf(dir.path() / "missing.exe"));
}
