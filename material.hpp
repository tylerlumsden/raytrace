#pragma once

#include "types.hpp"
#include "geometry.hpp"

#include <variant>
#include <cmath>

struct Scatter {
    Ray ray;
    Color attenuation;
};

namespace {
    Vec3f reflect(const Vec3f& vec, const Vec3f& normal) {
        return vec - (2 * dot(vec, normal) * normal);
    }

    float reflectance(float cos, float refraction_index) {
        float r_0 = (1 - refraction_index) / (1 + refraction_index);
        r_0 = r_0 * r_0;

        return r_0 + (1 - r_0) * std::pow((1 - cos), 5);
    }

    Vec3f refract(const Vec3f& vec, const Vec3f& normal, float refraction_ratio) {
        float cos_theta = std::fmin(dot(-vec, normal), 1.0);
        float sin_theta = std::sqrt(1.0 - cos_theta*cos_theta);

        if(refraction_ratio * sin_theta > 1.0 || reflectance(cos_theta, refraction_ratio) > random_float(0, 1)) {
            return reflect(vec, normal);
        }

        Vec3f orthogonal_direction = refraction_ratio * (vec + cos_theta * normal);
        Vec3f parallel_direction = -normal * std::sqrt(std::abs(1.0f - dot(orthogonal_direction, orthogonal_direction)));
        return orthogonal_direction + parallel_direction;
    }
}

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
        Vec3f bounce_direction = reflect(ray.direction, hit_record.normal);
        bounce_direction = unit(bounce_direction) + fuzz * random_unit_vector();
        
        return {Ray{hit_record.point, bounce_direction}, albedo};
    }
};

struct Dielectric {
    float refraction_index;

    Scatter scatter(const Ray& ray, const HitRecord& hit_record) const {
        float refraction_ratio = hit_record.from_outside ? (1.0f / refraction_index) : refraction_index;
        return {Ray{hit_record.point, refract(unit(ray.direction), hit_record.normal, refraction_ratio)}, White};
    }
};

struct Material {
    std::variant<LambertianDiffuse, Metal, Dielectric> material_type;

    Scatter scatter(const Ray& hit_ray, const HitRecord& hit_record) const { 
        return std::visit([&](const auto& type) {
            return type.scatter(hit_ray, hit_record);
        }, material_type);
    }
};

