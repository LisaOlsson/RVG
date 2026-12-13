#pragma once

#include <chrono>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

namespace rvg::tests
{
    struct BenchmarkResults {
        std::string_view algorithm;

        std::uint64_t iterations = 0;
        std::vector<double> samples;

        double total_mean = 0.0;
        double total_median = 0.0;
        double total_min = std::numeric_limits<double>::infinity();
        double total_max = 0.0;
        double total_stddev = 0.0;

        double ns_per_value = 0.0;
        double values_per_second = 0.0;
        std::uint64_t checksum = 0;
    };

    struct TestConfig {
        std::int64_t seed = 534;
        std::int32_t iterations_1d = 1024 * 1024 * 16;
        std::int32_t iterations_2d = 1024 * 4;
        std::int32_t iterations_3d = 64 * 4;
        std::int32_t num_tests = 10;

        std::int32_t cpu_index = 0;
    };
    inline TestConfig testconfig {};

    extern std::vector<BenchmarkResults> results;
    extern volatile std::uint64_t benchmark_sink;

    void finalize_result(BenchmarkResults& result);
    BenchmarkResults& get_or_create_result(std::string_view algorithm, std::uint64_t iterations);
    
    template <typename Work>
    void run_benchmark_case(
        std::string_view algorithm,
        std::uint64_t iterations,
        Work work
    ) {
        BenchmarkResults& result = get_or_create_result(algorithm, iterations);

        if (result.samples.empty())
            benchmark_sink = work(); // Warm-up

        const auto start = std::chrono::steady_clock::now();

        const std::uint64_t checksum = work();
        benchmark_sink = checksum;

        const auto end = std::chrono::steady_clock::now();

        result.samples.push_back(std::chrono::duration<double, std::milli>(end - start).count());

        result.checksum = checksum;
    }


    BenchmarkResults& get_or_create_result(std::string_view algorithm, std::uint64_t iterations);

    void test_all(const std::vector<std::vector<std::string>>& filter_tags);

    void test_simplehash_1d_32b();
    void test_simplehash_2d_32b();
    void test_simplehash_3d_32b();

    void test_simplehash_1d_64b();
    void test_simplehash_2d_64b();
    void test_simplehash_3d_64b();

    void test_simplehash_1d_32b_batch();
    void test_simplehash_2d_32b_batch();
    void test_simplehash_3d_32b_batch();

    void test_simplehash_1d_64b_batch();
    void test_simplehash_2d_64b_batch();
    void test_simplehash_3d_64b_batch();

    void test_simplehash_1d_32b_batch_safe();
    void test_simplehash_2d_32b_batch_safe();
    void test_simplehash_3d_32b_batch_safe();

    void test_simplehash_1d_64b_batch_safe();
    void test_simplehash_2d_64b_batch_safe();
    void test_simplehash_3d_64b_batch_safe();

    void test_simplehash_1d_128b();
    void test_simplehash_2d_128b();
    void test_simplehash_3d_128b();

    void test_simplehash_1d_128b_batch();
    void test_simplehash_2d_128b_batch();
    void test_simplehash_3d_128b_batch();

    void test_simplehash_1d_128b_batch_safe();
    void test_simplehash_2d_128b_batch_safe();
    void test_simplehash_3d_128b_batch_safe();

    void test_simplehash_1d_32b_stateful();
    void test_simplehash_2d_32b_stateful();
    void test_simplehash_3d_32b_stateful();
    void test_simplehash_4d_32b_stateful();
    void test_simplehash_5d_32b_stateful();
    void test_simplehash_6d_32b_stateful();
    void test_simplehash_7d_32b_stateful();
    void test_simplehash_8d_32b_stateful();
    void test_simplehash_9d_32b_stateful();
    void test_simplehash_10d_32b_stateful();
    void test_simplehash_11d_32b_stateful();
    void test_simplehash_12d_32b_stateful();
    void test_simplehash_13d_32b_stateful();
    void test_simplehash_14d_32b_stateful();
    void test_simplehash_15d_32b_stateful();
    void test_simplehash_16d_32b_stateful();

    void test_simplehash_1d_32b_stateful_batch();
    void test_simplehash_2d_32b_stateful_batch();
    void test_simplehash_3d_32b_stateful_batch();
    void test_simplehash_4d_32b_stateful_batch();
    void test_simplehash_5d_32b_stateful_batch();
    void test_simplehash_6d_32b_stateful_batch();
    void test_simplehash_7d_32b_stateful_batch();
    void test_simplehash_8d_32b_stateful_batch();
    void test_simplehash_9d_32b_stateful_batch();
    void test_simplehash_10d_32b_stateful_batch();
    void test_simplehash_11d_32b_stateful_batch();
    void test_simplehash_12d_32b_stateful_batch();
    void test_simplehash_13d_32b_stateful_batch();
    void test_simplehash_14d_32b_stateful_batch();
    void test_simplehash_15d_32b_stateful_batch();
    void test_simplehash_16d_32b_stateful_batch();

    void test_simplehash_1d_64b_stateful();
    void test_simplehash_2d_64b_stateful();
    void test_simplehash_3d_64b_stateful();
    void test_simplehash_4d_64b_stateful();
    void test_simplehash_5d_64b_stateful();
    void test_simplehash_6d_64b_stateful();
    void test_simplehash_7d_64b_stateful();
    void test_simplehash_8d_64b_stateful();
    void test_simplehash_9d_64b_stateful();
    void test_simplehash_10d_64b_stateful();
    void test_simplehash_11d_64b_stateful();
    void test_simplehash_12d_64b_stateful();
    void test_simplehash_13d_64b_stateful();
    void test_simplehash_14d_64b_stateful();
    void test_simplehash_15d_64b_stateful();
    void test_simplehash_16d_64b_stateful();

    void test_simplehash_1d_64b_stateful_batch();
    void test_simplehash_2d_64b_stateful_batch();
    void test_simplehash_3d_64b_stateful_batch();
    void test_simplehash_4d_64b_stateful_batch();
    void test_simplehash_5d_64b_stateful_batch();
    void test_simplehash_6d_64b_stateful_batch();
    void test_simplehash_7d_64b_stateful_batch();
    void test_simplehash_8d_64b_stateful_batch();
    void test_simplehash_9d_64b_stateful_batch();
    void test_simplehash_10d_64b_stateful_batch();
    void test_simplehash_11d_64b_stateful_batch();
    void test_simplehash_12d_64b_stateful_batch();
    void test_simplehash_13d_64b_stateful_batch();
    void test_simplehash_14d_64b_stateful_batch();
    void test_simplehash_15d_64b_stateful_batch();
    void test_simplehash_16d_64b_stateful_batch();

    void test_mixdimhash_1d_32b();
    void test_mixdimhash_2d_32b();
    void test_mixdimhash_3d_32b();

    void test_mixdimhash_1d_64b();
    void test_mixdimhash_2d_64b();
    void test_mixdimhash_3d_64b();

    void test_mixdimhash_1d_32b_batch();
    void test_mixdimhash_2d_32b_batch();
    void test_mixdimhash_3d_32b_batch();

    void test_mixdimhash_1d_64b_batch();
    void test_mixdimhash_2d_64b_batch();
    void test_mixdimhash_3d_64b_batch();

    void test_mixdimhash_1d_32b_batch_safe();
    void test_mixdimhash_2d_32b_batch_safe();
    void test_mixdimhash_3d_32b_batch_safe();

    void test_mixdimhash_1d_64b_batch_safe();
    void test_mixdimhash_2d_64b_batch_safe();
    void test_mixdimhash_3d_64b_batch_safe();

    void test_xxh_1d_32b();
    void test_xxh_2d_32b();
    void test_xxh_3d_32b();

    void test_xxh_1d_64b();
    void test_xxh_2d_64b();
    void test_xxh_3d_64b();

    void test_xxh_1d_32b_batch();
    void test_xxh_2d_32b_batch();
    void test_xxh_3d_32b_batch();

    void test_xxh_1d_64b_batch();
    void test_xxh_2d_64b_batch();
    void test_xxh_3d_64b_batch();

    void test_xxh_1d_32b_batch_safe();
    void test_xxh_2d_32b_batch_safe();
    void test_xxh_3d_32b_batch_safe();

    void test_xxh_1d_64b_batch_safe();
    void test_xxh_2d_64b_batch_safe();
    void test_xxh_3d_64b_batch_safe();

#if defined(RVG_BENCHMARK_WITCHYHASH)
    void test_witchyhash_1d_32b();
#endif

    void test_other();

    void print_results();

    std::vector<unsigned> available_cpus();
    void pin_benchmark_thread(unsigned cpu);

    bool match_filter(
        const std::vector<std::string>& filter_tags, 
        const std::vector<std::string_view>& test_tags
    );

    struct TestCase {
        std::string_view name;
        std::vector<std::string_view> tags;
        void (*run)();
    };

    inline const std::vector<TestCase> test_calls = {
        // SimpleHash tests
        {"SimpleHash 1D 32b",
         {"all", "simplehash", "1d", "32b", "stateless", "scalar"},
         rvg::tests::test_simplehash_1d_32b},
        {"SimpleHash 2D 32b",
         {"all", "simplehash", "2d", "32b", "stateless", "scalar"},
         rvg::tests::test_simplehash_2d_32b},
        {"SimpleHash 3D 32b",
         {"all", "simplehash", "3d", "32b", "stateless", "scalar"},
         rvg::tests::test_simplehash_3d_32b},
        {"SimpleHash 1D 64b",
         {"all", "simplehash", "1d", "64b", "stateless", "scalar"},
         rvg::tests::test_simplehash_1d_64b},
        {"SimpleHash 2D 64b",
         {"all", "simplehash", "2d", "64b", "stateless", "scalar"},
         rvg::tests::test_simplehash_2d_64b},
        {"SimpleHash 3D 64b",
         {"all", "simplehash", "3d", "64b", "stateless", "scalar"},
         rvg::tests::test_simplehash_3d_64b},
        {"SimpleHash 1D 32b Batch",
         {"all", "simplehash", "1d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_1d_32b_batch},
        {"SimpleHash 2D 32b Batch",
         {"all", "simplehash", "2d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_2d_32b_batch},
        {"SimpleHash 3D 32b Batch",
         {"all", "simplehash", "3d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_3d_32b_batch},
        {"SimpleHash 1D 64b Batch",
         {"all", "simplehash", "1d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_1d_64b_batch},
        {"SimpleHash 2D 64b Batch",
         {"all", "simplehash", "2d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_2d_64b_batch},
        {"SimpleHash 3D 64b Batch",
         {"all", "simplehash", "3d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_3d_64b_batch},

        // SimpleHash 32b/64b safe tests
        {"SimpleHash 1D 32b Batch Safe",
         {"all", "simplehash", "1d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_1d_32b_batch_safe},
        {"SimpleHash 2D 32b Batch Safe",
         {"all", "simplehash", "2d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_2d_32b_batch_safe},
        {"SimpleHash 3D 32b Batch Safe",
         {"all", "simplehash", "3d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_3d_32b_batch_safe},
        {"SimpleHash 1D 64b Batch Safe",
         {"all", "simplehash", "1d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_1d_64b_batch_safe},
        {"SimpleHash 2D 64b Batch Safe",
         {"all", "simplehash", "2d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_2d_64b_batch_safe},
        {"SimpleHash 3D 64b Batch Safe",
         {"all", "simplehash", "3d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_3d_64b_batch_safe},

        // SimpleHash 128b tests
        {"SimpleHash 1D 128b",
         {"all", "simplehash", "1d", "128b", "stateless", "scalar"},
         rvg::tests::test_simplehash_1d_128b},
        {"SimpleHash 2D 128b",
         {"all", "simplehash", "2d", "128b", "stateless", "scalar"},
         rvg::tests::test_simplehash_2d_128b},
        {"SimpleHash 3D 128b",
         {"all", "simplehash", "3d", "128b", "stateless", "scalar"},
         rvg::tests::test_simplehash_3d_128b},
        {"SimpleHash 1D 128b Batch",
         {"all", "simplehash", "1d", "128b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_1d_128b_batch},
        {"SimpleHash 2D 128b Batch",
         {"all", "simplehash", "2d", "128b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_2d_128b_batch},
        {"SimpleHash 3D 128b Batch",
         {"all", "simplehash", "3d", "128b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_simplehash_3d_128b_batch},

        // SimpleHash 128b Batch Safe tests
        {"SimpleHash 1D 128b Batch Safe",
         {"all", "simplehash", "1d", "128b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_1d_128b_batch_safe},
        {"SimpleHash 2D 128b Batch Safe",
         {"all", "simplehash", "2d", "128b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_2d_128b_batch_safe},
        {"SimpleHash 3D 128b Batch Safe",
         {"all", "simplehash", "3d", "128b", "stateless", "batch", "safe"},
         rvg::tests::test_simplehash_3d_128b_batch_safe},

        // Simplehash stateful tests
        {"SimpleHash 1D 32b Stateful",
         {"simplehash", "1d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_1d_32b_stateful},
        {"SimpleHash 2D 32b Stateful",
         {"simplehash", "2d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_2d_32b_stateful},
        {"SimpleHash 3D 32b Stateful",
         {"simplehash", "3d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_3d_32b_stateful},
        {"SimpleHash 4D 32b Stateful",
         {"simplehash", "4d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_4d_32b_stateful},
        {"SimpleHash 5D 32b Stateful",
         {"simplehash", "5d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_5d_32b_stateful},
        {"SimpleHash 6D 32b Stateful",
         {"simplehash", "6d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_6d_32b_stateful},
        {"SimpleHash 7D 32b Stateful",
         {"simplehash", "7d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_7d_32b_stateful},
        {"SimpleHash 8D 32b Stateful",
         {"simplehash", "8d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_8d_32b_stateful},
        {"SimpleHash 9D 32b Stateful",
         {"simplehash", "9d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_9d_32b_stateful},
        {"SimpleHash 10D 32b Stateful",
         {"simplehash", "10d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_10d_32b_stateful},
        {"SimpleHash 11D 32b Stateful",
         {"simplehash", "11d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_11d_32b_stateful},
        {"SimpleHash 12D 32b Stateful",
         {"simplehash", "12d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_12d_32b_stateful},
        {"SimpleHash 13D 32b Stateful",
         {"simplehash", "13d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_13d_32b_stateful},
        {"SimpleHash 14D 32b Stateful",
         {"simplehash", "14d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_14d_32b_stateful},
        {"SimpleHash 15D 32b Stateful",
         {"simplehash", "15d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_15d_32b_stateful},
        {"SimpleHash 16D 32b Stateful",
         {"simplehash", "16d", "32b", "scalar", "stateful"},
         rvg::tests::test_simplehash_16d_32b_stateful},

        // 32b Stateful SimpleHash batch tests
        {"SimpleHash 1D 32b Stateful Batch",
         {"simplehash", "1d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_1d_32b_stateful_batch},
        {"SimpleHash 2D 32b Stateful Batch",
         {"simplehash", "2d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_2d_32b_stateful_batch},
        {"SimpleHash 3D 32b Stateful Batch",
         {"simplehash", "3d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_3d_32b_stateful_batch},
        {"SimpleHash 4D 32b Stateful Batch",
         {"simplehash", "4d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_4d_32b_stateful_batch},
        {"SimpleHash 5D 32b Stateful Batch",
         {"simplehash", "5d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_5d_32b_stateful_batch},
        {"SimpleHash 6D 32b Stateful Batch",
         {"simplehash", "6d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_6d_32b_stateful_batch},
        {"SimpleHash 7D 32b Stateful Batch",
         {"simplehash", "7d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_7d_32b_stateful_batch},
        {"SimpleHash 8D 32b Stateful Batch",
         {"simplehash", "8d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_8d_32b_stateful_batch},
        {"SimpleHash 9D 32b Stateful Batch",
         {"simplehash", "9d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_9d_32b_stateful_batch},
        {"SimpleHash 10D 32b Stateful Batch",
         {"simplehash", "10d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_10d_32b_stateful_batch},
        {"SimpleHash 11D 32b Stateful Batch",
         {"simplehash", "11d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_11d_32b_stateful_batch},
        {"SimpleHash 12D 32b Stateful Batch",
         {"simplehash", "12d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_12d_32b_stateful_batch},
        {"SimpleHash 13D 32b Stateful Batch",
         {"simplehash", "13d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_13d_32b_stateful_batch},
        {"SimpleHash 14D 32b Stateful Batch",
         {"simplehash", "14d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_14d_32b_stateful_batch},
        {"SimpleHash 15D 32b Stateful Batch",
         {"simplehash", "15d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_15d_32b_stateful_batch},
        {"SimpleHash 16D 32b Stateful Batch",
         {"simplehash", "16d", "32b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_16d_32b_stateful_batch},

        // 64b Stateful SimpleHash tests
        {"SimpleHash 1D 64b Stateful",
         {"simplehash", "1d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_1d_64b_stateful},
        {"SimpleHash 2D 64b Stateful",
         {"simplehash", "2d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_2d_64b_stateful},
        {"SimpleHash 3D 64b Stateful",
         {"simplehash", "3d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_3d_64b_stateful},
        {"SimpleHash 4D 64b Stateful",
         {"simplehash", "4d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_4d_64b_stateful},
        {"SimpleHash 5D 64b Stateful",
         {"simplehash", "5d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_5d_64b_stateful},
        {"SimpleHash 6D 64b Stateful",
         {"simplehash", "6d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_6d_64b_stateful},
        {"SimpleHash 7D 64b Stateful",
         {"simplehash", "7d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_7d_64b_stateful},
        {"SimpleHash 8D 64b Stateful",
         {"simplehash", "8d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_8d_64b_stateful},
        {"SimpleHash 9D 64b Stateful",
         {"simplehash", "9d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_9d_64b_stateful},
        {"SimpleHash 10D 64b Stateful",
         {"simplehash", "10d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_10d_64b_stateful},
        {"SimpleHash 11D 64b Stateful",
         {"simplehash", "11d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_11d_64b_stateful},
        {"SimpleHash 12D 64b Stateful",
         {"simplehash", "12d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_12d_64b_stateful},
        {"SimpleHash 13D 64b Stateful",
         {"simplehash", "13d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_13d_64b_stateful},
        {"SimpleHash 14D 64b Stateful",
         {"simplehash", "14d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_14d_64b_stateful},
        {"SimpleHash 15D 64b Stateful",
         {"simplehash", "15d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_15d_64b_stateful},
        {"SimpleHash 16D 64b Stateful",
         {"simplehash", "16d", "64b", "scalar", "stateful"},
         rvg::tests::test_simplehash_16d_64b_stateful},

        // 64b Stateful SimpleHash batch tests
        {"SimpleHash 1D 64b Stateful Batch",
         {"simplehash", "1d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_1d_64b_stateful_batch},
        {"SimpleHash 2D 64b Stateful Batch",
         {"simplehash", "2d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_2d_64b_stateful_batch},
        {"SimpleHash 3D 64b Stateful Batch",
         {"simplehash", "3d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_3d_64b_stateful_batch},
        {"SimpleHash 4D 64b Stateful Batch",
         {"simplehash", "4d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_4d_64b_stateful_batch},
        {"SimpleHash 5D 64b Stateful Batch",
         {"simplehash", "5d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_5d_64b_stateful_batch},
        {"SimpleHash 6D 64b Stateful Batch",
         {"simplehash", "6d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_6d_64b_stateful_batch},
        {"SimpleHash 7D 64b Stateful Batch",
         {"simplehash", "7d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_7d_64b_stateful_batch},
        {"SimpleHash 8D 64b Stateful Batch",
         {"simplehash", "8d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_8d_64b_stateful_batch},
        {"SimpleHash 9D 64b Stateful Batch",
         {"simplehash", "9d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_9d_64b_stateful_batch},
        {"SimpleHash 10D 64b Stateful Batch",
         {"simplehash", "10d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_10d_64b_stateful_batch},
        {"SimpleHash 11D 64b Stateful Batch",
         {"simplehash", "11d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_11d_64b_stateful_batch},
        {"SimpleHash 12D 64b Stateful Batch",
         {"simplehash", "12d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_12d_64b_stateful_batch},
        {"SimpleHash 13D 64b Stateful Batch",
         {"simplehash", "13d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_13d_64b_stateful_batch},
        {"SimpleHash 14D 64b Stateful Batch",
         {"simplehash", "14d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_14d_64b_stateful_batch},
        {"SimpleHash 15D 64b Stateful Batch",
         {"simplehash", "15d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_15d_64b_stateful_batch},
        {"SimpleHash 16D 64b Stateful Batch",
         {"simplehash", "16d", "64b", "stateful", "nonsafe", "batch"},
         rvg::tests::test_simplehash_16d_64b_stateful_batch},

        // MixDimHash tests
        {"MixDimHash 1D 32b",
         {"all", "mixdimhash", "1d", "32b", "stateless", "scalar"},
         rvg::tests::test_mixdimhash_1d_32b},
        {"MixDimHash 2D 32b",
         {"all", "mixdimhash", "2d", "32b", "stateless", "scalar"},
         rvg::tests::test_mixdimhash_2d_32b},
        {"MixDimHash 3D 32b",
         {"all", "mixdimhash", "3d", "32b", "stateless", "scalar"},
         rvg::tests::test_mixdimhash_3d_32b},
        {"MixDimHash 1D 64b",
         {"all", "mixdimhash", "1d", "64b", "stateless", "scalar"},
         rvg::tests::test_mixdimhash_1d_64b},
        {"MixDimHash 2D 64b",
         {"all", "mixdimhash", "2d", "64b", "stateless", "scalar"},
         rvg::tests::test_mixdimhash_2d_64b},
        {"MixDimHash 3D 64b",
         {"all", "mixdimhash", "3d", "64b", "stateless", "scalar"},
         rvg::tests::test_mixdimhash_3d_64b},

        {"MixDimHash 1D 32b Batch",
         {"all", "mixdimhash", "1d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_mixdimhash_1d_32b_batch},
        {"MixDimHash 2D 32b Batch",
         {"all", "mixdimhash", "2d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_mixdimhash_2d_32b_batch},
        {"MixDimHash 3D 32b Batch",
         {"all", "mixdimhash", "3d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_mixdimhash_3d_32b_batch},
        {"MixDimHash 1D 64b Batch",
         {"all", "mixdimhash", "1d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_mixdimhash_1d_64b_batch},
        {"MixDimHash 2D 64b Batch",
         {"all", "mixdimhash", "2d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_mixdimhash_2d_64b_batch},
        {"MixDimHash 3D 64b Batch",
         {"all", "mixdimhash", "3d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_mixdimhash_3d_64b_batch},

        // MixDimHash Batch Safe tests
        {"MixDimHash 1D 32b Batch Safe",
         {"all", "mixdimhash", "1d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_mixdimhash_1d_32b_batch_safe},
        {"MixDimHash 2D 32b Batch Safe",
         {"all", "mixdimhash", "2d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_mixdimhash_2d_32b_batch_safe},
        {"MixDimHash 3D 32b Batch Safe",
         {"all", "mixdimhash", "3d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_mixdimhash_3d_32b_batch_safe},
        {"MixDimHash 1D 64b Batch Safe",
         {"all", "mixdimhash", "1d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_mixdimhash_1d_64b_batch_safe},
        {"MixDimHash 2D 64b Batch Safe",
         {"all", "mixdimhash", "2d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_mixdimhash_2d_64b_batch_safe},
        {"MixDimHash 3D 64b Batch Safe",
         {"all", "mixdimhash", "3d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_mixdimhash_3d_64b_batch_safe},

        // XXH tests
        {"XXH 1D 32b",
         {"all", "xxh", "1d", "32b", "stateless", "scalar"},
         rvg::tests::test_xxh_1d_32b},
        {"XXH 2D 32b",
         {"all", "xxh", "2d", "32b", "stateless", "scalar"},
         rvg::tests::test_xxh_2d_32b},
        {"XXH 3D 32b",
         {"all", "xxh", "3d", "32b", "stateless", "scalar"},
         rvg::tests::test_xxh_3d_32b},
        {"XXH 1D 64b",
         {"all", "xxh", "1d", "64b", "stateless", "scalar"},
         rvg::tests::test_xxh_1d_64b},
        {"XXH 2D 64b",
         {"all", "xxh", "2d", "64b", "stateless", "scalar"},
         rvg::tests::test_xxh_2d_64b},
        {"XXH 3D 64b",
         {"all", "xxh", "3d", "64b", "stateless", "scalar"},
         rvg::tests::test_xxh_3d_64b},
        {"XXH 1D 32b Batch",
         {"all", "xxh", "1d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_xxh_1d_32b_batch},
        {"XXH 2D 32b Batch",
         {"all", "xxh", "2d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_xxh_2d_32b_batch},
        {"XXH 3D 32b Batch",
         {"all", "xxh", "3d", "32b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_xxh_3d_32b_batch},
        {"XXH 1D 64b Batch",
         {"all", "xxh", "1d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_xxh_1d_64b_batch},
        {"XXH 2D 64b Batch",
         {"all", "xxh", "2d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_xxh_2d_64b_batch},
        {"XXH 3D 64b Batch",
         {"all", "xxh", "3d", "64b", "stateless", "nonsafe", "batch"},
         rvg::tests::test_xxh_3d_64b_batch},

        // XXH safe batch tests
        {"XXH 1D 32b Batch Safe",
         {"all", "xxh", "1d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_xxh_1d_32b_batch_safe},
        {"XXH 2D 32b Batch Safe",
         {"all", "xxh", "2d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_xxh_2d_32b_batch_safe},
        {"XXH 3D 32b Batch Safe",
         {"all", "xxh", "3d", "32b", "stateless", "batch", "safe"},
         rvg::tests::test_xxh_3d_32b_batch_safe},
        {"XXH 1D 64b Batch Safe",
         {"all", "xxh", "1d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_xxh_1d_64b_batch_safe},
        {"XXH 2D 64b Batch Safe",
         {"all", "xxh", "2d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_xxh_2d_64b_batch_safe},
        {"XXH 3D 64b Batch Safe",
         {"all", "xxh", "3d", "64b", "stateless", "batch", "safe"},
         rvg::tests::test_xxh_3d_64b_batch_safe},

#if defined(RVG_BENCHMARK_WITCHYHASH)
        // WitchyHash tests
        {"WitchyHash 1D 32b",
         {"all", "witchyhash", "1d", "stateless", "32b", "scalar"},
         rvg::tests::test_witchyhash_1d_32b},
#endif

        {"Checksum",
         {"all", "checksum", "control"},
         rvg::tests::test_other},

    };
}
