# cpu-ray-tracer

CPU, SIMD-ready C++20 path tracer with BVH acceleration, Lambertian and dielectric materials, multithreaded tile rendering, and PPM/optional PNG output.

## Features
- **BVH acceleration** (`src/bvh.hpp`): Longest-axis median split with iterative 64-entry stack traversal.
- **Materials** (`src/material.hpp`): Lambertian diffuse and dielectric (Schlick reflectance, refraction, total internal reflection).
- **Multithreaded rendering** (`src/main.cpp`): Atomic work-stealing over `32x32` pixel tiles using `std::thread`.
- **SIMD-friendly layout** (`src/vec3.hpp`): 16-byte aligned `Vec3` (`alignas(16)`) built with `-march=native` / `/arch:AVX2`.
- **Image output** (`src/image.hpp`): Binary `P6` PPM output out of the box; optional PNG output via `stb_image_write.h`.

## Requirements
- CMake 3.16+
- C++20 compiler (GCC, Clang, or MSVC)

## Build & Run (PPM)
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/raytracer
```
This outputs `render.ppm`.

## Enable Optional PNG Output
1. Download `stb_image_write.h` from the official `nothings/stb` repository and place it at `src/stb_image_write.h`.
2. Configure and build with `-DENABLE_PNG=ON`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DENABLE_PNG=ON
cmake --build build --config Release
./build/raytracer
```
This outputs both `render.ppm` and `render.png`.
