#pragma once

#include "camera.hpp"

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