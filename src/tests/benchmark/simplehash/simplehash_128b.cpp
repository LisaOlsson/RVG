#include "rvg_simplehash128.hpp"
#include "common/rvg_u128_ops.hpp"
#include "tests/test.hpp"

namespace rvg::tests
{

void test_simplehash_1d_128b() {
    const auto iterations = testconfig.iterations_1d;

    run_benchmark_case(
        "SimpleHash 1D 128b",
        iterations,
        [iterations] {
            rvg::simplehash128::u128 checksum = {0, 0};
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            for (int x = 0; x < iterations; ++x) {
                checksum = rvg::simplehash128::add128(
                    checksum,
                    rvg::simplehash128::get_128b_value_1d(
                        seed128,
                        x)
                );
            }

            return checksum.hi ^ checksum.lo;
        }
    );
}

void test_simplehash_2d_128b()
{
    const auto iterations = testconfig.iterations_2d;

    run_benchmark_case(
        "SimpleHash 2D 128b",
        iterations * iterations,
        [iterations]
        {
            rvg::simplehash128::u128 checksum = {0, 0};
            rvg::simplehash128::u128 seed128 = {36586, 36586};


            for (int y = 0; y < iterations; ++y) {
                for (int x = 0; x < iterations; ++x) {
                    checksum = rvg::simplehash128::add128(
                        checksum,
                        rvg::simplehash128::get_128b_value_2d(
                            seed128,
                            x,
                            y));
                }
            }

            return checksum.hi ^ checksum.lo;
        });
}

void test_simplehash_3d_128b()
{
    const auto iterations = testconfig.iterations_3d;

    run_benchmark_case(
        "SimpleHash 3D 128b",
        iterations * iterations * iterations,
        [iterations]
        {
            rvg::simplehash128::u128 checksum = {0, 0};
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            for (int z = 0; z < iterations; ++z) {
                for (int y = 0; y < iterations; ++y) {
                    for (int x = 0; x < iterations; ++x) {
                        checksum = rvg::simplehash128::add128(
                            checksum,
                            rvg::simplehash128::get_128b_value_3d(
                                seed128,
                                x,
                                y,
                                z));
                    }
                }
            }

            return checksum.hi ^ checksum.lo;
        });
}

void test_simplehash_1d_128b_batch()
{
    const auto iterations = testconfig.iterations_1d;

    std::vector<struct rvg::simplehash128::u128> values(iterations);

    run_benchmark_case(
        "SimpleHash 1D 128b Batch",
        iterations,
        [&values, iterations]
        {
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            rvg::simplehash128::get_128b_values_1d(values.data(), seed128, 0, static_cast<std::int64_t>(values.size()));

            rvg::simplehash128::u128 checksum = {0, 0};
//            for (const auto value : values) {
//                checksum = rvg::simplehash128::add128(checksum, value);
//            }

            return checksum.hi ^ checksum.lo;
        });
}

void test_simplehash_2d_128b_batch()
{
    const auto iterations = testconfig.iterations_2d;

    std::vector<struct rvg::simplehash128::u128> values(iterations * iterations);

    run_benchmark_case(
        "SimpleHash 2D 128b Batch",
        iterations * iterations,
        [&values, iterations]
        {
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            rvg::simplehash128::get_128b_values_2d(values.data(), seed128, 0, 0, static_cast<std::int64_t>(iterations), static_cast<std::int64_t>(iterations));

            rvg::simplehash128::u128 checksum = {0, 0};
            //            for (const auto value : values) {
            //                checksum = rvg::simplehash128::add128(checksum, value);
            //            }

            return checksum.hi ^ checksum.lo;
        });
}

void test_simplehash_3d_128b_batch()
{
    const auto iterations = testconfig.iterations_3d;

    std::vector<struct rvg::simplehash128::u128> values(iterations * iterations * iterations);

    run_benchmark_case(
        "SimpleHash 3D 128b Batch",
        iterations * iterations * iterations,
        [&values, iterations]
        {
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            rvg::simplehash128::get_128b_values_3d(values.data(), seed128, 0, 0, 0, static_cast<std::int64_t>(iterations), static_cast<std::int64_t>(iterations), static_cast<std::int64_t>(iterations));

            rvg::simplehash128::u128 checksum = {0, 0};
            //            for (const auto value : values) {
            //                checksum = rvg::simplehash128::add128(checksum, value);
            //            }

            return checksum.hi ^ checksum.lo;
        });
}

// Safe batch tests
void test_simplehash_1d_128b_batch_safe()
{
    const auto iterations = testconfig.iterations_1d;

    std::vector<struct rvg::simplehash128::u128> values(iterations);

    run_benchmark_case(
        "SimpleHash 1D 128b Safe Batch",
        iterations,
        [&values, iterations]
        {
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            rvg::simplehash128::get_128b_values_1d_safe(values.data(), seed128, 0, static_cast<std::int64_t>(values.size()));

            rvg::simplehash128::u128 checksum = {0, 0};
//            for (const auto value : values) {
//                checksum = rvg::simplehash128::add128(checksum, value);
//            }

            return checksum.hi ^ checksum.lo;
        });
}

void test_simplehash_2d_128b_batch_safe()
{
    const auto iterations = testconfig.iterations_2d;

    std::vector<struct rvg::simplehash128::u128> values(iterations * iterations);

    run_benchmark_case(
        "SimpleHash 2D 128b Safe Batch",
        iterations * iterations,
        [&values, iterations]
        {
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            rvg::simplehash128::get_128b_values_2d_safe(values.data(), seed128, 0, 0, static_cast<std::int64_t>(iterations), static_cast<std::int64_t>(iterations));

            rvg::simplehash128::u128 checksum = {0, 0};
            //            for (const auto value : values) {
            //                checksum = rvg::simplehash128::add128(checksum, value);
            //            }

            return checksum.hi ^ checksum.lo;
        });
}

void test_simplehash_3d_128b_batch_safe()
{
    const auto iterations = testconfig.iterations_3d;

    std::vector<struct rvg::simplehash128::u128> values(iterations * iterations * iterations);

    run_benchmark_case(
        "SimpleHash 3D 128b Safe Batch",
        iterations * iterations * iterations,
        [&values, iterations]
        {
            rvg::simplehash128::u128 seed128 = {36586, 36586};

            rvg::simplehash128::get_128b_values_3d_safe(values.data(), seed128, 0, 0, 0, static_cast<std::int64_t>(iterations), static_cast<std::int64_t>(iterations), static_cast<std::int64_t>(iterations));

            rvg::simplehash128::u128 checksum = {0, 0};
            //            for (const auto value : values) {
            //                checksum = rvg::simplehash128::add128(checksum, value);
            //            }

            return checksum.hi ^ checksum.lo;
        });
}


} // End of namespace rvg::tests
