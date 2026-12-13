#include "rvg_simplehash_internal.hpp"

#include "common/rvg_avx2_math.hpp"

#include <immintrin.h>

namespace rvg::simplehash
{
    using rvg::avx2::mullo_epi64;

    // Batch get functions!
    void get_32b_values_1d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
        if (size_x <= 0) {return;}

        std::uint32_t coordinate_term = static_cast<std::uint32_t>(x) * cx_32b;
        const std::uint32_t seed_u = static_cast<std::uint32_t>(seed);
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        const std::uint32_t mixed_seed = seed_mix32(seed_u);
        const __m256i mixed_seed_v = _mm256_set1_epi32(static_cast<std::int32_t>(mixed_seed));

        const __m256i x_step = _mm256_set1_epi32(static_cast<std::int32_t>(cx_32b * 16));
        const __m256i c1_v = _mm256_set1_epi32(static_cast<std::int32_t>(c1_32b));
        const __m256i c2_v = _mm256_set1_epi32(static_cast<std::int32_t>(c2_32b));
        const __m256i c3_v = _mm256_set1_epi32(static_cast<std::int32_t>(c3_32b));
        const __m256i x_offsets_a = _mm256_set_epi32(
            static_cast<std::int32_t>(cx_32b * 7),
            static_cast<std::int32_t>(cx_32b * 6),
            static_cast<std::int32_t>(cx_32b * 5),
            static_cast<std::int32_t>(cx_32b * 4),
            static_cast<std::int32_t>(cx_32b * 3),
            static_cast<std::int32_t>(cx_32b * 2),
            static_cast<std::int32_t>(cx_32b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi32(
            static_cast<std::int32_t>(cx_32b * 15),
            static_cast<std::int32_t>(cx_32b * 14),
            static_cast<std::int32_t>(cx_32b * 13),
            static_cast<std::int32_t>(cx_32b * 12),
            static_cast<std::int32_t>(cx_32b * 11),
            static_cast<std::int32_t>(cx_32b * 10),
            static_cast<std::int32_t>(cx_32b * 9),
            static_cast<std::int32_t>(cx_32b * 8)
        );

        __m256i coordinates_a = _mm256_add_epi32(_mm256_set1_epi32(static_cast<std::int32_t>(coordinate_term)), x_offsets_a);
        __m256i coordinates_b = _mm256_add_epi32(_mm256_set1_epi32(static_cast<std::int32_t>(coordinate_term)), x_offsets_b);        

        std::uint64_t index_x = 0;
        for(; index_x + 16 <= size_x_u; index_x += 16) {
            __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
            __m256i result_b = _mm256_xor_si256(coordinates_b, mixed_seed_v);

            // Finalizer first part
            result_a = _mm256_or_si256(_mm256_slli_epi32(result_a, s1_32b), _mm256_srli_epi32(result_a, 32 - s1_32b));
            result_b = _mm256_or_si256(_mm256_slli_epi32(result_b, s1_32b), _mm256_srli_epi32(result_b, 32 - s1_32b));

            result_a = _mm256_mullo_epi32(result_a, c1_v);
            result_b = _mm256_mullo_epi32(result_b, c1_v);

            result_a = _mm256_xor_si256(result_a, _mm256_slli_epi32(result_a, s2_32b));
            result_b = _mm256_xor_si256(result_b, _mm256_slli_epi32(result_b, s2_32b));

            // X re-injection
            result_a = _mm256_add_epi32(result_a, _mm256_add_epi32(coordinates_a, _mm256_srli_epi32(coordinates_a, inj_32b)));
            result_b = _mm256_add_epi32(result_b, _mm256_add_epi32(coordinates_b, _mm256_srli_epi32(coordinates_b, inj_32b)));


            // Finalizer second part
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s3_32b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s3_32b));

            result_a = _mm256_add_epi32(result_a, c2_v);
            result_b = _mm256_add_epi32(result_b, c2_v);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s4_32b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s4_32b));

            result_a = _mm256_mullo_epi32(result_a, c3_v);
            result_b = _mm256_mullo_epi32(result_b, c3_v);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s5_32b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s5_32b));


            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 8), result_b);                    

            output += 16;

            coordinates_a = _mm256_add_epi32(coordinates_a, x_step);                
            coordinates_b = _mm256_add_epi32(coordinates_b, x_step);                
        }

        if(index_x + 8 <= size_x_u) {
            __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);

            // Finalizer first part
            result_a = _mm256_or_si256(_mm256_slli_epi32(result_a, s1_32b), _mm256_srli_epi32(result_a, 32 - s1_32b));
            result_a = _mm256_mullo_epi32(result_a, c1_v);
            result_a = _mm256_xor_si256(result_a, _mm256_slli_epi32(result_a, s2_32b));

            // X re-injection
            result_a = _mm256_add_epi32(result_a, _mm256_add_epi32(coordinates_a, _mm256_srli_epi32(coordinates_a, inj_32b)));

            // Finalizer second part
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s3_32b));
            result_a = _mm256_add_epi32(result_a, c2_v);
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s4_32b));
            result_a = _mm256_mullo_epi32(result_a, c3_v);
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s5_32b));

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);

            output += 8;

            coordinates_a = _mm256_add_epi32(coordinates_a, x_step);                
            index_x += 8;
        }

        coordinate_term += index_x * cx_32b; 

        for(; index_x < size_x_u; ++index_x) {
            std::uint32_t result = coordinate_term ^ mixed_seed;

            result = finalize32(result, coordinate_term);

            *output++ = result;
            coordinate_term += cx_32b;
        }
    };

    void get_64b_values_1d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
        if (size_x <= 0) {return;}

        std::uint64_t coordinate_term = static_cast<std::uint64_t>(x) * cx_64b;
        const std::uint64_t seed_u = static_cast<std::uint64_t>(seed);
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        const std::uint64_t mixed_seed = seed_mix64(seed_u);
        const __m256i mixed_seed_v = _mm256_set1_epi64x(static_cast<std::int64_t>(mixed_seed));

        const __m256i x_step = _mm256_set1_epi64x(static_cast<std::int64_t>(cx_64b * 8));
        const __m256i c1_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c1_64b));
        const __m256i c2_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c2_64b));
        const __m256i c3_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c3_64b));
        const __m256i x_offsets_a = _mm256_set_epi64x(
            static_cast<std::int64_t>(cx_64b * 3),
            static_cast<std::int64_t>(cx_64b * 2),
            static_cast<std::int64_t>(cx_64b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi64x(
            static_cast<std::int64_t>(cx_64b * 7),
            static_cast<std::int64_t>(cx_64b * 6),
            static_cast<std::int64_t>(cx_64b * 5),
            static_cast<std::int64_t>(cx_64b * 4)
        );

        __m256i coordinates_a = _mm256_add_epi64(_mm256_set1_epi64x(static_cast<std::int64_t>(coordinate_term)), x_offsets_a);
        __m256i coordinates_b = _mm256_add_epi64(_mm256_set1_epi64x(static_cast<std::int64_t>(coordinate_term)), x_offsets_b);

        std::uint64_t index_x = 0;
        for(; index_x + 8 <= size_x_u; index_x += 8) {
            __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
            __m256i result_b = _mm256_xor_si256(coordinates_b, mixed_seed_v);

            // Finalizer first part
            result_a = _mm256_or_si256(_mm256_slli_epi64(result_a, s1_64b), _mm256_srli_epi64(result_a, 64 - s1_64b));
            result_b = _mm256_or_si256(_mm256_slli_epi64(result_b, s1_64b), _mm256_srli_epi64(result_b, 64 - s1_64b));

            result_a = mullo_epi64(result_a, c1_v);
            result_b = mullo_epi64(result_b, c1_v);

            result_a = _mm256_xor_si256(result_a, _mm256_slli_epi64(result_a, s2_64b));
            result_b = _mm256_xor_si256(result_b, _mm256_slli_epi64(result_b, s2_64b));

            // X re-injection
            result_a = _mm256_add_epi64(result_a, _mm256_add_epi64(coordinates_a, _mm256_srli_epi64(coordinates_a, inj_64b)));
            result_b = _mm256_add_epi64(result_b, _mm256_add_epi64(coordinates_b, _mm256_srli_epi64(coordinates_b, inj_64b)));


            // Finalizer second part
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s3_64b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s3_64b));

            result_a = _mm256_add_epi64(result_a, c2_v);
            result_b = _mm256_add_epi64(result_b, c2_v);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s4_64b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s4_64b));

            result_a = mullo_epi64(result_a, c3_v);
            result_b = mullo_epi64(result_b, c3_v);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s5_64b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s5_64b));


            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 4), result_b);

            output += 8;

            coordinates_a = _mm256_add_epi64(coordinates_a, x_step);
            coordinates_b = _mm256_add_epi64(coordinates_b, x_step);
        }

        if(index_x + 4 <= size_x_u) {
            __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);

            // Finalizer first part
            result_a = _mm256_or_si256(_mm256_slli_epi64(result_a, s1_64b), _mm256_srli_epi64(result_a, 64 - s1_64b));
            result_a = mullo_epi64(result_a, c1_v);
            result_a = _mm256_xor_si256(result_a, _mm256_slli_epi64(result_a, s2_64b));

            // X re-injection
            result_a = _mm256_add_epi64(result_a, _mm256_add_epi64(coordinates_a, _mm256_srli_epi64(coordinates_a, inj_64b)));

            // Finalizer second part
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s3_64b));
            result_a = _mm256_add_epi64(result_a, c2_v);
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s4_64b));
            result_a = mullo_epi64(result_a, c3_v);
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s5_64b));

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);

            output += 4;

            index_x += 4;
        }

        coordinate_term += index_x * cx_64b;

        for(; index_x < size_x_u; ++index_x) {
            std::uint64_t result = coordinate_term ^ mixed_seed;

            result = finalize64(result, coordinate_term);

            *output++ = result;
            coordinate_term += cx_64b;
        }
    };


    void get_32b_values_2d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}

        const std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        const __m256i mixed_seed_v = _mm256_set1_epi32(static_cast<std::int32_t>(mixed_seed));
        const std::uint32_t base_term = static_cast<std::uint32_t>(x) * cx_32b;

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        const __m256i x_step = _mm256_set1_epi32(static_cast<std::int32_t>(cx_32b * 16));
        const __m256i c1_v = _mm256_set1_epi32(static_cast<std::int32_t>(c1_32b));
        const __m256i c2_v = _mm256_set1_epi32(static_cast<std::int32_t>(c2_32b));
        const __m256i c3_v = _mm256_set1_epi32(static_cast<std::int32_t>(c3_32b));
        const __m256i x_offsets_a = _mm256_set_epi32(
            static_cast<std::int32_t>(cx_32b * 7),
            static_cast<std::int32_t>(cx_32b * 6),
            static_cast<std::int32_t>(cx_32b * 5),
            static_cast<std::int32_t>(cx_32b * 4),
            static_cast<std::int32_t>(cx_32b * 3),
            static_cast<std::int32_t>(cx_32b * 2),
            static_cast<std::int32_t>(cx_32b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi32(
            static_cast<std::int32_t>(cx_32b * 15),
            static_cast<std::int32_t>(cx_32b * 14),
            static_cast<std::int32_t>(cx_32b * 13),
            static_cast<std::int32_t>(cx_32b * 12),
            static_cast<std::int32_t>(cx_32b * 11),
            static_cast<std::int32_t>(cx_32b * 10),
            static_cast<std::int32_t>(cx_32b * 9),
            static_cast<std::int32_t>(cx_32b * 8)
        );

        std::uint32_t y_u = static_cast<std::uint32_t>(y);

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            const std::uint32_t mix_term = axis32(y_u, cy_32b);
            const __m256i mix_term_v = _mm256_set1_epi32(static_cast<std::int32_t>(mix_term));

            std::uint32_t coordinate_term = base_term;

            __m256i coordinates_a = _mm256_add_epi32(_mm256_set1_epi32(static_cast<std::int32_t>(base_term)), x_offsets_a);
            __m256i coordinates_b = _mm256_add_epi32(_mm256_set1_epi32(static_cast<std::int32_t>(base_term)), x_offsets_b);


            std::uint64_t index_x = 0;
            for(; index_x + 16 <= size_x_u; index_x += 16) {

                __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                __m256i result_b = _mm256_xor_si256(coordinates_b, mixed_seed_v);

                result_a = _mm256_xor_si256(result_a, mix_term_v);
                result_b = _mm256_xor_si256(result_b, mix_term_v);

                // Finalizer first part
                result_a = _mm256_or_si256(_mm256_slli_epi32(result_a, s1_32b), _mm256_srli_epi32(result_a, 32 - s1_32b));
                result_b = _mm256_or_si256(_mm256_slli_epi32(result_b, s1_32b), _mm256_srli_epi32(result_b, 32 - s1_32b));

                result_a = _mm256_mullo_epi32(result_a, c1_v);
                result_b = _mm256_mullo_epi32(result_b, c1_v);

                result_a = _mm256_xor_si256(result_a, _mm256_slli_epi32(result_a, s2_32b));
                result_b = _mm256_xor_si256(result_b, _mm256_slli_epi32(result_b, s2_32b));

                // X re-injection
                result_a = _mm256_add_epi32(result_a, _mm256_add_epi32(coordinates_a, _mm256_srli_epi32(coordinates_a, inj_32b)));
                result_b = _mm256_add_epi32(result_b, _mm256_add_epi32(coordinates_b, _mm256_srli_epi32(coordinates_b, inj_32b)));


                // Finalizer second part
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s3_32b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s3_32b));

                result_a = _mm256_add_epi32(result_a, c2_v);
                result_b = _mm256_add_epi32(result_b, c2_v);

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s4_32b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s4_32b));

                result_a = _mm256_mullo_epi32(result_a, c3_v);
                result_b = _mm256_mullo_epi32(result_b, c3_v);

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s5_32b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s5_32b));

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 8), result_b);                    

                output += 16;

                coordinates_a = _mm256_add_epi32(coordinates_a, x_step);                
                coordinates_b = _mm256_add_epi32(coordinates_b, x_step);                
            }

            if(index_x + 8 <= size_x_u) {
                __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                result_a = _mm256_xor_si256(result_a, mix_term_v);

                // Finalizer first part
                result_a = _mm256_or_si256(_mm256_slli_epi32(result_a, s1_32b), _mm256_srli_epi32(result_a, 32 - s1_32b));
                result_a = _mm256_mullo_epi32(result_a, c1_v);
                result_a = _mm256_xor_si256(result_a, _mm256_slli_epi32(result_a, s2_32b));

                // X re-injection
                result_a = _mm256_add_epi32(result_a, _mm256_add_epi32(coordinates_a, _mm256_srli_epi32(coordinates_a, inj_32b)));

                // Finalizer second part
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s3_32b));
                result_a = _mm256_add_epi32(result_a, c2_v);
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s4_32b));
                result_a = _mm256_mullo_epi32(result_a, c3_v);
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s5_32b));

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);

                output += 8;

                coordinates_a = _mm256_add_epi32(coordinates_a, x_step);                
                index_x += 8;
            }
            coordinate_term = base_term + index_x * cx_32b; 

            for(; index_x < size_x_u; ++index_x) {
                std::uint32_t result = coordinate_term ^ mixed_seed;

                result = result ^ mix_term;
                result = finalize32(result, coordinate_term);

                *output++ = result;
                coordinate_term += cx_32b;
            }

            ++y_u;
        }
    };

    void get_64b_values_2d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}

        const std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        const __m256i mixed_seed_v = _mm256_set1_epi64x(static_cast<std::int64_t>(mixed_seed));
        const std::uint64_t base_term = static_cast<std::uint64_t>(x) * cx_64b;

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        const __m256i x_step = _mm256_set1_epi64x(static_cast<std::int64_t>(cx_64b * 8));
        const __m256i c1_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c1_64b));
        const __m256i c2_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c2_64b));
        const __m256i c3_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c3_64b));
        const __m256i x_offsets_a = _mm256_set_epi64x(
            static_cast<std::int64_t>(cx_64b * 3),
            static_cast<std::int64_t>(cx_64b * 2),
            static_cast<std::int64_t>(cx_64b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi64x(
            static_cast<std::int64_t>(cx_64b * 7),
            static_cast<std::int64_t>(cx_64b * 6),
            static_cast<std::int64_t>(cx_64b * 5),
            static_cast<std::int64_t>(cx_64b * 4)
        );

        std::uint64_t y_u = static_cast<std::uint64_t>(y);

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            const std::uint64_t mix_term = axis64(y_u, cy_64b);
            const __m256i mix_term_v = _mm256_set1_epi64x(static_cast<std::int64_t>(mix_term));

            std::uint64_t coordinate_term = base_term;

            __m256i coordinates_a = _mm256_add_epi64(_mm256_set1_epi64x(static_cast<std::int64_t>(base_term)), x_offsets_a);
            __m256i coordinates_b = _mm256_add_epi64(_mm256_set1_epi64x(static_cast<std::int64_t>(base_term)), x_offsets_b);


            std::uint64_t index_x = 0;
            for(; index_x + 8 <= size_x_u; index_x += 8) {

                __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                __m256i result_b = _mm256_xor_si256(coordinates_b, mixed_seed_v);

                result_a = _mm256_xor_si256(result_a, mix_term_v);
                result_b = _mm256_xor_si256(result_b, mix_term_v);

                // Finalizer first part
                result_a = _mm256_or_si256(_mm256_slli_epi64(result_a, s1_64b), _mm256_srli_epi64(result_a, 64 - s1_64b));
                result_b = _mm256_or_si256(_mm256_slli_epi64(result_b, s1_64b), _mm256_srli_epi64(result_b, 64 - s1_64b));

                result_a = mullo_epi64(result_a, c1_v);
                result_b = mullo_epi64(result_b, c1_v);

                result_a = _mm256_xor_si256(result_a, _mm256_slli_epi64(result_a, s2_64b));
                result_b = _mm256_xor_si256(result_b, _mm256_slli_epi64(result_b, s2_64b));

                // X re-injection
                result_a = _mm256_add_epi64(result_a, _mm256_add_epi64(coordinates_a, _mm256_srli_epi64(coordinates_a, inj_64b)));
                result_b = _mm256_add_epi64(result_b, _mm256_add_epi64(coordinates_b, _mm256_srli_epi64(coordinates_b, inj_64b)));


                // Finalizer second part
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s3_64b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s3_64b));

                result_a = _mm256_add_epi64(result_a, c2_v);
                result_b = _mm256_add_epi64(result_b, c2_v);

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s4_64b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s4_64b));

                result_a = mullo_epi64(result_a, c3_v);
                result_b = mullo_epi64(result_b, c3_v);

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s5_64b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s5_64b));

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 4), result_b);

                output += 8;

                coordinates_a = _mm256_add_epi64(coordinates_a, x_step);
                coordinates_b = _mm256_add_epi64(coordinates_b, x_step);
            }

            if(index_x + 4 <= size_x_u) {
                __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                result_a = _mm256_xor_si256(result_a, mix_term_v);

                // Finalizer first part
                result_a = _mm256_or_si256(_mm256_slli_epi64(result_a, s1_64b), _mm256_srli_epi64(result_a, 64 - s1_64b));
                result_a = mullo_epi64(result_a, c1_v);
                result_a = _mm256_xor_si256(result_a, _mm256_slli_epi64(result_a, s2_64b));

                // X re-injection
                result_a = _mm256_add_epi64(result_a, _mm256_add_epi64(coordinates_a, _mm256_srli_epi64(coordinates_a, inj_64b)));

                // Finalizer second part
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s3_64b));
                result_a = _mm256_add_epi64(result_a, c2_v);
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s4_64b));
                result_a = mullo_epi64(result_a, c3_v);
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s5_64b));

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);

                output += 4;

                index_x += 4;
            }
            coordinate_term = base_term + index_x * cx_64b;

            for(; index_x < size_x_u; ++index_x) {
                std::uint64_t result = coordinate_term ^ mixed_seed;

                result = result ^ mix_term;
                result = finalize64(result, coordinate_term);

                *output++ = result;
                coordinate_term += cx_64b;
            }

            ++y_u;
        }
    };

    void get_32b_values_3d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        const __m256i mixed_seed_v = _mm256_set1_epi32(static_cast<std::int32_t>(mixed_seed));
        const std::uint32_t base_term = static_cast<std::uint32_t>(x) * cx_32b;


        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);


        const __m256i x_step = _mm256_set1_epi32(static_cast<std::int32_t>(cx_32b * 16));
        const __m256i c1_v = _mm256_set1_epi32(static_cast<std::int32_t>(c1_32b));
        const __m256i c2_v = _mm256_set1_epi32(static_cast<std::int32_t>(c2_32b));
        const __m256i c3_v = _mm256_set1_epi32(static_cast<std::int32_t>(c3_32b));
        const __m256i x_offsets_a = _mm256_set_epi32(
            static_cast<std::int32_t>(cx_32b * 7),
            static_cast<std::int32_t>(cx_32b * 6),
            static_cast<std::int32_t>(cx_32b * 5),
            static_cast<std::int32_t>(cx_32b * 4),
            static_cast<std::int32_t>(cx_32b * 3),
            static_cast<std::int32_t>(cx_32b * 2),
            static_cast<std::int32_t>(cx_32b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi32(
            static_cast<std::int32_t>(cx_32b * 15),
            static_cast<std::int32_t>(cx_32b * 14),
            static_cast<std::int32_t>(cx_32b * 13),
            static_cast<std::int32_t>(cx_32b * 12),
            static_cast<std::int32_t>(cx_32b * 11),
            static_cast<std::int32_t>(cx_32b * 10),
            static_cast<std::int32_t>(cx_32b * 9),
            static_cast<std::int32_t>(cx_32b * 8)
        );

        const std::uint32_t y_start = static_cast<std::uint32_t>(y);
        std::uint32_t z_u = static_cast<std::uint32_t>(z);

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            const std::uint32_t z_term = axis32(z_u, cz_32b);
            const __m256i z_term_v = _mm256_set1_epi32(static_cast<std::int32_t>(z_term));

            std::uint32_t y_u = y_start;

            std::uint64_t index_y = 0;
            for (; index_y < size_y_u; ++index_y) {
                const std::uint32_t y_term = axis32(y_u, cy_32b);
                const __m256i y_term_v = _mm256_set1_epi32(static_cast<std::int32_t>(y_term));

                std::uint32_t coordinate_term = base_term;

                __m256i coordinates_a = _mm256_add_epi32(_mm256_set1_epi32(static_cast<std::int32_t>(base_term)), x_offsets_a);
                __m256i coordinates_b = _mm256_add_epi32(_mm256_set1_epi32(static_cast<std::int32_t>(base_term)), x_offsets_b);

                std::uint64_t index_x = 0;
                for(; index_x + 16 <= size_x_u; index_x += 16) {

                    __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                    __m256i result_b = _mm256_xor_si256(coordinates_b, mixed_seed_v);

                    result_a = _mm256_xor_si256(result_a, y_term_v);
                    result_b = _mm256_xor_si256(result_b, y_term_v);

                    result_a = _mm256_add_epi32(result_a, z_term_v);
                    result_b = _mm256_add_epi32(result_b, z_term_v);

                    // Finalizer first part
                    result_a = _mm256_or_si256(_mm256_slli_epi32(result_a, s1_32b), _mm256_srli_epi32(result_a, 32 - s1_32b));
                    result_b = _mm256_or_si256(_mm256_slli_epi32(result_b, s1_32b), _mm256_srli_epi32(result_b, 32 - s1_32b));

                    result_a = _mm256_mullo_epi32(result_a, c1_v);
                    result_b = _mm256_mullo_epi32(result_b, c1_v);

                    result_a = _mm256_xor_si256(result_a, _mm256_slli_epi32(result_a, s2_32b));
                    result_b = _mm256_xor_si256(result_b, _mm256_slli_epi32(result_b, s2_32b));

                    // X re-injection
                    result_a = _mm256_add_epi32(result_a, _mm256_add_epi32(coordinates_a, _mm256_srli_epi32(coordinates_a, inj_32b)));
                    result_b = _mm256_add_epi32(result_b, _mm256_add_epi32(coordinates_b, _mm256_srli_epi32(coordinates_b, inj_32b)));


                    // Finalizer second part
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s3_32b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s3_32b));

                    result_a = _mm256_add_epi32(result_a, c2_v);
                    result_b = _mm256_add_epi32(result_b, c2_v);

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s4_32b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s4_32b));

                    result_a = _mm256_mullo_epi32(result_a, c3_v);
                    result_b = _mm256_mullo_epi32(result_b, c3_v);

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s5_32b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, s5_32b));


                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    
                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 8), result_b);                    

                    output += 16;

                    coordinates_a = _mm256_add_epi32(coordinates_a, x_step);                
                    coordinates_b = _mm256_add_epi32(coordinates_b, x_step);                
                }

                if(index_x + 8 <= size_x_u) {
                    __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                    result_a = _mm256_xor_si256(result_a, y_term_v);
                    result_a = _mm256_add_epi32(result_a, z_term_v);

                    // Finalizer first part
                    result_a = _mm256_or_si256(_mm256_slli_epi32(result_a, s1_32b), _mm256_srli_epi32(result_a, 32 - s1_32b));
                    result_a = _mm256_mullo_epi32(result_a, c1_v);
                    result_a = _mm256_xor_si256(result_a, _mm256_slli_epi32(result_a, s2_32b));

                    // X re-injection
                    result_a = _mm256_add_epi32(result_a, _mm256_add_epi32(coordinates_a, _mm256_srli_epi32(coordinates_a, inj_32b)));

                    // Finalizer second part
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s3_32b));
                    result_a = _mm256_add_epi32(result_a, c2_v);
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s4_32b));
                    result_a = _mm256_mullo_epi32(result_a, c3_v);
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, s5_32b));

                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);

                    output += 8;

                    coordinates_a = _mm256_add_epi32(coordinates_a, x_step);                
                    index_x += 8;
                }
                coordinate_term = base_term + index_x * cx_32b; 


                for(; index_x < size_x_u; ++index_x) {
                    std::uint32_t result = coordinate_term ^ mixed_seed;

                    result ^= y_term;
                    result += z_term;

                    result = finalize32(result, coordinate_term);

                    *output++ = result;
                    coordinate_term += cx_32b;
                }
                ++y_u;

            }

            ++z_u;
        }
    };

    void get_64b_values_3d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        const __m256i mixed_seed_v = _mm256_set1_epi64x(static_cast<std::int64_t>(mixed_seed));
        const std::uint64_t base_term = static_cast<std::uint64_t>(x) * cx_64b;


        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);


        const __m256i x_step = _mm256_set1_epi64x(static_cast<std::int64_t>(cx_64b * 8));
        const __m256i c1_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c1_64b));
        const __m256i c2_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c2_64b));
        const __m256i c3_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c3_64b));
        const __m256i x_offsets_a = _mm256_set_epi64x(
            static_cast<std::int64_t>(cx_64b * 3),
            static_cast<std::int64_t>(cx_64b * 2),
            static_cast<std::int64_t>(cx_64b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi64x(
            static_cast<std::int64_t>(cx_64b * 7),
            static_cast<std::int64_t>(cx_64b * 6),
            static_cast<std::int64_t>(cx_64b * 5),
            static_cast<std::int64_t>(cx_64b * 4)
        );

        const std::uint64_t y_start = static_cast<std::uint64_t>(y);
        std::uint64_t z_u = static_cast<std::uint64_t>(z);

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            const std::uint64_t z_term = axis64(z_u, cz_64b);
            const __m256i z_term_v = _mm256_set1_epi64x(static_cast<std::int64_t>(z_term));

            std::uint64_t y_u = y_start;

            std::uint64_t index_y = 0;
            for (; index_y < size_y_u; ++index_y) {
                const std::uint64_t y_term = axis64(y_u, cy_64b);
                const __m256i y_term_v = _mm256_set1_epi64x(static_cast<std::int64_t>(y_term));

                std::uint64_t coordinate_term = base_term;

                __m256i coordinates_a = _mm256_add_epi64(_mm256_set1_epi64x(static_cast<std::int64_t>(base_term)), x_offsets_a);
                __m256i coordinates_b = _mm256_add_epi64(_mm256_set1_epi64x(static_cast<std::int64_t>(base_term)), x_offsets_b);

                std::uint64_t index_x = 0;
                for(; index_x + 8 <= size_x_u; index_x += 8) {

                    __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                    __m256i result_b = _mm256_xor_si256(coordinates_b, mixed_seed_v);

                    result_a = _mm256_xor_si256(result_a, y_term_v);
                    result_b = _mm256_xor_si256(result_b, y_term_v);

                    result_a = _mm256_add_epi64(result_a, z_term_v);
                    result_b = _mm256_add_epi64(result_b, z_term_v);

                    // Finalizer first part
                    result_a = _mm256_or_si256(_mm256_slli_epi64(result_a, s1_64b), _mm256_srli_epi64(result_a, 64 - s1_64b));
                    result_b = _mm256_or_si256(_mm256_slli_epi64(result_b, s1_64b), _mm256_srli_epi64(result_b, 64 - s1_64b));

                    result_a = mullo_epi64(result_a, c1_v);
                    result_b = mullo_epi64(result_b, c1_v);

                    result_a = _mm256_xor_si256(result_a, _mm256_slli_epi64(result_a, s2_64b));
                    result_b = _mm256_xor_si256(result_b, _mm256_slli_epi64(result_b, s2_64b));

                    // X re-injection
                    result_a = _mm256_add_epi64(result_a, _mm256_add_epi64(coordinates_a, _mm256_srli_epi64(coordinates_a, inj_64b)));
                    result_b = _mm256_add_epi64(result_b, _mm256_add_epi64(coordinates_b, _mm256_srli_epi64(coordinates_b, inj_64b)));


                    // Finalizer second part
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s3_64b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s3_64b));

                    result_a = _mm256_add_epi64(result_a, c2_v);
                    result_b = _mm256_add_epi64(result_b, c2_v);

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s4_64b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s4_64b));

                    result_a = mullo_epi64(result_a, c3_v);
                    result_b = mullo_epi64(result_b, c3_v);

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s5_64b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, s5_64b));


                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);
                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 4), result_b);

                    output += 8;

                    coordinates_a = _mm256_add_epi64(coordinates_a, x_step);
                    coordinates_b = _mm256_add_epi64(coordinates_b, x_step);
                }

                if(index_x + 4 <= size_x_u) {
                    __m256i result_a = _mm256_xor_si256(coordinates_a, mixed_seed_v);
                    result_a = _mm256_xor_si256(result_a, y_term_v);
                    result_a = _mm256_add_epi64(result_a, z_term_v);

                    // Finalizer first part
                    result_a = _mm256_or_si256(_mm256_slli_epi64(result_a, s1_64b), _mm256_srli_epi64(result_a, 64 - s1_64b));
                    result_a = mullo_epi64(result_a, c1_v);
                    result_a = _mm256_xor_si256(result_a, _mm256_slli_epi64(result_a, s2_64b));

                    // X re-injection
                    result_a = _mm256_add_epi64(result_a, _mm256_add_epi64(coordinates_a, _mm256_srli_epi64(coordinates_a, inj_64b)));

                    // Finalizer second part
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s3_64b));
                    result_a = _mm256_add_epi64(result_a, c2_v);
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s4_64b));
                    result_a = mullo_epi64(result_a, c3_v);
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, s5_64b));

                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);

                    output += 4;

                    index_x += 4;
                }
                coordinate_term = base_term + index_x * cx_64b;


                for(; index_x < size_x_u; ++index_x) {
                    std::uint64_t result = coordinate_term ^ mixed_seed;

                    result ^= y_term;
                    result += z_term;

                    result = finalize64(result, coordinate_term);

                    *output++ = result;
                    coordinate_term += cx_64b;
                }
                ++y_u;

            }

            ++z_u;
        }
    };


} // end namespace
