#pragma once

#include <cstdint>
#include <array>
#include <span>

namespace rvg::stateful::simplehash {

    enum class WrapPolicy {
        WrapAround,
        IncreaseNextDimension,
        IncreaseSeed
    };

    struct Rvg32bState {
        std::uint32_t dimensions = 1;
        std::uint32_t effective_dims = dimensions;
        std::uint32_t seed = 0;

        std::uint32_t advance_policy = 1;
        std::array<std::uint32_t, 16> coords = {0};

        WrapPolicy wrap_policy = WrapPolicy::IncreaseNextDimension;
        std::uint32_t wraps = 0;

        Rvg32bState() = default;
    };

    struct Rvg64bState {
        std::uint64_t dimensions = 1;
        std::uint64_t effective_dims = dimensions;
        std::uint64_t seed = 0;

        std::uint64_t advance_policy = 1;
        std::array<std::uint64_t, 16> coords = {0};

        WrapPolicy wrap_policy = WrapPolicy::IncreaseNextDimension;
        std::uint64_t wraps = 0;

        Rvg64bState() = default;
    };


    void set_dimensions(Rvg32bState &state, std::uint32_t dimensions);
    void set_seed(Rvg32bState &state, std::uint32_t seed);
    void set_origin(Rvg32bState &state, std::span<const std::int32_t> coords);
    void set_wrap_policy(Rvg32bState &state, WrapPolicy policy);
    void set_advance_policy(Rvg32bState &state, std::uint32_t policy);

    void set_dimensions(Rvg64bState &state, std::uint64_t dimensions);
    void set_seed(Rvg64bState &state, std::uint64_t seed);
    void set_origin(Rvg64bState &state, std::span<const std::int64_t> coords);
    void set_wrap_policy(Rvg64bState &state, WrapPolicy policy);
    void set_advance_policy(Rvg64bState &state, std::uint64_t policy);

    std::uint32_t next_32b_value(Rvg32bState &state);
    std::uint64_t next_64b_value(Rvg64bState &state);

    void next_32b_values(Rvg32bState &state, std::uint32_t* output, std::int32_t count);
    void next_64b_values(Rvg64bState &state, std::uint64_t* output, std::int64_t count);

    void skip_32b_value(Rvg32bState &state);
    void skip_64b_value(Rvg64bState &state);

    void skip_32b_values(Rvg32bState &state, std::int32_t count);
    void skip_64b_values(Rvg64bState &state, std::int64_t count);

} // namespace rvg::stateful::simplehash