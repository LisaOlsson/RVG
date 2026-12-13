#include "rvg_mixdimhash_internal.hpp"

namespace rvg::mixdimhash
{
    void get_32b_values_1d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x)
    {
        if (size_x <= 0) {return;}

        std::uint32_t coordinate_term = (static_cast<std::uint32_t>(x) * static_cast<std::uint32_t>(cx_32b));
        const std::uint32_t seed_u = static_cast<std::uint32_t>(seed);

        const std::uint32_t size_x_u = static_cast<std::uint32_t>(size_x);

        std::uint32_t index_x = 0;
        for (; index_x + 4 <= size_x_u; index_x += 4)
        {
            std::uint32_t result_1 = coordinate_term ^ seed_u;
            std::uint32_t result_2 = (coordinate_term + cx_32b) ^ seed_u;
            std::uint32_t result_3 = (coordinate_term + cx_32b * 2) ^ seed_u;
            std::uint32_t result_4 = (coordinate_term + cx_32b * 3) ^ seed_u;

            result_1 = (result_1 ^ (result_1 >> s1_32b)) * c1_32b;
            result_2 = (result_2 ^ (result_2 >> s1_32b)) * c1_32b;
            result_3 = (result_3 ^ (result_3 >> s1_32b)) * c1_32b;
            result_4 = (result_4 ^ (result_4 >> s1_32b)) * c1_32b;

            result_1 = (result_1 ^ (result_1 >> s2_32b)) * c2_32b;
            result_2 = (result_2 ^ (result_2 >> s2_32b)) * c2_32b;
            result_3 = (result_3 ^ (result_3 >> s2_32b)) * c2_32b;
            result_4 = (result_4 ^ (result_4 >> s2_32b)) * c2_32b;

            result_1 = result_1 ^ (result_1 >> s3_32b);
            result_2 = result_2 ^ (result_2 >> s3_32b);
            result_3 = result_3 ^ (result_3 >> s3_32b);
            result_4 = result_4 ^ (result_4 >> s3_32b);

            output[0] = result_1;
            output[1] = result_2;
            output[2] = result_3;
            output[3] = result_4;

            output += 4;
            coordinate_term += cx_32b * 4;
        }

        for (; index_x < size_x_u; ++index_x)
        {
            std::uint32_t result = coordinate_term ^ seed_u;

            result = (result ^ (result >> s1_32b)) * c1_32b;
            result = (result ^ (result >> s2_32b)) * c2_32b;
            result = result ^ (result >> s3_32b);

            *output++ = result;
            coordinate_term += cx_32b;
        }
    }

    void get_64b_values_1d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x)
    {
        if (size_x <= 0) {return;}

        std::uint64_t coordinate_term = (static_cast<std::uint64_t>(x) * static_cast<std::uint64_t>(cx_64b));
        const std::uint64_t seed_u = static_cast<std::uint64_t>(seed);

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        std::uint64_t index_x = 0;
        for (; index_x + 2 <= size_x_u; index_x += 2)
        {
            std::uint64_t result_1 = coordinate_term ^ seed_u;
            std::uint64_t result_2 = (coordinate_term + cx_64b) ^ seed_u;

            result_1 = (result_1 ^ (result_1 >> s1_64b)) * c1_64b;
            result_2 = (result_2 ^ (result_2 >> s1_64b)) * c1_64b;

            result_1 = (result_1 ^ (result_1 >> s2_64b)) * c2_64b;
            result_2 = (result_2 ^ (result_2 >> s2_64b)) * c2_64b;

            result_1 = result_1 ^ (result_1 >> s3_64b);
            result_2 = result_2 ^ (result_2 >> s3_64b);

            output[0] = result_1;
            output[1] = result_2;

            output += 2;
            coordinate_term += cx_64b * 2;
        }

        for (; index_x < size_x_u; ++index_x)
        {
            std::uint64_t result = coordinate_term ^ seed_u;

            result = (result ^ (result >> s1_64b)) * c1_64b;
            result = (result ^ (result >> s2_64b)) * c2_64b;
            result = result ^ (result >> s3_64b);

            *output++ = result;
            coordinate_term += cx_64b;
        }
    }

    void get_32b_values_2d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y)
    {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}

        const std::uint32_t seed_u = static_cast<std::uint32_t>(seed);

        const std::uint32_t size_x_u = static_cast<std::uint32_t>(size_x);
        const std::uint32_t size_y_u = static_cast<std::uint32_t>(size_y);

        const std::uint32_t x_u = static_cast<std::uint32_t>(x);
        std::uint32_t y_u = static_cast<std::uint32_t>(y);

        std::uint32_t x_term = cx_32b + y_u;
        std::uint32_t row_base = x_u * x_term + y_u * cy_32b;
        const std::uint32_t row_step = x_u + cy_32b;

        for (std::uint32_t index_y = 0; index_y < size_y_u; ++index_y)
        {
            std::uint32_t coordinate_term = row_base;

            std::uint32_t index_x = 0;
            for (; index_x + 4 <= size_x_u; index_x += 4)
            {
                std::uint32_t result_1 = coordinate_term ^ seed_u;
                std::uint32_t result_2 = (coordinate_term + x_term) ^ seed_u;
                std::uint32_t result_3 = (coordinate_term + x_term * 2) ^ seed_u;
                std::uint32_t result_4 = (coordinate_term + x_term * 3) ^ seed_u;

                result_1 = (result_1 ^ (result_1 >> s1_32b)) * c1_32b;
                result_2 = (result_2 ^ (result_2 >> s1_32b)) * c1_32b;
                result_3 = (result_3 ^ (result_3 >> s1_32b)) * c1_32b;
                result_4 = (result_4 ^ (result_4 >> s1_32b)) * c1_32b;

                result_1 = (result_1 ^ (result_1 >> s2_32b)) * c2_32b;
                result_2 = (result_2 ^ (result_2 >> s2_32b)) * c2_32b;
                result_3 = (result_3 ^ (result_3 >> s2_32b)) * c2_32b;
                result_4 = (result_4 ^ (result_4 >> s2_32b)) * c2_32b;

                result_1 = result_1 ^ (result_1 >> s3_32b);
                result_2 = result_2 ^ (result_2 >> s3_32b);
                result_3 = result_3 ^ (result_3 >> s3_32b);
                result_4 = result_4 ^ (result_4 >> s3_32b);

                output[0] = result_1;
                output[1] = result_2;
                output[2] = result_3;
                output[3] = result_4;

                output += 4;
                coordinate_term += x_term * 4;
            }

            for (; index_x < size_x_u; ++index_x)
            {
                std::uint32_t result = coordinate_term ^ seed_u;

                result = (result ^ (result >> s1_32b)) * c1_32b;
                result = (result ^ (result >> s2_32b)) * c2_32b;
                result = result ^ (result >> s3_32b);

                *output++ = result;
                coordinate_term += x_term;
            }
            row_base += row_step;
            x_term += 1;
        }
    }

    void get_64b_values_2d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y)
    {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}

        const std::uint64_t seed_u = static_cast<std::uint64_t>(seed);

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        const std::uint64_t x_u = static_cast<std::uint64_t>(x);
        std::uint64_t y_u = static_cast<std::uint64_t>(y);

        std::uint64_t x_term = cx_64b + y_u;
        std::uint64_t row_base = x_u * x_term + y_u * cy_64b;
        const std::uint64_t row_step = x_u + cy_64b;

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y)
        {
            std::uint64_t coordinate_term = row_base;

            std::uint64_t index_x = 0;
            for (; index_x + 2 <= size_x_u; index_x += 2)
            {
                std::uint64_t result_1 = coordinate_term ^ seed_u;
                std::uint64_t result_2 = (coordinate_term + x_term) ^ seed_u;

                result_1 = (result_1 ^ (result_1 >> s1_64b)) * c1_64b;
                result_2 = (result_2 ^ (result_2 >> s1_64b)) * c1_64b;

                result_1 = (result_1 ^ (result_1 >> s2_64b)) * c2_64b;
                result_2 = (result_2 ^ (result_2 >> s2_64b)) * c2_64b;

                result_1 = result_1 ^ (result_1 >> s3_64b);
                result_2 = result_2 ^ (result_2 >> s3_64b);

                output[0] = result_1;
                output[1] = result_2;

                output += 2;
                coordinate_term += x_term * 2;
            }

            for (; index_x < size_x_u; ++index_x)
            {
                std::uint64_t result = coordinate_term ^ seed_u;

                result = (result ^ (result >> s1_64b)) * c1_64b;
                result = (result ^ (result >> s2_64b)) * c2_64b;
                result = result ^ (result >> s3_64b);

                *output++ = result;
                coordinate_term += x_term;
            }
            row_base += row_step;
            x_term += 1;
        }
    }

    void get_32b_values_3d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z)
    {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint32_t seed_u = static_cast<std::uint32_t>(seed);

        const std::uint32_t size_x_u = static_cast<std::uint32_t>(size_x);
        const std::uint32_t size_y_u = static_cast<std::uint32_t>(size_y);
        const std::uint32_t size_z_u = static_cast<std::uint32_t>(size_z);

        const std::uint32_t x_u = static_cast<std::uint32_t>(x);
        const std::uint32_t y_start = static_cast<std::uint32_t>(y);
        const std::uint32_t z_start = static_cast<std::uint32_t>(z);

        std::uint32_t x_term_start = cx_32b + y_start + z_start;
        std::uint32_t slice_base = x_u * x_term_start + y_start * (cy_32b + z_start) + z_start * cz_32b;
        std::uint32_t row_step = x_u + cy_32b + z_start;
        const std::uint32_t slice_step = x_u + y_start + cz_32b;

        for (std::uint32_t index_z = 0; index_z < size_z_u; ++index_z)
        {
            std::uint32_t row_base = slice_base;
            std::uint32_t x_term = x_term_start;

            for (std::uint32_t index_y = 0; index_y < size_y_u; ++index_y)
            {
                std::uint32_t coordinate_term = row_base;

                std::uint32_t index_x = 0;
                for (; index_x + 4 <= size_x_u; index_x += 4)
                {
                    std::uint32_t result_1 = coordinate_term ^ seed_u;
                    std::uint32_t result_2 = (coordinate_term + x_term) ^ seed_u;
                    std::uint32_t result_3 = (coordinate_term + x_term * 2) ^ seed_u;
                    std::uint32_t result_4 = (coordinate_term + x_term * 3) ^ seed_u;

                    result_1 = (result_1 ^ (result_1 >> s1_32b)) * c1_32b;
                    result_2 = (result_2 ^ (result_2 >> s1_32b)) * c1_32b;
                    result_3 = (result_3 ^ (result_3 >> s1_32b)) * c1_32b;
                    result_4 = (result_4 ^ (result_4 >> s1_32b)) * c1_32b;

                    result_1 = (result_1 ^ (result_1 >> s2_32b)) * c2_32b;
                    result_2 = (result_2 ^ (result_2 >> s2_32b)) * c2_32b;
                    result_3 = (result_3 ^ (result_3 >> s2_32b)) * c2_32b;
                    result_4 = (result_4 ^ (result_4 >> s2_32b)) * c2_32b;

                    result_1 = result_1 ^ (result_1 >> s3_32b);
                    result_2 = result_2 ^ (result_2 >> s3_32b);
                    result_3 = result_3 ^ (result_3 >> s3_32b);
                    result_4 = result_4 ^ (result_4 >> s3_32b);

                    output[0] = result_1;
                    output[1] = result_2;
                    output[2] = result_3;
                    output[3] = result_4;

                    output += 4;
                    coordinate_term += x_term * 4;
                }

                for (; index_x < size_x_u; ++index_x)
                {
                    std::uint32_t result = coordinate_term ^ seed_u;

                    result = (result ^ (result >> s1_32b)) * c1_32b;
                    result = (result ^ (result >> s2_32b)) * c2_32b;
                    result = result ^ (result >> s3_32b);

                    *output++ = result;
                    coordinate_term += x_term;
                }
                row_base += row_step;
                x_term += 1;
            }
            slice_base += slice_step;

            x_term_start += 1;
            row_step += 1;
        }
    }

    void get_64b_values_3d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z)
    {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint64_t seed_u = static_cast<std::uint64_t>(seed);

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);

        const std::uint64_t x_u = static_cast<std::uint64_t>(x);
        const std::uint64_t y_start = static_cast<std::uint64_t>(y);
        const std::uint64_t z_start = static_cast<std::uint64_t>(z);

        std::uint64_t x_term_start = cx_64b + y_start + z_start;
        std::uint64_t slice_base = x_u * x_term_start + y_start * (cy_64b + z_start) + z_start * cz_64b;
        std::uint64_t row_step = x_u + cy_64b + z_start;
        const std::uint64_t slice_step = x_u + y_start + cz_64b;

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z)
        {
            std::uint64_t row_base = slice_base;
            std::uint64_t x_term = x_term_start;

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y)
            {
                std::uint64_t coordinate_term = row_base;

                std::uint64_t index_x = 0;
                for (; index_x + 2 <= size_x_u; index_x += 2)
                {
                    std::uint64_t result_1 = coordinate_term ^ seed_u;
                    std::uint64_t result_2 = (coordinate_term + x_term) ^ seed_u;

                    result_1 = (result_1 ^ (result_1 >> s1_64b)) * c1_64b;
                    result_2 = (result_2 ^ (result_2 >> s1_64b)) * c1_64b;

                    result_1 = (result_1 ^ (result_1 >> s2_64b)) * c2_64b;
                    result_2 = (result_2 ^ (result_2 >> s2_64b)) * c2_64b;

                    result_1 = result_1 ^ (result_1 >> s3_64b);
                    result_2 = result_2 ^ (result_2 >> s3_64b);

                    output[0] = result_1;
                    output[1] = result_2;
                    
                    output += 2;
                    coordinate_term += x_term * 2;
                }

                for (; index_x < size_x_u; ++index_x)
                {
                    std::uint64_t result = coordinate_term ^ seed_u;

                    result = (result ^ (result >> s1_64b)) * c1_64b;
                    result = (result ^ (result >> s2_64b)) * c2_64b;
                    result = result ^ (result >> s3_64b);

                    *output++ = result;
                    coordinate_term += x_term;
                }
                row_base += row_step;
                x_term += 1;
            }
            slice_base += slice_step;

            x_term_start += 1;
            row_step += 1;
        }
    }

}
