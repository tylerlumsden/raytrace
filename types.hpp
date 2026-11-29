#pragma once

#include <vector>

#include "vec.hpp"

using Vec3f = Vec3<float>;
using Color = Vec3<float>;
using Image = std::vector<Color>;

struct Ray {
    Vec3f origin;
    Vec3f direction;

    Vec3f position(float t) const {
        return origin + (t * direction);
    }
};

struct HitRecord {
    Vec3f point;
    Vec3f normal;
    bool from_outside;
};