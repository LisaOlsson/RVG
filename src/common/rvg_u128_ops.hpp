#pragma once

#include "rvg_simplehash128.hpp"

#if defined(_MSC_VER) && defined(_M_X64)
    #include <intrin.h>
#endif

namespace rvg::simplehash128
{

[[nodiscard]] inline u128 add128(u128 a, u128 b) noexcept
{
    u128 r;

    r.lo = a.lo + b.lo;
    r.hi = a.hi + b.hi + (r.lo < a.lo);

    return r;
}

// Requires 0 < n && n < 64.
[[nodiscard]] inline u128 rotl128(u128 x, std::uint32_t n) noexcept
{
    u128 r;

    r.lo = (x.lo << n) | (x.hi >> (64 - n));
    r.hi = (x.hi << n) | (x.lo >> (64 - n));

    return r;
}

// Requires 0 < n && n < 64.
[[nodiscard]] inline u128 shr128(u128 x, std::uint32_t n) noexcept
{
    u128 r;

    r.lo = (x.lo >> n) | (x.hi << (64 - n));
    r.hi = x.hi >> n;

    return r;
}

// Requires 0 < n && n < 64.
[[nodiscard]] inline u128 shl128(u128 x, std::uint32_t n) noexcept
{
    u128 r;

    r.lo = x.lo << n;
    r.hi = (x.hi << n) | (x.lo >> (64 - n));

    return r;
}

[[nodiscard]] inline u128 xor128(u128 a, u128 b) noexcept
{
    u128 r;
    r.hi = a.hi ^ b.hi;
    r.lo = a.lo ^ b.lo;
    return r;
}

[[nodiscard]] inline u128 mul128(u128 a, u128 b) noexcept
{
    u128 r;

#if defined(_MSC_VER) && defined(_M_X64)
    std::uint64_t product_hi;

    r.lo = ::_umul128(a.lo, b.lo, &product_hi);

    r.hi = product_hi + a.lo * b.hi + a.hi * b.lo;

    return r;
#elif defined(__SIZEOF_INT128__)
    __uint128_t product = static_cast<__uint128_t>(a.lo) * b.lo;
    product += (static_cast<__uint128_t>(a.lo) * b.hi) << 64;
    product += (static_cast<__uint128_t>(a.hi) * b.lo) << 64;

    r.lo = static_cast<std::uint64_t>(product);
    r.hi = static_cast<std::uint64_t>(product >> 64);

    return r;
#else
    #error "mul128 is not implemented for this platform"
#endif
}

[[nodiscard]] inline u128 mul128_fast(u128 a, u128 b) noexcept
{
    return {
        a.lo * b.hi,
        a.hi * b.lo};
}

} // namespace rvg::simplehash128
