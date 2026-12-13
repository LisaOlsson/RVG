#include "rvg_mixdimhash_internal.hpp"

#include "common/rvg_avx2_math.hpp"

#include <immintrin.h>
namespace rvg::mixdimhash
{
    void get_32b_values_1d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x)
    {
        if (size_x <= 0) {return;}

        std::uint32_t coordinate_term = (static_cast<std::uint32_t>(x) * static_cast<std::uint32_t>(cx_32b));
        const std::uint32_t seed_u = static_cast<std::uint32_t>(seed);

        const std::uint32_t size_x_u = static_cast<std::uint32_t>(size_x);

        const __m256i c1_v = _mm256_set1_epi32(static_cast<std::int32_t>(c1_32b));
        const __m256i c2_v = _mm256_set1_epi32(static_cast<std::int32_t>(c2_32b));
        const __m256i seed_u_v = _mm256_set1_epi32(static_cast<std::int32_t>(seed_u));
        const __m256i x_step = _mm256_set1_epi32(static_cast<std::int32_t>(cx_32b * 8));
        const __m256i x_offsets_a = _mm256_set_epi32(
            static_cast<std::int32_t>(cx_32b * 7),
            static_cast<std::int32_t>(cx_32b * 6),
            static_cast<std::int32_t>(cx_32b * 5),
            static_cast<std::int32_t>(cx_32b * 4),
            static_cast<std::int32_t>(cx_32b * 3),
            static_cast<std::int32_t>(cx_32b * 2),
            static_cast<std::int32_t>(cx_32b),
            0
        );
        

        __m256i coordinates_a = _mm256_add_epi32(
            _mm256_set1_epi32(static_cast<std::int32_t>(coordinate_term)),
            x_offsets_a
        );

        std::uint32_t index_x = 0;
        for (; index_x + 8 <= size_x_u; index_x += 8)
        {
            __m256i result_a = _mm256_xor_si256(coordinates_a, seed_u_v);

            __m256i result_a_1 = _mm256_srli_epi32(result_a, s1_32b);
            result_a_1 = _mm256_xor_si256(result_a, result_a_1);
            result_a = _mm256_mullo_epi32(result_a_1, c1_v);

            result_a_1 = _mm256_srli_epi32(result_a, s2_32b);
            result_a_1 = _mm256_xor_si256(result_a, result_a_1);
            result_a = _mm256_mullo_epi32(result_a_1, c2_v);

            result_a_1 = _mm256_srli_epi32(result_a, s3_32b);
            result_a = _mm256_xor_si256(result_a, result_a_1);

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    

            output += 8;
            coordinates_a = _mm256_add_epi32(coordinates_a, x_step);
        }

        coordinate_term += index_x * cx_32b;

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

    void get_64b_values_1d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x)
    {
        if (size_x <= 0) {return;}

        std::uint64_t coordinate_term = (static_cast<std::uint64_t>(x) * static_cast<std::uint64_t>(cx_64b));
        const std::uint64_t seed_u = static_cast<std::uint64_t>(seed);

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        const __m256i c1_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c1_64b));
        const __m256i c2_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c2_64b));
        const __m256i seed_u_v = _mm256_set1_epi64x(static_cast<std::int64_t>(seed_u));
        const __m256i x_step = _mm256_set1_epi64x(static_cast<std::int64_t>(cx_64b * 4));
        const __m256i x_offsets_a = _mm256_set_epi64x(
            static_cast<std::int64_t>(cx_64b * 3),
            static_cast<std::int64_t>(cx_64b * 2),
            static_cast<std::int64_t>(cx_64b),
            0
        );
        

        __m256i coordinates_a = _mm256_add_epi64(
            _mm256_set1_epi64x(static_cast<std::int64_t>(coordinate_term)),
            x_offsets_a
        );

        std::uint64_t index_x = 0;
        for (; index_x + 4 <= size_x_u; index_x += 4)
        {
            __m256i result_a = _mm256_xor_si256(coordinates_a, seed_u_v);

            __m256i result_a_1 = _mm256_srli_epi64(result_a, s1_64b);
            result_a_1 = _mm256_xor_si256(result_a, result_a_1);
            result_a = rvg::avx2::mullo_epi64(result_a_1, c1_v);

            result_a_1 = _mm256_srli_epi64(result_a, s2_64b);
            result_a_1 = _mm256_xor_si256(result_a, result_a_1);
            result_a = rvg::avx2::mullo_epi64(result_a_1, c2_v);

            result_a_1 = _mm256_srli_epi64(result_a, s3_64b);
            result_a = _mm256_xor_si256(result_a, result_a_1);

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    

            output += 4;
            coordinates_a = _mm256_add_epi64(coordinates_a, x_step);
        }

        coordinate_term += index_x * cx_64b;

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

    void get_32b_values_2d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y)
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


        const __m256i c1_v = _mm256_set1_epi32(static_cast<std::int32_t>(c1_32b));
        const __m256i c2_v = _mm256_set1_epi32(static_cast<std::int32_t>(c2_32b));
        const __m256i seed_u_v = _mm256_set1_epi32(static_cast<std::int32_t>(seed_u));
        const __m256i index_offsets = _mm256_set_epi32(7, 6, 5, 4, 3, 2, 1, 0);
        __m256i x_offsets_a = _mm256_mullo_epi32(index_offsets, _mm256_set1_epi32(static_cast<std::int32_t>(x_term)));

        for (std::uint32_t index_y = 0; index_y < size_y_u; ++index_y)
        {
            std::uint32_t coordinate_term = row_base;

            const __m256i x_step_v = _mm256_set1_epi32(static_cast<std::int32_t>(x_term * 8));

            __m256i coordinates_a = _mm256_add_epi32(
                _mm256_set1_epi32(static_cast<std::int32_t>(row_base)),
                x_offsets_a
            );

            std::uint32_t index_x = 0;
            for (; index_x + 8 <= size_x_u; index_x += 8)
            {
                __m256i result_a = _mm256_xor_si256(coordinates_a, seed_u_v);

                __m256i result_a_1 = _mm256_srli_epi32(result_a, s1_32b);
                result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                result_a = _mm256_mullo_epi32(result_a_1, c1_v);

                result_a_1 = _mm256_srli_epi32(result_a, s2_32b);
                result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                result_a = _mm256_mullo_epi32(result_a_1, c2_v);

                result_a_1 = _mm256_srli_epi32(result_a, s3_32b);
                result_a = _mm256_xor_si256(result_a, result_a_1);

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    

                output += 8;
                coordinates_a = _mm256_add_epi32(coordinates_a, x_step_v);
            }

            coordinate_term += index_x * x_term;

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
            // Advancing the row adds one lane index to each coordinate offset.
            x_offsets_a = _mm256_add_epi32(x_offsets_a, index_offsets);
        }

    }

    void get_64b_values_2d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y)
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


        const __m256i c1_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c1_64b));
        const __m256i c2_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c2_64b));
        const __m256i seed_u_v = _mm256_set1_epi64x(static_cast<std::int64_t>(seed_u));
        const __m256i index_offsets = _mm256_set_epi64x(3, 2, 1, 0);
        __m256i x_offsets_a = rvg::avx2::mullo_epi64(index_offsets, _mm256_set1_epi64x(static_cast<std::int64_t>(x_term)));

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y)
        {
            std::uint64_t coordinate_term = row_base;

            const __m256i x_step_v = _mm256_set1_epi64x(static_cast<std::int64_t>(x_term * 4));

            __m256i coordinates_a = _mm256_add_epi64(
                _mm256_set1_epi64x(static_cast<std::int64_t>(row_base)),
                x_offsets_a
            );

            std::uint64_t index_x = 0;
            for (; index_x + 4 <= size_x_u; index_x += 4)
            {
                __m256i result_a = _mm256_xor_si256(coordinates_a, seed_u_v);

                __m256i result_a_1 = _mm256_srli_epi64(result_a, s1_64b);
                result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                result_a = rvg::avx2::mullo_epi64(result_a_1, c1_v);

                result_a_1 = _mm256_srli_epi64(result_a, s2_64b);
                result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                result_a = rvg::avx2::mullo_epi64(result_a_1, c2_v);

                result_a_1 = _mm256_srli_epi64(result_a, s3_64b);
                result_a = _mm256_xor_si256(result_a, result_a_1);

                _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    

                output += 4;
                coordinates_a = _mm256_add_epi64(coordinates_a, x_step_v);
            }

            coordinate_term += index_x * x_term;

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
            // Advancing the row adds one lane index to each coordinate offset.
            x_offsets_a = _mm256_add_epi64(x_offsets_a, index_offsets);
        }

    }

    void get_32b_values_3d_avx2(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z)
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

        const __m256i c1_v = _mm256_set1_epi32(static_cast<std::int32_t>(c1_32b));
        const __m256i c2_v = _mm256_set1_epi32(static_cast<std::int32_t>(c2_32b));
        const __m256i seed_u_v = _mm256_set1_epi32(static_cast<std::int32_t>(seed_u));
        const __m256i index_offsets = _mm256_set_epi32(7, 6, 5, 4, 3, 2, 1, 0);
        __m256i x_offsets_start = _mm256_mullo_epi32(index_offsets, _mm256_set1_epi32(static_cast<std::int32_t>(x_term_start)));

        for (std::uint32_t index_z = 0; index_z < size_z_u; ++index_z)
        {
            std::uint32_t row_base = slice_base;
            std::uint32_t x_term = x_term_start;
            __m256i x_offsets_a = x_offsets_start;

            for (std::uint32_t index_y = 0; index_y < size_y_u; ++index_y)
            {
                std::uint32_t coordinate_term = row_base;

                const __m256i x_step_v = _mm256_set1_epi32(static_cast<std::int32_t>(x_term * 8));

                __m256i coordinates_a = _mm256_add_epi32(
                    _mm256_set1_epi32(static_cast<std::int32_t>(row_base)),
                    x_offsets_a
                );

                std::uint32_t index_x = 0;
                for (; index_x + 8 <= size_x_u; index_x += 8)
                {
                    __m256i result_a = _mm256_xor_si256(coordinates_a, seed_u_v);

                    __m256i result_a_1 = _mm256_srli_epi32(result_a, s1_32b);
                    result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                    result_a = _mm256_mullo_epi32(result_a_1, c1_v);

                    result_a_1 = _mm256_srli_epi32(result_a, s2_32b);
                    result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                    result_a = _mm256_mullo_epi32(result_a_1, c2_v);

                    result_a_1 = _mm256_srli_epi32(result_a, s3_32b);
                    result_a = _mm256_xor_si256(result_a, result_a_1);

                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    

                    output += 8;
                    coordinates_a = _mm256_add_epi32(coordinates_a, x_step_v);
                }

                coordinate_term += index_x * x_term;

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
                // Advancing the row adds one lane index to each coordinate offset.
                x_offsets_a = _mm256_add_epi32(x_offsets_a, index_offsets);
            }
            slice_base += slice_step;

            x_term_start += 1;
            x_offsets_start = _mm256_add_epi32(x_offsets_start, index_offsets);
            row_step += 1;
        }
    }

    void get_64b_values_3d_avx2(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z)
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

        const __m256i c1_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c1_64b));
        const __m256i c2_v = _mm256_set1_epi64x(static_cast<std::int64_t>(c2_64b));
        const __m256i seed_u_v = _mm256_set1_epi64x(static_cast<std::int64_t>(seed_u));
        const __m256i index_offsets = _mm256_set_epi64x(3, 2, 1, 0);
        __m256i x_offsets_start = rvg::avx2::mullo_epi64(index_offsets, _mm256_set1_epi64x(static_cast<std::int64_t>(x_term_start)));

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z)
        {
            std::uint64_t row_base = slice_base;
            std::uint64_t x_term = x_term_start;
            __m256i x_offsets_a = x_offsets_start;

            for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y)
            {
                std::uint64_t coordinate_term = row_base;

                const __m256i x_step_v = _mm256_set1_epi64x(static_cast<std::int64_t>(x_term * 4));

                __m256i coordinates_a = _mm256_add_epi64(
                    _mm256_set1_epi64x(static_cast<std::int64_t>(row_base)),
                    x_offsets_a
                );

                std::uint64_t index_x = 0;
                for (; index_x + 4 <= size_x_u; index_x += 4)
                {
                    __m256i result_a = _mm256_xor_si256(coordinates_a, seed_u_v);

                    __m256i result_a_1 = _mm256_srli_epi64(result_a, s1_64b);
                    result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                    result_a = rvg::avx2::mullo_epi64(result_a_1, c1_v);

                    result_a_1 = _mm256_srli_epi64(result_a, s2_64b);
                    result_a_1 = _mm256_xor_si256(result_a, result_a_1);
                    result_a = rvg::avx2::mullo_epi64(result_a_1, c2_v);

                    result_a_1 = _mm256_srli_epi64(result_a, s3_64b);
                    result_a = _mm256_xor_si256(result_a, result_a_1);

                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(output), result_a);                    

                    output += 4;
                    coordinates_a = _mm256_add_epi64(coordinates_a, x_step_v);
                }

                coordinate_term += index_x * x_term;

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
                // Advancing the row adds one lane index to each coordinate offset.
                x_offsets_a = _mm256_add_epi64(x_offsets_a, index_offsets);
            }
            slice_base += slice_step;

            x_term_start += 1;
            x_offsets_start = _mm256_add_epi64(x_offsets_start, index_offsets);
            row_step += 1;
        }

    }

}
