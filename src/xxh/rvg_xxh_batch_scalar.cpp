#include "rvg_xxh_internal.hpp"

#include <bit>

namespace rvg::xxh
{
    void get_32b_values_1d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
        if (size_x <= 0) { return; }

        std::uint32_t initial_state = seed + p5_32b + 4;
        std::uint32_t coordinate_term = static_cast<std::uint32_t>(x) * p3_32b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        std::uint32_t result_1;
        std::uint32_t result_2;
        std::uint32_t result_3;
        std::uint32_t result_4;

        std::uint32_t index_x = 0;
        for(; index_x + 4 <= size_x_u; index_x += 4) {
            // Mix x
            result_1 = initial_state + coordinate_term;
            result_2 = initial_state + coordinate_term + p3_32b;
            result_3 = initial_state + coordinate_term + p3_32b * 2;
            result_4 = initial_state + coordinate_term + p3_32b * 3;

            result_1 = std::rotl(result_1, mix1_32b);
            result_2 = std::rotl(result_2, mix1_32b);
            result_3 = std::rotl(result_3, mix1_32b);
            result_4 = std::rotl(result_4, mix1_32b);

            result_1 *= p4_32b;
            result_2 *= p4_32b;
            result_3 *= p4_32b;
            result_4 *= p4_32b;

            // Avalanche
            result_1 ^= result_1 >> ava1_32b;
            result_2 ^= result_2 >> ava1_32b;
            result_3 ^= result_3 >> ava1_32b;
            result_4 ^= result_4 >> ava1_32b;

            result_1 *= p2_32b;
            result_2 *= p2_32b;
            result_3 *= p2_32b;
            result_4 *= p2_32b;

            result_1 ^= result_1 >> ava2_32b;
            result_2 ^= result_2 >> ava2_32b;
            result_3 ^= result_3 >> ava2_32b;
            result_4 ^= result_4 >> ava2_32b;

            result_1 *= p3_32b;
            result_2 *= p3_32b;
            result_3 *= p3_32b;
            result_4 *= p3_32b;

            result_1 ^= result_1 >> ava3_32b;
            result_2 ^= result_2 >> ava3_32b;
            result_3 ^= result_3 >> ava3_32b;
            result_4 ^= result_4 >> ava3_32b;
            
            output[0] = result_1;
            output[1] = result_2;
            output[2] = result_3;
            output[3] = result_4;

            output += 4;

            coordinate_term += p3_32b * 4;
        }

        for(; index_x < size_x_u; ++index_x) {
            // Mix x
            std::uint32_t result = initial_state + coordinate_term;

            result = std::rotl(result, mix1_32b);
            result *= p4_32b;

            // Avalanche
            result ^= result >> ava1_32b;
            result *= p2_32b;
            result ^= result >> ava2_32b;
            result *= p3_32b;
            result ^= result >> ava3_32b;
            
            *output++ = result;

            coordinate_term += p3_32b;
        }

    }

    void get_64b_values_1d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
        if (size_x <= 0) { return; }

        std::uint64_t initial_state = static_cast<std::uint64_t>(seed) + p5_64b + 8;
        std::uint64_t coordinate_term = static_cast<std::uint64_t>(x) * p2_64b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        std::uint64_t result_1;
        std::uint64_t result_2;

        std::uint64_t index_x = 0;
        for(; index_x + 2 <= size_x_u; index_x += 2) {
            // Mix x
            result_1 = coordinate_term;
            result_2 = coordinate_term + p2_64b;

            result_1 = std::rotl(result_1, mix1_64b);
            result_2 = std::rotl(result_2, mix1_64b);

            result_1 *= p1_64b;
            result_2 *= p1_64b;

            result_1 ^= initial_state;
            result_2 ^= initial_state;

            result_1 = std::rotl(result_1, mix2_64b);
            result_2 = std::rotl(result_2, mix2_64b);

            result_1 *= p1_64b;
            result_2 *= p1_64b;

            result_1 += p4_64b;
            result_2 += p4_64b;

            // Avalanche
            result_1 ^= result_1 >> ava1_64b;
            result_2 ^= result_2 >> ava1_64b;

            result_1 *= p2_64b;
            result_2 *= p2_64b;

            result_1 ^= result_1 >> ava2_64b;
            result_2 ^= result_2 >> ava2_64b;

            result_1 *= p3_64b;
            result_2 *= p3_64b;

            result_1 ^= result_1 >> ava3_64b;
            result_2 ^= result_2 >> ava3_64b;

            output[0] = result_1;
            output[1] = result_2;

            output += 2;

            coordinate_term += p2_64b + p2_64b;
        }

        for(; index_x < size_x_u; ++index_x) {
            // Mix x
            std::uint64_t result = coordinate_term;

            result = std::rotl(result, mix1_64b);
            result *= p1_64b;

            result ^= initial_state;
            result = std::rotl(result, mix2_64b);
            result *= p1_64b;
            result += p4_64b;

            // Avalanche
            result ^= result >> ava1_64b;
            result *= p2_64b;
            result ^= result >> ava2_64b;
            result *= p3_64b;
            result ^= result >> ava3_64b;

            *output++ = result;

            coordinate_term += p2_64b;
        }
    }

    void get_32b_values_2d_scalar(std::uint32_t* output, std::int32_t seed,
        std::int32_t x, std::int32_t y,
        std::int32_t size_x, std::int32_t size_y) {
        if (size_x <= 0) { return; }
        if (size_y <= 0) { return; }

        const std::uint32_t initial_state = seed + p5_32b + 8;
        const std::uint32_t initial_x_term = static_cast<std::uint32_t>(x) * p3_32b;
        std::uint32_t y_term = static_cast<std::uint32_t>(y) * p3_32b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            std::uint32_t coordinate_term = initial_x_term;
            std::uint32_t result_1;
            std::uint32_t result_2;
            std::uint32_t result_3;
            std::uint32_t result_4;

            std::uint64_t index_x = 0;
            for (; index_x + 4 <= size_x_u; index_x += 4) {
                // Mix x
                result_1 = initial_state + coordinate_term;
                result_2 = initial_state + coordinate_term + p3_32b;
                result_3 = initial_state + coordinate_term + p3_32b * 2;
                result_4 = initial_state + coordinate_term + p3_32b * 3;

                result_1 = std::rotl(result_1, mix1_32b);
                result_2 = std::rotl(result_2, mix1_32b);
                result_3 = std::rotl(result_3, mix1_32b);
                result_4 = std::rotl(result_4, mix1_32b);

                result_1 *= p4_32b;
                result_2 *= p4_32b;
                result_3 *= p4_32b;
                result_4 *= p4_32b;

                // Mix y
                result_1 += y_term;
                result_2 += y_term;
                result_3 += y_term;
                result_4 += y_term;

                result_1 = std::rotl(result_1, mix1_32b);
                result_2 = std::rotl(result_2, mix1_32b);
                result_3 = std::rotl(result_3, mix1_32b);
                result_4 = std::rotl(result_4, mix1_32b);

                result_1 *= p4_32b;
                result_2 *= p4_32b;
                result_3 *= p4_32b;
                result_4 *= p4_32b;

                // Avalanche
                result_1 ^= result_1 >> ava1_32b;
                result_2 ^= result_2 >> ava1_32b;
                result_3 ^= result_3 >> ava1_32b;
                result_4 ^= result_4 >> ava1_32b;

                result_1 *= p2_32b;
                result_2 *= p2_32b;
                result_3 *= p2_32b;
                result_4 *= p2_32b;

                result_1 ^= result_1 >> ava2_32b;
                result_2 ^= result_2 >> ava2_32b;
                result_3 ^= result_3 >> ava2_32b;
                result_4 ^= result_4 >> ava2_32b;

                result_1 *= p3_32b;
                result_2 *= p3_32b;
                result_3 *= p3_32b;
                result_4 *= p3_32b;

                result_1 ^= result_1 >> ava3_32b;
                result_2 ^= result_2 >> ava3_32b;
                result_3 ^= result_3 >> ava3_32b;
                result_4 ^= result_4 >> ava3_32b;

                output[0] = result_1;
                output[1] = result_2;
                output[2] = result_3;
                output[3] = result_4;

                output += 4;
                coordinate_term += p3_32b * 4;
            }

            for (; index_x < size_x_u; ++index_x) {
                // Mix x
                std::uint32_t result = initial_state + coordinate_term;

                result = std::rotl(result, mix1_32b);
                result *= p4_32b;

                // Mix y
                result += y_term;
                result = std::rotl(result, mix1_32b);
                result *= p4_32b;

                // Avalanche
                result ^= result >> ava1_32b;
                result *= p2_32b;
                result ^= result >> ava2_32b;
                result *= p3_32b;
                result ^= result >> ava3_32b;

                *output++ = result;
                coordinate_term += p3_32b;
            }

            y_term += p3_32b;
        }
    }

    void get_32b_values_3d_scalar(std::uint32_t* output, std::int32_t seed,
        std::int32_t x, std::int32_t y, std::int32_t z,
        std::int32_t size_x, std::int32_t size_y, std::int32_t size_z) {
        if (size_x <= 0) { return; }
        if (size_y <= 0) { return; }
        if (size_z <= 0) { return; }

        const std::uint32_t initial_state = seed + p5_32b + 12;
        const std::uint32_t initial_x_term = static_cast<std::uint32_t>(x) * p3_32b;
        const std::uint32_t initial_y_term = static_cast<std::uint32_t>(y) * p3_32b;
        std::uint32_t z_term = static_cast<std::uint32_t>(z) * p3_32b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            std::uint32_t y_term = initial_y_term;

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
                std::uint32_t coordinate_term = initial_x_term;
                std::uint32_t result_1;
                std::uint32_t result_2;
                std::uint32_t result_3;
                std::uint32_t result_4;

                std::uint64_t index_x = 0;
                for (; index_x + 4 <= size_x_u; index_x += 4) {
                    // Mix x
                    result_1 = initial_state + coordinate_term;
                    result_2 = initial_state + coordinate_term + p3_32b;
                    result_3 = initial_state + coordinate_term + p3_32b * 2;
                    result_4 = initial_state + coordinate_term + p3_32b * 3;

                    result_1 = std::rotl(result_1, mix1_32b);
                    result_2 = std::rotl(result_2, mix1_32b);
                    result_3 = std::rotl(result_3, mix1_32b);
                    result_4 = std::rotl(result_4, mix1_32b);

                    result_1 *= p4_32b;
                    result_2 *= p4_32b;
                    result_3 *= p4_32b;
                    result_4 *= p4_32b;

                    // Mix y
                    result_1 += y_term;
                    result_2 += y_term;
                    result_3 += y_term;
                    result_4 += y_term;

                    result_1 = std::rotl(result_1, mix1_32b);
                    result_2 = std::rotl(result_2, mix1_32b);
                    result_3 = std::rotl(result_3, mix1_32b);
                    result_4 = std::rotl(result_4, mix1_32b);

                    result_1 *= p4_32b;
                    result_2 *= p4_32b;
                    result_3 *= p4_32b;
                    result_4 *= p4_32b;

                    // Mix z
                    result_1 += z_term;
                    result_2 += z_term;
                    result_3 += z_term;
                    result_4 += z_term;

                    result_1 = std::rotl(result_1, mix1_32b);
                    result_2 = std::rotl(result_2, mix1_32b);
                    result_3 = std::rotl(result_3, mix1_32b);
                    result_4 = std::rotl(result_4, mix1_32b);

                    result_1 *= p4_32b;
                    result_2 *= p4_32b;
                    result_3 *= p4_32b;
                    result_4 *= p4_32b;

                    // Avalanche
                    result_1 ^= result_1 >> ava1_32b;
                    result_2 ^= result_2 >> ava1_32b;
                    result_3 ^= result_3 >> ava1_32b;
                    result_4 ^= result_4 >> ava1_32b;

                    result_1 *= p2_32b;
                    result_2 *= p2_32b;
                    result_3 *= p2_32b;
                    result_4 *= p2_32b;

                    result_1 ^= result_1 >> ava2_32b;
                    result_2 ^= result_2 >> ava2_32b;
                    result_3 ^= result_3 >> ava2_32b;
                    result_4 ^= result_4 >> ava2_32b;

                    result_1 *= p3_32b;
                    result_2 *= p3_32b;
                    result_3 *= p3_32b;
                    result_4 *= p3_32b;

                    result_1 ^= result_1 >> ava3_32b;
                    result_2 ^= result_2 >> ava3_32b;
                    result_3 ^= result_3 >> ava3_32b;
                    result_4 ^= result_4 >> ava3_32b;

                    output[0] = result_1;
                    output[1] = result_2;
                    output[2] = result_3;
                    output[3] = result_4;

                    output += 4;
                    coordinate_term += p3_32b * 4;
                }

                for (; index_x < size_x_u; ++index_x) {
                    // Mix x
                    std::uint32_t result = initial_state + coordinate_term;

                    result = std::rotl(result, mix1_32b);
                    result *= p4_32b;

                    // Mix y
                    result += y_term;
                    result = std::rotl(result, mix1_32b);
                    result *= p4_32b;

                    // Mix z
                    result += z_term;
                    result = std::rotl(result, mix1_32b);
                    result *= p4_32b;

                    // Avalanche
                    result ^= result >> ava1_32b;
                    result *= p2_32b;
                    result ^= result >> ava2_32b;
                    result *= p3_32b;
                    result ^= result >> ava3_32b;

                    *output++ = result;
                    coordinate_term += p3_32b;
                }

                y_term += p3_32b;
            }

            z_term += p3_32b;
        }
    }

    void get_64b_values_2d_scalar(std::uint64_t* output, std::int64_t seed,
        std::int64_t x, std::int64_t y,
        std::int64_t size_x, std::int64_t size_y) {
        if (size_x <= 0) { return; }
        if (size_y <= 0) { return; }

        const std::uint64_t initial_state = static_cast<std::uint64_t>(seed) + p5_64b + 16;
        const std::uint64_t initial_x_term = static_cast<std::uint64_t>(x) * p2_64b;
        std::uint64_t y_term = static_cast<std::uint64_t>(y) * p2_64b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            std::uint64_t mixed_y = y_term;
            mixed_y = std::rotl(mixed_y, mix1_64b);
            mixed_y *= p1_64b;

            std::uint64_t coordinate_term = initial_x_term;
            std::uint64_t result_1;
            std::uint64_t result_2;

            std::uint64_t index_x = 0;
            for (; index_x + 2 <= size_x_u; index_x += 2) {
                // Mix x
                result_1 = coordinate_term;
                result_2 = coordinate_term + p2_64b;

                result_1 = std::rotl(result_1, mix1_64b);
                result_2 = std::rotl(result_2, mix1_64b);

                result_1 *= p1_64b;
                result_2 *= p1_64b;

                result_1 ^= initial_state;
                result_2 ^= initial_state;

                result_1 = std::rotl(result_1, mix2_64b);
                result_2 = std::rotl(result_2, mix2_64b);

                result_1 *= p1_64b;
                result_2 *= p1_64b;

                result_1 += p4_64b;
                result_2 += p4_64b;

                // Mix y
                result_1 ^= mixed_y;
                result_2 ^= mixed_y;

                result_1 = std::rotl(result_1, mix2_64b);
                result_2 = std::rotl(result_2, mix2_64b);

                result_1 *= p1_64b;
                result_2 *= p1_64b;

                result_1 += p4_64b;
                result_2 += p4_64b;

                // Avalanche
                result_1 ^= result_1 >> ava1_64b;
                result_2 ^= result_2 >> ava1_64b;

                result_1 *= p2_64b;
                result_2 *= p2_64b;

                result_1 ^= result_1 >> ava2_64b;
                result_2 ^= result_2 >> ava2_64b;

                result_1 *= p3_64b;
                result_2 *= p3_64b;

                result_1 ^= result_1 >> ava3_64b;
                result_2 ^= result_2 >> ava3_64b;

                output[0] = result_1;
                output[1] = result_2;

                output += 2;
                coordinate_term += p2_64b + p2_64b;
            }

            for (; index_x < size_x_u; ++index_x) {
                // Mix x
                std::uint64_t result = coordinate_term;

                result = std::rotl(result, mix1_64b);
                result *= p1_64b;

                result ^= initial_state;
                result = std::rotl(result, mix2_64b);
                result *= p1_64b;
                result += p4_64b;

                // Mix y
                result ^= mixed_y;
                result = std::rotl(result, mix2_64b);
                result *= p1_64b;
                result += p4_64b;

                // Avalanche
                result ^= result >> ava1_64b;
                result *= p2_64b;
                result ^= result >> ava2_64b;
                result *= p3_64b;
                result ^= result >> ava3_64b;

                *output++ = result;
                coordinate_term += p2_64b;
            }

            y_term += p2_64b;
        }
    }

    void get_64b_values_3d_scalar(std::uint64_t* output, std::int64_t seed,
        std::int64_t x, std::int64_t y, std::int64_t z,
        std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
        if (size_x <= 0) { return; }
        if (size_y <= 0) { return; }
        if (size_z <= 0) { return; }

        const std::uint64_t initial_state = static_cast<std::uint64_t>(seed) + p5_64b + 24;
        const std::uint64_t initial_x_term = static_cast<std::uint64_t>(x) * p2_64b;
        const std::uint64_t initial_y_term = static_cast<std::uint64_t>(y) * p2_64b;
        std::uint64_t z_term = static_cast<std::uint64_t>(z) * p2_64b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            std::uint64_t mixed_z = z_term;
            mixed_z = std::rotl(mixed_z, mix1_64b);
            mixed_z *= p1_64b;

            std::uint64_t y_term = initial_y_term;

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
                std::uint64_t mixed_y = y_term;
                mixed_y = std::rotl(mixed_y, mix1_64b);
                mixed_y *= p1_64b;

                std::uint64_t coordinate_term = initial_x_term;
                std::uint64_t result_1;
                std::uint64_t result_2;

                std::uint64_t index_x = 0;
                for (; index_x + 2 <= size_x_u; index_x += 2) {
                    // Mix x
                    result_1 = coordinate_term;
                    result_2 = coordinate_term + p2_64b;

                    result_1 = std::rotl(result_1, mix1_64b);
                    result_2 = std::rotl(result_2, mix1_64b);

                    result_1 *= p1_64b;
                    result_2 *= p1_64b;

                    result_1 ^= initial_state;
                    result_2 ^= initial_state;

                    result_1 = std::rotl(result_1, mix2_64b);
                    result_2 = std::rotl(result_2, mix2_64b);

                    result_1 *= p1_64b;
                    result_2 *= p1_64b;

                    result_1 += p4_64b;
                    result_2 += p4_64b;

                    // Mix y
                    result_1 ^= mixed_y;
                    result_2 ^= mixed_y;

                    result_1 = std::rotl(result_1, mix2_64b);
                    result_2 = std::rotl(result_2, mix2_64b);

                    result_1 *= p1_64b;
                    result_2 *= p1_64b;

                    result_1 += p4_64b;
                    result_2 += p4_64b;

                    // Mix z
                    result_1 ^= mixed_z;
                    result_2 ^= mixed_z;

                    result_1 = std::rotl(result_1, mix2_64b);
                    result_2 = std::rotl(result_2, mix2_64b);

                    result_1 *= p1_64b;
                    result_2 *= p1_64b;

                    result_1 += p4_64b;
                    result_2 += p4_64b;

                    // Avalanche
                    result_1 ^= result_1 >> ava1_64b;
                    result_2 ^= result_2 >> ava1_64b;

                    result_1 *= p2_64b;
                    result_2 *= p2_64b;

                    result_1 ^= result_1 >> ava2_64b;
                    result_2 ^= result_2 >> ava2_64b;

                    result_1 *= p3_64b;
                    result_2 *= p3_64b;

                    result_1 ^= result_1 >> ava3_64b;
                    result_2 ^= result_2 >> ava3_64b;

                    output[0] = result_1;
                    output[1] = result_2;

                    output += 2;
                    coordinate_term += p2_64b + p2_64b;
                }

                for (; index_x < size_x_u; ++index_x) {
                    // Mix x
                    std::uint64_t result = coordinate_term;

                    result = std::rotl(result, mix1_64b);
                    result *= p1_64b;

                    result ^= initial_state;
                    result = std::rotl(result, mix2_64b);
                    result *= p1_64b;
                    result += p4_64b;

                    // Mix y
                    result ^= mixed_y;
                    result = std::rotl(result, mix2_64b);
                    result *= p1_64b;
                    result += p4_64b;

                    // Mix z
                    result ^= mixed_z;
                    result = std::rotl(result, mix2_64b);
                    result *= p1_64b;
                    result += p4_64b;

                    // Avalanche
                    result ^= result >> ava1_64b;
                    result *= p2_64b;
                    result ^= result >> ava2_64b;
                    result *= p3_64b;
                    result ^= result >> ava3_64b;

                    *output++ = result;
                    coordinate_term += p2_64b;
                }

                y_term += p2_64b;
            }

            z_term += p2_64b;
        }
    }




} // end namespace
