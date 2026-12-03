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

struct CameraConfig {
    Ray look = {{0, 0,0 }, {0, 0, 1}};
    Vec3f view_up = Vec3f{0, 1, 0};
    float vertical_fov = 90;
    float aspect_ratio = 16.0 / 9.0;
    float defocus_angle = 0;
    float focus_dist = 10;
    int image_width = 400;
};

struct Camera {
    Vec3f pixel_delta_u;
    Vec3f pixel_delta_v;
    Vec3f pixel_upper_left;
    Vec3f u, v, w;
    Vec3f defocus_disk_u;
    Vec3f defocus_disk_v;
    int image_height;
    int image_width;

    Ray look;

    Image render(const World& world, int num_samples = 1) const {
        Image image(image_width * image_height);
        for(int j = 0; j < image_height; ++j) {
            for(int i = 0; i < image_width; ++i) {
                // We always take one sample from the center
                Vec3f pixel_center = pixel_upper_left + pixel_delta_u * i + pixel_delta_v * j;

                // Sample the defocus disk
                Vec3f point = random_in_unit_disk();
                Vec3f center = this->look.origin + (point.x * defocus_disk_u) + (point.y * defocus_disk_v);

                Ray ray{center, pixel_center - center};
                Color pixel_color = ray_color(ray, world);
                
                // We take num_samples - 1 many samples from a random offset to the center of the pixel
                for(int sample = 1; sample < num_samples; ++sample) {
                    Vec3f offset_u = (pixel_delta_u / 2) * random_float(-1.0f, 1.0f);
                    Vec3f offset_v = (pixel_delta_v / 2) * random_float(-1.0f, 1.0f);

                    Vec3f pixel_sample = pixel_center + offset_u + offset_v;
                    point = random_in_unit_disk();
                    center = this->look.origin + (point.x * defocus_disk_u) + (point.y * defocus_disk_v);
                    pixel_color = pixel_color + ray_color(Ray{center, pixel_sample - center}, world);
                }

                pixel_color = pixel_color / num_samples;

                image[j * image_width + i] = pixel_color;
            }
        }
        return image;
    }
};

inline Camera create_camera(CameraConfig cfg) {
    Camera camera;

    camera.look = cfg.look;

    camera.image_width = cfg.image_width;
    camera.image_height = std::max(1.0f, std::round(cfg.image_width / cfg.aspect_ratio));

    // Camera
    float theta = cfg.vertical_fov * std::numbers::pi / 180;
    float h = std::tan(theta / 2);
    float viewport_height = 2 * h * cfg.focus_dist;
    float viewport_width = viewport_height * (static_cast<float>(cfg.image_width) / camera.image_height);

    // Calculate the basis vectors for the viewport
    camera.w = unit(camera.look.origin - camera.look.direction);
    camera.u = unit(cross(cfg.view_up, camera.w));
    camera.v = cross(camera.w, camera.u);

    // Calculate vectors composing viewport plane
    Vec3f viewport_u = viewport_width * -camera.u;
    Vec3f viewport_v = viewport_height * -camera.v;

    // Calculate pixel-size viewport vectors
    camera.pixel_delta_u = viewport_u / cfg.image_width;
    camera.pixel_delta_v = viewport_v / camera.image_height;

    // Calculate the location of the top-left pixel
    Vec3f viewport_upper_left = (camera.look.origin - cfg.focus_dist * camera.w) + (-viewport_u / 2) + (-viewport_v / 2);
    camera.pixel_upper_left = viewport_upper_left + (camera.pixel_delta_u + camera.pixel_delta_v) / 2;

    float defocus_radius = cfg.focus_dist * std::tan((cfg.defocus_angle * std::numbers::pi / 180) / 2);
    camera.defocus_disk_u = camera.u * defocus_radius;
    camera.defocus_disk_v = camera.v * defocus_radius;

    return camera;
}
