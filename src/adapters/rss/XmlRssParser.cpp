#include "hurbex/adapters/XmlRssParser.h"

#include <objidl.h>
#include <windows.h>
#include <xmllite.h>
#include <wrl/client.h>

#include <string_view>

namespace hurbex {
namespace {

constexpr std::size_t kMaxFeedBytes = 1024 * 1024;
constexpr std::size_t kMaxEntries = 100;
constexpr std::size_t kMaxFieldLength = 4096;

using Microsoft::WRL::ComPtr;

std::wstring_view localName(IXmlReader& reader) {
    const wchar_t* name = nullptr;
    UINT length = 0;
    if (FAILED(reader.GetLocalName(&name, &length)) || name == nullptr) {
        return {};
    }
    return {name, length};
}

bool getDepth(IXmlReader& reader, UINT& depth) {
    return SUCCEEDED(reader.GetDepth(&depth));
}

std::string utf8(const wchar_t* value, UINT length) {
    if (value == nullptr || length == 0) {
        return {};
    }
    const int size = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value, static_cast<int>(length), nullptr, 0,
                                         nullptr, nullptr);
    if (size <= 0) {
        return {};
    }
    std::string result(static_cast<std::size_t>(size), '\0');
    if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value, static_cast<int>(length), result.data(), size,
                            nullptr, nullptr) != size) {
        return {};
    }
    return result;
}

std::optional<std::string> elementText(IXmlReader& reader, UINT elementDepth) {
    if (reader.IsEmptyElement()) {
        return std::string();
    }
    std::string result;
    bool tooLong = false;
    bool closed = false;
    XmlNodeType type = XmlNodeType_None;
    HRESULT readResult = S_OK;
    while ((readResult = reader.Read(&type)) == S_OK) {
        if (type == XmlNodeType_EndElement) {
            UINT depth = 0;
            if (!getDepth(reader, depth)) {
                return std::nullopt;
            }
            if (depth == elementDepth + 1) {
                closed = true;
                break;
            }
        }
        if (type != XmlNodeType_Text && type != XmlNodeType_CDATA &&
            type != XmlNodeType_Whitespace) {
            continue;
        }
        const wchar_t* value = nullptr;
        UINT length = 0;
        if (FAILED(reader.GetValue(&value, &length)) || value == nullptr) {
            return std::nullopt;
        }
        const std::string part = utf8(value, length);
        if (length > 0 && part.empty()) {
            return std::nullopt;
        }
        if (result.size() + part.size() > kMaxFieldLength) {
            tooLong = true;
        } else if (!tooLong) {
            result += part;
        }
    }
    if (readResult != S_OK || !closed || tooLong) {
        return std::nullopt;
    }
    return result;
}

std::optional<std::string> attributeValue(IXmlReader& reader, const wchar_t* name) {
    if (reader.MoveToAttributeByName(name, nullptr) == S_OK) {
        const wchar_t* value = nullptr;
        UINT length = 0;
        const HRESULT result = reader.GetValue(&value, &length);
        const HRESULT moved = reader.MoveToElement();
        if (FAILED(result) || FAILED(moved) || length > kMaxFieldLength) {
            return std::nullopt;
        }
        const std::string text = utf8(value, length);
        return length == 0 || !text.empty() ? std::optional<std::string>(text) : std::nullopt;
    }
    return std::nullopt;
}

std::optional<std::string> linkValue(IXmlReader& reader, UINT elementDepth) {
    if (const auto href = attributeValue(reader, L"href")) {
        return href;
    }
    return elementText(reader, elementDepth);
}

bool isImageType(std::string_view value) {
    return value.starts_with("image/");
}

} // namespace

std::optional<std::vector<NewsFeedEntry>> XmlRssParser::parse(const std::string& xml) const {
    if (xml.empty() || xml.size() > kMaxFeedBytes) {
        return std::nullopt;
    }

    ComPtr<IStream> stream;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream))) {
        return std::nullopt;
    }
    ULONG written = 0;
    if (FAILED(stream->Write(xml.data(), static_cast<ULONG>(xml.size()), &written)) ||
        written != static_cast<ULONG>(xml.size())) {
        return std::nullopt;
    }
    LARGE_INTEGER start{};
    if (FAILED(stream->Seek(start, STREAM_SEEK_SET, nullptr))) {
        return std::nullopt;
    }

    ComPtr<IXmlReader> reader;
    if (FAILED(CreateXmlReader(IID_PPV_ARGS(&reader), nullptr)) ||
        FAILED(reader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit)) ||
        FAILED(reader->SetInput(stream.Get()))) {
        return std::nullopt;
    }

    std::vector<NewsFeedEntry> entries;
    NewsFeedEntry current;
    UINT itemDepth = 0;
    bool inItem = false;
    XmlNodeType type = XmlNodeType_None;
    HRESULT result = S_OK;
    while ((result = reader->Read(&type)) == S_OK) {
        if (type == XmlNodeType_Element) {
            IXmlReader& currentReader = *reader.Get();
            const auto name = localName(currentReader);
            if (!inItem && (name == L"item" || name == L"entry")) {
                current = {};
                if (!getDepth(currentReader, itemDepth)) {
                    return std::nullopt;
                }
                inItem = true;
                continue;
            }
            if (!inItem) {
                continue;
            }
            UINT depth = 0;
            if (!getDepth(currentReader, depth)) {
                return std::nullopt;
            }
            if (name == L"title") {
                const auto text = elementText(currentReader, depth);
                if (!text) {
                    return std::nullopt;
                }
                current.title = *text;
            } else if (name == L"link") {
                const auto rel = attributeValue(currentReader, L"rel");
                const auto linkType = attributeValue(currentReader, L"type");
                const bool enclosure = rel == "enclosure" && linkType && isImageType(*linkType);
                if (enclosure) {
                    if (const auto image = attributeValue(currentReader, L"href")) {
                        current.imageUrl = *image;
                    }
                } else if (!rel || *rel == "alternate") {
                    const auto text = linkValue(currentReader, depth);
                    if (!text) {
                        return std::nullopt;
                    }
                    current.url = *text;
                }
            } else if (name == L"enclosure" || name == L"thumbnail" || name == L"content") {
                const auto mediaType = attributeValue(currentReader, L"type");
                const auto medium = attributeValue(currentReader, L"medium");
                const bool image = name == L"thumbnail" ||
                                   (mediaType && isImageType(*mediaType)) ||
                                   (medium && *medium == "image");
                if (image && current.imageUrl.empty()) {
                    if (const auto url = attributeValue(currentReader, L"url")) {
                        current.imageUrl = *url;
                    }
                }
            } else if (current.published.empty() &&
                       (name == L"pubDate" || name == L"published" || name == L"updated")) {
                const auto text = elementText(currentReader, depth);
                if (!text) {
                    return std::nullopt;
                }
                current.published = *text;
            }
        } else if (type == XmlNodeType_EndElement && inItem) {
            UINT depth = 0;
            if (!getDepth(*reader.Get(), depth)) {
                return std::nullopt;
            }
            if (depth == itemDepth + 1) {
                if (!current.title.empty() && !current.url.empty() && entries.size() < kMaxEntries) {
                    entries.push_back(std::move(current));
                }
                current = {};
                inItem = false;
            }
        }
    }
    if (FAILED(result)) {
        return std::nullopt;
    }
    return entries;
}

} // namespace hurbex
