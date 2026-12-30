#pragma once
#include "vec3.hpp"

struct Ray {
    Vec3 origin, dir, inv_dir;
    Ray(const Vec3& o, const Vec3& d) : origin(o), dir(d),
        inv_dir(1.0f / d.x, 1.0f / d.y, 1.0f / d.z) {}
    Vec3 at(float t) const { return origin + t * dir; }
};
