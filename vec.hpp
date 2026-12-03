#pragma once

#include <cmath>

template<typename T>
struct Vec3 {
    T x;
    T y;
    T z;
};

template<typename A, typename B>
inline auto operator+(const Vec3<A>& a, const Vec3<B>& b) {
    return Vec3{a.x + b.x, a.y + b.y, a.z + b.z};
}

template <typename T>
inline auto operator-(const Vec3<T>& vec) {
    return Vec3<T>{-vec.x, -vec.y, -vec.z};
}
template<typename A, typename B>
inline auto operator-(const Vec3<A>& a, const Vec3<B>& b) {
    return a + (-b);
}

template<typename F, typename T>
inline auto operator*(const Vec3<T>& a, const Vec3<F>& b) {
    return Vec3{a.x * b.x, a.y * b.y, a.z * b.z};
}

template<typename T>
concept Scalar = std::is_arithmetic_v<T>;

// Scalar multiplication should be defined commutatively
template<typename T, Scalar F>
inline auto operator*(const Vec3<T>& vec, F scalar) {
    return Vec3{vec.x * scalar, vec.y * scalar, vec.z * scalar};
}
template<typename T, Scalar F>
inline auto operator*(F scalar, const Vec3<T>& vec) {
    return vec * scalar;
}

template<typename T, Scalar F>
inline auto operator/(const Vec3<T>& vec, F scalar) {
    return Vec3{vec.x / scalar, vec.y / scalar, vec.z / scalar};
}

template<typename A, typename B>
inline auto dot(const Vec3<A>& a, const Vec3<B>& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

template<typename T>
inline auto magnitude(const Vec3<T>& vec) {
    return std::sqrt(dot(vec, vec));
}

template<typename T>
inline Vec3<T> unit(const Vec3<T>& vec) {
    return vec / magnitude(vec);
}

template<typename A, typename B>
inline auto cross(const Vec3<A>& a, const Vec3<B>& b) {
    return Vec3{
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}
