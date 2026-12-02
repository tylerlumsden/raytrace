#pragma once

#include "types.hpp"
#include "geometry.hpp"

#include <variant>

struct Scatter {
    Ray ray;
    Color attenuation;
};

struct LambertianDiffuse {
    Color albedo;

    Scatter scatter(const Ray& ray, const HitRecord& hit_record) const {
        Vec3f bounce_direction = (hit_record.normal + random_unit_vector());
        
        return {Ray{hit_record.point, bounce_direction}, albedo};
    }
};

struct Metal {
    Color albedo;
    float fuzz;

    Scatter scatter(const Ray& ray, const HitRecord& hit_record) const {
        Vec3f bounce_direction = ray.direction - (2 * dot(ray.direction, hit_record.normal) * hit_record.normal);
        bounce_direction = unit(bounce_direction) + fuzz * random_unit_vector();
        
        return {Ray{hit_record.point, bounce_direction}, albedo};
    }
};

struct Material {
    std::variant<LambertianDiffuse, Metal> material_type;

    Scatter scatter(const Ray& hit_ray, const HitRecord& hit_record) const { 
        return std::visit([&](const auto& type) {
            return type.scatter(hit_ray, hit_record);
        }, material_type);
    }
};

