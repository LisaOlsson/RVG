// Util includes
#include "string_utils.hpp"

// Algorithm includes
#include "rvg_simplehash.hpp"
#include "tests/test.hpp"

#include <iomanip>
#include <chrono>
#include <sstream>
#include <iostream>
#include <cctype>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <cstdlib>
#include <utility>
#include <cmath>


// 2D vector of parsed args. Each rows contain tags to be matched with an implicit AND when 
// matching test-tags. Rows are OR'd.
std::vector<std::vector<std::string>> filter_tags = {};

bool is_valid_integer(const std::string& s) {
    if(s.empty()) return false;
    for(char c : s) {
        if(!std::isdigit(c)) return false;
    }
    return true;
}

int main(int argc, char **argv) {

    try {
        std::string args;
        std::string::size_type br_start = std::string::npos;
        std::string::size_type br_end = std::string::npos;

        // Concatenate argument strings into one string, and do some validity checks.
        if(argc > 1) {
            for(int i = 1; i < argc; i++) {
                args += rvg::string::to_lower(argv[i]);
                args += ' '; // add space between args
            }

            br_start = args.find("[");
            br_end = args.find("]", br_start); 
            if(br_start == std::string::npos || br_end == std::string::npos) {
                throw std::runtime_error("Arguments must contain at least one '[' - ']' pair");
            }
        } else {
            // No args mean run all tests
            filter_tags.push_back({"all"});
        }

        // Check for dash-arguments befor parsing tags
        std::string::size_type dash_start = args.find("--");
        while(dash_start != std::string::npos && dash_start < br_start) {
            // Separate and handle dash-arguments here if needed
            std::string::size_type cmd_start = dash_start + 2;

            std::string::size_type cmd_end = args.find("=", cmd_start);
            if(cmd_end == std::string::npos)
                throw std::runtime_error("Invalid dash-argument format");

            std::string::size_type arg_end = args.find(" ", cmd_end);
            if(arg_end == std::string::npos)
                arg_end = args.size();

            std::string dash_cmd = args.substr(cmd_start, cmd_end - cmd_start);
            std::string dash_arg = args.substr(cmd_end + 1, arg_end - cmd_end - 1);

            if(dash_cmd == "runs") {
                if(!is_valid_integer(dash_arg))
                    throw std::runtime_error("Invalid value for --runs");

                std::int32_t iterations = std::stoi(dash_arg);
                if(iterations <= 0 || iterations >= 128)
                    throw std::runtime_error("Runs must be a positive number less than 128");

                rvg::tests::testconfig.num_tests = iterations;
            } else if(dash_cmd == "iterations_exp") {
                if(!is_valid_integer(dash_arg))
                    throw std::runtime_error("Invalid value for --iterations_exp");

                std::int32_t iterations = std::stoi(dash_arg);
                if(iterations <= 0 || iterations > 30)
                    throw std::runtime_error("Iterations_exp must be a positive number less than 31");

                rvg::tests::testconfig.iterations_1d = 1u << iterations;
                rvg::tests::testconfig.iterations_2d = std::lround(std::sqrt(1u << iterations));
                rvg::tests::testconfig.iterations_3d = std::lround(std::cbrt(1u << iterations));
            } else if(dash_cmd == "cpu") {
                if(!is_valid_integer(dash_arg))
                    throw std::runtime_error("Invalid value for --cpu");

                std::int32_t cpu_index = std::stoi(dash_arg);
                const auto cpus = rvg::tests::available_cpus();

                if (cpu_index < 0 || static_cast<std::size_t>(cpu_index) >= cpus.size())
                    throw std::runtime_error("Invalid CPU index");

                rvg::tests::testconfig.cpu_index = cpu_index;
            } else {
                throw std::runtime_error("Unknown dash command: " + dash_cmd);
            }

            dash_start = args.find("--", arg_end);
        }

        // Parse args and create filters.
        while(br_start != std::string::npos && br_end != std::string::npos) {


            std::string tag_group = args.substr(br_start + 1, br_end - br_start - 1);

            std::istringstream stream(tag_group);

            std::string tag;

            // Only parse tag groups that actually contain tags.
            if(tag_group.size() > 0) {
                std::vector<std::string> row;

                while(stream >> tag) {
                    row.push_back(tag);
                }

                filter_tags.push_back(std::move(row));
            } else {
                // If the tag group is empty, default to "all"
                filter_tags.push_back({"all"});
            }

 
            br_start = args.find("[", br_end);
            br_end = args.find("]", br_start); 
        }

        rvg::tests::test_all(filter_tags);

    } catch (const std::exception &error) {
        std::cerr << "Benchmark error: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

}


