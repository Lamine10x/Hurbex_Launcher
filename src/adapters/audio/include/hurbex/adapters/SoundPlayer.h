#pragma once
// Sons d'interface (assets/sfx) avec miniaudio. Désactivables dans les Paramètres.

#include <filesystem>
#include <memory>
#include <string>

namespace hurbex {

class SoundPlayer {
public:
    explicit SoundPlayer(std::filesystem::path sfxDir);
    ~SoundPlayer();
    SoundPlayer(const SoundPlayer&) = delete;
    SoundPlayer& operator=(const SoundPlayer&) = delete;

    // name : chemin relatif dans assets/sfx, ex. "ui/tap.wav" (.wav or .ogg). Ne bloque jamais.
    void play(const std::string& name);
    // Decodes a sound into memory (play() does it the first time). False if missing or unreadable.
    bool load(const std::string& name);
    void setEnabled(bool enabled) { enabled_ = enabled; }
    void setVolume(float volume); // 0..1
    [[nodiscard]] bool isEnabled() const { return enabled_; }
    // False when Windows has no audio device: play() then does nothing.
    [[nodiscard]] bool isReady() const;

private:
    struct Engine;
    std::unique_ptr<Engine> engine_;
    std::filesystem::path dir_;
    bool enabled_ = true;
};

} // namespace hurbex
