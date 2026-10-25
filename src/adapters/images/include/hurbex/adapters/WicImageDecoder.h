#pragma once
// Décodage des jaquettes par WIC (intégré à Windows), directement à la taille d'affichage,
// puis cache disque de miniatures. Remplacera stb_image dans le backend RmlUi. (Semaine 5)

#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace hurbex {

struct DecodedImage {
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> rgba; // pixels RGBA 8 bits, prémultipliés
};

class WicImageDecoder {
public:
    // Décode et réduit l'image pour qu'elle tienne dans maxWidth × maxHeight.
    std::optional<DecodedImage> decode(const std::filesystem::path& file, int maxWidth, int maxHeight);
};

} // namespace hurbex
