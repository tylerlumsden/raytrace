#include <print>
#include <filesystem>
#include <fstream>
#include <format>
#include <iterator>

#include "material.hpp"
#include "types.hpp"
#include "shape.hpp"
#include "camera.hpp"

float linear_to_gamma(float num) {
    return std::sqrt(num);
}

Color gamma_corrected(Color linear_color) {
    return Color{
        linear_to_gamma(linear_color.x),
        linear_to_gamma(linear_color.y),
        linear_to_gamma(linear_color.z)
    };
}

void write_as_ppm(const Image& image, int dimension_x, int dimension_y, std::filesystem::path path = "default.ppm") {
    constexpr int color_max = 255;

    std::ofstream out(path);
    std::ostreambuf_iterator<char> outfile(out);

    std::format_to(outfile, "P3\n");
    std::format_to(outfile, "{} {}\n", dimension_x, dimension_y);
    std::format_to(outfile, "{}\n", color_max);

    for(int y = 0; y < dimension_y; ++y) {
        for(int x = 0; x < dimension_x; ++x) {
            size_t index = y * dimension_x + x;
            Color pixel = gamma_corrected(image[index]) * color_max;
            std::format_to(outfile, "{} ", static_cast<int>(pixel.x));
            std::format_to(outfile, "{} ", static_cast<int>(pixel.y));
            std::format_to(outfile, "{}\n", static_cast<int>(pixel.z));
        }
        std::format_to(outfile, "\n");
    }
}

int main() {
    // Initialize camera and world
    const Camera camera = create_camera(Vec3f(0, 0, 0), 1.0, 16.0 / 9.0, 400);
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

    // Build Image
    std::println("Building image");
    Image image = camera.render(world, 100);

    // Write image
    std::println("Writing image to file with dimensions {}x{}", camera.image_width, camera.image_height);
    write_as_ppm(image, camera.image_width, camera.image_height);
}