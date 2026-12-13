#include "rvg_config.hpp"
#include "rvg_simplehash.hpp"
#include "rvg_simplehash_internal.hpp"

#include <bit>
#include <stdexcept>
#include <span>
#include <array>

/*
Very fast coordinate hash intended for procedural/noise applications. 
Not intended as a high-quality general-purpose sequential RNG.

/////
Using (u)int64_t as the index type in the batch get-functions has been empirically shown to be ~0.04 ns/value faster
than using (u)int32_t on a Ryzen 7 5800X + MSVC /O2.
*/

namespace rvg::simplehash
{

    std::uint32_t get_32b_value_1d(std::int32_t seed, std::int32_t x) {
        std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
//        std::uint32_t mixed_seed = crossfold32(static_cast<std::uint32_t>(seed));
        std::uint32_t x_term = static_cast<std::uint32_t>(x) * static_cast<std::uint32_t>(cx_32b);

        std::uint32_t result = x_term;
        result ^= mixed_seed;

        result = finalize32(result, x_term);

        return result;
    }

    std::uint64_t get_64b_value_1d(std::int64_t seed, std::int64_t x) {
        std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        std::uint64_t x_term = static_cast<std::uint64_t>(x) * static_cast<std::uint64_t>(cx_64b);

        std::uint64_t result = x_term;
        result ^= mixed_seed;

        result = finalize64(result, x_term);

        return result;
    }

    std::uint32_t get_32b_value_2d(std::int32_t seed, std::int32_t x, std::int32_t y) {
        std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        std::uint32_t x_term = static_cast<std::uint32_t>(x) * static_cast<std::uint32_t>(cx_32b);
        std::uint32_t y_term = axis32(static_cast<std::uint32_t>(y), cy_32b);

        std::uint32_t result = x_term;
        result ^= mixed_seed;
        result ^= y_term;

        result = finalize32(result, x_term);

        return result;
    }

    std::uint64_t get_64b_value_2d(std::int64_t seed, std::int64_t x, std::int64_t y) {
        std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        std::uint64_t x_term = static_cast<std::uint64_t>(x) * static_cast<std::uint64_t>(cx_64b);
        std::uint64_t y_term = axis64(static_cast<std::uint64_t>(y), cy_64b);

        std::uint64_t result = x_term;
        result ^= mixed_seed;
        result ^= y_term;

        result = finalize64(result, x_term);

        return result;
    }

    std::uint32_t get_32b_value_3d(std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z) {
        std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        std::uint32_t x_term = static_cast<std::uint32_t>(x) * static_cast<std::uint32_t>(cx_32b);
        std::uint32_t y_term = axis32(static_cast<std::uint32_t>(y), cy_32b);
        std::uint32_t z_term = axis32(static_cast<std::uint32_t>(z), cz_32b);

        std::uint32_t result = x_term;
        result ^= mixed_seed;
        result ^= y_term;
        result += z_term;
        
        result = finalize32(result, x_term);

        return result;
    }

    std::uint64_t get_64b_value_3d(std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z) {
        std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        std::uint64_t x_term = static_cast<std::uint64_t>(x) * static_cast<std::uint64_t>(cx_64b);
        std::uint64_t y_term = axis64(static_cast<std::uint64_t>(y), cy_64b);
        std::uint64_t z_term = axis64(static_cast<std::uint64_t>(z), cz_64b);

        std::uint64_t result = x_term;
        result ^= mixed_seed;
        result ^= y_term;
        result += z_term;

        result = finalize64(result, x_term);

        return result;
    }

    std::uint32_t get_32b_value_xd(std::int32_t seed, std::uint32_t dims, const std::array<std::int32_t, 16>& coords) {
        if(dims < 2 || dims > 16)
            throw std::runtime_error("Unsupported number of coordinates");

        std::uint32_t mixed_seed = seed_mix32(seed);
        std::uint32_t x_term = static_cast<std::uint32_t>(coords[0]) * cxd_32b[0];
        std::uint32_t result = x_term ^ mixed_seed;

        for(std::size_t i = 1; i < dims; ++i) {
            std::uint32_t term = axis32(static_cast<std::uint32_t>(coords[i]), cxd_32b[i]);
            if(i & 1)
                result ^= term;
            else
                result += term;
        }

        result = finalize32(result, x_term);

        return result;
    }

    std::uint64_t get_64b_value_xd(std::int64_t seed, std::uint64_t dims, const std::array<std::int64_t, 16>& coords) {
        if(dims < 2 || dims > 16)
            throw std::runtime_error("Unsupported number of coordinates");

        std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        std::uint64_t x_term = static_cast<std::uint64_t>(coords[0]) * cxd_64b[0];
        std::uint64_t result = x_term ^ mixed_seed;

        for(std::size_t i = 1; i < dims; ++i) {
            std::uint64_t term = axis64(static_cast<std::uint64_t>(coords[i]), cxd_64b[i]);
            if(i & 1)
                result ^= term;
            else
                result += term;
        }

        result = finalize64(result, x_term);

        return result;
    }


    // Internal XD value functions (used by stateful interface), has uint32_t and uint64_t coordinate parameters
    std::uint32_t get_32b_value_xd_internal(std::int32_t seed, std::uint32_t dims, const std::array<std::uint32_t, 16>& coords) {
        if(dims < 2 || dims > 16)
            throw std::runtime_error("Unsupported number of coordinates");

        std::uint32_t mixed_seed = seed_mix32(seed);
        std::uint32_t x_term = coords[0] * cxd_32b[0];
        std::uint32_t result = x_term ^ mixed_seed;

        for(std::size_t i = 1; i < dims; ++i) {
            std::uint32_t term = axis32(coords[i], cxd_32b[i]);
            if(i & 1)
                result ^= term;
            else
                result += term;
        }

        result = finalize32(result, x_term);

        return result;
    }

    std::uint64_t get_64b_value_xd_internal(std::int64_t seed, std::uint64_t dims, const std::array<std::uint64_t, 16>& coords) {
        if(dims < 2 || dims > 16)
            throw std::runtime_error("Unsupported number of coordinates");

        std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        std::uint64_t x_term = coords[0] * cxd_64b[0];
        std::uint64_t result = x_term ^ mixed_seed;

        for(std::size_t i = 1; i < dims; ++i) {
            std::uint64_t term = axis64(coords[i], cxd_64b[i]);
            if(i & 1)
                result ^= term;
            else
                result += term;
        }

        result = finalize64(result, x_term);

        return result;
    }

    void get_32b_values_xd_internal(std::uint32_t* output, std::int32_t seed, std::uint32_t dims, const std::array<std::uint32_t, 16>& coords, std::uint32_t adv_dim, std::uint32_t count) {
        if(dims < 2 || dims > 16)
            throw std::runtime_error("Unsupported number of coordinates");

        std::array<std::uint32_t, 16> dim_terms{};

        // Capture all dimension terms for later combination
        std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        std::uint32_t x_term = coords[0] * cxd_32b[0];
        dim_terms[0] = x_term ^ mixed_seed;
        
        for(std::size_t i = 1; i < dims; ++i) {
            dim_terms[i] = axis32(coords[i], cxd_32b[i]);
        }

        // Iterate over the count, updating the advanced coordinate each time
        std::uint32_t adv_coord = coords[adv_dim];
        for(std::uint32_t i = 0; i < count; ++i) {
            std::uint32_t result = dim_terms[0];
            for(std::size_t j = 1; j < dims; ++j) {
                if(j & 1)
                    result ^= dim_terms[j];
                else
                    result += dim_terms[j];
            }

            result = finalize32(result, x_term);

            output[i] = result;
           
            // Advance the coordinate for the next iteration
            adv_coord++;
            if(adv_dim == 0) {
                dim_terms[adv_dim] = adv_coord * cxd_32b[0] ^ mixed_seed;
                x_term += cxd_32b[0];
            } else {
                dim_terms[adv_dim] = axis32(adv_coord, cxd_32b[adv_dim]);
            }
        }
    }

    void get_64b_values_xd_internal(std::uint64_t* output, std::int64_t seed, std::uint64_t dims, const std::array<std::uint64_t, 16>& coords, std::uint64_t adv_dim, std::uint64_t count) {
        if(dims < 2 || dims > 16)
            throw std::runtime_error("Unsupported number of coordinates");

        std::array<std::uint64_t, 16> dim_terms{};

        // Capture all dimension terms for later combination
        std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        std::uint64_t x_term = coords[0] * cxd_64b[0];
        dim_terms[0] = x_term ^ mixed_seed;

        for(std::size_t i = 1; i < dims; ++i) {
            dim_terms[i] = axis64(coords[i], cxd_64b[i]);
        }

        // Iterate over the count, updating the advanced coordinate each time
        std::uint64_t adv_coord = coords[adv_dim];
        for(std::uint64_t i = 0; i < count; ++i) {
            std::uint64_t result = dim_terms[0];
            for(std::size_t j = 1; j < dims; ++j) {
                if(j & 1)
                    result ^= dim_terms[j];
                else
                    result += dim_terms[j];
            }

            result = finalize64(result, x_term);

            output[i] = result;

            // Advance the coordinate for the next iteration
            adv_coord++;
            if(adv_dim == 0) {
                dim_terms[adv_dim] = adv_coord * cxd_64b[0] ^ mixed_seed;
                x_term += cxd_64b[0];
            } else {
                dim_terms[adv_dim] = axis64(adv_coord, cxd_64b[adv_dim]);
            }
        }

    }

    // Batch get functions!
    void get_32b_values_1d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
#if defined(RVG_SIMPLEHASH_BACKEND_CUDA)
        get_32b_values_1d_cuda_host(output, seed, x, size_x);
#elif defined(RVG_SIMPLEHASH_BACKEND_AVX2)
        get_32b_values_1d_avx2(output, seed, x, size_x);
#else
        get_32b_values_1d_scalar(output, seed, x, size_x);
#endif
    }


    void get_64b_values_1d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
#if defined(RVG_SIMPLEHASH_BACKEND_CUDA)
        get_64b_values_1d_cuda_host(output, seed, x, size_x);
#elif defined(RVG_SIMPLEHASH_BACKEND_AVX2)
        get_64b_values_1d_avx2(output, seed, x, size_x);
#else
        get_64b_values_1d_scalar(output, seed, x, size_x);
#endif
    }

    void get_32b_values_2d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y) {
#if defined(RVG_SIMPLEHASH_BACKEND_CUDA)
        get_32b_values_2d_cuda_host(output, seed, x, y, size_x, size_y);
#elif defined(RVG_SIMPLEHASH_BACKEND_AVX2)
        get_32b_values_2d_avx2(output, seed, x, y, size_x, size_y);
#else
        get_32b_values_2d_scalar(output, seed, x, y, size_x, size_y);
#endif
    }

    void get_64b_values_2d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
#if defined(RVG_SIMPLEHASH_BACKEND_CUDA)
        get_64b_values_2d_cuda_host(output, seed, x, y, size_x, size_y);
#elif defined(RVG_SIMPLEHASH_BACKEND_AVX2)
        get_64b_values_2d_avx2(output, seed, x, y, size_x, size_y);
#else
        get_64b_values_2d_scalar(output, seed, x, y, size_x, size_y);
#endif
    }

    void get_32b_values_3d(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z) {
#if defined(RVG_SIMPLEHASH_BACKEND_CUDA)
        get_32b_values_3d_cuda_host(output, seed, x, y, z, size_x, size_y, size_z);
#elif defined(RVG_SIMPLEHASH_BACKEND_AVX2)
        get_32b_values_3d_avx2(output, seed, x, y, z, size_x, size_y, size_z);
#else
        get_32b_values_3d_scalar(output, seed, x, y, z, size_x, size_y, size_z);
#endif
    }

    void get_64b_values_3d(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
#if defined(RVG_SIMPLEHASH_BACKEND_CUDA)
        get_64b_values_3d_cuda_host(output, seed, x, y, z, size_x, size_y, size_z);
#elif defined(RVG_SIMPLEHASH_BACKEND_AVX2)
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
