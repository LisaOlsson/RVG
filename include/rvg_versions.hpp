#pragma once

#include <cstdint>

namespace rvg
{
    struct Version {
        std::uint32_t major;
        std::uint32_t minor;
        std::uint32_t patch;
    };

    namespace versions
    {
        inline constexpr Version rvg            {0, 1, 0};

        inline constexpr Version simplehash32   {1, 0, 0};
        inline constexpr Version simplehash64   {1, 0, 0};
        inline constexpr Version simplehash128  {0, 1, 0};

        inline constexpr Version mixdimhash32   {0, 1, 0};
        inline constexpr Version mixdimhash64   {0, 1, 0};

        inline constexpr Version xxh32          {1, 0, 0};
        inline constexpr Version xxh64          {1, 0, 0};
    }
}