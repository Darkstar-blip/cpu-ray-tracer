#pragma once
#include <vector>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <cstdint>

inline void write_ppm(const char* path, int w, int h, const std::vector<uint8_t>& rgb) {
    std::ofstream out(path, std::ios::binary);
    out << "P6\n" << w << " " << h << "\n255\n";
    out.write(reinterpret_cast<const char*>(rgb.data()), rgb.size());
}

#ifdef USE_STB_PNG
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
inline void write_png(const char* path, int w, int h, const std::vector<uint8_t>& rgb) {
    stbi_write_png(path, w, h, 3, rgb.data(), w * 3);
}
#endif
