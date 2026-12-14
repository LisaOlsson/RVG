#if defined(__linux__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE
#endif

#include "num_utils.hpp"
#include "tests/test.hpp"

#include <algorithm>
#include <cmath>
#include <print>
#include <string>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <cstddef>
#include <climits>
#include <new>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__linux__)
#include <sched.h>
#include <cerrno>
#else
#error Unsupported operating system
#endif


namespace rvg::tests
{
    std::vector<BenchmarkResults> results;
    volatile std::uint64_t benchmark_sink = 0;

    void test_all(const std::vector<std::vector<std::string>>& filter_tags) {
        const auto cpus = available_cpus();

        if (testconfig.cpu_index >= cpus.size())
            throw std::runtime_error("Invalid CPU index");

        const unsigned cpu = cpus[testconfig.cpu_index];

        pin_benchmark_thread(cpu);

        results.clear();

        for(std::size_t i = 0; i < rvg::tests::testconfig.num_tests; ++i) {
            for (const rvg::tests::TestCase &test : test_calls)
            {
                for (const std::vector<std::string> &tags : filter_tags)
                {
                    if (match_filter(tags, test.tags))
                    {
                        test.run();
                        break;
                    }
                }
            }
        }

        if (results.empty())
            throw std::runtime_error("No benchmark results collected");        

        for (auto& result : results)
            finalize_result(result);

        print_results();
    }

    void print_results() {
        std::print("Benchmark setup:\n");
        std::print("CPU index:     {}\n", rvg::tests::testconfig.cpu_index);
        std::print("Runs:          {}\n", rvg::tests::testconfig.num_tests);
        std::print("Iterations 1D: {} (Stateful benchmarks will always use this value)\n", rvg::tests::testconfig.iterations_1d);
        std::print("Iterations 2D: {}\n", rvg::tests::testconfig.iterations_2d * rvg::tests::testconfig.iterations_2d);
        std::print("Iterations 3D: {}\n", rvg::tests::testconfig.iterations_3d * rvg::tests::testconfig.iterations_3d * rvg::tests::testconfig.iterations_3d);
        std::print("------------------------------------------------------------\n");

        std::print("{:<35} {:>12} {:>10} {:>10} {:>10} {:>10} {:>10}\n",
                "Benchmark",
                "ns/value",
                "mean",
                "median",
                "min",
                "max",
                "std dev");

        for (const auto& result : results) {
            std::print("{:<35} {:>12.5f} {:>10.5f} {:>10.5f} {:>10.5f} {:>10.5f} {:>10.5f}\n",
                    result.algorithm,
                    result.ns_per_value,
                    result.total_mean,
                    result.total_median,
                    result.total_min,
                    result.total_max,
                    result.total_stddev);
        }
    }

    bool match_filter(const std::vector<std::string>& filter_tags, const std::vector<std::string_view>& test_tags) {
        for(auto filter_tag : filter_tags) {
            if(std::count(test_tags.begin(), test_tags.end(), filter_tag) == 0) {
                return false;
            }
        }
        return true;
    }

    void finalize_result(BenchmarkResults& result) {
        // Calculate average, min and max
        for (const auto& sample : result.samples) {
            result.total_mean += sample;
            result.total_min = std::min(result.total_min, sample);
            result.total_max = std::max(result.total_max, sample);
        }
        result.total_mean /= result.samples.size();

        // Calculate standard deviation
        double stddev = 0.0;
        for (const auto& sample : result.samples) {
            stddev += rvg::num::sqr(sample - result.total_mean);
        }
        result.total_stddev = std::sqrt(stddev / result.samples.size());

        result.total_median = rvg::num::median(result.samples);

        result.ns_per_value = result.total_median / result.iterations * 1'000'000;
        result.values_per_second = 1'000'000'000.0 / result.ns_per_value;
    }

    void test_other() {
        const auto iterations = testconfig.iterations_1d;

        run_benchmark_case(
            "Checksum",
            iterations,
            [iterations] {
                std::uint64_t checksum = 0;

                for (int x = 0; x < iterations; ++x) {
                    checksum += x;
                }

                return checksum;
            }
        );
    }

    BenchmarkResults& get_or_create_result(std::string_view algorithm, std::uint64_t iterations) {
        for (auto& result : results) {
            if (result.algorithm == algorithm) {
                if (result.iterations != iterations)
                    throw std::runtime_error("Inconsistent benchmark iteration count");

                return result;
            }
        }

        auto& result = results.emplace_back();

        result.algorithm = algorithm;
        result.iterations = iterations;
        result.samples.reserve(rvg::tests::testconfig.num_tests);

        return result;
    }


    std::vector<unsigned> available_cpus() {
        std::vector<unsigned> cpus;

#ifdef _WIN32
        DWORD bytes = 0;
        GetLogicalProcessorInformationEx(RelationGroup, nullptr, &bytes);

        if (bytes == 0 || GetLastError() != ERROR_INSUFFICIENT_BUFFER)
            throw std::runtime_error("Cannot query Windows CPU topology");

        std::vector<std::max_align_t> buffer(
            (bytes + sizeof(std::max_align_t) - 1) / sizeof(std::max_align_t)
        );

        auto* data = reinterpret_cast<std::byte*>(buffer.data());

        if (!GetLogicalProcessorInformationEx(
                RelationGroup,
                reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(data),
                &bytes))
            throw std::runtime_error("Cannot read Windows CPU topology");

        // Respect process affinity restrictions on single-group systems.
        DWORD_PTR process_mask = 0, system_mask = 0;
        const bool single_group = GetActiveProcessorGroupCount() == 1;

        if (single_group && !GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask))
            throw std::runtime_error("Cannot query process affinity");

        constexpr unsigned bits = sizeof(KAFFINITY) * CHAR_BIT;

        for (DWORD offset = 0; offset < bytes;) {
            auto* info = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(data + offset);

            if (info->Relationship == RelationGroup) {
                for (unsigned group = 0;
                    group < info->Group.ActiveGroupCount; ++group) {

                    const KAFFINITY mask = info->Group.GroupInfo[group].ActiveProcessorMask;

                    for (unsigned bit = 0; bit < bits; ++bit) {
                        const KAFFINITY flag = KAFFINITY{1} << bit;

                        if (!(mask & flag))
                            continue;

                        if (single_group && !(process_mask & flag))
                            continue;

                        cpus.push_back(group * bits + bit);
                    }
                }
            }

            offset += info->Size;
        }

#elif defined(__linux__)
        std::size_t capacity = 1024;

        for (;;) {
            cpu_set_t* mask = CPU_ALLOC(capacity);
            if (!mask)
                throw std::bad_alloc{};

            const auto bytes = CPU_ALLOC_SIZE(capacity);
            CPU_ZERO_S(bytes, mask);

            if (sched_getaffinity(0, bytes, mask) == 0) {
                for (std::size_t cpu = 0; cpu < capacity; ++cpu) {
                    if (CPU_ISSET_S(cpu, bytes, mask))
                        cpus.push_back(static_cast<unsigned>(cpu));
                }

                CPU_FREE(mask);
                break;
            }

            const int error = errno;
            CPU_FREE(mask);

            if (error != EINVAL)
                throw std::runtime_error("sched_getaffinity failed");

            capacity *= 2;
        }
#endif

        return cpus;
    }


    void pin_benchmark_thread(unsigned cpu) {
#ifdef _WIN32
        constexpr unsigned bits = sizeof(KAFFINITY) * CHAR_BIT;

        GROUP_AFFINITY affinity{};
        affinity.Group = static_cast<WORD>(cpu / bits);
        affinity.Mask = KAFFINITY{1} << (cpu % bits);

        if (!SetThreadGroupAffinity(GetCurrentThread(), &affinity, nullptr))
            throw std::runtime_error("SetThreadGroupAffinity failed");

#elif defined(__linux__)
        const auto capacity = static_cast<std::size_t>(cpu) + 1;

        cpu_set_t* mask = CPU_ALLOC(capacity);
        if (!mask)
            throw std::bad_alloc{};

        const auto bytes = CPU_ALLOC_SIZE(capacity);

        CPU_ZERO_S(bytes, mask);
        CPU_SET_S(cpu, bytes, mask);

        const int result = sched_setaffinity(0, bytes, mask);

        CPU_FREE(mask);

        if (result != 0)
            throw std::runtime_error("sched_setaffinity failed");
#endif
    }


} // End of namespace rvg::tests
