#pragma once

#include "core/Rect.hpp"

namespace horace {

class Car {
public:
    static constexpr float kLaneChangeSpeed = 100.f;

    Car(Rect bounds, float speed, int model = 0);

    void update(float dt, float fieldWidth);

    void changeLane(float laneY, float newSpeed);
    bool isChangingLane() const { return bounds_.y != targetY_; }
    float laneY() const { return targetY_; }

    const Rect& bounds() const { return bounds_; }
    float speed() const { return speed_; }
    int model() const { return model_; }

private:
    Rect bounds_;
    float speed_;
    int model_;
    float targetY_;
    float targetSpeed_;
};

}
