#pragma once

#include "common/rvg_u128_ops.hpp"
#include "rvg_simplehash128.hpp"

namespace rvg::simplehash128
{

    // Function to scramble new dimensions, and avoid translation vectors
    [[nodiscard]] inline u128 axis128(
        u128 coordinate,
        u128 coord_const) noexcept
    {
        u128 v = add128(coordinate, coord_const);

        v = xor128(v, shr128(v, axis_s1));
        v = add128(v, shl128(v, axis_l1));
        v = rotl128(v, axis_r1);
        v = xor128(v, shr128(v, axis_s2));

        return v;
    }

    void get_128b_values_1d_scalar(u128*, u128, std::int64_t, std::int64_t);
    void get_128b_values_1d_avx2(u128*, u128, std::int64_t, std::int64_t);
    void get_128b_values_1d_cuda(u128*, u128, std::int64_t, std::int64_t);

    void get_128b_values_2d_scalar(u128 *, u128, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
    void get_128b_values_2d_avx2(u128 *, u128, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
    void get_128b_values_2d_cuda(u128 *, u128, std::int64_t, std::int64_t, std::int64_t, std::int64_t);

    void get_128b_values_3d_scalar(u128 *, u128, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
    void get_128b_values_3d_avx2(u128 *, u128, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
    void get_128b_values_3d_cuda(u128 *, u128, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
}
