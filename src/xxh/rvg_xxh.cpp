#include "rvg_config.hpp"
#include "rvg_xxh.hpp"
#include "rvg_xxh_internal.hpp"

#include "num_utils.hpp"

#include <bit>
#include <stdexcept>

/*
XXH32 / XXH64

C++ implementation of the xxHash algorithms,
written for this project from the published algorithm specification.

Original algorithm: Yann Collet
Official project: https://github.com/Cyan4973/xxHash
Specification:    doc/xxhash_spec.md in the official repository

The implementation in this file is project-specific rather than
a vendored copy of the official reference implementation.

The official xxHash project is distributed under the BSD 2-Clause License.
This is an independent RVG implementation written from the published
algorithm specification.

Extended SmallCrush: 116/120 cases passed. The four suspects were isolated,
marginal p-values across different traversals and bit views; no repeatable
failure pattern has been established.

Batch implementations are split by backend. The public wrappers use scalar
unless RVG_XXH_BACKEND_AVX2 or RVG_XXH_BACKEND_CUDA is defined. The CUDA
backend file are currently empty stand-ins. SCons exposes the selection as
xxh_backend=scalar|avx2|cuda and builds every backend symbol for direct
benchmarking through rvg_xxh_internal.hpp.
*/

namespace rvg::xxh
{
    std::uint32_t get_32b_value_1d(std::int32_t seed, std::int32_t x) {
        std::uint32_t result = seed + p5_32b + 4;

        // Mix x
        result += x * p3_32b;
        result = std::rotl(result, mix1_32b);
        result *= p4_32b;

        // Avalanche
        result ^= result >> ava1_32b;
        result *= p2_32b;
        result ^= result >> ava2_32b;
        result *= p3_32b;
        result ^= result >> ava3_32b;

        return result;
    }

    std::uint64_t get_64b_value_1d(std::int64_t seed, std::int64_t x) {
        std::uint64_t result = seed + p5_64b + 8;
        std::uint64_t k;

        // Mix x
        k = x * p2_64b;
        k = std::rotl(k, mix1_64b);
        k *= p1_64b;

        result ^= k;
        result = std::rotl(result, mix2_64b);
        result *= p1_64b;
        result += p4_64b;

        // Avalanche
        result ^= result >> ava1_64b;
        result *= p2_64b;
        result ^= result >> ava2_64b;
        result *= p3_64b;
        result ^= result >> ava3_64b;

        return result;
    }

    std::uint32_t get_32b_value_2d(std::int32_t seed, std::int32_t x, std::int32_t y) {
        std::uint32_t result = seed + p5_32b + 8;

        // Mix x
        result += x * p3_32b;
        result = std::rotl(result, mix1_32b);
        result *= p4_32b;

        // Mix y
        result += y * p3_32b;
        result = std::rotl(result, mix1_32b);
        result *= p4_32b;

        // Avalanche
        result ^= result >> ava1_32b;
        result *= p2_32b;
        result ^= result >> ava2_32b;
        result *= p3_32b;
        result ^= result >> ava3_32b;

        return result;
    }

    std::uint64_t get_64b_value_2d(std::int64_t seed, std::int64_t x, std::int64_t y) {
        std::uint64_t result = seed + p5_64b + 16;
        std::uint64_t k;

        // Mix x
        k = x * p2_64b;
        k = std::rotl(k, mix1_64b);
        k *= p1_64b;

        result ^= k;
        result = std::rotl(result, mix2_64b);
        result *= p1_64b;
        result += p4_64b;

        // Mix y
        k = y * p2_64b;
        k = std::rotl(k, mix1_64b);
        k *= p1_64b;

        result ^= k;
        result = std::rotl(result, mix2_64b);
        result *= p1_64b;
        result += p4_64b;

        // Avalanche
        result ^= result >> ava1_64b;
        result *= p2_64b;
        result ^= result >> ava2_64b;
        result *= p3_64b;
        result ^= result >> ava3_64b;

        return result;
    }

    std::uint32_t get_32b_value_3d(std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z) {
        std::uint32_t result = seed + p5_32b + 12;

        // Mix x
        result += x * p3_32b;
        result = std::rotl(result, mix1_32b);
        result *= p4_32b;

        // Mix y
        result += y * p3_32b;
        result = std::rotl(result, mix1_32b);
        result *= p4_32b;

        // Mix z
        result += z * p3_32b;
        result = std::rotl(result, mix1_32b);
        result *= p4_32b;

        // Avalanche
        result ^= result >> ava1_32b;
        result *= p2_32b;
        result ^= result >> ava2_32b;
        result *= p3_32b;
        result ^= result >> ava3_32b;

        return result;
    }

    std::uint64_t get_64b_value_3d(std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z) {
        std::uint64_t result = seed + p5_64b + 24;
        std::uint64_t k;

        // Mix x
        k = x * p2_64b;
        k = std::rotl(k, mix1_64b);
        k *= p1_64b;

        result ^= k;
        result = std::rotl(result, mix2_64b);
        result *= p1_64b;
        result += p4_64b;

        // Mix y
        k = y * p2_64b;
        k = std::rotl(k, mix1_64b);
        k *= p1_64b;

        result ^= k;
        result = std::rotl(result, mix2_64b);
        result *= p1_64b;
        result += p4_64b;

        // Mix z
        k = z * p2_64b;
        k = std::rotl(k, mix1_64b);
        k *= p1_64b;

        result ^= k;
        result = std::rotl(result, mix2_64b);
        result *= p1_64b;
        result += p4_64b;

        // Avalanche
        result ^= result >> ava1_64b;
        result *= p2_64b;
        result ^= result >> ava2_64b;
        result *= p3_64b;
        result ^= result >> ava3_64b;

        return result;
    }


    // Batch functions!
    void get_32b_values_1d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
#if defined(RVG_XXH_BACKEND_CUDA)
        get_32b_values_1d_cuda(output, seed, x, size_x);
#elif defined(RVG_XXH_BACKEND_AVX2)
        get_32b_values_1d_avx2(output, seed, x, size_x);
#else
        get_32b_values_1d_scalar(output, seed, x, size_x);
#endif
    }

    void get_64b_values_1d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
#if defined(RVG_XXH_BACKEND_CUDA)
        get_64b_values_1d_cuda(output, seed, x, size_x);
#elif defined(RVG_XXH_BACKEND_AVX2)
        get_64b_values_1d_avx2(output, seed, x, size_x);
#else
        get_64b_values_1d_scalar(output, seed, x, size_x);
#endif
    }

    void get_32b_values_2d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y) {
#if defined(RVG_XXH_BACKEND_CUDA)
        get_32b_values_2d_cuda(output, seed, x, y, size_x, size_y);
#elif defined(RVG_XXH_BACKEND_AVX2)
        get_32b_values_2d_avx2(output, seed, x, y, size_x, size_y);
#else
        get_32b_values_2d_scalar(output, seed, x, y, size_x, size_y);
#endif
    }

    void get_64b_values_2d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
#if defined(RVG_XXH_BACKEND_CUDA)
        get_64b_values_2d_cuda(output, seed, x, y, size_x, size_y);
#elif defined(RVG_XXH_BACKEND_AVX2)
        get_64b_values_2d_avx2(output, seed, x, y, size_x, size_y);
#else
        get_64b_values_2d_scalar(output, seed, x, y, size_x, size_y);
#endif
    }

    void get_32b_values_3d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z) {
#if defined(RVG_XXH_BACKEND_CUDA)
        get_32b_values_3d_cuda(output, seed, x, y, z, size_x, size_y, size_z);
#elif defined(RVG_XXH_BACKEND_AVX2)
        get_32b_values_3d_avx2(output, seed, x, y, z, size_x, size_y, size_z);
#else
        get_32b_values_3d_scalar(output, seed, x, y, z, size_x, size_y, size_z);
#endif
    }

    void get_64b_values_3d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
#if defined(RVG_XXH_BACKEND_CUDA)
        get_64b_values_3d_cuda(output, seed, x, y, z, size_x, size_y, size_z);
#elif defined(RVG_XXH_BACKEND_AVX2)
        get_64b_values_3d_avx2(output, seed, x, y, z, size_x, size_y, size_z);
#else
        get_64b_values_3d_scalar(output, seed, x, y, z, size_x, size_y, size_z);
#endif
    }

        // Safe versions of batch calls.

    void get_32b_values_1d_safe(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}

        get_32b_values_1d(output, seed, x, size_x);
    }


    void get_64b_values_1d_safe(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}

        get_64b_values_1d(output, seed, x, size_x);
    }

    void get_32b_values_2d_safe(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}
        if(size_y <= 0) {throw std::invalid_argument("size_y must be greater than zero.");}

        get_32b_values_2d(output, seed, x, y, size_x, size_y);
    }


    void get_64b_values_2d_safe(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}
        if(size_y <= 0) {throw std::invalid_argument("size_y must be greater than zero.");}

        get_64b_values_2d(output, seed, x, y, size_x, size_y);
    }

    void get_32b_values_3d_safe(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}
        if(size_y <= 0) {throw std::invalid_argument("size_y must be greater than zero.");}
        if(size_z <= 0) {throw std::invalid_argument("size_z must be greater than zero.");}

        get_32b_values_3d(output, seed, x, y, z, size_x, size_y, size_z);
    }


    void get_64b_values_3d_safe(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
        if(output == nullptr) {throw std::invalid_argument("Output pointer cannot be null.");}

        if(size_x <= 0) {throw std::invalid_argument("size_x must be greater than zero.");}
        if(size_y <= 0) {throw std::invalid_argument("size_y must be greater than zero.");}
        if(size_z <= 0) {throw std::invalid_argument("size_z must be greater than zero.");}

        get_64b_values_3d(output, seed, x, y, z, size_x, size_y, size_z);
    }




} // end namespace
