cat << 'EOF' > README.md
# cpu-ray-tracer

A lightweight, SIMD-ready C++20 CPU path tracer featuring **BVH acceleration**, **Lambertian diffuse** and **dielectric glass** materials, **multithreaded tile-based rendering**, and **PPM/PNG output**.

![Rendered Output](render.png)

## Features
- **BVH Acceleration (`src/bvh.hpp`):** Constructs an Axis-Aligned Bounding Box (AABB) hierarchy using longest-axis median splits (`std::nth_element`) and performs iterative, stack-based traversal (64-entry stack) to prune non-intersected geometry in $O(\log N)$ expected time per ray.
- **Physically Inspired Materials (`src/material.hpp`):**
  - **Lambertian:** Cosine-weighted diffuse scattering using random unit vectors.
  - **Dielectric:** Glass/refractive material supporting Snell's law refraction, total internal reflection, and Schlick's Fresnel reflectance approximation.
- **Multithreaded Tile Rendering (`src/main.cpp`):** Divides the framebuffer into `32×32` pixel tiles and distributes work dynamically across `std::thread::hardware_concurrency()` worker threads using lock-free atomic work-stealing (`std::atomic<int>`).
- **SIMD-Friendly Memory Layout (`src/vec3.hpp`):** Aligns 3D vectors to 16-byte boundaries (`alignas(16) Vec3`) and compiles with `-O3 -march=native -ffast-math` (GCC/Clang) or `/O2 /arch:AVX2` (MSVC) to maximize compiler auto-vectorization.
- **Dual Image Output (`src/image.hpp`):** Outputs binary `P6` PPM files out of the box and supports direct PNG export via the bundled `src/stb_image_write.h`.

## Requirements
- CMake 3.16+
- C++20 compiler (GCC, Clang, or MSVC)
- pthreads (automatically linked via Threads::Threads)

## Clone the repository
git clone [https://github.com/Darkstar-blip/cpu-ray-tracer.git](https://github.com/Darkstar-blip/cpu-ray-tracer.git)
cd cpu-ray-tracer

## Project Structure
```text
cpu-ray-tracer/
├── .gitignore
├── CMakeLists.txt
├── README.md
├── render.png
└── src/
    ├── bvh.hpp             # AABB, HitRecord, Sphere, and iterative BVH builder/traverser
    ├── image.hpp           # Binary P6 PPM and optional PNG writers
    ├── main.cpp            # Scene setup, path-tracing loop, and multithreaded tile scheduler
    ├── material.hpp        # Lambertian and Dielectric scattering + Schlick reflectance
    ├── ray.hpp             # Ray origin, direction, and precomputed inverse direction
    ├── stb_image_write.h   # Bundled single-header PNG writer
    └── vec3.hpp            # 16-byte aligned Vec3 math & thread-local xorshift RNG
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DENABLE_PNG=ON
cmake --build build --config Release
./build/raytracer
```
This outputs both `render.ppm` and `render.png`.

