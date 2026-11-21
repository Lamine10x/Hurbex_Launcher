#pragma once
// Enveloppe l'interface système du backend RmlUi pour traduire automatiquement
// chaque texte des écrans : dans un .rml, on écrit la clé ("home.play").

#include "hurbex/ui/Translator.h"

#include <RmlUi/Core/SystemInterface.h>

#include <functional>
#include <string>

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

    // Called with the file each time RmlUi could not read a picture ("Could not load texture"),
    // on the UI thread, while RmlUi is working: the callback only schedules work for later.
    void setOnTextureFailed(std::function<void(const std::string&)> callback) { onTextureFailed_ = std::move(callback); }

private:
    std::function<void(const std::string&)> onTextureFailed_;
    Rml::SystemInterface& inner_;
    const Translator& translator_;
};

} // namespace hurbex
