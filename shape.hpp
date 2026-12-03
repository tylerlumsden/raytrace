#pragma once

#include "types.hpp"
#include "geometry.hpp"

#include <optional>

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

        // Try both roots
        constexpr float error = 0.001;

        float sqrt_d = std::sqrt(discriminant);
        float t = (-b - sqrt_d) / (2.0f * a);
        if(t < 0 + error) {
            t = (-b + sqrt_d) / (2.0f * a);
            if (t < 0 + error) {
                return std::nullopt;
            }
        }

        HitRecord hit;
        hit.point = ray.position(t);
        
        Vec3f outward_normal = unit(hit.point - this->center);
        hit.from_outside = dot(ray.direction, outward_normal) < 0;
        hit.normal = hit.from_outside ? outward_normal : -outward_normal;
        return hit;
    }
};
using Shape = Sphere;

inline std::optional<HitRecord> intersects(const Ray& ray, const std::vector<Shape>& objects) {
    std::optional<HitRecord> closest_hit = std::nullopt;
    for(size_t i = 0; i < objects.size(); ++i) {
        std::optional<HitRecord> hit = objects[i].intersects(ray);

        if(!hit) {
            continue;
        }

        hit->world_id = i;

        if(!closest_hit) {
            closest_hit = hit;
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