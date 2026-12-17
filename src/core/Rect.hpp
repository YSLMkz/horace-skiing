#pragma once

namespace horace {

struct Rect {
    float x = 0.f;
    float y = 0.f;
    float width = 0.f;
    float height = 0.f;

    bool intersects(const Rect& other) const;
};

}
