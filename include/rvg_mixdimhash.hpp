#pragma once

#include "rvg_versions.hpp"
#include <cstdint>

namespace rvg::mixdimhash
{
    inline constexpr auto version_32b = rvg::versions::mixdimhash32;
    inline constexpr auto version_64b = rvg::versions::mixdimhash64;



    // Coordinate constants for 32-bit mixing
    constexpr std::uint32_t cx_32b = 0x416DA5C5;
    constexpr std::uint32_t cy_32b = 0x3364364F;
    constexpr std::uint32_t cz_32b = 0x8EE72D95;

    // Mixing shifts for 32-bit coordinates
    constexpr std::int32_t s1_32b = 26;
    constexpr std::int32_t s2_32b = 15;
    constexpr std::int32_t s3_32b = 13; 

    // Finalizer constants for 32-bit mixing
    constexpr std::uint32_t c1_32b = 0x6EA6E759;
    constexpr std::uint32_t c2_32b = 0xD3DA7AEF; 



    // 64-bit coordinate constants.
    constexpr std::uint64_t cx_64b = 0x9D9ADCCD0747F585ULL;
    constexpr std::uint64_t cy_64b = 0x9F974631AEC78F67ULL;
    constexpr std::uint64_t cz_64b = 0x1289B27B53CB0821ULL;

    // Mixing shifts for 64-bit coordinates
    constexpr std::int32_t s1_64b = 52;
    constexpr std::int32_t s2_64b = 26;
    constexpr std::int32_t s3_64b = 20;

    // Finalizer constants for 64-bit mixing
    constexpr std::uint64_t c1_64b = 0x9E970D75EFCA43AFULL;
    constexpr std::uint64_t c2_64b = 0x2D1592ECC3ECC6CBULL;

    // scalar calls
    std::uint32_t get_32b_value_1d(std::int32_t seed, std::int32_t x);
    std::uint64_t get_64b_value_1d(std::int64_t seed, std::int64_t x);

    std::uint32_t get_32b_value_2d(std::int32_t seed, std::int32_t x, std::int32_t y);
    std::uint64_t get_64b_value_2d(std::int64_t seed, std::int64_t x, std::int64_t y);

    std::uint32_t get_32b_value_3d(std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z);
    std::uint64_t get_64b_value_3d(std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z);

    

    // Batch calls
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

} // end namespace rvg::mixdimhash
