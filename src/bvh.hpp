#pragma once
#include "ray.hpp"
#include "material.hpp"
#include <vector>
#include <algorithm>

struct Sphere {
    Vec3 center;
    float radius;
    int mat_id;
};

struct AABB {
    Vec3 min_p{1e30f, 1e30f, 1e30f};
    Vec3 max_p{-1e30f, -1e30f, -1e30f};

    void expand(const Vec3& p) {
        min_p = {std::fmin(min_p.x, p.x), std::fmin(min_p.y, p.y), std::fmin(min_p.z, p.z)};
        max_p = {std::fmax(max_p.x, p.x), std::fmax(max_p.y, p.y), std::fmax(max_p.z, p.z)};
    }
    void expand(const AABB& b) { expand(b.min_p); expand(b.max_p); }

    bool hit(const Ray& r, float t_min, float t_max) const {
        for (int a = 0; a < 3; ++a) {
            float t0 = (min_p[a] - r.origin[a]) * r.inv_dir[a];
            float t1 = (max_p[a] - r.origin[a]) * r.inv_dir[a];
            if (r.inv_dir[a] < 0.0f) std::swap(t0, t1);
            t_min = t0 > t_min ? t0 : t_min;
            t_max = t1 < t_max ? t1 : t_max;
            if (t_max <= t_min) return false;
        }
        return true;
    }
};

struct HitRecord {
    float t;
    Vec3 p, normal;
    int mat_id;
    bool front_face;
};

struct BVHNode {
    AABB box;
    int left = -1, right = -1;
    int sphere_idx = -1;
};

class BVH {
public:
    std::vector<Sphere> spheres;
    std::vector<BVHNode> nodes;

    void build(std::vector<Sphere> input_spheres) {
        spheres = std::move(input_spheres);
        nodes.reserve(spheres.size() * 2);
        std::vector<int> indices(spheres.size());
        for (size_t i = 0; i < spheres.size(); ++i) indices[i] = int(i);
        build_node(indices, 0, int(indices.size()));
    }

    bool hit(const Ray& r, float t_min, float t_max, HitRecord& rec) const {
        if (nodes.empty()) return false;
        int stack[64];
        int ptr = 0;
        stack[ptr++] = 0;
        bool hit_any = false;
        float closest = t_max;

        while (ptr > 0) {
            const BVHNode& node = nodes[stack[--ptr]];
            if (!node.box.hit(r, t_min, closest)) continue;

            if (node.sphere_idx >= 0) {
                if (hit_sphere(spheres[node.sphere_idx], r, t_min, closest, rec)) {
                    hit_any = true;
                    closest = rec.t;
                }
            } else {
                stack[ptr++] = node.left;
                stack[ptr++] = node.right;
            }
        }
        return hit_any;
    }

private:
    static AABB sphere_box(const Sphere& s) {
        AABB b;
        b.expand(s.center - Vec3(s.radius, s.radius, s.radius));
        b.expand(s.center + Vec3(s.radius, s.radius, s.radius));
        return b;
    }

    int build_node(std::vector<int>& idx, int start, int end) {
        int node_id = int(nodes.size());
        nodes.emplace_back();
        AABB box;
        for (int i = start; i < end; ++i) box.expand(sphere_box(spheres[idx[i]]));
        nodes[node_id].box = box;

        int count = end - start;
        if (count == 1) {
            nodes[node_id].sphere_idx = idx[start];
            return node_id;
        }

        Vec3 extent = box.max_p - box.min_p;
        int axis = (extent.x > extent.y && extent.x > extent.z) ? 0 : (extent.y > extent.z ? 1 : 2);
        int mid = start + count / 2;
        std::nth_element(idx.begin() + start, idx.begin() + mid, idx.begin() + end,
            [&](int a, int b) { return spheres[a].center[axis] < spheres[b].center[axis]; });

        int l = build_node(idx, start, mid);
        int r = build_node(idx, mid, end);
        nodes[node_id].left = l;
        nodes[node_id].right = r;
        return node_id;
    }

    static bool hit_sphere(const Sphere& s, const Ray& r, float t_min, float t_max, HitRecord& rec) {
        Vec3 oc = r.origin - s.center;
        float a = dot(r.dir, r.dir);
        float half_b = dot(oc, r.dir);
        float c = dot(oc, oc) - s.radius * s.radius;
        float disc = half_b * half_b - a * c;
        if (disc < 0) return false;
        float sqrtd = std::sqrt(disc);

        float root = (-half_b - sqrtd) / a;
        if (root <= t_min || root >= t_max) {
            root = (-half_b + sqrtd) / a;
            if (root <= t_min || root >= t_max) return false;
        }

        rec.t = root;
        rec.p = r.at(root);
        Vec3 outward = (rec.p - s.center) / s.radius;
        rec.front_face = dot(r.dir, outward) < 0;
        rec.normal = rec.front_face ? outward : -outward;
        rec.mat_id = s.mat_id;
        return true;
    }
};
