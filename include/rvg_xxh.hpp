#pragma once

#include "rvg_versions.hpp"
#include <cstdint>

/*
XXH32 / XXH64

C++ implementation of the xxHash algorithms,
written for this project from the published algorithm specification.

Original algorithm: Yann Collet
Official project: https://github.com/Cyan4973/xxHash
Specification:    doc/xxhash_spec.md in the official repository

The implementation in this file is project-specific rather than
a vendored copy of the official reference implementation.

The official xxHash project is distributed under the BSD 2-Clause License.
This is an independent RVG implementation written from the published
algorithm specification.
*/

namespace rvg::xxh
{
    inline constexpr auto version_32b = rvg::versions::xxh32;
    inline constexpr auto version_64b = rvg::versions::xxh64;

    constexpr std::uint32_t p1_32b = 0x9E3779B1;
    constexpr std::uint32_t p2_32b = 0x85EBCA77;
    constexpr std::uint32_t p3_32b = 0xC2B2AE3D;
    constexpr std::uint32_t p4_32b = 0x27D4EB2F;
    constexpr std::uint32_t p5_32b = 0x165667B1;
    constexpr std::uint32_t mix1_32b = 17;
    constexpr std::uint32_t ava1_32b = 15;
    constexpr std::uint32_t ava2_32b = 13;
    constexpr std::uint32_t ava3_32b = 16;

    constexpr std::uint64_t p1_64b = 0x9E3779B185EBCA87;
    constexpr std::uint64_t p2_64b = 0xC2B2AE3D27D4EB4F;
    constexpr std::uint64_t p3_64b = 0x165667B19E3779F9;
    constexpr std::uint64_t p4_64b = 0x85EBCA77C2B2AE63;
    constexpr std::uint64_t p5_64b = 0x27D4EB2F165667C5;
    constexpr std::uint32_t mix1_64b = 31;
    constexpr std::uint32_t mix2_64b = 27;
    constexpr std::uint32_t ava1_64b = 33;
    constexpr std::uint32_t ava2_64b = 29;
    constexpr std::uint32_t ava3_64b = 32;



    // scalar calls
    std::uint32_t get_32b_value_1d(std::int32_t seed, std::int32_t x);
    std::uint64_t get_64b_value_1d(std::int64_t seed, std::int64_t x);

    std::uint32_t get_32b_value_2d(std::int32_t seed, std::int32_t x, std::int32_t y);
    std::uint64_t get_64b_value_2d(std::int64_t seed, std::int64_t x, std::int64_t y);

    std::uint32_t get_32b_value_3d(std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z);
    std::uint64_t get_64b_value_3d(std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z);

    // batch calls
    void get_32b_values_1d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x);
    void get_64b_values_1d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x);

    void get_32b_values_2d(std::uint32_t* output, std::int32_t seed,
        std::int32_t x, std::int32_t y,
        std::int32_t size_x, std::int32_t size_y);
    void get_64b_values_2d(std::uint64_t* output, std::int64_t seed,
        std::int64_t x, std::int64_t y,
        std::int64_t size_x, std::int64_t size_y);

    void get_32b_values_3d(std::uint32_t* output, std::int32_t seed,
        std::int32_t x, std::int32_t y, std::int32_t z,
        std::int32_t size_x, std::int32_t size_y, std::int32_t size_z);
    void get_64b_values_3d(std::uint64_t* output, std::int64_t seed,
        std::int64_t x, std::int64_t y, std::int64_t z,
        std::int64_t size_x, std::int64_t size_y, std::int64_t size_z);

    // Safe batch calls
    void get_32b_values_1d_safe(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x);
    void get_64b_values_1d_safe(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x);

    void get_32b_values_2d_safe(std::uint32_t* output, std::int32_t seed,
        std::int32_t x, std::int32_t y,
        std::int32_t size_x, std::int32_t size_y);
    void get_64b_values_2d_safe(std::uint64_t* output, std::int64_t seed,
        std::int64_t x, std::int64_t y,
        std::int64_t size_x, std::int64_t size_y);

    void get_32b_values_3d_safe(std::uint32_t* output, std::int32_t seed,
        std::int32_t x, std::int32_t y, std::int32_t z,
        std::int32_t size_x, std::int32_t size_y, std::int32_t size_z);
    void get_64b_values_3d_safe(std::uint64_t* output, std::int64_t seed,
        std::int64_t x, std::int64_t y, std::int64_t z,
        std::int64_t size_x, std::int64_t size_y, std::int64_t size_z);

} // end namespace rvg::xxh
