#include "rvg_simplehash_internal.hpp"

namespace rvg::simplehash
{

    // Batch get functions!
    void get_32b_values_1d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t size_x) {
        if (size_x <= 0) {return;}

        const std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        std::uint32_t x_term = static_cast<std::uint32_t>(x) * cx_32b;

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        std::uint64_t index_x = 0;
        for(; index_x + 4 <= size_x_u; index_x += 4) {
            std::uint32_t x_term_2 = x_term + cx_32b;
            std::uint32_t x_term_3 = x_term + cx_32b * 2;
            std::uint32_t x_term_4 = x_term + cx_32b * 3;

            std::uint32_t result_1 = x_term ^ mixed_seed;
            std::uint32_t result_2 = x_term_2 ^ mixed_seed;
            std::uint32_t result_3 = x_term_3 ^ mixed_seed;
            std::uint32_t result_4 = x_term_4 ^ mixed_seed;

            result_1 = (result_1 << s1_32b) | (result_1 >> (32 - s1_32b));
            result_2 = (result_2 << s1_32b) | (result_2 >> (32 - s1_32b));
            result_3 = (result_3 << s1_32b) | (result_3 >> (32 - s1_32b));
            result_4 = (result_4 << s1_32b) | (result_4 >> (32 - s1_32b));

            result_1 *= c1_32b;
            result_2 *= c1_32b;
            result_3 *= c1_32b;
            result_4 *= c1_32b;

            result_1 ^= result_1 << s2_32b;
            result_2 ^= result_2 << s2_32b;
            result_3 ^= result_3 << s2_32b;
            result_4 ^= result_4 << s2_32b;

            result_1 += x_term + (x_term >> inj_32b);
            result_2 += x_term_2 + (x_term_2 >> inj_32b);
            result_3 += x_term_3 + (x_term_3 >> inj_32b);
            result_4 += x_term_4 + (x_term_4 >> inj_32b);


            result_1 ^= result_1 >> s3_32b;
            result_2 ^= result_2 >> s3_32b;
            result_3 ^= result_3 >> s3_32b;
            result_4 ^= result_4 >> s3_32b;

            result_1 += c2_32b;
            result_2 += c2_32b;
            result_3 += c2_32b;
            result_4 += c2_32b;

            result_1 ^= result_1 >> s4_32b;
            result_2 ^= result_2 >> s4_32b;
            result_3 ^= result_3 >> s4_32b;
            result_4 ^= result_4 >> s4_32b;

            result_1 *= c3_32b;
            result_2 *= c3_32b;
            result_3 *= c3_32b;
            result_4 *= c3_32b;

            result_1 ^= result_1 >> s5_32b;
            result_2 ^= result_2 >> s5_32b;
            result_3 ^= result_3 >> s5_32b;
            result_4 ^= result_4 >> s5_32b;


            output[0] = result_1;
            output[1] = result_2;
            output[2] = result_3;
            output[3] = result_4;

            output += 4;
            x_term += cx_32b * 4;
        }


        for(; index_x < size_x_u; ++index_x) {
            std::uint32_t result = x_term ^ mixed_seed;

            result = finalize32(result, x_term);

            *output++ = result;
            x_term += cx_32b;
        }
    };

    void get_64b_values_1d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t size_x) {
        if (size_x <= 0) {return;}

        const std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        std::uint64_t x_term = static_cast<std::uint64_t>(x) * cx_64b;

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);

        std::uint64_t index_x = 0;
        for(; index_x + 2 <= size_x_u; index_x += 2) {
            std::uint64_t x_term_2 = x_term + cx_64b;

            std::uint64_t result_1 = x_term ^ mixed_seed;
            std::uint64_t result_2 = x_term_2 ^ mixed_seed;

            result_1 = (result_1 << s1_64b) | (result_1 >> (64 - s1_64b));
            result_2 = (result_2 << s1_64b) | (result_2 >> (64 - s1_64b));

            result_1 *= c1_64b;
            result_2 *= c1_64b;

            result_1 ^= result_1 << s2_64b;
            result_2 ^= result_2 << s2_64b;

            result_1 += x_term + (x_term >> inj_64b);
            result_2 += x_term_2 + (x_term_2 >> inj_64b);


            result_1 ^= result_1 >> s3_64b;
            result_2 ^= result_2 >> s3_64b;

            result_1 += c2_64b;
            result_2 += c2_64b;

            result_1 ^= result_1 >> s4_64b;
            result_2 ^= result_2 >> s4_64b;

            result_1 *= c3_64b;
            result_2 *= c3_64b;

            result_1 ^= result_1 >> s5_64b;
            result_2 ^= result_2 >> s5_64b;


            output[0] = result_1;
            output[1] = result_2;

            output += 2;
            x_term += cx_64b * 2;
        }


        for(; index_x < size_x_u; ++index_x) {
            std::uint64_t result = x_term ^ mixed_seed;

            result = finalize64(result, x_term);

            *output++ = result;
            x_term += cx_64b;
        }
    };


    void get_32b_values_2d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t size_x, std::int32_t size_y) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}

        const std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        const std::uint32_t x_term = static_cast<std::uint32_t>(x) * cx_32b;
        
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        std::uint32_t y_u = static_cast<std::uint32_t>(y);

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            const std::uint32_t mix_term = axis32(y_u, cy_32b);
            std::uint32_t coordinate_term = x_term;

            std::uint64_t index_x = 0;
            for(; index_x + 4 <= size_x_u; index_x += 4) {
                std::uint32_t coordinate_term_2 = coordinate_term + cx_32b;
                std::uint32_t coordinate_term_3 = coordinate_term + cx_32b * 2;
                std::uint32_t coordinate_term_4 = coordinate_term + cx_32b * 3;

                std::uint32_t result_1 = coordinate_term ^ mixed_seed;
                std::uint32_t result_2 = coordinate_term_2 ^ mixed_seed;
                std::uint32_t result_3 = coordinate_term_3 ^ mixed_seed;
                std::uint32_t result_4 = coordinate_term_4 ^ mixed_seed;

                result_1 ^= mix_term;
                result_2 ^= mix_term;
                result_3 ^= mix_term;
                result_4 ^= mix_term;

                result_1 = (result_1 << s1_32b) | (result_1 >> (32 - s1_32b));
                result_2 = (result_2 << s1_32b) | (result_2 >> (32 - s1_32b));
                result_3 = (result_3 << s1_32b) | (result_3 >> (32 - s1_32b));
                result_4 = (result_4 << s1_32b) | (result_4 >> (32 - s1_32b));

                result_1 *= c1_32b;
                result_2 *= c1_32b;
                result_3 *= c1_32b;
                result_4 *= c1_32b;

                result_1 ^= result_1 << s2_32b;
                result_2 ^= result_2 << s2_32b;
                result_3 ^= result_3 << s2_32b;
                result_4 ^= result_4 << s2_32b;

                result_1 += coordinate_term + (coordinate_term >> inj_32b);
                result_2 += coordinate_term_2 + (coordinate_term_2 >> inj_32b);
                result_3 += coordinate_term_3 + (coordinate_term_3 >> inj_32b);
                result_4 += coordinate_term_4 + (coordinate_term_4 >> inj_32b);


                result_1 ^= result_1 >> s3_32b;
                result_2 ^= result_2 >> s3_32b;
                result_3 ^= result_3 >> s3_32b;
                result_4 ^= result_4 >> s3_32b;

                result_1 += c2_32b;
                result_2 += c2_32b;
                result_3 += c2_32b;
                result_4 += c2_32b;

                result_1 ^= result_1 >> s4_32b;
                result_2 ^= result_2 >> s4_32b;
                result_3 ^= result_3 >> s4_32b;
                result_4 ^= result_4 >> s4_32b;

                result_1 *= c3_32b;
                result_2 *= c3_32b;
                result_3 *= c3_32b;
                result_4 *= c3_32b;

                result_1 ^= result_1 >> s5_32b;
                result_2 ^= result_2 >> s5_32b;
                result_3 ^= result_3 >> s5_32b;
                result_4 ^= result_4 >> s5_32b;

                output[0] = result_1;
                output[1] = result_2;
                output[2] = result_3;
                output[3] = result_4;

                output += 4;
                coordinate_term = coordinate_term_4 + cx_32b;
            }


            for(; index_x < size_x_u; ++index_x) {
                std::uint32_t result = coordinate_term ^ mixed_seed;

                result ^= mix_term;
                result = finalize32(result, coordinate_term);

                *output++ = result;
                coordinate_term += cx_32b;
            }

            ++y_u;
        }
    };

    void get_64b_values_2d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t size_x, std::int64_t size_y) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}

        const std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        const std::uint64_t x_term = static_cast<std::uint64_t>(x) * cx_64b;
        
        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);

        std::uint64_t y_u = static_cast<std::uint64_t>(y);

        for (std::uint64_t index_y = 0; index_y < size_y_u; ++index_y) {
            const std::uint64_t mix_term = axis64(y_u, cy_64b);
            std::uint64_t coordinate_term = x_term;

            std::uint64_t index_x = 0;
            for(; index_x + 2 <= size_x_u; index_x += 2) {
                std::uint64_t coordinate_term_2 = coordinate_term + cx_64b;

                std::uint64_t result_1 = coordinate_term ^ mixed_seed;
                std::uint64_t result_2 = coordinate_term_2 ^ mixed_seed;

                result_1 ^= mix_term;
                result_2 ^= mix_term;

                result_1 = (result_1 << s1_64b) | (result_1 >> (64 - s1_64b));
                result_2 = (result_2 << s1_64b) | (result_2 >> (64 - s1_64b));

                result_1 *= c1_64b;
                result_2 *= c1_64b;

                result_1 ^= result_1 << s2_64b;
                result_2 ^= result_2 << s2_64b;

                result_1 += coordinate_term + (coordinate_term >> inj_64b);
                result_2 += coordinate_term_2 + (coordinate_term_2 >> inj_64b);


                result_1 ^= result_1 >> s3_64b;
                result_2 ^= result_2 >> s3_64b;

                result_1 += c2_64b;
                result_2 += c2_64b;

                result_1 ^= result_1 >> s4_64b;
                result_2 ^= result_2 >> s4_64b;

                result_1 *= c3_64b;
                result_2 *= c3_64b;

                result_1 ^= result_1 >> s5_64b;
                result_2 ^= result_2 >> s5_64b;

                output[0] = result_1;
                output[1] = result_2;

                output += 2;
                coordinate_term = coordinate_term_2 + cx_64b;
            }


            for(; index_x < size_x_u; ++index_x) {
                std::uint64_t result = coordinate_term ^ mixed_seed;

                result ^= mix_term;
                result = finalize64(result, coordinate_term);

                *output++ = result;
                coordinate_term += cx_64b;
            }

            ++y_u;
        }
    };

    void get_32b_values_3d_scalar(std::uint32_t* output, std::int32_t seed, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t size_x, std::int32_t size_y, std::int32_t size_z) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint32_t mixed_seed = seed_mix32(static_cast<std::uint32_t>(seed));
        const std::uint32_t x_term = static_cast<std::uint32_t>(x) * cx_32b;

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);

        const std::uint32_t y_start = static_cast<std::uint32_t>(y);
        std::uint32_t z_u = static_cast<std::uint32_t>(z);

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            const std::uint32_t z_term = axis32(z_u, cz_32b);

            std::uint32_t y_u = y_start;

            std::uint64_t index_y = 0;
            for (; index_y < size_y_u; ++index_y) {
                const std::uint32_t y_term = axis32(y_u, cy_32b);

                std::uint32_t coordinate_term = x_term;

                std::uint64_t index_x = 0;
                for(; index_x + 4 <= size_x_u; index_x += 4) {
                    std::uint32_t coordinate_term_2 = coordinate_term + cx_32b;
                    std::uint32_t coordinate_term_3 = coordinate_term + cx_32b * 2;
                    std::uint32_t coordinate_term_4 = coordinate_term + cx_32b * 3;

                    std::uint32_t result_1 = coordinate_term ^ mixed_seed;
                    std::uint32_t result_2 = coordinate_term_2 ^ mixed_seed;
                    std::uint32_t result_3 = coordinate_term_3 ^ mixed_seed;
                    std::uint32_t result_4 = coordinate_term_4 ^ mixed_seed;

                    result_1 ^= y_term;
                    result_2 ^= y_term;
                    result_3 ^= y_term;
                    result_4 ^= y_term;

                    result_1 += z_term;
                    result_2 += z_term;
                    result_3 += z_term;
                    result_4 += z_term;

                    result_1 = (result_1 << s1_32b) | (result_1 >> (32 - s1_32b));
                    result_2 = (result_2 << s1_32b) | (result_2 >> (32 - s1_32b));
                    result_3 = (result_3 << s1_32b) | (result_3 >> (32 - s1_32b));
                    result_4 = (result_4 << s1_32b) | (result_4 >> (32 - s1_32b));

                    result_1 *= c1_32b;
                    result_2 *= c1_32b;
                    result_3 *= c1_32b;
                    result_4 *= c1_32b;

                    result_1 ^= result_1 << s2_32b;
                    result_2 ^= result_2 << s2_32b;
                    result_3 ^= result_3 << s2_32b;
                    result_4 ^= result_4 << s2_32b;

                    result_1 += coordinate_term + (coordinate_term >> inj_32b);
                    result_2 += coordinate_term_2 + (coordinate_term_2 >> inj_32b);
                    result_3 += coordinate_term_3 + (coordinate_term_3 >> inj_32b);
                    result_4 += coordinate_term_4 + (coordinate_term_4 >> inj_32b);


                    result_1 ^= result_1 >> s3_32b;
                    result_2 ^= result_2 >> s3_32b;
                    result_3 ^= result_3 >> s3_32b;
                    result_4 ^= result_4 >> s3_32b;

                    result_1 += c2_32b;
                    result_2 += c2_32b;
                    result_3 += c2_32b;
                    result_4 += c2_32b;

                    result_1 ^= result_1 >> s4_32b;
                    result_2 ^= result_2 >> s4_32b;
                    result_3 ^= result_3 >> s4_32b;
                    result_4 ^= result_4 >> s4_32b;

                    result_1 *= c3_32b;
                    result_2 *= c3_32b;
                    result_3 *= c3_32b;
                    result_4 *= c3_32b;

                    result_1 ^= result_1 >> s5_32b;
                    result_2 ^= result_2 >> s5_32b;
                    result_3 ^= result_3 >> s5_32b;
                    result_4 ^= result_4 >> s5_32b;

                    output[0] = result_1;
                    output[1] = result_2;
                    output[2] = result_3;
                    output[3] = result_4;

                    output += 4;
                    coordinate_term = coordinate_term_4 + cx_32b;
                }


                for(; index_x < size_x_u; ++index_x) {
                    std::uint32_t result = coordinate_term ^ mixed_seed;

                    result ^= y_term;
                    result += z_term;

                    result = finalize32(result, coordinate_term);

                    *output++ = result;
                    coordinate_term += cx_32b;
                }

                y_u += 1;
            }

            z_u += 1;
        }
    };

    void get_64b_values_3d_scalar(std::uint64_t* output, std::int64_t seed, std::int64_t x, std::int64_t y, std::int64_t z, std::int64_t size_x, std::int64_t size_y, std::int64_t size_z) {
        if (size_x <= 0) {return;}
        if (size_y <= 0) {return;}
        if (size_z <= 0) {return;}

        const std::uint64_t mixed_seed = seed_mix64(static_cast<std::uint64_t>(seed));
        const std::uint64_t x_term = static_cast<std::uint64_t>(x) * cx_64b;

        const std::uint64_t size_x_u = static_cast<std::uint64_t>(size_x);
        const std::uint64_t size_y_u = static_cast<std::uint64_t>(size_y);
        const std::uint64_t size_z_u = static_cast<std::uint64_t>(size_z);

        const std::uint64_t y_start = static_cast<std::uint64_t>(y);
        std::uint64_t z_u = static_cast<std::uint64_t>(z);

        for (std::uint64_t index_z = 0; index_z < size_z_u; ++index_z) {
            const std::uint64_t z_term = axis64(z_u, cz_64b);

            std::uint64_t y_u = y_start;

            std::uint64_t index_y = 0;
            for (; index_y < size_y_u; ++index_y) {
                const std::uint64_t y_term = axis64(y_u, cy_64b);

                std::uint64_t coordinate_term = x_term;

                std::uint64_t index_x = 0;
                for(; index_x + 2 <= size_x_u; index_x += 2) {
                    std::uint64_t coordinate_term_2 = coordinate_term + cx_64b;

                    std::uint64_t result_1 = coordinate_term ^ mixed_seed;
                    std::uint64_t result_2 = coordinate_term_2 ^ mixed_seed;

                    result_1 ^= y_term;
                    result_2 ^= y_term;

                    result_1 += z_term;
                    result_2 += z_term;

                    result_1 = (result_1 << s1_64b) | (result_1 >> (64 - s1_64b));
                    result_2 = (result_2 << s1_64b) | (result_2 >> (64 - s1_64b));

                    result_1 *= c1_64b;
                    result_2 *= c1_64b;

                    result_1 ^= result_1 << s2_64b;
                    result_2 ^= result_2 << s2_64b;

                    result_1 += coordinate_term + (coordinate_term >> inj_64b);
                    result_2 += coordinate_term_2 + (coordinate_term_2 >> inj_64b);


                    result_1 ^= result_1 >> s3_64b;
                    result_2 ^= result_2 >> s3_64b;

                    result_1 += c2_64b;
                    result_2 += c2_64b;

                    result_1 ^= result_1 >> s4_64b;
                    result_2 ^= result_2 >> s4_64b;

                    result_1 *= c3_64b;
                    result_2 *= c3_64b;

                    result_1 ^= result_1 >> s5_64b;
                    result_2 ^= result_2 >> s5_64b;

                    output[0] = result_1;
                    output[1] = result_2;

                    output += 2;
                    coordinate_term = coordinate_term_2 + cx_64b;
                }


                for(; index_x < size_x_u; ++index_x) {
                    std::uint64_t result = coordinate_term ^ mixed_seed;

                    result ^= y_term;
                    result += z_term;

                    result = finalize64(result, coordinate_term);

                    *output++ = result;
                    coordinate_term += cx_64b;
                }

                y_u += 1;
            }

            z_u += 1;
        }
    };


} // end namespace
