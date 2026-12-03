#pragma once

#include "camera.hpp"
#include "material.hpp"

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

inline World final_scene() {
    World world;
    Material ground_material = {LambertianDiffuse{Color{0.5, 0.5, 0.5}}};
    world.materials.push_back(ground_material);
    Shape ground_sphere = Sphere{{0, -1000, 0}, 1000};
    world.shapes.push_back(ground_sphere);

    for(int a = -11; a < 11; ++a) {
        for(int b = -11; b < 11; ++b) {
            float choose_material = random_float(0, 1);

            Vec3f center =  {a + 0.9f * random_float(0, 1), 0.2, -(b + 0.9f * random_float(0, 1))};

            if(magnitude(center - Vec3f{4, 0.2, 0}) > 0.9) {
                Material sphere_material;
                if(choose_material < 0.8) {
                    Color albedo = random_vector(0, 1) * random_vector(0, 1);
                    sphere_material.material_type = LambertianDiffuse{albedo};
                } else if(choose_material < 0.95) {
                    Color albedo = random_vector(0.5, 1);
                    float fuzz = random_float(0, 0.5);
                    sphere_material.material_type = Metal{albedo, fuzz};
                } else {
                    sphere_material.material_type = Dielectric{1.5};
                }

                world.shapes.push_back(Sphere{center, 0.2});
                world.materials.push_back(sphere_material);
            }
        }
    }

    Material material1 = {Dielectric{1.5}};
    world.materials.push_back(material1);
    world.shapes.push_back(Sphere{{0, 1, 0}, 1.0});

    Material material2 = {LambertianDiffuse{{0.4, 0.2, 0.1}}};
    world.materials.push_back(material2);
    world.shapes.push_back(Sphere{{-4, 1, 0}, 1.0});

    Material material3 = {Metal{{0.7, 0.6, 0.5}, 0.0}};
    world.materials.push_back(material3);
    world.shapes.push_back(Sphere{{4, 1, 0}, 1.0});

    return world;
}

inline Image render_final_scene() {
    CameraConfig cfg;
    cfg.image_width = 1200;

    cfg.vertical_fov = 20;
    cfg.look.origin  = Vec3f{13, 2, -3};
    cfg.look.direction = Vec3f{0, 0, 0};
    
    cfg.defocus_angle = 0.6;
    cfg.focus_dist = 10;

    Camera camera = create_camera(cfg);

    return camera.render(final_scene(), 500);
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