#pragma once

#include "core/Rect.hpp"

namespace horace {

enum class Direction { Up, Down, Left, Right };

class Horace {
public:
    Horace(float size, float step);

    void move(Direction dir, float fieldWidth, float fieldHeight);
    void setPosition(float x, float y);

    const Rect& bounds() const { return bounds_; }

private:
    Rect bounds_;
    float step_;
};

}
