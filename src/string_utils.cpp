#include "string_utils.hpp"

#include <algorithm>
#include <cctype>

namespace rvg::string
{
    std::string to_lower(std::string value)
    {
        std::transform(
            value.begin(),
            value.end(),
            value.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::tolower(c));
            }
        );

        return value;
    }

    std::string to_upper(std::string value)
    {
        std::transform(
            value.begin(),
            value.end(),
            value.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::toupper(c));
            }
        );

        return value;
    }
} // namespace rvg::string
