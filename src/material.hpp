#pragma once
#include "ray.hpp"

enum class MatType { Lambertian, Dielectric };

struct Material {
    MatType type;
    Vec3 albedo;
    float ior;
};

inline float reflectance(float cosine, float ref_idx) {
    float r0 = (1.0f - ref_idx) / (1.0f + ref_idx);
    r0 = r0 * r0;
    return r0 + (1.0f - r0) * std::pow((1.0f - cosine), 5.0f);
}

inline bool scatter(const Material& mat, const Ray& r_in, const Vec3& p, const Vec3& n,
                    bool front_face, Vec3& attenuation, Ray& scattered) {
    if (mat.type == MatType::Lambertian) {
        Vec3 dir = n + random_unit_vector();
        if (dir.length_sq() < 1e-8f) dir = n;
        scattered = Ray(p, normalize(dir));
        attenuation = mat.albedo;
        return true;
    }

    attenuation = {1.0f, 1.0f, 1.0f};
    float ri = front_face ? (1.0f / mat.ior) : mat.ior;
    Vec3 unit_dir = normalize(r_in.dir);
    float cos_theta = std::fmin(dot(-unit_dir, n), 1.0f);
    float sin_theta = std::sqrt(std::fmax(0.0f, 1.0f - cos_theta * cos_theta));

    Vec3 out_dir;
    if (ri * sin_theta > 1.0f || reflectance(cos_theta, ri) > random_float()) {
        out_dir = unit_dir - 2.0f * dot(unit_dir, n) * n;
    } else {
        Vec3 r_perp = ri * (unit_dir + cos_theta * n);
        Vec3 r_par = -std::sqrt(std::fabs(1.0f - r_perp.length_sq())) * n;
        out_dir = r_perp + r_par;
    }
    scattered = Ray(p, normalize(out_dir));
    return true;
}
