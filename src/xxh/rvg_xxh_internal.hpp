#pragma once

#include "rvg_xxh.hpp"

namespace rvg::xxh
{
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

    void get_32b_values_1d_cuda(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_1d_cuda(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t);
    void get_32b_values_2d_cuda(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_2d_cuda(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
    void get_32b_values_3d_cuda(std::uint32_t*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    void get_64b_values_3d_cuda(std::uint64_t*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t);
}
