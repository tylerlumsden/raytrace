#include <print>
#include <filesystem>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <format>
#include <iterator>

#include "types.hpp"
#include "sphere.hpp"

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
            std::format_to(outfile, "{} ", static_cast<int>(image[index].x * color_max));
            std::format_to(outfile, "{} ", static_cast<int>(image[index].y * color_max));
            std::format_to(outfile, "{}\n", static_cast<int>(image[index].z * color_max));
        }
        std::format_to(outfile, "\n");
    }
}


Color sky_color(const Ray& ray) {
    constexpr Color sky_blue{0.5, 0.7, 1.0};
    constexpr Color white{1.0, 1.0, 1.0};

    float a = 0.5 * (unit(ray.direction).y + 1.0);
    return (1.0f - a) * white + a * sky_blue;
}

Color ray_color(const Ray& ray) {
    Vec3f circle_center{0, 0, 1.0f};
    float circle_radius = 0.5f;
    auto intersects = Sphere{circle_center, circle_radius}.intersects(ray);
    if(intersects) {
        intersects->normal.z = -intersects->normal.z;
        return 0.5f * (intersects->normal + Vec3f{1.0, 1.0, 1.0});
    }

    return sky_color(ray);
}

int main() {
    // Image
    float aspect_ratio = 16.0 / 9.0;
    int image_width = 400;
    int image_height = std::max(1.0f, std::round(image_width / aspect_ratio));

    // Camera
    float focal_length = 1.0;
    float viewport_height = 2.0;
    float viewport_width = viewport_height * (static_cast<float>(image_width) / image_height);
    Vec3f camera_center{0, 0, 0};

    // Calculate vectors composing viewport plane
    Vec3f viewport_u{viewport_width, 0, 0};
    Vec3f viewport_v{0, -viewport_height, 0};

    // Calculate pixel-size viewport vectors
    Vec3f pixel_delta_u = viewport_u / image_width;
    Vec3f pixel_delta_v = viewport_v / image_height;

    // Calculate the location of the top-left pixel

    // Note: I make the focal vector positive here for no reason other than 
    // I feel like having the camera face the positive z axis.
    Vec3f viewport_upper_left = (camera_center + Vec3f{0, 0, focal_length}) + (-viewport_u / 2) + (-viewport_v / 2);
    Vec3f pixel_upper_left = viewport_upper_left + (pixel_delta_u + pixel_delta_v) / 2; 

    // Build Image
    std::println("Building image");
    Image image(image_height * image_width);
    for(int j = 0; j < image_height; ++j) {
        for(int i = 0; i < image_width; ++i) {
            Vec3f pixel_center = pixel_upper_left + pixel_delta_u * i + pixel_delta_v * j;
            Ray ray{camera_center, pixel_center - camera_center};

            image[j * image_width + i] = ray_color(ray);
        }
    }

    // Write image
    std::println("Writing image to file");
    write_as_ppm(image, image_width, image_height);
}