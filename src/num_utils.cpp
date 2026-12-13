
#include "num_utils.hpp"

#include <algorithm>
#include <cstdint>


namespace rvg::num
{

    double median(std::vector<double> values) {
        std::sort(values.begin(), values.end());

        const std::size_t n = values.size();

        if (n % 2 == 0) {
            return (values[n / 2 - 1] + values[n / 2]) / 2.0;
        }

        return values[n / 2];
    }


    constexpr std::uint32_t rotl32(std::uint32_t value, unsigned int shift) {
        shift &= 31u;
        return (value << shift) | (value >> ((32u - shift) & 31u));
    }

    constexpr std::uint64_t rotl64(std::uint64_t value, unsigned int shift) {
        shift &= 63u;
        return (value << shift) | (value >> ((64u - shift) & 63u));
    }

} // namespace rvg::num