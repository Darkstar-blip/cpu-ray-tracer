#pragma once
#include <cmath>
#include <cstdlib>
#include <cstdint>

struct alignas(16) Vec3 {
    float x, y, z, w;

    constexpr Vec3(float x = 0, float y = 0, float z = 0, float w = 0) : x(x), y(y), z(z), w(w) {}

    Vec3 operator-() const { return {-x, -y, -z}; }
    Vec3 operator+(const Vec3& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vec3 operator-(const Vec3& v) const { return {x - v.x, y - v.y, z - v.z}; }
    Vec3 operator*(const Vec3& v) const { return {x * v.x, y * v.y, z * v.z}; }
    Vec3 operator*(float t) const { return {x * t, y * t, z * t}; }
    Vec3 operator/(float t) const { return *this * (1.0f / t); }

    Vec3& operator+=(const Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    float length_sq() const { return x*x + y*y + z*z; }
    float length() const { return std::sqrt(length_sq()); }
    float operator[](int i) const { return (&x)[i]; }
};

inline Vec3 operator*(float t, const Vec3& v) { return v * t; }
inline float dot(const Vec3& a, const Vec3& b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x};
}
inline Vec3 normalize(const Vec3& v) { return v / v.length(); }

inline float random_float() {
    thread_local unsigned int seed = 0x12345678u ^ static_cast<unsigned int>(reinterpret_cast<uintptr_t>(&seed));
    seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
    return (seed & 0xFFFFFF) / float(0x1000000);
}

inline Vec3 random_unit_vector() {
    float z = random_float() * 2.0f - 1.0f;
    float a = random_float() * 6.2831853f;
    float r = std::sqrt(1.0f - z*z);
    return {r * std::cos(a), r * std::sin(a), z};
}
