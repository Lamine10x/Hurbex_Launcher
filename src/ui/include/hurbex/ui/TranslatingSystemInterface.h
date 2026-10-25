#pragma once
// Enveloppe l'interface système du backend RmlUi pour traduire automatiquement
// chaque texte des écrans : dans un .rml, on écrit la clé ("home.play").

#include "hurbex/ui/Translator.h"

#include <RmlUi/Core/SystemInterface.h>

namespace hurbex {

class TranslatingSystemInterface final : public Rml::SystemInterface {
public:
    TranslatingSystemInterface(Rml::SystemInterface& inner, const Translator& translator);

    double GetElapsedTime() override;
    int TranslateString(Rml::String& translated, const Rml::String& input) override;
    void JoinPath(Rml::String& translated_path, const Rml::String& document_path, const Rml::String& path) override;
    bool LogMessage(Rml::Log::Type type, const Rml::String& message) override;
    void SetMouseCursor(const Rml::String& cursor_name) override;
    void SetClipboardText(const Rml::String& text) override;
    void GetClipboardText(Rml::String& text) override;
    void ActivateKeyboard(Rml::Vector2f caret_position, float line_height) override;
    void DeactivateKeyboard() override;

private:
    Rml::SystemInterface& inner_;
    const Translator& translator_;
};

} // namespace hurbex
