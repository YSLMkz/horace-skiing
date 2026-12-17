#pragma once

#include "core/Beeper.hpp"
#include "core/Game.hpp"

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>

#include <array>
#include <vector>

namespace horace {

class SoundPlayer {
public:
    SoundPlayer();
    SoundPlayer(const SoundPlayer&) = delete;
    SoundPlayer& operator=(const SoundPlayer&) = delete;

    void handle(const std::vector<GameEvent>& events);
    void setSiren(bool on);

    void toggleMute();
    bool isMuted() const { return muted_; }

private:
    void play(beeper::Sound sound);

    static constexpr int kVoices = 8;
    static constexpr float kVolume = 60.f;

    std::array<sf::SoundBuffer, static_cast<size_t>(beeper::Sound::Count)> buffers_;
    std::array<sf::Sound, kVoices> voices_;
    size_t nextVoice_ = 0;
    sf::Sound siren_;
    bool muted_ = false;
};

}
