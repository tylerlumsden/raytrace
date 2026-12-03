#pragma once

#include "camera.hpp"

#include <print>


inline World three_spheres() {
    World world;
    
    // Ground
    world.shapes.push_back(Sphere{{0, -100.5, 1}, 100});
    world.materials.push_back(Material{LambertianDiffuse{{0.8, 0.8, 0}}});

    // Center
    world.shapes.push_back(Sphere{{0, 0, 1.2}, 0.5});
    world.materials.push_back(Material{LambertianDiffuse{{0.1, 0.2, 0.5}}});

    // Right
    world.shapes.push_back(Sphere{{1.0, 0, 1.0}, 0.5});
    world.materials.push_back(Material{Metal{{0.8, 0.6, 0.2}, 1.0}});

    // Left
    world.shapes.push_back(Sphere{{-1.0, 0, 1.0}, 0.5});
    world.materials.push_back(Material{Dielectric{1.50}});

    // Left bubble
    world.shapes.push_back(Sphere{{-1.0, 0, 1.0}, 0.4});
    world.materials.push_back(Material{Dielectric{1.00 / 1.50}});

    return world;
}

inline Image render_three_spheres() {
    // Initialize camera and world
    CameraConfig cfg;
    cfg.look.origin = Vec3f{-2, 2, -1};
    cfg.look.direction = Vec3f{0, 0, 1};
    cfg.vertical_fov = 20;
    cfg.image_width = 400;
    cfg.defocus_angle = 10.0;
    cfg.focus_dist = 3.4;
    Camera camera = create_camera(cfg);

    // Build Image
    std::println("Building image");
    return camera.render(three_spheres(), 100);
}

inline World fov_test() {
    World world;

    float R = std::cos(std::numbers::pi / 4);

    Sphere left_sphere{{-R, 0, 1}, R};
    world.shapes.push_back(left_sphere);
    Material material_left = Material(LambertianDiffuse{Color{0, 0, 1}});
    world.materials.push_back(material_left);

    Sphere right_sphere{{R, 0, 1}, R};
    world.shapes.push_back(right_sphere);
    Material material_right = Material(LambertianDiffuse{Color{1, 0, 0}});
    world.materials.push_back(material_right);

    return world;
}