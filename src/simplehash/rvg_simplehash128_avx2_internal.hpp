#pragma once

#include "rvg_simplehash128_internal.hpp"
#include "common/rvg_avx2_math.hpp"

#include <immintrin.h>

namespace rvg::simplehash128
{
    struct avx2_u128
    {
        __m256i lo; // four low limbs
        __m256i hi; // four high limbs
    };

    using rvg::avx2::mullo_epi64;

    [[nodiscard]] inline avx2_u128 mullo_epi128(avx2_u128 a, avx2_u128 b) noexcept
    {
        const __m256i low_mask = _mm256_set1_epi64x(UINT32_MAX);

        const __m256i a_low_high = _mm256_srli_epi64(a.lo, 32);
        const __m256i b_low_high = _mm256_srli_epi64(b.lo, 32);

        const __m256i low_low = _mm256_mul_epu32(a.lo, b.lo);
        const __m256i low_high = _mm256_mul_epu32(a.lo, b_low_high);
        const __m256i high_low = _mm256_mul_epu32(a_low_high, b.lo);
        const __m256i high_high = _mm256_mul_epu32(a_low_high, b_low_high);

        __m256i middle = _mm256_srli_epi64(low_low, 32);
        middle = _mm256_add_epi64(middle, _mm256_and_si256(low_high, low_mask));
        middle = _mm256_add_epi64(middle, _mm256_and_si256(high_low, low_mask));

        avx2_u128 result;
        result.lo = _mm256_or_si256(
            _mm256_and_si256(low_low, low_mask),
            _mm256_slli_epi64(middle, 32));

        result.hi = _mm256_add_epi64(
            high_high,
            _mm256_add_epi64(
                _mm256_add_epi64(
                    _mm256_srli_epi64(low_high, 32),
                    _mm256_srli_epi64(high_low, 32)),
                _mm256_srli_epi64(middle, 32)));

        result.hi = _mm256_add_epi64(
            result.hi,
            _mm256_add_epi64(
                mullo_epi64(a.lo, b.hi),
                mullo_epi64(a.hi, b.lo)));

        return result;
    }
}
