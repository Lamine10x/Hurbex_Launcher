#pragma once
// The share card drawn with Direct2D and DirectWrite into a WIC bitmap (all part of Windows),
// then saved as PNG or put on the clipboard. Fonts: the files in ShareCard::fontsFolder are
// loaded for this card only (DirectWrite font set, Windows 10 1709 or later); without them the
// card uses Segoe UI.

#include "hurbex/core/ports/IShareCard.h"

namespace hurbex {

class ShareCardRenderer final : public IShareCard {
public:
    bool savePng(const ShareCard& card, const std::filesystem::path& file) override;
    bool copyToClipboard(const ShareCard& card) override;

    static constexpr int kWidth = 1200;
    static constexpr int kHeight = 630;
};

} // namespace hurbex
