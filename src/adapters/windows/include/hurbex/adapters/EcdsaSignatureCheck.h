#pragma once
// ISignatureCheck with Windows' own cryptography (CNG, bcrypt.dll: part of Windows, nothing to
// ship): ECDSA on the P-256 curve over a SHA-256 hash, the signature OpenSSL makes in
// .github/workflows/release.yml.

#include "hurbex/core/ports/ISignatureCheck.h"

#include <string>
#include <string_view>

namespace hurbex {

class EcdsaSignatureCheck final : public ISignatureCheck {
public:
    // `publicKey`: the project's public key, 65 bytes: 0x04 then X then Y (32 bytes each), as
    // `openssl ec -pubout -outform DER` ends. A public key may ship in the app.
    explicit EcdsaSignatureCheck(std::string publicKey);

    [[nodiscard]] bool verify(std::string_view data, std::string_view signature) const override;

private:
    std::string publicKey_;
};

} // namespace hurbex
