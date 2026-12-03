#pragma once

#include "shape.hpp"
#include "material.hpp"
#include "types.hpp"

struct World {
    std::vector<Shape> shapes;
    std::vector<Material> materials;
};

namespace {
Color sky_color(const Ray& ray) {
    constexpr Color sky_blue{0.5, 0.7, 1.0};
    constexpr Color white{1.0, 1.0, 1.0};

    float a = 0.5 * (unit(ray.direction).y + 1.0);
    return (1.0f - a) * white + a * sky_blue;
}

Color ray_color(const Ray& ray, const World& world, int depth = 0) {
    constexpr int reflect_depth = 50;
    if(depth >= reflect_depth) {
        return Color{0, 0, 0};
    }

    auto hit = intersects(ray, world.shapes);
    if(hit) {
        Scatter scatter = world.materials[hit->world_id].scatter(ray, hit.value());
        return scatter.attenuation * ray_color(scatter.ray, world, depth + 1);
    }

    return sky_color(ray);
}
} // Anonymous namespace

struct Camera {
    Vec3f center;
    Vec3f pixel_delta_u;
    Vec3f pixel_delta_v;
    Vec3f pixel_upper_left;
    int image_height;
    int image_width;
    float focal_length;
    float vertical_fov;

    Image render(const World& world, int num_samples = 1) const {
        Image image(image_width * image_height);
        for(int j = 0; j < image_height; ++j) {
            for(int i = 0; i < image_width; ++i) {
                // We always take one sample from the center
                Vec3f pixel_center = pixel_upper_left + pixel_delta_u * i + pixel_delta_v * j;
                Ray ray{this->center, pixel_center - this->center};
                Color pixel_color = ray_color(ray, world);
                
                // We take num_samples - 1 many samples from a random offset to the center of the pixel
                for(int sample = 1; sample < num_samples; ++sample) {
                    Vec3f offset_u = (pixel_delta_u / 2) * random_float(-1.0f, 1.0f);
                    Vec3f offset_v = (pixel_delta_v / 2) * random_float(-1.0f, 1.0f);

                    Vec3f pixel_sample = pixel_center + offset_u + offset_v;
                    pixel_color = pixel_color + ray_color(Ray{this->center, pixel_sample - this->center}, world);
                }

                pixel_color = pixel_color / num_samples;

                image[j * image_width + i] = pixel_color;
            }
        }
        return image;
    }
};

inline Camera create_camera(Vec3f center, float vertical_fov, float focal_length, float aspect_ratio, int image_width) {
    Camera camera;

    camera.image_width = image_width;
    camera.image_height = std::max(1.0f, std::round(image_width / aspect_ratio));

    // Camera
    camera.center = center;
    camera.focal_length = focal_length;
    float theta = vertical_fov * std::numbers::pi  / 180;
    float h = std::tan(theta / 2);
    float viewport_height = 2 * h * focal_length;
    float viewport_width = viewport_height * (static_cast<float>(image_width) / camera.image_height);

    // Calculate vectors composing viewport plane
    Vec3f viewport_u{viewport_width, 0, 0};
    Vec3f viewport_v{0, -viewport_height, 0};

    // Calculate pixel-size viewport vectors
    camera.pixel_delta_u = viewport_u / image_width;
    camera.pixel_delta_v = viewport_v / camera.image_height;

    // Calculate the location of the top-left pixel

    // Note: I make the focal vector positive here for no reason other than 
    // I feel like having the camera face the positive z axis.
    Vec3f viewport_upper_left = (camera.center + Vec3f{0, 0, focal_length}) + (-viewport_u / 2) + (-viewport_v / 2);
    camera.pixel_upper_left = viewport_upper_left + (camera.pixel_delta_u + camera.pixel_delta_v) / 2;
    
    return camera;
}
