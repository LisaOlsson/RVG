#pragma once

#include <cstdint>

/*
unit         -> [0, 1)
signed_unit  -> [-1, 1)
*/

namespace rvg::accessory
{

    // Convert submitted generated random value into either unit or signed unit.
    [[nodiscard]] float to_float_unit(std::uint32_t value) noexcept;
    [[nodiscard]] float to_float_signed_unit(std::uint32_t value) noexcept;

    [[nodiscard]] double to_double_unit(std::uint32_t value) noexcept;
    [[nodiscard]] double to_double_signed_unit(std::uint32_t value) noexcept;

    [[nodiscard]] float to_float_unit(std::uint64_t value) noexcept;
    [[nodiscard]] float to_float_signed_unit(std::uint64_t value) noexcept;

    [[nodiscard]] double to_double_unit(std::uint64_t value) noexcept;
    [[nodiscard]] double to_double_signed_unit(std::uint64_t value) noexcept;

    // Batch
    // uint32_t -> float
    void to_float_unit_values(
        float* output,
        const std::uint32_t* input,
        std::uint64_t value_count) noexcept;

    void to_float_signed_unit_values(
        float* output,
        const std::uint32_t* input,
        std::uint64_t value_count) noexcept;


    // uint64_t -> double
    void to_double_unit_values(
        double* output,
        const std::uint64_t* input,
        std::uint64_t value_count) noexcept;

    void to_double_signed_unit_values(
        double* output,
        const std::uint64_t* input,
        std::uint64_t value_count) noexcept;

} // end namespace rvg::accessory