#pragma once

#include <string>
#include <vector>

namespace rvg::num
{
    template <typename T>
    constexpr T sqr(T x) {
        return x * x;
    }

    double median(std::vector<double> values);

}