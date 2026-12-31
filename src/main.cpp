#include "bvh.hpp"
#include "image.hpp"
#include <atomic>
#include <thread>
#include <iostream>

Vec3 trace(const Ray& r, const BVH& bvh, const std::vector<Material>& mats, int depth) {
    if (depth <= 0) return {0, 0, 0};

    HitRecord rec;
    if (bvh.hit(r, 0.001f, 1e30f, rec)) {
        Vec3 attenuation;
        Ray scattered({0, 0, 0}, {0, 0, 1});
        if (scatter(mats[rec.mat_id], r, rec.p, rec.normal, rec.front_face, attenuation, scattered)) {
            return attenuation * trace(scattered, bvh, mats, depth - 1);
        }
        return {0, 0, 0};
    }

    Vec3 unit_dir = normalize(r.dir);
    float t = 0.5f * (unit_dir.y + 1.0f);
    return (1.0f - t) * Vec3(1.0f, 1.0f, 1.0f) + t * Vec3(0.5f, 0.7f, 1.0f);
}

int main() {
    const int width = 800, height = 450, samples = 32, max_depth = 8;
    const int tile_size = 32;

    std::vector<Material> mats = {
        {MatType::Lambertian, {0.4f, 0.4f, 0.4f}, 1.0f},
        {MatType::Lambertian, {0.8f, 0.2f, 0.2f}, 1.0f},
        {MatType::Dielectric, {1.0f, 1.0f, 1.0f}, 1.5f}
    };

    std::vector<Sphere> spheres = {
        {{0.0f, -100.5f, -1.0f}, 100.0f, 0},
        {{-1.1f, 0.0f, -1.5f}, 0.5f, 1},
        {{0.0f, 0.0f, -1.2f}, 0.5f, 2},
        {{1.1f, 0.0f, -1.5f}, 0.5f, 1}
    };

    BVH bvh;
    bvh.build(std::move(spheres));

    std::vector<uint8_t> pixels(width * height * 3);
    int tiles_x = (width + tile_size - 1) / tile_size;
    int tiles_y = (height + tile_size - 1) / tile_size;
    int total_tiles = tiles_x * tiles_y;
    std::atomic<int> next_tile{0};

    unsigned int num_threads = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> workers;

    for (unsigned int t = 0; t < num_threads; ++t) {
        workers.emplace_back([&]() {
            while (true) {
                int tile_id = next_tile.fetch_add(1);
                if (tile_id >= total_tiles) break;

                int ty = (tile_id / tiles_x) * tile_size;
                int tx = (tile_id % tiles_x) * tile_size;
                int x_end = std::min(tx + tile_size, width);
                int y_end = std::min(ty + tile_size, height);

                for (int j = ty; j < y_end; ++j) {
                    for (int i = tx; i < x_end; ++i) {
                        Vec3 color(0, 0, 0);
                        for (int s = 0; s < samples; ++s) {
                            float u = (i + random_float()) / float(width - 1);
                            float v = (height - 1 - j + random_float()) / float(height - 1);
                            Vec3 dir(u * 3.55f - 1.775f, v * 2.0f - 1.0f, -1.0f);
                            Ray r({0, 0, 0}, normalize(dir));
                            color += trace(r, bvh, mats, max_depth);
                        }
                        color = color / float(samples);
                        int idx = (j * width + i) * 3;
                        pixels[idx + 0] = uint8_t(255.99f * std::clamp(std::sqrt(color.x), 0.0f, 1.0f));
                        pixels[idx + 1] = uint8_t(255.99f * std::clamp(std::sqrt(color.y), 0.0f, 1.0f));
                        pixels[idx + 2] = uint8_t(255.99f * std::clamp(std::sqrt(color.z), 0.0f, 1.0f));
                    }
                }
            }
        });
    }

    for (auto& w : workers) w.join();

    write_ppm("render.ppm", width, height, pixels);
    std::cout << "Rendered " << width << "x" << height << " on " << num_threads << " threads -> render.ppm\n";
#ifdef USE_STB_PNG
    write_png("render.png", width, height, pixels);
    std::cout << "Saved PNG -> render.png\n";
#endif
    return 0;
}
