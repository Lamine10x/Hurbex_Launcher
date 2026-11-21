#include "hurbex/ui/TranslatingSystemInterface.h"

#include "hurbex/ui/CoverRetry.h"

namespace hurbex {

TranslatingSystemInterface::TranslatingSystemInterface(Rml::SystemInterface& inner, const Translator& translator)
    : inner_(inner), translator_(translator) {}

double TranslatingSystemInterface::GetElapsedTime() { return inner_.GetElapsedTime(); }

int TranslatingSystemInterface::TranslateString(Rml::String& translated, const Rml::String& input) {
    if (translator_.has(input)) {
        translated = translator_.tr(input);
        return 1;
    }
    translated = input;
    return 0;
}

void TranslatingSystemInterface::JoinPath(Rml::String& translated_path, const Rml::String& document_path,
                                          const Rml::String& path) {
    inner_.JoinPath(translated_path, document_path, path);
}

bool TranslatingSystemInterface::LogMessage(Rml::Log::Type type, const Rml::String& message) {
    if (onTextureFailed_) {
        if (const std::string file = CoverRetry::failedFile(message); !file.empty()) {
            onTextureFailed_(file);
        }
    }
    return inner_.LogMessage(type, message);
}

void TranslatingSystemInterface::SetMouseCursor(const Rml::String& cursor_name) { inner_.SetMouseCursor(cursor_name); }
void TranslatingSystemInterface::SetClipboardText(const Rml::String& text) { inner_.SetClipboardText(text); }
void TranslatingSystemInterface::GetClipboardText(Rml::String& text) { inner_.GetClipboardText(text); }
void TranslatingSystemInterface::ActivateKeyboard(Rml::Vector2f caret_position, float line_height) {
    inner_.ActivateKeyboard(caret_position, line_height);
}
void TranslatingSystemInterface::DeactivateKeyboard() { inner_.DeactivateKeyboard(); }

} // namespace hurbex
