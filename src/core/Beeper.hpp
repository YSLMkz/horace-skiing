#pragma once

#include <cstdint>
#include <vector>

namespace horace {

namespace beeper {

using Samples = std::vector<std::int16_t>;

constexpr int kSampleRate = 44100;
constexpr std::int16_t kLevel = 6000;

Samples square(float fromHz, float toHz, float seconds, float duty = 0.5f);

Samples vibrato(float centerHz, float depthHz, float rateHz, float seconds, float duty = 0.5f);

Samples chord(const std::vector<float>& notesHz, float seconds, float switchHz);

Samples noise(float seconds, float rateHz, unsigned seed);

Samples silence(float seconds);

void append(Samples& to, const Samples& from);

enum class Sound {
    Step,
    Crash,
    Siren,
    SkisRented,
    GatePassed,
    GateMissed,
    TreeHit,
    SkisBroken,
    Finished,
    GameOver,
    BonusMoney,
    Count
};

Samples makeSound(Sound sound);

}
}
