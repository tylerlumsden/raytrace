#pragma once

#include <vector>

template<typename T>
struct Vec3 {
    T x;
    T y;
    T z;
};

template<typename T>
inline Vec3<T> operator+(const Vec3<T>& a, const Vec3<T>& b) {
    return Vec3<T>{a.x + b.x, a.y + b.y, a.z + b.z};
}

template <typename T>
inline Vec3<T> operator-(const Vec3<T>& vec) {
    return Vec3<T>{-vec.x, -vec.y, -vec.z};
}
template<typename T>
inline Vec3<T> operator-(const Vec3<T>& a, const Vec3<T>& b) {
    return a + (-b);
}

// Scalar multiplication should be defined commutatively
template<typename F, typename T>
    requires std::convertible_to<F, T>
inline Vec3<T> operator*(const Vec3<T>& vec, F scalar) {
    return Vec3<T>{vec.x * scalar, vec.y * scalar, vec.z * scalar};
}
template<typename F, typename T>
    requires std::convertible_to<F, T>
inline Vec3<T> operator*(F scalar, const Vec3<T>& vec) {
    return vec * scalar;
}

template<typename F, typename T>
    requires std::convertible_to<F, T>
inline Vec3<T> operator/(const Vec3<T>& vec, F scalar) {
    return Vec3<T>{vec.x / scalar, vec.y / scalar, vec.z / scalar};
}

template<typename T>
inline T dot(const Vec3<T>& a, const Vec3<T>& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

using Vec3f = Vec3<float>;
using Color = Vec3<float>;
using Image = std::vector<Color>;

struct Ray {
    Vec3f origin;
    Vec3f direction;

    Vec3f position(float t) {
        return origin + (t * direction);
    }
};


