#pragma once

#include "rvg_simplehash.hpp"

#include <bit>

namespace rvg::simplehash
{

    static constexpr uint16_t rotl16(uint16_t x, unsigned n) {
        return static_cast<uint16_t>((uint32_t(x) << n) | (uint32_t(x) >> (16 - n)));
    }


    [[nodiscard]] inline std::uint32_t axis32(std::uint32_t dimension, std::uint32_t constant) {
        std::uint32_t result = dimension + constant;

        result ^= result >> axis_s1_32b;
        result *= constant;
        result = std::rotl(result, axis_r1_32b);
        result ^= result >> axis_s2_32b;

        return result;
    }

    [[nodiscard]] inline std::uint32_t seed_mix32(std::uint32_t seed) {
        std::uint32_t result = seed + seed_c1_32b;

        result ^= result >> seed_s1_32b;
        result = std::rotl(result, seed_r1_32b);
        result ^= result << seed_s2_32b;
        result *= seed_c2_32b;

        return result;
    }

    [[nodiscard]] inline std::uint64_t axis64(std::uint64_t dimension, std::uint64_t constant) {
        std::uint64_t result = dimension + constant;

        result ^= result >> axis_s1_64b;
        result *= constant;
        result = std::rotl(result, axis_r1_64b);
        result ^= result >> axis_s2_64b;

        return result;
    }

    [[nodiscard]] inline std::uint64_t seed_mix64(std::uint64_t seed) {
        std::uint64_t result = seed + seed_c1_64b;

        result ^= result >> seed_s1_64b;
        result = std::rotl(result, seed_r1_64b);
        result ^= result << seed_s2_64b;
        result *= seed_c2_64b;    

        return result;
    }

    [[nodiscard]] inline std::uint32_t finalize32(std::uint32_t result, std::uint32_t x_term) {
        result = (result << s1_32b) | (result >> (32 - s1_32b));
        result *= c1_32b;
        result ^= result << s2_32b;

        result += x_term + (x_term >> inj_32b);

        result ^= result >> s3_32b;
        result += c2_32b;
        result ^= result >> s4_32b;
        result *= c3_32b;
        result ^= result >> s5_32b;

        return result;
    }

    [[nodiscard]] inline std::uint64_t finalize64(std::uint64_t result, std::uint64_t x_term) {
        result = (result << s1_64b) | (result >> (64 - s1_64b));
        result *= c1_64b;
        result ^= result << s2_64b;

        result += x_term + (x_term >> inj_64b);

        result ^= result >> s3_64b;
        result += c2_64b;
        result ^= result >> s4_64b;
        result *= c3_64b;
        result ^= result >> s5_64b;

        return result;
    }

    // Internal functions for getting XD values
    std::uint32_t get_32b_value_xd_internal(std::int32_t seed, std::uint32_t dims, const std::array<std::uint32_t, 16>& coords);
    std::uint64_t get_64b_value_xd_internal(std::int64_t seed, std::uint64_t dims, const std::array<std::uint64_t, 16>& coords);

    void get_32b_values_xd_internal(std::uint32_t* output, std::int32_t seed, std::uint32_t dims, const std::array<std::uint32_t, 16>& coords, std::uint32_t adv_dim, std::uint32_t count);
    void get_64b_values_xd_internal(std::uint64_t* output, std::int64_t seed, std::uint64_t dims, const std::array<std::uint64_t, 16>& coords, std::uint64_t adv_dim, std::uint64_t count);

    void get_32b_values_1d_scalar(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_1d_scalar(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t);
    void get_32b_values_2d_scalar(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_2d_scalar(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
    void get_32b_values_3d_scalar(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_3d_scalar(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);

    void get_32b_values_1d_avx2(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_1d_avx2(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t);
    void get_32b_values_2d_avx2(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_2d_avx2(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
    void get_32b_values_3d_avx2(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_3d_avx2(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);

}
