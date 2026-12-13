#include "rvg_config.hpp"
#include "rvg_simplehash128.hpp"
#include "rvg_simplehash128_internal.hpp"

#include <stdexcept>

namespace rvg::simplehash128
{
    u128 get_128b_value_1d(u128 seed, std::int64_t x) {
            const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};

            u128 x_term = mul128(x_u, cx);
            u128 result = add128(x_term, seed);

            result = xor128(result, shr128(result, s1));
            result = mul128_fast(result, c1);
    
            const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
            result = xor128(result, rotated);

            result = mul128_fast(result, c2);

            result = xor128(result, shr128(result, s2));

            return result;
    }

    u128 get_128b_value_2d(u128 seed, std::int64_t x, std::int64_t y) {
            const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};
            const u128 y_u = {y < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(y)};

            u128 x_term = mul128(x_u, cx);
            u128 y_term = axis128(y_u, cy);

            u128 result = add128(x_term, seed);
            result = add128(result, y_term);

            result = xor128(result, shr128(result, s1));
            result = mul128_fast(result, c1);

            const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
            result = xor128(result, rotated);
            //        result = rotl128(result, r2);     // May replace above two rows if I want to save a few low 0.1 ns / value.

            result = mul128_fast(result, c2);

            result = xor128(result, shr128(result, s2));

            return result;
    }

    u128 get_128b_value_3d(u128 seed, std::int64_t x, std::int64_t y, std::int64_t z) {
        const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};
        const u128 y_u = {y < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(y)};
        const u128 z_u = {z < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(z)};

        u128 x_term = mul128(x_u, cx);
        u128 y_term = axis128(y_u, cy);
        u128 z_term = axis128(z_u, cz);

        u128 result = add128(x_term, seed);
        result = add128(result, y_term);
        result = add128(result, z_term);

        result = xor128(result, shr128(result, s1));
        result = mul128_fast(result, c1);

        const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
        result = xor128(result, rotated);
        //        result = rotl128(result, r2);     // May replace above two rows if I want to save a few low 0.1 ns / value.

        result = mul128_fast(result, c2);

        result = xor128(result, shr128(result, s2));

        return result;
    }

    // Batch get functions!
    void get_128b_values_1d(u128* output, u128 seed, std::int64_t x, std::int64_t size_x) {
#if defined(RVG_SIMPLEHASH128_BACKEND_CUDA)
        get_128b_values_1d_cuda(output, seed, x, size_x);
#elif defined(RVG_SIMPLEHASH128_BACKEND_AVX2)
        get_128b_values_1d_avx2(output, seed, x, size_x);
#else
        get_128b_values_1d_scalar(output, seed, x, size_x);
#endif
    }

    void get_128b_values_2d(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
#if defined(RVG_SIMPLEHASH128_BACKEND_CUDA)
        get_128b_values_2d_cuda(output, seed, x, y, size_x, size_y);
#elif defined(RVG_SIMPLEHASH128_BACKEND_AVX2)
        get_128b_values_2d_avx2(output, seed, x, y, size_x, size_y);
#else
        get_128b_values_2d_scalar(output, seed, x, y, size_x, size_y);
#endif
    }

    void get_128b_values_3d(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
#if defined(RVG_SIMPLEHASH128_BACKEND_CUDA)
        get_128b_values_3d_cuda(output, seed, x, y, z, size_x, size_y, size_z);
#elif defined(RVG_SIMPLEHASH128_BACKEND_AVX2)
        get_128b_values_3d_avx2(output, seed, x, y, z, size_x, size_y, size_z);
#else
        get_128b_values_3d_scalar(output, seed, x, y, z, size_x, size_y, size_z);
#endif
    }

    // Safe versions of batch calls.
    void get_128b_values_1d_safe(u128* output, u128 seed, std::int64_t x, std::int64_t size_x) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}

        get_128b_values_1d(output, seed, x, size_x);
    }

    void get_128b_values_2d_safe(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}
        if(size_y <= 0) {throw std::invalid_argument("size_y must be greater than zero.");}

        get_128b_values_2d(output, seed, x, y, size_x, size_y);
    }

    void get_128b_values_3d_safe(u128* output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}
        if(size_y <= 0) {throw std::invalid_argument("size_y must be greater than zero.");}
        if(size_z <= 0) {throw std::invalid_argument("size_z must be greater than zero.");}

        get_128b_values_3d(output, seed, x, y, z, size_x, size_y, size_z);
    }
}




