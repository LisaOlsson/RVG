#pragma once

#include "rvg_versions.hpp"

#include <cstdint>
#include <array>
#include <span>

namespace rvg::simplehash
{

    inline constexpr auto version_32b = rvg::versions::simplehash32;
    inline constexpr auto version_64b = rvg::versions::simplehash64;

    // 32bit coordinate constants.
    // Axis mix constants
    constexpr std::int32_t axis_s1_32b = 14;
    constexpr std::int32_t axis_r1_32b = 8;
    constexpr std::int32_t axis_s2_32b = 5;

    // Seed mix constants for 32-bit mixing
    constexpr std::uint32_t seed_c1_32b = 0xB9A1CAF5;
    constexpr std::uint32_t seed_c2_32b = 0x9E3779B9u;
    constexpr std::int32_t seed_s1_32b = 16;
    constexpr std::int32_t seed_r1_32b = 3;
    constexpr std::int32_t seed_s2_32b = 1;

    // Avalanche constants for 32-bit mixing
    constexpr std::uint32_t c1_32b = 0x2FD78AD3;
    constexpr std::uint32_t c2_32b = 0x1B937D62;
    constexpr std::uint32_t c3_32b = 0x2027F345;

    // Coordinate constants
    constexpr std::uint32_t cx_32b = 0x416DA5C5u;
    constexpr std::uint32_t cy_32b = 0x3364364Fu;
    constexpr std::uint32_t cz_32b = 0x8EE72D95u;

    constexpr std::int32_t s1_32b = 7;
    constexpr std::int32_t s2_32b = 5;
    constexpr std::int32_t s3_32b = 12;
    constexpr std::int32_t s4_32b = 15;
    constexpr std::int32_t s5_32b = 10;

    constexpr std::int32_t inj_32b = 24;

    // XD coordinate constants
    constexpr std::array<std::uint32_t, 16> cxd_32b = {
        cx_32b, cy_32b, cz_32b, 0x12345677,
        0x23456789, 0x3456789B, 0x456789AB, 0x56789ABB,
        0x6789ABCB, 0x789ABCDF, 0x89ABCDEF, 0x9ABCDEF1,
        0xABCDEF01, 0xBCDEF011, 0xCDEF0123, 0xDEF01233
    };

    // Constants for breaking local collision symmetry in 3d
    constexpr std::uint32_t c1_3d_lo_32b = 0xE2E4B1D7;
    constexpr std::uint32_t c1_3d_hi_32b = 0x273350B9;

    // 64-bit coordinate constants.

    // Axis mix constants
    constexpr std::int32_t axis_s1_64b = 25;
    constexpr std::int32_t axis_r1_64b = 12;
    constexpr std::int32_t axis_s2_64b = 33;

    // Seed mix constants for 64-bit mixing
    constexpr std::uint64_t seed_c1_64b = 0xEE650C4C60607C6CULL;
    constexpr std::uint64_t seed_c2_64b = 0xFC63D2CBFCBDC07BULL;
    constexpr std::int64_t seed_s1_64b = 32;
    constexpr std::int64_t seed_r1_64b = 13;
    constexpr std::int64_t seed_s2_64b = 7;

    // Finalizer constants
    constexpr std::uint64_t c1_64b = 0x9E970D75EFCA43AFULL;
    constexpr std::uint64_t c2_64b = 0x2D1592ECC3ECC6CBULL;
    constexpr std::uint64_t c3_64b = 0xCEBE9BDD8D2CECCFULL;

    // Coordinate constants
    constexpr std::uint64_t cx_64b = 0x9D9ADCCD0747F585ULL;
    constexpr std::uint64_t cy_64b = 0x9F974631AEC78F67ULL;
    constexpr std::uint64_t cz_64b = 0x1289B27B53CB0821ULL;

    constexpr std::int32_t s1_64b = 14;
    constexpr std::int32_t s2_64b = 10;
    constexpr std::int32_t s3_64b = 24;
    constexpr std::int32_t s4_64b = 30;
    constexpr std::int32_t s5_64b = 20;

    constexpr std::int64_t inj_64b = 48;

    // XD coordinate constants for 64-bit
    constexpr std::array<std::uint64_t, 16> cxd_64b = {
        cx_64b, cy_64b, cz_64b, 0x123456789ABCDEF1ULL,
        0x23456789ABCDEF01ULL, 0x3456789ABCDEF013ULL, 0x456789ABCDEF0123ULL, 0x56789ABCDEF01235ULL,
        0x6789ABCDEF012345ULL, 0x789ABCDEF0123455ULL, 0x89ABCDEF01234567ULL, 0x9ABCDEF012345679ULL,
        0xABCDEF0123456789ULL, 0xBCDEF01234567899ULL, 0xCDEF0123456789ABULL, 0xDEF0123456789ABBULL
    };

    // scalar calls
    std::uint32_t get_32b_value_1d(std::int32_t seed, std::int32_t x);
    std::uint64_t get_64b_value_1d(std::int64_t seed, std::int64_t x);

    std::uint32_t get_32b_value_2d(std::int32_t seed, std::int32_t x, std::int32_t y);
    std::uint64_t get_64b_value_2d(std::int64_t seed, std::int64_t x, std::int64_t y);

    std::uint32_t get_32b_value_3d(std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z);
    std::uint64_t get_64b_value_3d(std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z);

    std::uint32_t get_32b_value_xd(std::int32_t seed, std::uint32_t dims, const std::array<std::int32_t, 16>& coords);
    std::uint64_t get_64b_value_xd(std::int64_t seed, std::uint64_t dims, const std::array<std::int64_t, 16>& coords);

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

} // end namespace rvg::simplehash