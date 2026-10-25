// miniaudio est une bibliothèque « un seul fichier » : son code est compilé ici, une seule fois.
#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_ENCODING
#define MA_NO_GENERATION
#include <miniaudio.h>

#if defined(_MSC_VER)
#  pragma warning(push, 0)   // désactive tous les warnings pour la lib tierce
#endif


#include "hurbex/adapters/SoundPlayer.h"
#include <map>
#include <string>

namespace hurbex {

struct SoundPlayer::Engine {
    ma_engine engine{};
    bool ok = false;
    // Sons déjà chargés (décodés en mémoire une fois, rejoués sans relire le disque).
    std::map<std::string, std::unique_ptr<ma_sound>> sounds;
};

SoundPlayer::SoundPlayer(std::filesystem::path sfxDir) : engine_(std::make_unique<Engine>()), dir_(std::move(sfxDir)) {
    engine_->ok = ma_engine_init(nullptr, &engine_->engine) == MA_SUCCESS;
}

SoundPlayer::~SoundPlayer() {
    for (auto& [name, sound] : engine_->sounds) {
        ma_sound_uninit(sound.get());
    }
    if (engine_->ok) {
        ma_engine_uninit(&engine_->engine);
    }
}

void SoundPlayer::play(const std::string& name) {
    if (!enabled_ || !engine_->ok) {
        return;
    }
    auto it = engine_->sounds.find(name);
    if (it == engine_->sounds.end()) {
        auto sound = std::make_unique<ma_sound>();
        const std::wstring path = (dir_ / name).wstring();
        if (ma_sound_init_from_file_w(&engine_->engine, path.c_str(), MA_SOUND_FLAG_DECODE, nullptr, nullptr,
                                      sound.get()) != MA_SUCCESS) {
            return; // son manquant : on ne bloque jamais l'interface pour ça
        }
        it = engine_->sounds.emplace(name, std::move(sound)).first;
    }
    ma_sound_seek_to_pcm_frame(it->second.get(), 0);
    ma_sound_start(it->second.get());
}

void SoundPlayer::setVolume(float volume) {
    if (engine_->ok) {
        ma_engine_set_volume(&engine_->engine, volume);
    }
}

} // namespace hurbex
