#include "rvg_simplehash128_internal.hpp"

/*
Using a fast stand-in for true 128-bit multiplication is a deliberate design
choice. It trades exact 128-bit multiplication for speed. The resulting
algorithm has nevertheless performed well in PractRand and TestU01.
*/
namespace rvg::simplehash128
{
    // Scalar implementation of the batch get function.
    void get_128b_values_1d_scalar(u128* output, u128 seed, std::int64_t x, std::int64_t size_x) {
        if (size_x <= 0) {return;}

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};

        u128 x_term = mul128(x_u, cx);
        u128 coordinate_term = add128(x_term, seed);

        std::uint64_t index_x = 0;
        for(; index_x < size_x_u; ++index_x) {
            u128 result = coordinate_term;
            coordinate_term = add128(coordinate_term, cx);

            result = xor128(result, shr128(result, s1));
            result = mul128_fast(result, c1);

            const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
            result = xor128(result, rotated);

            result = mul128_fast(result, c2);

            result = xor128(result, shr128(result, s2));

            *output++ = result;
        }
    }

    void get_128b_values_2d_scalar(u128 *output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
        if (size_x <= 0) {return; }
        if (size_y <= 0) {return; }

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};
        u128 y_u = {y < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(y)};

        u128 x_term = mul128(x_u, cx);
        u128 base_term = add128(x_term, seed);

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            u128 y_term = axis128(y_u, cy);
            u128 coordinate_term = add128(base_term, y_term);

            std::uint64_t index_x = 0;
            for (; index_x < size_x_u; ++index_x)
            {
                u128 result = coordinate_term;
                coordinate_term = add128(coordinate_term, cx);

                result = xor128(result, shr128(result, s1));
                result = mul128_fast(result, c1);

                const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
                result = xor128(result, rotated);

                result = mul128_fast(result, c2);

                result = xor128(result, shr128(result, s2));

                *output++ = result;
            }
            y_u = add128(y_u, u128{0, 1});
        }
    }

    void get_128b_values_3d_scalar(u128 *output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z){
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);
        const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};
        u128 y_u = {y < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(y)};
        u128 z_u = {z < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(z)};

        u128 x_term = mul128(x_u, cx);
        u128 base_term = add128(x_term, seed);

        u128 y_start_u = y_u;

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z)
        {
            const u128 z_term = axis128(z_u, cz);
            const u128 base_term_z = add128(base_term, z_term);

            u128 y_u = y_start_u;

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y)
            {
                const u128 y_term = axis128(y_u, cy);
                u128 coordinate_term = add128(base_term_z, y_term);

                std::uint64_t index_x = 0;
                for (; index_x < size_x_u; ++index_x)
                {
                    u128 result = coordinate_term;
                    coordinate_term = add128(coordinate_term, cx);

                    result = xor128(result, shr128(result, s1));
                    result = mul128_fast(result, c1);

                    const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
                    result = xor128(result, rotated);

                    result = mul128_fast(result, c2);

                    result = xor128(result, shr128(result, s2));

                    *output++ = result;
                }
                y_u = add128(y_u, u128{0, 1});
            }
            z_u = add128(z_u, u128{0, 1});
        }
    }
}