#include "rvg_xxh_internal.hpp"
#include "common/rvg_avx2_math.hpp"

#include <immintrin.h>
#include <bit>

namespace rvg::xxh
{

    using rvg::avx2::mullo_epi64;
    using rvg::avx2::mullo_epi64_const;



    void get_32b_values_1d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
        if (size_x <= 0) { return; }

        std::uint32_t initial_state = seed + p5_32b + 4;
        std::uint32_t coordinate_term = static_cast<std::uint32_t>(x) * p3_32b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        const __m256i p4_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p4_32b));
        const __m256i p3_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p3_32b));
        const __m256i p2_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p2_32b));
        const __m256i x_offsets_a = _mm256_set_epi32(
            static_cast<std::int32_t>(p3_32b * 7),
            static_cast<std::int32_t>(p3_32b * 6),
            static_cast<std::int32_t>(p3_32b * 5),
            static_cast<std::int32_t>(p3_32b * 4),
            static_cast<std::int32_t>(p3_32b * 3),
            static_cast<std::int32_t>(p3_32b * 2),
            static_cast<std::int32_t>(p3_32b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi32(
            static_cast<std::int32_t>(p3_32b * 15),
            static_cast<std::int32_t>(p3_32b * 14),
            static_cast<std::int32_t>(p3_32b * 13),
            static_cast<std::int32_t>(p3_32b * 12),
            static_cast<std::int32_t>(p3_32b * 11),
            static_cast<std::int32_t>(p3_32b * 10),
            static_cast<std::int32_t>(p3_32b * 9),
            static_cast<std::int32_t>(p3_32b * 8)
        );

        std::uint64_t index_x = 0;
        for(; index_x + 16 <= size_x_u; index_x += 16) {
            // Mix x

            __m256i result_a = _mm256_add_epi32(_mm256_set1_epi32(
                static_cast<std::int32_t>(initial_state + coordinate_term)), x_offsets_a);
            __m256i result_b = _mm256_add_epi32(_mm256_set1_epi32(
                static_cast<std::int32_t>(initial_state + coordinate_term)), x_offsets_b);

            result_a = _mm256_or_si256(
                _mm256_slli_epi32(result_a, mix1_32b),
                _mm256_srli_epi32(result_a, 32 - mix1_32b));
            result_b = _mm256_or_si256(
                _mm256_slli_epi32(result_b, mix1_32b),
                _mm256_srli_epi32(result_b, 32 - mix1_32b));

            result_a = _mm256_mullo_epi32(result_a, p4_32b_avx2);
            result_b = _mm256_mullo_epi32(result_b, p4_32b_avx2);

            // Avalanche
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava1_32b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava1_32b));

            result_a = _mm256_mullo_epi32(result_a, p2_32b_avx2);
            result_b = _mm256_mullo_epi32(result_b, p2_32b_avx2);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava2_32b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava2_32b));

            result_a = _mm256_mullo_epi32(result_a, p3_32b_avx2);
            result_b = _mm256_mullo_epi32(result_b, p3_32b_avx2);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava3_32b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava3_32b));

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);  
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 8), result_b);

            output += 16;

            coordinate_term += p3_32b * 16;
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
    void get_64b_values_1d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
        if (size_x <= 0) { return; }

        std::uint64_t initial_state = static_cast<std::uint64_t>(seed) + p5_64b + 8;
        std::uint64_t coordinate_term = static_cast<std::uint64_t>(x) * p2_64b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        const __m256i p4_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p4_64b));
        const __m256i p3_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p3_64b));
        const __m256i p2_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p2_64b));
        const __m256i p1_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p1_64b));
        const __m256i initial_state_v = _mm256_set1_epi64x(static_cast<std::int64_t>(initial_state));
        const __m256i x_offsets_a = _mm256_set_epi64x(
            static_cast<std::int64_t>(p2_64b * 3),
            static_cast<std::int64_t>(p2_64b * 2),
            static_cast<std::int64_t>(p2_64b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi64x(
            static_cast<std::int64_t>(p2_64b * 7),
            static_cast<std::int64_t>(p2_64b * 6),
            static_cast<std::int64_t>(p2_64b * 5),
            static_cast<std::int64_t>(p2_64b * 4)
        );

        std::uint64_t index_x = 0;
        for(; index_x + 8 <= size_x_u; index_x += 8) {
            // Mix x
            __m256i result_a = _mm256_add_epi64(_mm256_set1_epi64x(
                static_cast<std::int64_t>(coordinate_term)), x_offsets_a);
            __m256i result_b = _mm256_add_epi64(_mm256_set1_epi64x(
                static_cast<std::int64_t>(coordinate_term)), x_offsets_b);

            result_a = _mm256_or_si256(
                _mm256_slli_epi64(result_a, mix1_64b),
                _mm256_srli_epi64(result_a, 64 - mix1_64b));
            result_b = _mm256_or_si256(
                _mm256_slli_epi64(result_b, mix1_64b),
                _mm256_srli_epi64(result_b, 64 - mix1_64b));

            result_a = mullo_epi64_const<p1_64b>(result_a);
            result_b = mullo_epi64_const<p1_64b>(result_b);

            result_a = _mm256_xor_si256(result_a, initial_state_v);
            result_b = _mm256_xor_si256(result_b, initial_state_v);

            result_a = _mm256_or_si256(
                _mm256_slli_epi64(result_a, mix2_64b),
                _mm256_srli_epi64(result_a, 64 - mix2_64b));
            result_b = _mm256_or_si256(
                _mm256_slli_epi64(result_b, mix2_64b),
                _mm256_srli_epi64(result_b, 64 - mix2_64b));

            result_a = mullo_epi64_const<p1_64b>(result_a);
            result_b = mullo_epi64_const<p1_64b>(result_b);

            result_a = _mm256_add_epi64(result_a, _mm256_set1_epi64x(p4_64b));
            result_b = _mm256_add_epi64(result_b, _mm256_set1_epi64x(p4_64b));

//            // Avalanche
            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava1_64b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava1_64b));

            result_a = mullo_epi64_const<p2_64b>(result_a);
            result_b = mullo_epi64_const<p2_64b>(result_b);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava2_64b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava2_64b));

            result_a = mullo_epi64_const<p3_64b>(result_a);
            result_b = mullo_epi64_const<p3_64b>(result_b);

            result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava3_64b));
            result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava3_64b));

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 4), result_b);

            output += 8;

            coordinate_term += p2_64b * 8;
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
    void get_32b_values_2d_avx2(std::uint32_t* output, std::int32_t seed,
        std::int32_t x, std::int32_t y,
        std::int32_t size_x, std::int32_t size_y) {
        if (size_x <= 0) { return; }
        if (size_y <= 0) { return; }

        const std::uint32_t initial_state = seed + p5_32b + 8;
        const std::uint32_t initial_x_term = static_cast<std::uint32_t>(x) * p3_32b;
        std::uint32_t y_term = static_cast<std::uint32_t>(y) * p3_32b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        const __m256i p4_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p4_32b));
        const __m256i p3_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p3_32b));
        const __m256i p2_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p2_32b));
        const __m256i x_offsets_a = _mm256_set_epi32(
            static_cast<std::int32_t>(p3_32b * 7),
            static_cast<std::int32_t>(p3_32b * 6),
            static_cast<std::int32_t>(p3_32b * 5),
            static_cast<std::int32_t>(p3_32b * 4),
            static_cast<std::int32_t>(p3_32b * 3),
            static_cast<std::int32_t>(p3_32b * 2),
            static_cast<std::int32_t>(p3_32b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi32(
            static_cast<std::int32_t>(p3_32b * 15),
            static_cast<std::int32_t>(p3_32b * 14),
            static_cast<std::int32_t>(p3_32b * 13),
            static_cast<std::int32_t>(p3_32b * 12),
            static_cast<std::int32_t>(p3_32b * 11),
            static_cast<std::int32_t>(p3_32b * 10),
            static_cast<std::int32_t>(p3_32b * 9),
            static_cast<std::int32_t>(p3_32b * 8)
        );
        __m256i y_term_v = _mm256_set1_epi32(static_cast<std::int32_t>(y_term));
        

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            std::uint32_t coordinate_term = initial_x_term;

            std::uint64_t index_x = 0;
            for (; index_x + 16 <= size_x_u; index_x += 16) {
                // Mix x
                __m256i result_a = _mm256_add_epi32(_mm256_set1_epi32(
                    static_cast<std::int32_t>(initial_state + coordinate_term)), x_offsets_a);
                __m256i result_b = _mm256_add_epi32(_mm256_set1_epi32(
                    static_cast<std::int32_t>(initial_state + coordinate_term)), x_offsets_b);

                result_a = _mm256_or_si256(
                    _mm256_slli_epi32(result_a, mix1_32b),
                    _mm256_srli_epi32(result_a, 32 - mix1_32b));
                result_b = _mm256_or_si256(
                    _mm256_slli_epi32(result_b, mix1_32b),
                    _mm256_srli_epi32(result_b, 32 - mix1_32b));

                result_a = _mm256_mullo_epi32(result_a, p4_32b_avx2);
                result_b = _mm256_mullo_epi32(result_b, p4_32b_avx2);

                // Mix y
                result_a = _mm256_add_epi32(result_a, y_term_v);
                result_b = _mm256_add_epi32(result_b, y_term_v);

                result_a = _mm256_or_si256(
                    _mm256_slli_epi32(result_a, mix1_32b),
                    _mm256_srli_epi32(result_a, 32 - mix1_32b));
                result_b = _mm256_or_si256(
                    _mm256_slli_epi32(result_b, mix1_32b),
                    _mm256_srli_epi32(result_b, 32 - mix1_32b));

                result_a = _mm256_mullo_epi32(result_a, p4_32b_avx2);
                result_b = _mm256_mullo_epi32(result_b, p4_32b_avx2);

                // Avalanche
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava1_32b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava1_32b));

                result_a = _mm256_mullo_epi32(result_a, p2_32b_avx2);   
                result_b = _mm256_mullo_epi32(result_b, p2_32b_avx2);   

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava2_32b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava2_32b));

                result_a = _mm256_mullo_epi32(result_a, p3_32b_avx2);
                result_b = _mm256_mullo_epi32(result_b, p3_32b_avx2);

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava3_32b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava3_32b));

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);  
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 8), result_b);

                output += 16;
                coordinate_term += p3_32b * 16;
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
            y_term_v = _mm256_add_epi32(y_term_v, p3_32b_avx2);
        }
    }
    void get_64b_values_2d_avx2(std::uint64_t* output, std::int64_t seed,
        std::int64_t x, std::int64_t y,
        std::int64_t size_x, std::int64_t size_y) {
        if (size_x <= 0) { return; }
        if (size_y <= 0) { return; }

        const std::uint64_t initial_state = static_cast<std::uint64_t>(seed) + p5_64b + 16;
        const std::uint64_t initial_x_term = static_cast<std::uint64_t>(x) * p2_64b;
        std::uint64_t y_term = static_cast<std::uint64_t>(y) * p2_64b;
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        const __m256i p4_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p4_64b));
        const __m256i p3_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p3_64b));
        const __m256i p2_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p2_64b));
        const __m256i p1_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p1_64b));
        const __m256i initial_state_v = _mm256_set1_epi64x(static_cast<std::int64_t>(initial_state));
        const __m256i x_offsets_a = _mm256_set_epi64x(
            static_cast<std::int64_t>(p2_64b * 3),
            static_cast<std::int64_t>(p2_64b * 2),
            static_cast<std::int64_t>(p2_64b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi64x(
            static_cast<std::int64_t>(p2_64b * 7),
            static_cast<std::int64_t>(p2_64b * 6),
            static_cast<std::int64_t>(p2_64b * 5),
            static_cast<std::int64_t>(p2_64b * 4)
        );

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            std::uint64_t coordinate_term = initial_x_term;
            std::uint64_t mixed_y = y_term;
            mixed_y = std::rotl(mixed_y, mix1_64b);
            mixed_y *= p1_64b;
            const __m256i mixed_y_v = _mm256_set1_epi64x(static_cast<std::int64_t>(mixed_y));

            std::uint64_t index_x = 0;
            for (; index_x + 8 <= size_x_u; index_x += 8) {
                // Mix x
                __m256i result_a = _mm256_add_epi64(_mm256_set1_epi64x(
                    static_cast<std::int64_t>(coordinate_term)), x_offsets_a);
                __m256i result_b = _mm256_add_epi64(_mm256_set1_epi64x(
                    static_cast<std::int64_t>(coordinate_term)), x_offsets_b);

                result_a = _mm256_or_si256(
                    _mm256_slli_epi64(result_a, mix1_64b),
                    _mm256_srli_epi64(result_a, 64 - mix1_64b));
                result_b = _mm256_or_si256(
                    _mm256_slli_epi64(result_b, mix1_64b),
                    _mm256_srli_epi64(result_b, 64 - mix1_64b));

                result_a = mullo_epi64_const<p1_64b>(result_a);
                result_b = mullo_epi64_const<p1_64b>(result_b);

                result_a = _mm256_xor_si256(result_a, initial_state_v);
                result_b = _mm256_xor_si256(result_b, initial_state_v);
                    
                result_a = _mm256_or_si256(
                    _mm256_slli_epi64(result_a, mix2_64b),
                    _mm256_srli_epi64(result_a, 64 - mix2_64b));
                result_b = _mm256_or_si256(
                    _mm256_slli_epi64(result_b, mix2_64b),
                    _mm256_srli_epi64(result_b, 64 - mix2_64b));

                result_a = mullo_epi64_const<p1_64b>(result_a);
                result_b = mullo_epi64_const<p1_64b>(result_b);

                result_a = _mm256_add_epi64(result_a, _mm256_set1_epi64x(p4_64b));
                result_b = _mm256_add_epi64(result_b, _mm256_set1_epi64x(p4_64b));

                // Mix y
                result_a = _mm256_xor_si256(result_a, mixed_y_v);
                result_b = _mm256_xor_si256(result_b, mixed_y_v);

                result_a = _mm256_or_si256(
                    _mm256_slli_epi64(result_a, mix2_64b),
                    _mm256_srli_epi64(result_a, 64 - mix2_64b));
                result_b = _mm256_or_si256(
                    _mm256_slli_epi64(result_b, mix2_64b),
                    _mm256_srli_epi64(result_b, 64 - mix2_64b));

                result_a = mullo_epi64_const<p1_64b>(result_a);
                result_b = mullo_epi64_const<p1_64b>(result_b);

                result_a = _mm256_add_epi64(result_a, _mm256_set1_epi64x(p4_64b));
                result_b = _mm256_add_epi64(result_b, _mm256_set1_epi64x(p4_64b));

                // Avalanche
                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava1_64b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava1_64b));

                result_a = mullo_epi64_const<p2_64b>(result_a);
                result_b = mullo_epi64_const<p2_64b>(result_b);

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava2_64b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava2_64b));

                result_a = mullo_epi64_const<p3_64b>(result_a);
                result_b = mullo_epi64_const<p3_64b>(result_b);

                result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava3_64b));
                result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava3_64b));

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 4), result_b);

                output += 8;
                coordinate_term += p2_64b * 8;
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
    void get_32b_values_3d_avx2(std::uint32_t* output, std::int32_t seed,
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

        const __m256i p4_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p4_32b));
        const __m256i p3_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p3_32b));
        const __m256i p2_32b_avx2 = _mm256_set1_epi32(static_cast<std::int32_t>(p2_32b));
        const __m256i x_offsets_a = _mm256_set_epi32(
            static_cast<std::int32_t>(p3_32b * 7),
            static_cast<std::int32_t>(p3_32b * 6),
            static_cast<std::int32_t>(p3_32b * 5),
            static_cast<std::int32_t>(p3_32b * 4),
            static_cast<std::int32_t>(p3_32b * 3),
            static_cast<std::int32_t>(p3_32b * 2),
            static_cast<std::int32_t>(p3_32b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi32(
            static_cast<std::int32_t>(p3_32b * 15),
            static_cast<std::int32_t>(p3_32b * 14),
            static_cast<std::int32_t>(p3_32b * 13),
            static_cast<std::int32_t>(p3_32b * 12),
            static_cast<std::int32_t>(p3_32b * 11),
            static_cast<std::int32_t>(p3_32b * 10),
            static_cast<std::int32_t>(p3_32b * 9),
            static_cast<std::int32_t>(p3_32b * 8)
        );
        __m256i z_term_v = _mm256_set1_epi32(static_cast<std::int32_t>(z_term));

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            std::uint32_t y_term = initial_y_term;
            __m256i y_term_v = _mm256_set1_epi32(static_cast<std::int32_t>(y_term));

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
                std::uint32_t coordinate_term = initial_x_term;

                std::uint64_t index_x = 0;
                for (; index_x + 16 <= size_x_u; index_x += 16) {
                    // Mix x
                    __m256i result_a = _mm256_add_epi32(_mm256_set1_epi32(
                        static_cast<std::int32_t>(initial_state + coordinate_term)), x_offsets_a);
                    __m256i result_b = _mm256_add_epi32(_mm256_set1_epi32(
                        static_cast<std::int32_t>(initial_state + coordinate_term)), x_offsets_b);

                    result_a = _mm256_or_si256(
                        _mm256_slli_epi32(result_a, mix1_32b),
                        _mm256_srli_epi32(result_a, 32 - mix1_32b));
                    result_b = _mm256_or_si256(
                        _mm256_slli_epi32(result_b, mix1_32b),
                        _mm256_srli_epi32(result_b, 32 - mix1_32b));

                    result_a = _mm256_mullo_epi32(result_a, p4_32b_avx2);
                    result_b = _mm256_mullo_epi32(result_b, p4_32b_avx2);

                    // Mix y
                    result_a = _mm256_add_epi32(result_a, y_term_v);
                    result_b = _mm256_add_epi32(result_b, y_term_v);

                    result_a = _mm256_or_si256(
                        _mm256_slli_epi32(result_a, mix1_32b),
                        _mm256_srli_epi32(result_a, 32 - mix1_32b));
                    result_b = _mm256_or_si256(
                        _mm256_slli_epi32(result_b, mix1_32b),
                        _mm256_srli_epi32(result_b, 32 - mix1_32b));

                    result_a = _mm256_mullo_epi32(result_a, p4_32b_avx2);
                    result_b = _mm256_mullo_epi32(result_b, p4_32b_avx2);

                    // Mix z
                    result_a = _mm256_add_epi32(result_a, z_term_v);
                    result_b = _mm256_add_epi32(result_b, z_term_v);

                    result_a = _mm256_or_si256(
                        _mm256_slli_epi32(result_a, mix1_32b),
                        _mm256_srli_epi32(result_a, 32 - mix1_32b));
                    result_b = _mm256_or_si256(
                        _mm256_slli_epi32(result_b, mix1_32b),
                        _mm256_srli_epi32(result_b, 32 - mix1_32b));

                    result_a = _mm256_mullo_epi32(result_a, p4_32b_avx2);
                    result_b = _mm256_mullo_epi32(result_b, p4_32b_avx2);

                    // Avalanche
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava1_32b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava1_32b));

                    result_a = _mm256_mullo_epi32(result_a, p2_32b_avx2);   
                    result_b = _mm256_mullo_epi32(result_b, p2_32b_avx2);   

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava2_32b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava2_32b));

                    result_a = _mm256_mullo_epi32(result_a, p3_32b_avx2);
                    result_b = _mm256_mullo_epi32(result_b, p3_32b_avx2);

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi32(result_a, ava3_32b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi32(result_b, ava3_32b));

                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);  
                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 8), result_b);

                    output += 16;
                    coordinate_term += p3_32b * 16;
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
                y_term_v = _mm256_add_epi32(y_term_v, p3_32b_avx2);
            }

            z_term += p3_32b;
            z_term_v = _mm256_add_epi32(z_term_v, p3_32b_avx2);
        }
    }
    void get_64b_values_3d_avx2(std::uint64_t* output, std::int64_t seed,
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

        const __m256i p4_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p4_64b));
        const __m256i p3_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p3_64b));
        const __m256i p2_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p2_64b));
        const __m256i p1_64b_avx2 = _mm256_set1_epi64x(static_cast<std::int64_t>(p1_64b));
        const __m256i initial_state_v = _mm256_set1_epi64x(static_cast<std::int64_t>(initial_state));
        const __m256i x_offsets_a = _mm256_set_epi64x(
            static_cast<std::int64_t>(p2_64b * 3),
            static_cast<std::int64_t>(p2_64b * 2),
            static_cast<std::int64_t>(p2_64b),
            0
        );
        const __m256i x_offsets_b = _mm256_set_epi64x(
            static_cast<std::int64_t>(p2_64b * 7),
            static_cast<std::int64_t>(p2_64b * 6),
            static_cast<std::int64_t>(p2_64b * 5),
            static_cast<std::int64_t>(p2_64b * 4)
        );

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            std::uint64_t mixed_z = z_term;
            mixed_z = std::rotl(mixed_z, mix1_64b);
            mixed_z *= p1_64b;
            const __m256i mixed_z_v = _mm256_set1_epi64x(static_cast<std::int64_t>(mixed_z));

            std::uint64_t y_term = initial_y_term;

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
                std::uint64_t coordinate_term = initial_x_term;

                std::uint64_t mixed_y = y_term;
                mixed_y = std::rotl(mixed_y, mix1_64b);
                mixed_y *= p1_64b;
                const __m256i mixed_y_v = _mm256_set1_epi64x(static_cast<std::int64_t>(mixed_y));

                std::uint64_t index_x = 0;
                for (; index_x + 8 <= size_x_u; index_x += 8) {
                    // Mix x
                    __m256i result_a = _mm256_add_epi64(_mm256_set1_epi64x(
                        static_cast<std::int64_t>(coordinate_term)), x_offsets_a);
                    __m256i result_b = _mm256_add_epi64(_mm256_set1_epi64x(
                        static_cast<std::int64_t>(coordinate_term)), x_offsets_b);

                    result_a = _mm256_or_si256(
                        _mm256_slli_epi64(result_a, mix1_64b),
                        _mm256_srli_epi64(result_a, 64 - mix1_64b));
                    result_b = _mm256_or_si256(
                        _mm256_slli_epi64(result_b, mix1_64b),
                        _mm256_srli_epi64(result_b, 64 - mix1_64b));

                    result_a = mullo_epi64_const<p1_64b>(result_a);
                    result_b = mullo_epi64_const<p1_64b>(result_b);

                    result_a = _mm256_xor_si256(result_a, initial_state_v);
                    result_b = _mm256_xor_si256(result_b, initial_state_v);
                    
                    result_a = _mm256_or_si256(
                        _mm256_slli_epi64(result_a, mix2_64b),
                        _mm256_srli_epi64(result_a, 64 - mix2_64b));
                    result_b = _mm256_or_si256(
                        _mm256_slli_epi64(result_b, mix2_64b),
                        _mm256_srli_epi64(result_b, 64 - mix2_64b));

                    result_a = mullo_epi64_const<p1_64b>(result_a);
                    result_b = mullo_epi64_const<p1_64b>(result_b);

                    result_a = _mm256_add_epi64(result_a, p4_64b_avx2);
                    result_b = _mm256_add_epi64(result_b, p4_64b_avx2);

                    // Mix y
                    result_a = _mm256_xor_si256(result_a, mixed_y_v);
                    result_b = _mm256_xor_si256(result_b, mixed_y_v);

                    result_a = _mm256_or_si256(
                        _mm256_slli_epi64(result_a, mix2_64b),
                        _mm256_srli_epi64(result_a, 64 - mix2_64b));
                    result_b = _mm256_or_si256(
                        _mm256_slli_epi64(result_b, mix2_64b),
                        _mm256_srli_epi64(result_b, 64 - mix2_64b));

                    result_a = mullo_epi64_const<p1_64b>(result_a);
                    result_b = mullo_epi64_const<p1_64b>(result_b);

                    result_a = _mm256_add_epi64(result_a, p4_64b_avx2);
                    result_b = _mm256_add_epi64(result_b, p4_64b_avx2);

                    // Mix z
                    result_a = _mm256_xor_si256(result_a, mixed_z_v);
                    result_b = _mm256_xor_si256(result_b, mixed_z_v);

                    result_a = _mm256_or_si256(
                        _mm256_slli_epi64(result_a, mix2_64b),
                        _mm256_srli_epi64(result_a, 64 - mix2_64b));
                    result_b = _mm256_or_si256(
                        _mm256_slli_epi64(result_b, mix2_64b),
                        _mm256_srli_epi64(result_b, 64 - mix2_64b));

                    result_a = mullo_epi64_const<p1_64b>(result_a);
                    result_b = mullo_epi64_const<p1_64b>(result_b);

                    result_a = _mm256_add_epi64(result_a, p4_64b_avx2);
                    result_b = _mm256_add_epi64(result_b, p4_64b_avx2);

                    // Avalanche
                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava1_64b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava1_64b));

                    result_a = mullo_epi64_const<p2_64b>(result_a);
                    result_b = mullo_epi64_const<p2_64b>(result_b);

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava2_64b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava2_64b));

                    result_a = mullo_epi64_const<p3_64b>(result_a);
                    result_b = mullo_epi64_const<p3_64b>(result_b);

                    result_a = _mm256_xor_si256(result_a, _mm256_srli_epi64(result_a, ava3_64b));
                    result_b = _mm256_xor_si256(result_b, _mm256_srli_epi64(result_b, ava3_64b));

                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);
                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output + 4), result_b);

                    output += 8;
                    coordinate_term += p2_64b * 8;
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
}
