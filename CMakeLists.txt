cmake_minimum_required(VERSION 3.16)
project(RayTracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE Threads::Threads)

if(MSVC)
    target_compile_options(raytracer PRIVATE /O2 /arch:AVX2 /W4)
else()
    target_compile_options(raytracer PRIVATE -O3 -march=native -ffast-math -Wall -Wextra)
endif()
