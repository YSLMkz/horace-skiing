#pragma once

#include "core/Rect.hpp"

namespace horace {

enum class AmbulancePhase {
    Idle,
    Arriving,
    Loading,
    Leaving,
};

class Ambulance {
public:
    static constexpr float kWidth       = 80.f;
    static constexpr float kHeight      = 40.f;
    static constexpr float kSpeed       = 450.f;
    static constexpr float kLoadingTime = 0.7f;

    void call(const Rect& patient, float fieldWidth);

    bool update(float dt);

    AmbulancePhase phase() const { return phase_; }
    bool isActive() const { return phase_ != AmbulancePhase::Idle; }
    const Rect& bounds() const { return bounds_; }
    float time() const { return time_; }

private:
    AmbulancePhase phase_ = AmbulancePhase::Idle;
    Rect bounds_;
    float targetX_ = 0.f;
    float fieldWidth_ = 0.f;
    float timer_ = 0.f;
    float time_ = 0.f;
};

}
