#pragma once

#include "rvg_versions.hpp"
#include <cstdint>

namespace rvg::simplehash128
{
    inline constexpr auto version_128b = rvg::versions::simplehash128;

    // 128b structure representing a 128-bit unsigned integer.
    struct u128 {
        std::uint64_t hi;
        std::uint64_t lo;
    };

    // X coordinate constant, and multiples thereof for AVX2
    constexpr u128 cx = {0x35CDC20727133A88ULL, 0xF7C6DC72BEC91577ULL};
    constexpr u128 cx_2 = {0x6B9B840E4E267511ULL, 0xEF8DB8E57D922AEEULL};
    constexpr u128 cx_3 = {0xA16946157539AF9AULL, 0xE75495583C5B4065ULL};
    constexpr u128 cx_4 = {0xD737081C9C4CEA23ULL, 0xDF1B71CAFB2455DCULL};

    // Y and z coordinate constants
    constexpr u128 cy = {0x0A42A20ABE2EF4DCULL, 0x5ABCC1E843630355ULL};
    constexpr u128 cz = {0xB29AF54F3B28B193ULL, 0xDB4763864A2885E7ULL};

    // Finalizer constants
    constexpr u128 c1 = {0xCEBE9BDD8D2CECCFULL, 0xA68C6C2D2549B679ULL};
    constexpr u128 c2 = {0xD3B7CB4071143D09ULL, 0x78D39B67170EBDA5ULL};

    // Axis and shift constants for 128-bit mixing
    constexpr std::int32_t axis_r1 = 63;
    constexpr std::int32_t axis_l1 = 19;
    constexpr std::int32_t axis_s1 = 37;
    constexpr std::int32_t axis_s2 = 10;

    // Additional shift constants for 128-bit mixing
    constexpr std::int32_t s1 = 63;
    constexpr std::int32_t s2 = 57;
    constexpr std::int32_t r1 = 23;
    constexpr std::int32_t r2 = 51;

    // Scalar calls sign-extend x into the 128-bit arithmetic coordinate.
    u128 get_128b_value_1d(u128 seed, std::int64_t x);
    u128 get_128b_value_2d(u128 seed, std::int64_t x, std::int64_t y);
    u128 get_128b_value_3d(u128 seed, std::int64_t x, std::int64_t y, std::int64_t z);

    // Batch calls start from sign-extended x, then advance the internal
    // 128-bit arithmetic coordinate for the duration of the run.
    void get_128b_values_1d(u128* output, u128 seed, std::int64_t x, std::int64_t size_x);
    void get_128b_values_2d(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y);
    void get_128b_values_3d(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z);

    // Safe batch calls
    void get_128b_values_1d_safe(u128* output, u128 seed, std::int64_t x, std::int64_t size_x);
    void get_128b_values_2d_safe(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y);
    void get_128b_values_3d_safe(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z);
} // end namespace rvg::simplehash128
