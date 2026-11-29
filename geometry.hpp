#pragma once

#include <vector>
#include <optional>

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
    bool from_outside;
};

struct Sphere {
    Vec3f center;
    float radius;

    std::optional<HitRecord> intersects(const Ray& ray) const {   
        float a = dot(ray.direction, ray.direction);
        float b = dot(-2 * ray.direction, center - ray.origin);
        float c = dot(center - ray.origin, center - ray.origin) - radius * radius;

        float discriminant = b * b - 4 * a * c;
        if(discriminant < 0) {
            return std::nullopt;
        }

        float t = (-b - std::sqrt(discriminant)) / (2.0f * a);
        if(t < 0) {
            return std::nullopt;
        }

        HitRecord hit;
        hit.point = ray.position(t);
        hit.normal = unit(hit.point - this->center);
        hit.from_outside = dot(ray.direction, hit.normal) < 0;
        return hit;
    }
};

inline std::optional<HitRecord> intersects(const Ray& ray, const std::vector<Sphere>& objects) {
    std::optional<HitRecord> closest_hit = std::nullopt;
    for(const Sphere& obj : objects) {
        std::optional<HitRecord> hit = obj.intersects(ray);

        if(!closest_hit) {
            closest_hit = hit;
            continue;
        }

        if(!hit) {
            continue;
        }

        // a closest hit exists and we found a new hit, hence they are comparable
        float closest_distance = magnitude(ray.origin - closest_hit->point);
        float new_distance = magnitude(ray.origin - hit->point);

        if(new_distance < closest_distance) {
            closest_hit = hit;
        }
    }
    return closest_hit;
}