#include "rvg_config.hpp"
#include "rvg_mixdimhash_internal.hpp"

#include <stdexcept>

namespace rvg::mixdimhash
{
    std::uint32_t get_32b_value_1d(std::int32_t seed, std::int32_t x) {
        std::uint32_t result = (
            static_cast<std::uint32_t>(x) * static_cast<std::uint32_t>(cx_32b)) 
            ^ static_cast<std::uint32_t>(seed);

        result = (result ^ (result >> s1_32b)) * c1_32b;
        result = (result ^ (result >> s2_32b)) * c2_32b;
        result = result ^ (result >> s3_32b);

        return result;
    }

    std::uint64_t get_64b_value_1d(std::int64_t seed, std::int64_t x) {
        std::uint64_t result = (
            static_cast<std::uint64_t>(x) * static_cast<std::uint64_t>(cx_64b)) 
            ^ static_cast<std::uint64_t>(seed);

        result = (result ^ (result >> s1_64b)) * c1_64b;
        result = (result ^ (result >> s2_64b)) * c2_64b;
        result = result ^ (result >> s3_64b);

        return result;
    }


    std::uint32_t get_32b_value_2d(std::int32_t seed, std::int32_t x, std::int32_t y) {
        std::uint32_t result = (
            static_cast<std::uint32_t>(x) * (static_cast<std::uint32_t>(cx_32b) + static_cast<std::uint32_t>(y)) +
            static_cast<std::uint32_t>(y) * static_cast<std::uint32_t>(cy_32b))
            ^ static_cast<std::uint32_t>(seed);

        result = (result ^ (result >> s1_32b)) * c1_32b;
        result = (result ^ (result >> s2_32b)) * c2_32b;
        result = result ^ (result >> s3_32b);

        return result;
    }

    std::uint64_t get_64b_value_2d(std::int64_t seed, std::int64_t x, std::int64_t y) {
        std::uint64_t result = (
            static_cast<std::uint64_t>(x) * (static_cast<std::uint64_t>(cx_64b) + static_cast<std::uint64_t>(y)) +
            static_cast<std::uint64_t>(y) * static_cast<std::uint64_t>(cy_64b)) 
            ^ static_cast<std::uint64_t>(seed);

        result = (result ^ (result >> s1_64b)) * c1_64b;
        result = (result ^ (result >> s2_64b)) * c2_64b;
        result = result ^ (result >> s3_64b);

        return result;
    }

    std::uint32_t get_32b_value_3d(std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z) {
        std::uint32_t result = (
            static_cast<std::uint32_t>(x) * (static_cast<std::uint32_t>(cx_32b) + static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(z)) +
            static_cast<std::uint32_t>(y) * (static_cast<std::uint32_t>(cy_32b) + static_cast<std::uint32_t>(z)) +
            static_cast<std::uint32_t>(z) * static_cast<std::uint32_t>(cz_32b))
            ^ static_cast<std::uint32_t>(seed);

        result = (result ^ (result >> s1_32b)) * c1_32b;
        result = (result ^ (result >> s2_32b)) * c2_32b;
        result = result ^ (result >> s3_32b);

        return result;
    }

    std::uint64_t get_64b_value_3d(std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z) {
        std::uint64_t result = (
            static_cast<std::uint64_t>(x) * (static_cast<std::uint64_t>(cx_64b) + static_cast<std::uint64_t>(y) + static_cast<std::uint64_t>(z)) +
            static_cast<std::uint64_t>(y) * (static_cast<std::uint64_t>(cy_64b) + static_cast<std::uint64_t>(z)) +
            static_cast<std::uint64_t>(z) * static_cast<std::uint64_t>(cz_64b)) 
            ^ static_cast<std::uint64_t>(seed);

        result = (result ^ (result >> s1_64b)) * c1_64b;
        result = (result ^ (result >> s2_64b)) * c2_64b;
        result = result ^ (result >> s3_64b);

        return result;
    }


    // Batch get functions!
    void get_32b_values_1d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
#if defined(RVG_MIXDIMHASH_BACKEND_CUDA)
        get_32b_values_1d_cuda(output, seed, x, size_x);
#elif defined(RVG_MIXDIMHASH_BACKEND_AVX2)
        get_32b_values_1d_avx2(output, seed, x, size_x);
#else
        get_32b_values_1d_scalar(output, seed, x, size_x);
#endif
    }

    void get_64b_values_1d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
#if defined(RVG_MIXDIMHASH_BACKEND_CUDA)
        get_64b_values_1d_cuda(output, seed, x, size_x);
#elif defined(RVG_MIXDIMHASH_BACKEND_AVX2)
        get_64b_values_1d_avx2(output, seed, x, size_x);
#else
        get_64b_values_1d_scalar(output, seed, x, size_x);
#endif
    }

    void get_32b_values_2d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y) {
#if defined(RVG_MIXDIMHASH_BACKEND_CUDA)
        get_32b_values_2d_cuda(output, seed, x, y, size_x, size_y);
#elif defined(RVG_MIXDIMHASH_BACKEND_AVX2)
        get_32b_values_2d_avx2(output, seed, x, y, size_x, size_y);
#else
        get_32b_values_2d_scalar(output, seed, x, y, size_x, size_y);
#endif
    }

    void get_64b_values_2d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
#if defined(RVG_MIXDIMHASH_BACKEND_CUDA)
        get_64b_values_2d_cuda(output, seed, x, y, size_x, size_y);
#elif defined(RVG_MIXDIMHASH_BACKEND_AVX2)
        get_64b_values_2d_avx2(output, seed, x, y, size_x, size_y);
#else
        get_64b_values_2d_scalar(output, seed, x, y, size_x, size_y);
#endif
    }

    void get_32b_values_3d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z) {
#if defined(RVG_MIXDIMHASH_BACKEND_CUDA)
        get_32b_values_3d_cuda(output, seed, x, y, z, size_x, size_y, size_z);
#elif defined(RVG_MIXDIMHASH_BACKEND_AVX2)
        get_32b_values_3d_avx2(output, seed, x, y, z, size_x, size_y, size_z);
#else
        get_32b_values_3d_scalar(output, seed, x, y, z, size_x, size_y, size_z);
#endif
    }

    void get_64b_values_3d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
#if defined(RVG_MIXDIMHASH_BACKEND_CUDA)
        get_64b_values_3d_cuda(output, seed, x, y, z, size_x, size_y, size_z);
#elif defined(RVG_MIXDIMHASH_BACKEND_AVX2)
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
