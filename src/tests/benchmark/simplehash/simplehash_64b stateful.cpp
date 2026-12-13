#include "rvg_simplehash.hpp"
#include "rvg_stateful_simplehash.hpp"
#include "tests/test.hpp"

namespace rvg::tests
{

void test_simplehash_1d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 1D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 1);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_2d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 2D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 2);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_3d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 3D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 3);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_4d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 4D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 4);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_5d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 5D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 5);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_6d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 6D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 6);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_7d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 7D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 7);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_8d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 8D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 8);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_9d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 9D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 9);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_10d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 10D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 10);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_11d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 11D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 11);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_12d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 12D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 12);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_13d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 13D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 13);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_14d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 14D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 14);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_15d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 15D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 15);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}

void test_simplehash_16d_64b_stateful() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    run_benchmark_case(
        "SimpleHash 16D 64b Stateful",
        iterations,
        [iterations, seed] {
            std::uint64_t checksum = 0;

            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 16);

            for (int x = 0; x < iterations; ++x) {
                checksum += rvg::stateful::simplehash::next_64b_value(state);
            }

            return checksum;
        }
    );
}



void test_simplehash_1d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 1D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 1);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_2d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 2D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 2);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_3d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 3D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 3);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_4d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 4D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 4);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_5d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 5D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 5);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_6d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 6D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 6);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_7d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 7D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 7);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_8d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 8D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 8);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_9d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 9D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 9);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_10d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 10D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 10);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_11d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 11D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 11);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_12d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 12D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 12);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_13d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 13D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 13);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_14d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 14D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 14);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_15d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 15D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 15);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

void test_simplehash_16d_64b_stateful_batch() {
    const auto iterations = testconfig.iterations_1d;
    const auto seed = testconfig.seed;

    std::vector<std::uint64_t> values(iterations);

    run_benchmark_case(
        "SimpleHash 16D 64b Stateful Batch",
        iterations,
         [&values, iterations, seed] {
            rvg::stateful::simplehash::Rvg64bState state;
            rvg::stateful::simplehash::set_seed(state, seed);
            rvg::stateful::simplehash::set_dimensions(state, 16);
            rvg::stateful::simplehash::next_64b_values(state, values.data(), static_cast<std::int64_t>(values.size()));

            std::uint64_t checksum = 0;
/*
            for (const auto value : values) {
                checksum += value;
           }*/

            return checksum;
        }
    );
}

} // End of namespace rvg::tests
