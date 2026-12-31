cmake_minimum_required(VERSION 3.16)
project(cpu_ray_tracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

option(ENABLE_PNG "Enable PNG output via src/stb_image_write.h" OFF)

add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE Threads::Threads)

if(ENABLE_PNG)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/stb_image_write.h")
        target_compile_definitions(raytracer PRIVATE USE_STB_PNG)
        message(STATUS "PNG output enabled (USE_STB_PNG)")
    else()
        message(FATAL_ERROR "ENABLE_PNG is ON, but src/stb_image_write.h was not found.")
    endif()
endif()

if(MSVC)
    target_compile_options(raytracer PRIVATE /O2 /arch:AVX2 /W4)
else()
    target_compile_options(raytracer PRIVATE -O3 -march=native -ffast-math -Wall -Wextra)
endif()
