#include "rvg_simplehash.hpp"
#include "rvg_simplehash128.hpp"
#include "rvg_stateful_simplehash.hpp"
#include "simplehash/rvg_simplehash_internal.hpp"
#include "rvg_versions.hpp"

#include <print>
#include <array>
#include <vector>
#include <cstdint>

constexpr std::uint32_t known_answers_version_32b = 1;
constexpr std::uint32_t known_answers_version_64b = 1;

constexpr std::array<std::array<std::int32_t, 4>, 8> test_values_32b = {{
    { 0,          0,          0,          0},
    { 1,          1,          2,          3},
    {-1,         -1,         -2,         -3},
    { 12345,      17,         31,         63},
    {-9876,      -17,         12345,     -999},
    { 42,         INT32_MIN,  INT32_MAX,  1},
    { INT32_MAX,  INT32_MAX,  INT32_MIN,  INT32_MIN},
    { INT32_MIN,  1234567,   -7654321,    9876543},
}};

constexpr std::array<std::array<std::int64_t, 4>, 8> test_values_64b = {{
    { 0,          0,          0,          0},
    { 1,          1,          2,          3},
    {-1,         -1,         -2,         -3},
    { 12345,      17,         31,         63},
    {-987654321, -1234567,    7654321,   -999},
    { 42,         INT64_MIN,  INT64_MAX,  1},
    { INT64_MAX,  INT64_MAX,  INT64_MIN,  INT64_MIN},
    { INT64_MIN,  1234567,    7654321,    9876543},
}};

// Number of equivalence values to be used for testing between single calls, batch calls, 
// between scalar, avx2 and cuda, and between stateless and stateful implementations
constexpr std::uint32_t equivalence_values = 17;

constexpr std::array<std::array<std::uint32_t, 8>, 3> answers_32b = {{
    {{857226332, 642437603, 4083475183, 2354396631, 853230246, 3415315896, 2273722666, 4115615301}},
    {{2355392836, 1202320238, 1701194457, 3951180395, 1765988745, 3998596167, 559912142, 2538631863}},
    {{437995472, 472630154, 3113278348, 1509180120, 3415286634, 1419333594, 2148695255, 2667533377}}
}};

constexpr std::array<std::array<std::uint64_t, 8>, 3> answers_64b = {{
    {{6632528483021360961, 9495362778665443444, 13818249036367286981, 9358597008411441984, 17315066118761541682, 13251869856141890597, 13132867817553288616, 7887979068662542304}},
    {{17677557640686896844, 17088711398315963576, 3846217730868004931, 13323486747870540167, 17934975053231230383, 3685500684579821476, 17315802275632225476, 6795526994567644654}},
    {{150992142277294495, 8703865857619708087, 6745192514801587807, 13407322095572294918, 1452333981964571417, 16611787747155854101, 8429713206950419855, 13735353077650430428}}
}};

enum class EquivalenceTests {
    Scalar,
    Avx2,
    Cuda,
    Dispatched,
};

enum class EquivalenceState {
    Stateless,
    Stateful
};

enum class EquivalenceBatch {
    Single,
    Batch
};

struct equivalence_test_case {
    EquivalenceTests test;
    EquivalenceState state;
    EquivalenceBatch batch;

    std::vector<std::uint32_t> values_1d_32b = std::vector<std::uint32_t>(equivalence_values);
    std::vector<std::uint32_t> values_2d_32b = std::vector<std::uint32_t>(equivalence_values * equivalence_values);
    std::vector<std::uint32_t> values_3d_32b = std::vector<std::uint32_t>(equivalence_values * equivalence_values * equivalence_values);

    std::vector<std::uint64_t> values_1d_64b = std::vector<std::uint64_t>(equivalence_values);
    std::vector<std::uint64_t> values_2d_64b = std::vector<std::uint64_t>(equivalence_values * equivalence_values);
    std::vector<std::uint64_t> values_3d_64b = std::vector<std::uint64_t>(equivalence_values * equivalence_values * equivalence_values);
};

int main() {

    namespace sh = rvg::stateful::simplehash;

    std::print("Running regression test for SimpleHash.\n");
    std::print("Known answer version (32-bit): {}, (64-bit): {}\n", known_answers_version_32b, known_answers_version_64b);
    std::print("Compiled version (32-bit): {}, (64-bit): {}\n", rvg::versions::simplehash32.major, rvg::versions::simplehash64.major);
    if(rvg::versions::simplehash32.major != known_answers_version_32b) {
        std::print("Warning: 32-bit version mismatch. Skipping 32-bit known answer tests. Known: {}, Compiled: {}\n", known_answers_version_32b, rvg::versions::simplehash32.major);
    }
    if(rvg::versions::simplehash64.major != known_answers_version_64b) {
        std::print("Warning: 64-bit version mismatch. Skipping 64-bit known answer tests. Known: {}, Compiled: {}\n", known_answers_version_64b, rvg::versions::simplehash64.major);
    }

    int failures = 0;
    bool failed = false;

    // Run known answer tests for all 32b test values
    if(rvg::versions::simplehash32.major == known_answers_version_32b) {
        std::print("\nRunning known answer tests for all 32b test values...\n");
        for(std::size_t i = 0; i < test_values_32b.size(); ++i) {
            std::array<std::int32_t, 4> values32 = test_values_32b[i];

            // Test 32-bit hash for 1D values (first two elements of the array)
            std::uint32_t result32 = rvg::simplehash::get_32b_value_1d(values32[0], values32[1]);
            if(result32 != answers_32b[0][i]) {
                std::print("Test failed for values: {}, expected: {}, got: {}\n", values32, answers_32b[0][i], result32);
                ++failures;
                failed = true;
            }

            // Test 32-bit hash for 2D values (first three elements of the array)
            result32 = rvg::simplehash::get_32b_value_2d(values32[0], values32[1], values32[2]);
            if(result32 != answers_32b[1][i]) {
                std::print("Test failed for values: {}, expected: {}, got: {}\n", values32, answers_32b[1][i], result32);
                ++failures;
                failed = true;
            }

            // Test 32-bit hash for 3D values (all four elements of the array)  
            result32 = rvg::simplehash::get_32b_value_3d(values32[0], values32[1], values32[2], values32[3]);
            if(result32 != answers_32b[2][i]) {
                std::print("Test failed for values: {}, expected: {}, got: {}\n", values32, answers_32b[2][i], result32);
                ++failures;
                failed = true;
            }
        }
    }

    // Run known answer tests for all 64b test values
    if(rvg::versions::simplehash64.major == known_answers_version_64b) {
        std::print("\nRunning known answer tests for all 64b test values...\n");
        for(std::size_t i = 0; i < test_values_64b.size(); ++i) {
            std::array<std::int64_t, 4> values64 = test_values_64b[i];

            // Test 64-bit hash for 1D values (first two elements of the array)
            std::uint64_t result64 = rvg::simplehash::get_64b_value_1d(values64[0], values64[1]);
            if(result64 != answers_64b[0][i]) {
                std::print("Test failed for values: {}, expected: {}, got: {}\n", values64, answers_64b[0][i], result64);
                ++failures;
                failed = true;
            }

            // Test 64-bit hash for 2D values (first three elements of the array)
            result64 = rvg::simplehash::get_64b_value_2d(values64[0], values64[1], values64[2]);
            if(result64 != answers_64b[1][i]) {
                std::print("Test failed for values: {}, expected: {}, got: {}\n", values64, answers_64b[1][i], result64);
                ++failures;
                failed = true;
            }

            // Test 64-bit hash for 3D values (all four elements of the array)
            result64 = rvg::simplehash::get_64b_value_3d(values64[0], values64[1], values64[2], values64[3]);
            if(result64 != answers_64b[2][i]) {
                std::print("Test failed for values: {}, expected: {}, got: {}\n", values64, answers_64b[2][i], result64);
                ++failures;
                failed = true;
            }
        }
    }
    
    if(rvg::versions::simplehash64.major == known_answers_version_64b || rvg::versions::simplehash32.major == known_answers_version_32b) {
        if(failures > 0) {
            std::print("Known answer test completed with {} failures.\n", failures);
        } else {
            std::print("Known answer test passed successfully.\n");
        }
    }

    // Running equivalence tests for selected streams of values
    std::print("Collecting data for equivalence test cases...\n");
    std::vector<equivalence_test_case> eq_test_cases;
    equivalence_test_case test_case;

    // Collect single, stateless data for equivalence tests
    test_case.test = EquivalenceTests::Scalar;
    test_case.state = EquivalenceState::Stateless;
    test_case.batch = EquivalenceBatch::Single;

    // Fill in the 1D values for the equivalence test case
    std::uint32_t* data_32b = test_case.values_1d_32b.data();
    std::uint64_t* data_64b = test_case.values_1d_64b.data();
    for(std::size_t x = 0; x < equivalence_values; ++x) {
        *data_32b++ = rvg::simplehash::get_32b_value_1d(0, x);
        *data_64b++ = rvg::simplehash::get_64b_value_1d(0, x);
    }

    // Fill in the 2D values for the equivalence test case
    data_32b = test_case.values_2d_32b.data();
    data_64b = test_case.values_2d_64b.data();
    for(std::size_t y = 0; y < equivalence_values; ++y) {
        for(std::size_t x = 0; x < equivalence_values; ++x) {
            *data_32b++ = rvg::simplehash::get_32b_value_2d(0, x, y);
            *data_64b++ = rvg::simplehash::get_64b_value_2d(0, x, y);
        }
    }

    // Fill in the 3D values for the equivalence test case
    data_32b = test_case.values_3d_32b.data();
    data_64b = test_case.values_3d_64b.data();
    for(std::size_t z = 0; z < equivalence_values; ++z) {
        for(std::size_t y = 0; y < equivalence_values; ++y) {
            for(std::size_t x = 0; x < equivalence_values; ++x) {
                *data_32b++ = rvg::simplehash::get_32b_value_3d(0, x, y, z);
                *data_64b++ = rvg::simplehash::get_64b_value_3d(0, x, y, z);
            }
        }
    }
    eq_test_cases.push_back(test_case);

    // Collect batch, scalar, stateless data for equivalence tests
    test_case = equivalence_test_case();
    test_case.test = EquivalenceTests::Scalar;
    test_case.state = EquivalenceState::Stateless;
    test_case.batch = EquivalenceBatch::Batch;

    // Fill in the 1D values for the equivalence test case
    data_32b = test_case.values_1d_32b.data();
    data_64b = test_case.values_1d_64b.data();
    rvg::simplehash::get_32b_values_1d_scalar(data_32b, 0, 0, equivalence_values);
    rvg::simplehash::get_64b_values_1d_scalar(data_64b, 0, 0, equivalence_values);

    // Fill in the 2D values for the equivalence test case
    data_32b = test_case.values_2d_32b.data();
    data_64b = test_case.values_2d_64b.data();
    rvg::simplehash::get_32b_values_2d_scalar(data_32b, 0, 0, 0, equivalence_values, equivalence_values);
    rvg::simplehash::get_64b_values_2d_scalar(data_64b, 0, 0, 0, equivalence_values, equivalence_values);

    // Fill in the 3D values for the equivalence test case
    data_32b = test_case.values_3d_32b.data();
    data_64b = test_case.values_3d_64b.data();
    rvg::simplehash::get_32b_values_3d_scalar(data_32b, 0, 0, 0, 0, equivalence_values, equivalence_values, equivalence_values);
    rvg::simplehash::get_64b_values_3d_scalar(data_64b, 0, 0, 0, 0, equivalence_values, equivalence_values, equivalence_values);

    eq_test_cases.push_back(test_case);

#if RVG_HAS_AVX2
    // Collect batch, avx2, stateless data for equivalence tests
    test_case = equivalence_test_case();
    test_case.test = EquivalenceTests::Avx2;
    test_case.state = EquivalenceState::Stateless;
    test_case.batch = EquivalenceBatch::Batch;

    // Fill in the 1D values for the equivalence test case
    data_32b = test_case.values_1d_32b.data();
    data_64b = test_case.values_1d_64b.data();
    rvg::simplehash::get_32b_values_1d_avx2(data_32b, 0, 0, equivalence_values);
    rvg::simplehash::get_64b_values_1d_avx2(data_64b, 0, 0, equivalence_values);

    // Fill in the 2D values for the equivalence test case
    data_32b = test_case.values_2d_32b.data();
    data_64b = test_case.values_2d_64b.data();
    rvg::simplehash::get_32b_values_2d_avx2(data_32b, 0, 0, 0, equivalence_values, equivalence_values);
    rvg::simplehash::get_64b_values_2d_avx2(data_64b, 0, 0, 0, equivalence_values, equivalence_values);

    // Fill in the 3D values for the equivalence test case
    data_32b = test_case.values_3d_32b.data();
    data_64b = test_case.values_3d_64b.data();
    rvg::simplehash::get_32b_values_3d_avx2(data_32b, 0, 0, 0, 0, equivalence_values, equivalence_values, equivalence_values);
    rvg::simplehash::get_64b_values_3d_avx2(data_64b, 0, 0, 0, 0, equivalence_values, equivalence_values, equivalence_values);

    eq_test_cases.push_back(test_case);
#endif

    // Collect single, scalar, stateful data for equivalence tests
    test_case = equivalence_test_case();
    test_case.test = EquivalenceTests::Scalar;
    test_case.state = EquivalenceState::Stateful;
    test_case.batch = EquivalenceBatch::Single;

    sh::Rvg32bState state32;
    sh::Rvg64bState state64;

    // Fill in the 1D values for the equivalence test case
    sh::set_dimensions(state32, 1);
    sh::set_dimensions(state64, 1);

    data_32b = test_case.values_1d_32b.data();
    data_64b = test_case.values_1d_64b.data();

    for(std::size_t x = 0; x < equivalence_values; ++x) {
        *data_32b++ = sh::next_32b_value(state32);
        *data_64b++ = sh::next_64b_value(state64);
    }

    // Fill in the 2D values for the equivalence test case
    sh::set_dimensions(state32, 2);
    sh::set_dimensions(state64, 2);

    data_32b = test_case.values_2d_32b.data();    
    data_64b = test_case.values_2d_64b.data();

    for(std::size_t y = 0; y < equivalence_values; ++y) {
        sh::set_origin(state32, {{0, static_cast<std::int32_t>(y)}});
        sh::set_origin(state64, {{0, static_cast<std::int64_t>(y)}});

        for(std::size_t x = 0; x < equivalence_values; ++x) {
            *data_32b++ = sh::next_32b_value(state32);
            *data_64b++ = sh::next_64b_value(state64);
        }
    }

    // Fill in the 3D values for the equivalence test case
    sh::set_dimensions(state32, 3);
    sh::set_dimensions(state64, 3);

    data_32b = test_case.values_3d_32b.data();    
    data_64b = test_case.values_3d_64b.data();

    for(std::size_t z = 0; z < equivalence_values; ++z) {
        for(std::size_t y = 0; y < equivalence_values; ++y) {
            sh::set_origin(state32, {{0, static_cast<std::int32_t>(y), static_cast<std::int32_t>(z)}});
            sh::set_origin(state64, {{0, static_cast<std::int64_t>(y), static_cast<std::int64_t>(z)}});

            for(std::size_t x = 0; x < equivalence_values; ++x) {
                *data_32b++ = sh::next_32b_value(state32);
                *data_64b++ = sh::next_64b_value(state64);
            }
        }
    }

    eq_test_cases.push_back(test_case);

    // Collect batch, scalar, stateful data for equivalence tests
    // Stateful has no multidimensional batch calls, it only follows the advancement policy,
    // Origin is therefore reset between each row, to simulate multi-dimensional batch behavior
    test_case = equivalence_test_case();
    test_case.test = EquivalenceTests::Dispatched;
    test_case.state = EquivalenceState::Stateful;
    test_case.batch = EquivalenceBatch::Batch;

    // Fill in the 1D values for the equivalence test case
    sh::set_dimensions(state32, 1);
    sh::set_dimensions(state64, 1);

    sh::set_origin(state32, {{0}});
    sh::set_origin(state64, {{0}});

    data_32b = test_case.values_1d_32b.data();
    data_64b = test_case.values_1d_64b.data();
    sh::next_32b_values(state32, data_32b, equivalence_values);
    sh::next_64b_values(state64, data_64b, equivalence_values);

    // Fill in the 2D values for the equivalence test case
    sh::set_dimensions(state32, 2);
    sh::set_dimensions(state64, 2);

    data_32b = test_case.values_2d_32b.data();    
    data_64b = test_case.values_2d_64b.data();

    // Divided into two parts: first equivalence_values - 5, then 5
    // To test that the state correctly handles partial row advancements and resets the origin for the remaining values
    for(std::size_t y = 0; y < equivalence_values; ++y) {
        sh::set_origin(state32, {{0, static_cast<std::int32_t>(y)}});
        sh::set_origin(state64, {{0, static_cast<std::int64_t>(y)}});

        sh::next_32b_values(state32, data_32b, equivalence_values - 5);
        sh::next_64b_values(state64, data_64b, equivalence_values - 5);

        data_32b += equivalence_values - 5;
        data_64b += equivalence_values - 5;

        sh::next_32b_values(state32, data_32b, 5);
        sh::next_64b_values(state64, data_64b, 5);
        data_32b += 5;
        data_64b += 5;
    }

    // Fill in the 3D values for the equivalence test case
    sh::set_dimensions(state32, 3);
    sh::set_dimensions(state64, 3);

    data_32b = test_case.values_3d_32b.data();    
    data_64b = test_case.values_3d_64b.data();

    for(std::size_t z = 0; z < equivalence_values; ++z) {
        for(std::size_t y = 0; y < equivalence_values; ++y) {
            sh::set_origin(state32, {{0, static_cast<std::int32_t>(y), static_cast<std::int32_t>(z)}});
            sh::set_origin(state64, {{0, static_cast<std::int64_t>(y), static_cast<std::int64_t>(z)}});

            sh::next_32b_values(state32, data_32b, equivalence_values);
            sh::next_64b_values(state64, data_64b, equivalence_values);

            data_32b += equivalence_values;
            data_64b += equivalence_values;
        }
    }

    eq_test_cases.push_back(test_case);

    // Run equivalence tests
    // First pushed test in the vector is considered the reference for equivalence comparisons
    std::print("Running equivalence tests for selected streams of values...\n");
    const auto &reference_test_case = eq_test_cases.front();
    for(std::size_t i = 1; i < eq_test_cases.size(); ++i) {
        const auto &test_case = eq_test_cases[i];

        std::print("Running equivalence test for: ");
        switch(test_case.test) {
        case EquivalenceTests::Scalar:
            std::print("Scalar");
            break;
        case EquivalenceTests::Avx2:
            std::print("Avx2");
            break;
        case EquivalenceTests::Cuda:
            std::print("Cuda");
            break;
        case EquivalenceTests::Dispatched:
            std::print("Dispatched");
            break;
        }
        std::print(", {}, {}\n", 
            test_case.state == EquivalenceState::Stateless ? "Stateless" : "Stateful",
            test_case.batch == EquivalenceBatch::Batch ? "Batch" : "Single");

        // Compare 1D values
        for(std::size_t i = 0; i < equivalence_values; ++i) {
            if(test_case.values_1d_32b[i] != reference_test_case.values_1d_32b[i]) {
                ++failures;
                failed = true;
                std::print("32b 1D values mismatch at index {}\n", i);
            }
            if(test_case.values_1d_64b[i] != reference_test_case.values_1d_64b[i]) {
                ++failures;
                failed = true;
                std::print("64b 1D values mismatch at index {}\n", i);
            }
        }

        // Compare 2D values
        for(std::size_t y = 0; y < equivalence_values; ++y) {
            for(std::size_t x = 0; x < equivalence_values; ++x) {
                std::size_t idx = y * equivalence_values + x;
                if(test_case.values_2d_32b[idx] != reference_test_case.values_2d_32b[idx]) {
                    ++failures;
                    failed = true;
                    std::print("32b 2D values mismatch at index ({}, {})\n", x, y);
                }
                if(test_case.values_2d_64b[idx] != reference_test_case.values_2d_64b[idx]) {
                    ++failures;
                    failed = true;
                    std::print("64b 2D values mismatch at index ({}, {})\n", x, y);
                }
            }
        }

        // Compare 3D values
        for(std::size_t z = 0; z < equivalence_values; ++z) {
            for(std::size_t y = 0; y < equivalence_values; ++y) {
                for(std::size_t x = 0; x < equivalence_values; ++x) {
                    std::size_t idx = z * equivalence_values * equivalence_values + y * equivalence_values + x;
                    if(test_case.values_3d_32b[idx] != reference_test_case.values_3d_32b[idx]) {
                        ++failures;
                        failed = true;
                        std::print("32b 3D values mismatch at index ({}, {}, {})\n", x, y, z);
                    }
                    if(test_case.values_3d_64b[idx] != reference_test_case.values_3d_64b[idx]) {
                        ++failures;
                        failed = true;
                        std::print("64b 3D values mismatch at index ({}, {}, {})\n", x, y, z);
                    }
                }
            }
        }
    }

    if(failed) {
        std::print("Regression tests completed with failures.\n");
        return 1;
    }
    std::print("Regression tests passed successfully.\n");
    return 0;
}

