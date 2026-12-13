#include "rvg_mixdimhash.hpp"
#include "tests/test.hpp"

namespace rvg::tests
{

void test_mixdimhash_1d_32b() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "MixDimHash 1D 32b",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::mixdimhash::get_32b_value_1d(seed, x);
            }

            return checksum;
        }
    );
}

void test_mixdimhash_2d_32b() {
    const auto iterations = testconfig.iterations_2d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "MixDimHash 2D 32b",
        iterations * iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            for (int x = 0; x < iterations; ++x) {
                for (int y = 0; y < iterations; ++y) {
                    checksum += rvg::mixdimhash::get_32b_value_2d(seed, x, y);
                }
            }

            return checksum;
        }
    );
}

void test_mixdimhash_3d_32b() {
    const auto iterations = testconfig.iterations_3d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "MixDimHash 3D 32b",
        iterations * iterations * iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            for (int x = 0; x < iterations; ++x) {
                for (int y = 0; y < iterations; ++y) {
                    for (int z = 0; z < iterations; ++z) {
                        checksum += rvg::mixdimhash::get_32b_value_3d(seed, x, y, z);
                    }
                }
            }

            return checksum;
        }
    );
}

void test_mixdimhash_1d_32b_batch()
{
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint32_t> values(iterations);

    run_benchmark_case(
        "MixDimHash 1D 32b Batch",
        iterations,
        [&values, iterations, seed]
        {
            rvg::mixdimhash::get_32b_values_1d(values.data(), seed, 0, static_cast<std::int32_t>(values.size()));

            std::uint64_t checksum = 0;
            /*
                        for (const auto value : values) {
                            checksum += value;
                       }*/

            return checksum;
        });
}

void test_mixdimhash_2d_32b_batch()
{
    const auto iterations = testconfig.iterations_2d;
    const auto seed = testconfig.seed;

    std::vector<std::uint32_t> values(iterations * iterations);

    run_benchmark_case(
        "MixDimHash 2D 32b Batch",
        iterations * iterations,
        [&values, iterations, seed]
        {
            rvg::mixdimhash::get_32b_values_2d(values.data(), seed, 0, 0, iterations, iterations);

            std::uint64_t checksum = 0;
            /*
                        for (const auto value : values) {
                            checksum += value;
                       }*/

            return checksum;
        });
}

void test_mixdimhash_3d_32b_batch()
{
    const auto iterations = testconfig.iterations_3d;
    const auto seed = testconfig.seed;

    std::vector<std::uint32_t> values(iterations * iterations * iterations);

    run_benchmark_case(
        "MixDimHash 3D 32b Batch",
        iterations * iterations * iterations,
        [&values, iterations, seed]
        {
            rvg::mixdimhash::get_32b_values_3d(values.data(), seed, 0, 0, 0, iterations, iterations, iterations);

            std::uint64_t checksum = 0;
            /*
                        for (const auto value : values) {
                            checksum += value;
                       }*/

            return checksum;
        });
}

// Safe batch tests
void test_mixdimhash_1d_32b_batch_safe()
{
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint32_t> values(iterations);

    run_benchmark_case(
        "MixDimHash 1D 32b Safe Batch",
        iterations,
        [&values, iterations, seed]
        {
            rvg::mixdimhash::get_32b_values_1d_safe(values.data(), seed, 0, static_cast<std::int32_t>(values.size()));

            std::uint64_t checksum = 0;
            /*
                        for (const auto value : values) {
                            checksum += value;
                       }*/

            return checksum;
        });
}

void test_mixdimhash_2d_32b_batch_safe()
{
    const auto iterations = testconfig.iterations_2d;
    const auto seed = testconfig.seed;

    std::vector<std::uint32_t> values(iterations * iterations);

    run_benchmark_case(
        "MixDimHash 2D 32b Safe Batch",
        iterations * iterations,
        [&values, iterations, seed]
        {
            rvg::mixdimhash::get_32b_values_2d_safe(values.data(), seed, 0, 0, iterations, iterations);

            std::uint64_t checksum = 0;
            /*
                        for (const auto value : values) {
                            checksum += value;
                       }*/

            return checksum;
        });
}

void test_mixdimhash_3d_32b_batch_safe()
{
    const auto iterations = testconfig.iterations_3d;
    const auto seed = testconfig.seed;

    std::vector<std::uint32_t> values(iterations * iterations * iterations);

    run_benchmark_case(
        "MixDimHash 3D 32b Safe Batch",
        iterations * iterations * iterations,
        [&values, iterations, seed]
        {
            rvg::mixdimhash::get_32b_values_3d_safe(values.data(), seed, 0, 0, 0, iterations, iterations, iterations);

            std::uint64_t checksum = 0;
            /*
                        for (const auto value : values) {
                            checksum += value;
                       }*/

            return checksum;
        });
}


}