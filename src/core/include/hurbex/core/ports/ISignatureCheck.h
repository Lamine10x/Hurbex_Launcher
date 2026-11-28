#pragma once
// Port: checks that a downloaded file was signed by the Hurbex project (the installer of an update).
// Implemented by src/adapters/windows (Windows' own cryptography, CNG: nothing to ship).

#include <string_view>

namespace hurbex {

class ISignatureCheck {
public:
    virtual ~ISignatureCheck() = default;

    // `signature`: the ECDSA P-256 signature of the SHA-256 of `data`, as 64 bytes (r then s).
    // True only when it was made with the project's private key.
    [[nodiscard]] virtual bool verify(std::string_view data, std::string_view signature) const = 0;
};

} // namespace hurbex
