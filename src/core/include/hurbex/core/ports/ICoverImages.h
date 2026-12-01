#pragma once
// Port: turns a picture chosen by the player into a cover file that Hurbex can draw.
// Implemented by src/adapters/images (WIC, part of Windows, then an uncompressed TGA file:
// the only image format the RmlUi DX11 backend reads).

#include <filesystem>

namespace hurbex {

class ICoverImages {
public:
    virtual ~ICoverImages() = default;

    // Reads `picture` (PNG, JPEG, BMP, GIF, TIFF…), crops its middle to the 5:7 shape of a box
    // cover, scales it down and writes it to `target`. Returns false when the picture cannot be
    // read or the file cannot be written. Slow (disk): never call it on the UI thread.
    virtual bool makeCover(const std::filesystem::path& picture, const std::filesystem::path& target) = 0;

    // The same for a banner, the wide picture at the top of the profile: its middle is kept with
    // the 31:10 shape of a SteamGridDB "hero" (1920 x 620), scaled down, square corners.
    virtual bool makeBanner(const std::filesystem::path& picture, const std::filesystem::path& target) = 0;

    // A small 16:9 thumbnail of a capture (the hub of Home's Row view): its middle, 320 x 180.
    virtual bool makeThumbnail(const std::filesystem::path& picture, const std::filesystem::path& target) = 0;
};

} // namespace hurbex
