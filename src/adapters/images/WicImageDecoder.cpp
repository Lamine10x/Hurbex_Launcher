#include "hurbex/adapters/WicImageDecoder.h"

namespace hurbex {

std::optional<DecodedImage> WicImageDecoder::decode(const std::filesystem::path& file, int maxWidth, int maxHeight) {
    // TODO (semaine 5) : IWICImagingFactory -> CreateDecoderFromFilename -> IWICBitmapScaler
    // -> IWICFormatConverter (GUID_WICPixelFormat32bppPRGBA) -> CopyPixels.
    (void)file;
    (void)maxWidth;
    (void)maxHeight;
    return std::nullopt;
}

} // namespace hurbex
