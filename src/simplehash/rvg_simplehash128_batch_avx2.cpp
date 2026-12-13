#include "rvg_simplehash128_avx2_internal.hpp"

#include <immintrin.h>

namespace rvg::simplehash128
{
    void get_128b_values_1d_avx2(u128* output, u128 seed, std::int64_t x, std::int64_t size_x) {
        if (size_x <= 0) {return;}

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};

        // Set avx2 128b struct for initial offsets
        avx2_u128 offset_v;
        offset_v.lo = _mm256_set_epi64x(
            cx_3.lo,
            cx_2.lo,
            cx.lo,
            0
        );
        offset_v.hi = _mm256_set_epi64x(
            cx_3.hi,
            cx_2.hi,
            cx.hi,
            0
        );

        // Set up constants
        const __m256i sign = _mm256_set1_epi64x(INT64_MIN);
        const __m256i c2_hi_v = _mm256_set1_epi64x(c1.hi);
        const __m256i c2_lo_v = _mm256_set1_epi64x(c1.lo);
        const __m256i c3_hi_v = _mm256_set1_epi64x(c2.hi);
        const __m256i c3_lo_v = _mm256_set1_epi64x(c2.lo);
        const avx2_u128 c2_v = {c2_lo_v, c2_hi_v};
        const avx2_u128 c3_v = {c3_lo_v, c3_hi_v};

        // Set avx 128b struct for continuous offsets.
        avx2_u128 offset2_v;
        offset2_v.lo = _mm256_set1_epi64x(cx_4.lo);
        offset2_v.hi = _mm256_set1_epi64x(cx_4.hi);

        u128 coordinate_term = add128(mul128(x_u, cx), seed);

        avx2_u128 coordinate_term_v;
        coordinate_term_v.lo = _mm256_set1_epi64x(coordinate_term.lo);
        coordinate_term_v.hi = _mm256_set1_epi64x(coordinate_term.hi);


        __m256i old_lo = coordinate_term_v.lo;
        coordinate_term_v.lo = _mm256_add_epi64(coordinate_term_v.lo, offset_v.lo);
        coordinate_term_v.hi = _mm256_add_epi64(coordinate_term_v.hi, offset_v.hi);
        __m256i carry_mask = _mm256_cmpgt_epi64(
            _mm256_xor_si256(old_lo, sign),
            _mm256_xor_si256(coordinate_term_v.lo, sign));
        coordinate_term_v.hi = _mm256_sub_epi64(coordinate_term_v.hi, carry_mask);

        std::uint64_t index_x = 0;
        for (; index_x + 4 <= size_x_u; index_x += 4)
        {
            avx2_u128 result_v = coordinate_term_v;

            result_v.lo = _mm256_xor_si256(
                result_v.lo,
                _mm256_or_si256(
                    _mm256_srli_epi64(result_v.lo, s1),
                    _mm256_slli_epi64(result_v.hi, 64 - s1)));

            result_v.hi = _mm256_xor_si256(
                result_v.hi,
                _mm256_srli_epi64(result_v.hi, s1));
//            result = xor128(result, shr128(result, s1));

            old_lo = result_v.lo;
            __m256i old_hi = result_v.hi;
            result_v.hi = mullo_epi64(old_lo, c2_hi_v);
            result_v.lo = mullo_epi64(old_hi, c2_lo_v);
//            result_v = mullo_epi128(result_v, c2_v); // Correct 128b multiplication, if I change my mind

            old_lo = result_v.lo;
            old_hi = result_v.hi;
            result_v.lo = _mm256_xor_si256(
                old_lo,
                _mm256_xor_si256(
                    _mm256_xor_si256(
                        _mm256_slli_epi64(old_lo, r1),
                        _mm256_srli_epi64(old_hi, 64 - r1)),
                    _mm256_xor_si256(
                        _mm256_slli_epi64(old_lo, r2),
                        _mm256_srli_epi64(old_hi, 64 - r2))));

            result_v.hi = _mm256_xor_si256(
                old_hi,
                _mm256_xor_si256(
                    _mm256_xor_si256(
                        _mm256_slli_epi64(old_hi, r1),
                        _mm256_srli_epi64(old_lo, 64 - r1)),
                    _mm256_xor_si256(
                        _mm256_slli_epi64(old_hi, r2),
                        _mm256_srli_epi64(old_lo, 64 - r2))));
//            const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
//            result = xor128(result, rotated);

            old_lo = result_v.lo;
            old_hi = result_v.hi;
            result_v.hi = mullo_epi64(old_lo, c3_hi_v);
            result_v.lo = mullo_epi64(old_hi, c3_lo_v);
//            result_v = mullo_epi128(result_v, c3_v); // Correct 128b multiplication, if I change my mind

            result_v.lo = _mm256_xor_si256(
                result_v.lo,
                _mm256_xor_si256(
                    _mm256_srli_epi64(result_v.lo, s2),
                    _mm256_slli_epi64(result_v.hi, 64 - s2)));

            result_v.hi = _mm256_xor_si256(
                result_v.hi,
                _mm256_srli_epi64(result_v.hi, s2));
//            result = xor128(result, shr128(result, s2));

            const __m256i even = _mm256_unpacklo_epi64(result_v.hi, result_v.lo);
            const __m256i odd = _mm256_unpackhi_epi64(result_v.hi, result_v.lo);

            const __m256i out01 = _mm256_permute2x128_si256(even, odd, 0x20);
            const __m256i out23 = _mm256_permute2x128_si256(even, odd, 0x31);

            _mm256_storeu_si256(reinterpret_cast<__m256i *>(output), out01);
            _mm256_storeu_si256(reinterpret_cast<__m256i *>(output + 2), out23);
            //            *output++ = result;

            output += 4;

            // Remember the old low part before addition
            old_lo = coordinate_term_v.lo;
            // Add low and high 64-bits separately
            coordinate_term_v.lo = _mm256_add_epi64(coordinate_term_v.lo, offset2_v.lo);
            coordinate_term_v.hi = _mm256_add_epi64(coordinate_term_v.hi, offset2_v.hi);
            // Check if .lo have overflowed and propagate to .hi
            carry_mask = _mm256_cmpgt_epi64(
                _mm256_xor_si256(old_lo, sign),
                _mm256_xor_si256(coordinate_term_v.lo, sign));
            coordinate_term_v.hi = _mm256_sub_epi64(coordinate_term_v.hi, carry_mask);
//            coordinate_term = add128(coordinate_term, offset_4);
        }


        // Complete the remaining tail.
        coordinate_term.lo = static_cast<std::uint64_t>(_mm256_extract_epi64(coordinate_term_v.lo, 0));
        coordinate_term.hi = static_cast<std::uint64_t>(_mm256_extract_epi64(coordinate_term_v.hi, 0));

        for (; index_x < size_x_u; ++index_x) {
            u128 result = coordinate_term;

            result = xor128(result, shr128(result, s1));
            result = mul128_fast(result, c1);

            const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
            result = xor128(result, rotated);

            result = mul128_fast(result, c2);

            result = xor128(result, shr128(result, s2));

            *output++ = result;

            coordinate_term = add128(coordinate_term, cx);
        }
    }

    void get_128b_values_2d_avx2(u128 *output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y)
    {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};
        u128 y_u = {y < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(y)};


        // Set avx2 128b struct for initial offsets
        avx2_u128 offset_v;
        offset_v.lo = _mm256_set_epi64x(
            cx_3.lo,
            cx_2.lo,
            cx.lo,
            0);
        offset_v.hi = _mm256_set_epi64x(
            cx_3.hi,
            cx_2.hi,
            cx.hi,
            0);

        // Set up constants
        const __m256i sign = _mm256_set1_epi64x(INT64_MIN);
        const __m256i c2_hi_v = _mm256_set1_epi64x(c1.hi);
        const __m256i c2_lo_v = _mm256_set1_epi64x(c1.lo);
        const __m256i c3_hi_v = _mm256_set1_epi64x(c2.hi);
        const __m256i c3_lo_v = _mm256_set1_epi64x(c2.lo);
        const avx2_u128 c2_v = {c2_lo_v, c2_hi_v};
        const avx2_u128 c3_v = {c3_lo_v, c3_hi_v};

        // Set avx 128b struct for continuous offsets.
        avx2_u128 offset2_v;
        offset2_v.lo = _mm256_set1_epi64x(cx_4.lo);
        offset2_v.hi = _mm256_set1_epi64x(cx_4.hi);

        u128 x_term = mul128(x_u, cx);
        u128 base_term = add128(x_term, seed);

        for(std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            const u128 y_term = axis128(y_u, cy);
            const u128 row_term = add128(base_term, y_term);

            avx2_u128 coordinate_term_v;
            coordinate_term_v.lo = _mm256_set1_epi64x(row_term.lo);
            coordinate_term_v.hi = _mm256_set1_epi64x(row_term.hi);

            __m256i old_lo = coordinate_term_v.lo;
            coordinate_term_v.lo = _mm256_add_epi64(coordinate_term_v.lo, offset_v.lo);
            coordinate_term_v.hi = _mm256_add_epi64(coordinate_term_v.hi, offset_v.hi);
            __m256i carry_mask = _mm256_cmpgt_epi64(
                _mm256_xor_si256(old_lo, sign),
                _mm256_xor_si256(coordinate_term_v.lo, sign));
            coordinate_term_v.hi = _mm256_sub_epi64(coordinate_term_v.hi, carry_mask);

            std::uint64_t index_x = 0;
            for (; index_x + 4 <= size_x_u; index_x += 4)
            {
                avx2_u128 result_v = coordinate_term_v;

                result_v.lo = _mm256_xor_si256(
                    result_v.lo,
                    _mm256_or_si256(
                        _mm256_srli_epi64(result_v.lo, s1),
                        _mm256_slli_epi64(result_v.hi, 64 - s1)));

                result_v.hi = _mm256_xor_si256(
                    result_v.hi,
                    _mm256_srli_epi64(result_v.hi, s1));
                //            result = xor128(result, shr128(result, s1));

                old_lo = result_v.lo;
                __m256i old_hi = result_v.hi;
                result_v.hi = mullo_epi64(old_lo, c2_hi_v);
                result_v.lo = mullo_epi64(old_hi, c2_lo_v);
                //            result_v = mullo_epi128(result_v, c2_v); // Correct 128b multiplication, if I change my mind

                old_lo = result_v.lo;
                old_hi = result_v.hi;
                result_v.lo = _mm256_xor_si256(
                    old_lo,
                    _mm256_xor_si256(
                        _mm256_xor_si256(
                            _mm256_slli_epi64(old_lo, r1),
                            _mm256_srli_epi64(old_hi, 64 - r1)),
                        _mm256_xor_si256(
                            _mm256_slli_epi64(old_lo, r2),
                            _mm256_srli_epi64(old_hi, 64 - r2))));

                result_v.hi = _mm256_xor_si256(
                    old_hi,
                    _mm256_xor_si256(
                        _mm256_xor_si256(
                            _mm256_slli_epi64(old_hi, r1),
                            _mm256_srli_epi64(old_lo, 64 - r1)),
                        _mm256_xor_si256(
                            _mm256_slli_epi64(old_hi, r2),
                            _mm256_srli_epi64(old_lo, 64 - r2))));
                //            const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
                //            result = xor128(result, rotated);

                old_lo = result_v.lo;
                old_hi = result_v.hi;
                result_v.hi = mullo_epi64(old_lo, c3_hi_v);
                result_v.lo = mullo_epi64(old_hi, c3_lo_v);
                //            result_v = mullo_epi128(result_v, c3_v); // Correct 128b multiplication, if I change my mind

                result_v.lo = _mm256_xor_si256(
                    result_v.lo,
                    _mm256_xor_si256(
                        _mm256_srli_epi64(result_v.lo, s2),
                        _mm256_slli_epi64(result_v.hi, 64 - s2)));

                result_v.hi = _mm256_xor_si256(
                    result_v.hi,
                    _mm256_srli_epi64(result_v.hi, s2));
                //            result = xor128(result, shr128(result, s2));

                const __m256i even = _mm256_unpacklo_epi64(result_v.hi, result_v.lo);
                const __m256i odd = _mm256_unpackhi_epi64(result_v.hi, result_v.lo);

                const __m256i out01 = _mm256_permute2x128_si256(even, odd, 0x20);
                const __m256i out23 = _mm256_permute2x128_si256(even, odd, 0x31);

                _mm256_storeu_si256(reinterpret_cast<__m256i *>(output), out01);
                _mm256_storeu_si256(reinterpret_cast<__m256i *>(output + 2), out23);
                //            *output++ = result;

                output += 4;

                // Remember the old low part before addition
                old_lo = coordinate_term_v.lo;
                // Add low and high 64-bits separately
                coordinate_term_v.lo = _mm256_add_epi64(coordinate_term_v.lo, offset2_v.lo);
                coordinate_term_v.hi = _mm256_add_epi64(coordinate_term_v.hi, offset2_v.hi);
                // Check if .lo have overflowed and propagate to .hi
                carry_mask = _mm256_cmpgt_epi64(
                    _mm256_xor_si256(old_lo, sign),
                    _mm256_xor_si256(coordinate_term_v.lo, sign));
                coordinate_term_v.hi = _mm256_sub_epi64(coordinate_term_v.hi, carry_mask);
                //            coordinate_term = add128(coordinate_term, offset_4);
            }

            // Complete the remaining tail.
            u128 coordinate_term;
            coordinate_term.lo = static_cast<std::uint64_t>(_mm256_extract_epi64(coordinate_term_v.lo, 0));
            coordinate_term.hi = static_cast<std::uint64_t>(_mm256_extract_epi64(coordinate_term_v.hi, 0));

            for (; index_x < size_x_u; ++index_x)
            {
                u128 result = coordinate_term;

                result = xor128(result, shr128(result, s1));
                result = mul128_fast(result, c1);

                const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
                result = xor128(result, rotated);

                result = mul128_fast(result, c2);

                result = xor128(result, shr128(result, s2));

                *output++ = result;

                coordinate_term = add128(coordinate_term, cx);
            }
            y_u = add128(y_u, u128{0, 1});
        }
    }

    void get_128b_values_3d_avx2(u128 *output, u128 seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z)
    {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);
        const u128 x_u = {x < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(x)};
        u128 y_u = {y < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(y)};
        u128 z_u = {z < 0 ? UINT64_MAX : 0, static_cast<std::uint64_t>(z)};


        // Set avx2 128b struct for initial offsets
        avx2_u128 offset_v;
        offset_v.lo = _mm256_set_epi64x(
            cx_3.lo,
            cx_2.lo,
            cx.lo,
            0);
        offset_v.hi = _mm256_set_epi64x(
            cx_3.hi,
            cx_2.hi,
            cx.hi,
            0);

        // Set up constants
        const __m256i sign = _mm256_set1_epi64x(INT64_MIN);
        const __m256i c2_hi_v = _mm256_set1_epi64x(c1.hi);
        const __m256i c2_lo_v = _mm256_set1_epi64x(c1.lo);
        const __m256i c3_hi_v = _mm256_set1_epi64x(c2.hi);
        const __m256i c3_lo_v = _mm256_set1_epi64x(c2.lo);
        const avx2_u128 c2_v = {c2_lo_v, c2_hi_v};
        const avx2_u128 c3_v = {c3_lo_v, c3_hi_v};

        // Set avx 128b struct for continuous offsets.
        avx2_u128 offset2_v;
        offset2_v.lo = _mm256_set1_epi64x(cx_4.lo);
        offset2_v.hi = _mm256_set1_epi64x(cx_4.hi);

        u128 x_term = mul128(x_u, cx);
        u128 base_term = add128(x_term, seed);

        u128 y_start_u = y_u;

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            const u128 z_term = axis128(z_u, cz);
            const u128 base_term_z = add128(base_term, z_term);

            u128 y_u = y_start_u;

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y)
            {
                const u128 y_term = axis128(y_u, cy);
                const u128 row_term = add128(base_term_z, y_term);

                avx2_u128 coordinate_term_v;
                coordinate_term_v.lo = _mm256_set1_epi64x(row_term.lo);
                coordinate_term_v.hi = _mm256_set1_epi64x(row_term.hi);

                __m256i old_lo = coordinate_term_v.lo;
                coordinate_term_v.lo = _mm256_add_epi64(coordinate_term_v.lo, offset_v.lo);
                coordinate_term_v.hi = _mm256_add_epi64(coordinate_term_v.hi, offset_v.hi);
                __m256i carry_mask = _mm256_cmpgt_epi64(
                    _mm256_xor_si256(old_lo, sign),
                    _mm256_xor_si256(coordinate_term_v.lo, sign));
                coordinate_term_v.hi = _mm256_sub_epi64(coordinate_term_v.hi, carry_mask);

                std::uint64_t index_x = 0;
                for (; index_x + 4 <= size_x_u; index_x += 4)
                {
                    avx2_u128 result_v = coordinate_term_v;

                    result_v.lo = _mm256_xor_si256(
                        result_v.lo,
                        _mm256_or_si256(
                            _mm256_srli_epi64(result_v.lo, s1),
                            _mm256_slli_epi64(result_v.hi, 64 - s1)));

                    result_v.hi = _mm256_xor_si256(
                        result_v.hi,
                        _mm256_srli_epi64(result_v.hi, s1));
                    //            result = xor128(result, shr128(result, s1));

                    old_lo = result_v.lo;
                    __m256i old_hi = result_v.hi;
                    result_v.hi = mullo_epi64(old_lo, c2_hi_v);
                    result_v.lo = mullo_epi64(old_hi, c2_lo_v);
                    //            result_v = mullo_epi128(result_v, c2_v); // Correct 128b multiplication, if I change my mind

                    old_lo = result_v.lo;
                    old_hi = result_v.hi;
                    result_v.lo = _mm256_xor_si256(
                        old_lo,
                        _mm256_xor_si256(
                            _mm256_xor_si256(
                                _mm256_slli_epi64(old_lo, r1),
                                _mm256_srli_epi64(old_hi, 64 - r1)),
                            _mm256_xor_si256(
                                _mm256_slli_epi64(old_lo, r2),
                                _mm256_srli_epi64(old_hi, 64 - r2))));

                    result_v.hi = _mm256_xor_si256(
                        old_hi,
                        _mm256_xor_si256(
                            _mm256_xor_si256(
                                _mm256_slli_epi64(old_hi, r1),
                                _mm256_srli_epi64(old_lo, 64 - r1)),
                            _mm256_xor_si256(
                                _mm256_slli_epi64(old_hi, r2),
                                _mm256_srli_epi64(old_lo, 64 - r2))));
                    //            const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
                    //            result = xor128(result, rotated);

                    old_lo = result_v.lo;
                    old_hi = result_v.hi;
                    result_v.hi = mullo_epi64(old_lo, c3_hi_v);
                    result_v.lo = mullo_epi64(old_hi, c3_lo_v);
                    //            result_v = mullo_epi128(result_v, c3_v); // Correct 128b multiplication, if I change my mind

                    result_v.lo = _mm256_xor_si256(
                        result_v.lo,
                        _mm256_xor_si256(
                            _mm256_srli_epi64(result_v.lo, s2),
                            _mm256_slli_epi64(result_v.hi, 64 - s2)));

                    result_v.hi = _mm256_xor_si256(
                        result_v.hi,
                        _mm256_srli_epi64(result_v.hi, s2));
                    //            result = xor128(result, shr128(result, s2));

                    const __m256i even = _mm256_unpacklo_epi64(result_v.hi, result_v.lo);
                    const __m256i odd = _mm256_unpackhi_epi64(result_v.hi, result_v.lo);

                    const __m256i out01 = _mm256_permute2x128_si256(even, odd, 0x20);
                    const __m256i out23 = _mm256_permute2x128_si256(even, odd, 0x31);

                    _mm256_storeu_si256(reinterpret_cast<__m256i *>(output), out01);
                    _mm256_storeu_si256(reinterpret_cast<__m256i *>(output + 2), out23);
                    //            *output++ = result;

                    output += 4;

                    // Remember the old low part before addition
                    old_lo = coordinate_term_v.lo;
                    // Add low and high 64-bits separately
                    coordinate_term_v.lo = _mm256_add_epi64(coordinate_term_v.lo, offset2_v.lo);
                    coordinate_term_v.hi = _mm256_add_epi64(coordinate_term_v.hi, offset2_v.hi);
                    // Check if .lo have overflowed and propagate to .hi
                    carry_mask = _mm256_cmpgt_epi64(
                        _mm256_xor_si256(old_lo, sign),
                        _mm256_xor_si256(coordinate_term_v.lo, sign));
                    coordinate_term_v.hi = _mm256_sub_epi64(coordinate_term_v.hi, carry_mask);
                    //            coordinate_term = add128(coordinate_term, offset_4);
                }

                // Complete the remaining tail.
                u128 coordinate_term;
                coordinate_term.lo = static_cast<std::uint64_t>(_mm256_extract_epi64(coordinate_term_v.lo, 0));
                coordinate_term.hi = static_cast<std::uint64_t>(_mm256_extract_epi64(coordinate_term_v.hi, 0));

                for (; index_x < size_x_u; ++index_x)
                {
                    u128 result = coordinate_term;

                    result = xor128(result, shr128(result, s1));
                    result = mul128_fast(result, c1);

                    const u128 rotated = xor128(rotl128(result, r1), rotl128(result, r2));
                    result = xor128(result, rotated);

                    result = mul128_fast(result, c2);

                    result = xor128(result, shr128(result, s2));

                    *output++ = result;

                    coordinate_term = add128(coordinate_term, cx);
                }
                y_u = add128(y_u, u128{0, 1});
            }
            z_u = add128(z_u, u128{0, 1});
    }
    }
}
