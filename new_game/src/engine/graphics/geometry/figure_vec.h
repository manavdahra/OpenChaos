#ifndef ENGINE_GRAPHICS_GEOMETRY_FIGURE_VEC_H
#define ENGINE_GRAPHICS_GEOMETRY_FIGURE_VEC_H

#include <cmath>

// Small vector type for the enhanced-character mesh builders (figure_rounding.cpp,
// figure_joining.cpp).
namespace figure_vec {

struct Vec {
    float x, y, z;
};
inline Vec operator+(const Vec& a, const Vec& b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
inline Vec operator-(const Vec& a, const Vec& b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
inline Vec operator*(const Vec& a, float k) { return { a.x * k, a.y * k, a.z * k }; }
inline float dot(const Vec& a, const Vec& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec cross(const Vec& a, const Vec& b)
{
    return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
}
inline float length(const Vec& a) { return sqrtf(dot(a, a)); }
inline Vec unit(const Vec& a)
{
    const float len = length(a);
    return len > 0.0f ? a * (1.0f / len) : Vec { 0.0f, 0.0f, 0.0f };
}

} // namespace figure_vec

#endif // ENGINE_GRAPHICS_GEOMETRY_FIGURE_VEC_H
