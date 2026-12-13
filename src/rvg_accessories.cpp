#include "rvg_accessories.hpp"

namespace rvg::accessory
{

    float to_float_unit(std::uint32_t value) noexcept {
        return static_cast<float>(value >> 8) * 0x1.0p-24f;
    }

    float to_float_signed_unit(std::uint32_t value) noexcept {
        return to_float_unit(value) * 2.0f - 1.0f;
    }


    double to_double_unit(std::uint32_t value) noexcept {
        return static_cast<double>(value) * 0x1.0p-32;
    }

    double to_double_signed_unit(std::uint32_t value) noexcept {
        return to_double_unit(value) * 2.0 - 1.0;
    }


    float to_float_unit(std::uint64_t value) noexcept {
        return static_cast<float>(value >> 40) * 0x1.0p-24f;
    }

    float to_float_signed_unit(std::uint64_t value) noexcept {
        return to_float_unit(value) * 2.0f - 1.0f;
    }


    double to_double_unit(std::uint64_t value) noexcept {
        return static_cast<double>(value >> 11) * 0x1.0p-53;
    }

    double to_double_signed_unit(std::uint64_t value) noexcept {
        return to_double_unit(value) * 2.0 - 1.0;
    }


    // Batch
    // uint32_t -> float
    void to_float_unit_values(
        float* output,
        const std::uint32_t* input,
        std::uint64_t size) noexcept {
        
        for (std::uint64_t i = 0; i < size; ++i) {
            output[i] =
                static_cast<float>(input[i] >> 8) * 0x1.0p-24f;
        }
    }

    void to_float_signed_unit_values(
        float* output,
        const std::uint32_t* input,
        std::uint64_t size) noexcept {

        for (std::uint64_t i = 0; i < size; ++i) {
            output[i] =
                static_cast<float>(input[i] >> 8) * 0x1.0p-23f - 1.0f;
        }

    }

    // uint64_t -> double
    void to_double_unit_values(
        double* output,
        const std::uint64_t* input,
        std::uint64_t size) noexcept {

        for (std::uint64_t i = 0; i < size; ++i) {
            output[i] =
                static_cast<double>(input[i] >> 11) * 0x1.0p-53;
        }
    }

    void to_double_signed_unit_values(
        double* output,
        const std::uint64_t* input,
        std::uint64_t size) noexcept {

        for (std::uint64_t i = 0; i < size; ++i) {
            output[i] =
                static_cast<double>(input[i] >> 11) * 0x1.0p-52 - 1.0f;
        }
    }
} // namespace rvg::accessories
