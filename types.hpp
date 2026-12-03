#pragma once

#include <vector>
#include <random>

#include "vec.hpp"

using Vec3f = Vec3<float>;
using Color = Vec3<float>;
struct Image {
    std::vector<Color> data;
    int width;
    int height;

    Image(int width, int height) : data(width * height), width(width), height(height) {}

    Color& operator[](size_t index) {
        return data[index];
    }

    const Color& operator[](size_t index) const {
        return data[index];
    }
};

constexpr Color White = Color{1, 1, 1};
constexpr Color Black = Color{0, 0 ,0};
constexpr Color Red = Color{1, 0, 0};
constexpr Color Green = Color{0, 1, 0};
constexpr Color Blue = Color{0, 0, 1};

inline float random_float(float min, float max) {
    static std::random_device dev;
    static std::mt19937 generator(dev());

    std::uniform_real_distribution<float> distribution(min, max);

    return distribution(generator);
}

inline Vec3f random_vector(float min, float max) {
    return Vec3f{random_float(min, max), random_float(min, max), random_float(min, max)};
}

inline Vec3f random_unit_vector() {
    Vec3f vec = random_vector(-1.0, 1.0);
    // We need the bounce direction to be a point on the unit sphere
    // Otherwise the direction might get weighted to the corners so the probability isnt uniform
    while(magnitude(vec) > 1.0f) {
        vec = random_vector(-1.0, 1.0);
    }
    return unit(vec);
}

inline Vec3f random_in_unit_disk() {
    Vec3f point = Vec3f(random_float(-1, 1), random_float(-1, 1), 0);
    while(dot(point, point) >= 1) {
        point = Vec3f(random_float(-1, 1), random_float(-1, 1), 0);
    }
    return point;
}