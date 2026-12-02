#pragma once

#include "types.hpp"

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
    size_t world_id;
    bool from_outside;
};