#include "hurbex/adapters/WicImageDecoder.h"

#include <windows.h>
#include <wincodec.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>
#include <fstream>

using Microsoft::WRL::ComPtr;

namespace hurbex {

CropRect centreCrop(int width, int height, double ratio) {
    if (width <= 0 || height <= 0 || ratio <= 0) {
        return {};
    }
    CropRect r{0, 0, width, height};
    if (static_cast<double>(width) / height > ratio) {
        r.width = std::max(1, static_cast<int>(std::lround(height * ratio))); // too wide: cut the sides
        r.x = (width - r.width) / 2;
    } else {
        r.height = std::max(1, static_cast<int>(std::lround(width / ratio))); // too tall: cut top and bottom
        r.y = (height - r.height) / 2;
    }
    return r;
}

std::vector<std::uint8_t> encodeTga(const DecodedImage& image) {
    std::vector<std::uint8_t> out(18, 0);
    out[2] = 2; // uncompressed true colour
    out[12] = static_cast<std::uint8_t>(image.width & 0xFF);
    out[13] = static_cast<std::uint8_t>((image.width >> 8) & 0xFF);
    out[14] = static_cast<std::uint8_t>(image.height & 0xFF);
    out[15] = static_cast<std::uint8_t>((image.height >> 8) & 0xFF);
    out[16] = 32;   // bits per pixel
    out[17] = 0x28; // 8 alpha bits, rows from the top
    out.reserve(out.size() + image.rgba.size());
    for (std::size_t i = 0; i + 3 < image.rgba.size(); i += 4) {
        out.push_back(image.rgba[i + 2]); // TGA stores blue, green, red, alpha
        out.push_back(image.rgba[i + 1]);
        out.push_back(image.rgba[i]);
        out.push_back(image.rgba[i + 3]);
    }
    return out;
}

std::optional<DecodedImage> WicImageDecoder::decodeCropped(const std::filesystem::path& file, int width, int height) {
    // WIC is COM: it needs COM started on this thread (a worker thread: multithreaded).
    const HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    const bool mustUninit = SUCCEEDED(init); // RPC_E_CHANGED_MODE: already started, differently
    std::optional<DecodedImage> result;
    {
        ComPtr<IWICImagingFactory> factory;
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICBitmapClipper> clipper;
        ComPtr<IWICBitmapScaler> scaler;
        ComPtr<IWICFormatConverter> converter;
        UINT w = 0;
        UINT h = 0;
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
            SUCCEEDED(factory->CreateDecoderFromFilename(file.c_str(), nullptr, GENERIC_READ,
                                                         WICDecodeMetadataCacheOnDemand, &decoder)) &&
            SUCCEEDED(decoder->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w > 0 && h > 0) {
            const CropRect crop = centreCrop(static_cast<int>(w), static_cast<int>(h), static_cast<double>(width) / height);
            const WICRect rect{crop.x, crop.y, crop.width, crop.height};
            DecodedImage image{width, height, std::vector<std::uint8_t>(static_cast<std::size_t>(width) * height * 4)};
            if (SUCCEEDED(factory->CreateBitmapClipper(&clipper)) && SUCCEEDED(clipper->Initialize(frame.Get(), &rect)) &&
                SUCCEEDED(factory->CreateBitmapScaler(&scaler)) &&
                SUCCEEDED(scaler->Initialize(clipper.Get(), static_cast<UINT>(width), static_cast<UINT>(height),
                                             WICBitmapInterpolationModeHighQualityCubic)) &&
                SUCCEEDED(factory->CreateFormatConverter(&converter)) &&
                SUCCEEDED(converter->Initialize(scaler.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr,
                                                0.0, WICBitmapPaletteTypeCustom)) &&
                SUCCEEDED(converter->CopyPixels(nullptr, static_cast<UINT>(width) * 4, static_cast<UINT>(image.rgba.size()),
                                                image.rgba.data()))) {
                result = std::move(image);
            }
        }
    } // the COM objects are released before COM is stopped
    if (mustUninit) {
        CoUninitialize();
    }
    return result;
}

bool WicCoverImages::makeCover(const std::filesystem::path& picture, const std::filesystem::path& target) {
    WicImageDecoder decoder;
    const auto image = decoder.decodeCropped(picture, kWidth, kHeight);
    if (!image) {
        return false;
    }
    const auto bytes = encodeTga(*image);
    std::ofstream out(target, std::ios::binary | std::ios::trunc);
    out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    return static_cast<bool>(out);
}

} // namespace hurbex
