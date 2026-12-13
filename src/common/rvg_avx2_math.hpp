#pragma once

#include <cstdint>
#include <immintrin.h>

namespace rvg::avx2
{

// Old mullo_epi64 implementation kept for reference.
/*[[nodiscard]] inline __m256i mullo_epi64_reference(__m256i a, __m256i b) noexcept
{
    const __m256i low_low = _mm256_mul_epu32(a, b);

    const __m256i a_high = _mm256_srli_epi64(a, 32);
    const __m256i b_high = _mm256_srli_epi64(b, 32);

    const __m256i low_high = _mm256_mul_epu32(a, b_high);
    const __m256i high_low = _mm256_mul_epu32(a_high, b);

    const __m256i cross = _mm256_add_epi64(low_high, high_low);

    return _mm256_add_epi64(low_low, _mm256_slli_epi64(cross, 32));
}*/

[[nodiscard]] inline __m256i mullo_epi64(__m256i a, __m256i b) noexcept
{
    // Full 32x32 -> 64 product for the low halves.
    const __m256i low_low = _mm256_mul_epu32(a, b);

    // Swap the low/high 32-bit halves inside every 64-bit lane of b.
    const __m256i b_swapped = _mm256_shuffle_epi32(b, _MM_SHUFFLE(2, 3, 0, 1));

    // Eight low-32 products:
    // even dwords = a_lo * b_hi
    // odd  dwords = a_hi * b_lo
    const __m256i cross = _mm256_mullo_epi32(a, b_swapped);

    // Swap adjacent dwords so each cross term meets its partner.
    const __m256i cross_swapped = _mm256_shuffle_epi32(cross, _MM_SHUFFLE(2, 3, 0, 1));

    // Addition modulo 2^32 is exactly what we need.
    const __m256i cross_sum = _mm256_add_epi32(cross, cross_swapped);

    return _mm256_add_epi64(low_low, _mm256_slli_epi64(cross_sum, 32));
}

// Previous fixed-multiplier helper kept for reference beside the active helper.
/*template <std::uint64_t multiplier>
[[nodiscard]] inline __m256i mullo_epi64_const_reference(__m256i value) noexcept
{
    constexpr std::uint32_t multiplier_low =
        static_cast<std::uint32_t>(multiplier);

    constexpr std::uint32_t multiplier_high =
        static_cast<std::uint32_t>(multiplier >> 32);

    const __m256i low_product = _mm256_mul_epu32(
        value,
        _mm256_set1_epi32(static_cast<std::int32_t>(multiplier_low)));

    const __m256i cross_multiplier = _mm256_set1_epi64x(
        static_cast<std::int64_t>(
            (static_cast<std::uint64_t>(multiplier_low) << 32)
            | multiplier_high));

    __m256i cross = _mm256_mullo_epi32(value, cross_multiplier);
    cross = _mm256_add_epi32(
        cross,
        _mm256_shuffle_epi32(cross, _MM_SHUFFLE(2, 3, 0, 1)));
    cross = _mm256_slli_epi64(cross, 32);

    return _mm256_add_epi64(low_product, cross);
}*/

template <std::uint64_t multiplier>
[[nodiscard]] inline __m256i mullo_epi64_const(__m256i value) noexcept
{
    constexpr std::uint32_t multiplier_low = static_cast<std::uint32_t>(multiplier);

    constexpr std::uint32_t multiplier_high = static_cast<std::uint32_t>(multiplier >> 32);

    const __m256i low_product = _mm256_mul_epu32(value, _mm256_set1_epi32(static_cast<std::int32_t>(multiplier_low)));

    const __m256i cross_multiplier = _mm256_set1_epi64x(static_cast<std::int64_t>((static_cast<std::uint64_t>(multiplier_low) << 32) | multiplier_high));

    __m256i cross = _mm256_mullo_epi32(value, cross_multiplier);
    cross = _mm256_add_epi32(cross, _mm256_shuffle_epi32(cross, _MM_SHUFFLE(2, 3, 0, 1)));
    cross = _mm256_slli_epi64(cross, 32);

    return _mm256_add_epi64(low_product, cross);
}

} // namespace rvg::avx2
