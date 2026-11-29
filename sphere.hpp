#pragma once

#include <optional>

#include "types.hpp"

struct Sphere {
    Vec3f center;
    float radius;

    std::optional<HitRecord> intersects(const Ray& ray) {   
        float a = dot(ray.direction, ray.direction);
        float b = dot(-2 * ray.direction, center - ray.origin);
        float c = dot(center - ray.origin, center - ray.origin) - radius * radius;

        float discriminant = b * b - 4 * a * c;
        if(discriminant < 0) {
            return std::nullopt;
        }

        HitRecord hit;
        hit.point = ray.position((-b - std::sqrt(discriminant)) / (2.0f * a));
        hit.normal = hit.point - this->center;
        hit.from_outside = dot(ray.direction, hit.normal) < 0;
        return hit;
    }
};
