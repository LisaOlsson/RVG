#pragma once

#include "rvg_mixdimhash.hpp"

namespace rvg::mixdimhash
{
    void get_32b_values_1d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x);
    void get_64b_values_1d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x);
    void get_32b_values_2d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y);
    void get_64b_values_2d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y);
    void get_32b_values_3d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z);
    void get_64b_values_3d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z);

    void get_32b_values_1d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x);
    void get_64b_values_1d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x);
    void get_32b_values_2d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y);
    void get_64b_values_2d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y);
    void get_32b_values_3d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z);
    void get_64b_values_3d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z);

    void get_32b_values_1d_cuda(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x);
    void get_64b_values_1d_cuda(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x);
    void get_32b_values_2d_cuda(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y);
    void get_64b_values_2d_cuda(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y);
    void get_32b_values_3d_cuda(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z);
    void get_64b_values_3d_cuda(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z);

}
