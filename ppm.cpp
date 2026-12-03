#include <print>
#include <filesystem>
#include <fstream>
#include <format>
#include <iterator>

#include "types.hpp"
#include "camera.hpp"
#include "scenes.hpp"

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
    Image image = camera.render(three_spheres(), 100);

    // Write image
    std::println("Writing image to file with dimensions {}x{}", camera.image_width, camera.image_height);
    write_as_ppm(image, camera.image_width, camera.image_height);
}