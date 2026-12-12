// csvstat v0.1: summary statistics for a one-column file of numbers.
// Spec: see README.md in this folder.
//
// Use the functions you wrote and tested in ../exercises (parse_double,
// compute_stats, format_stat_line). Professionals don't rewrite tested code.

#include "exercises.hpp"

#include <fstream>
#include <print>
#include <span>
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
    // std::span gives safe, bounds-aware access to argv. We'll cover span properly in Module 04.
    const std::span<char*> args(argv, static_cast<std::size_t>(argc));

    if (args.size() != 2) {
        std::println(stderr, "usage: csvstat <file>");
        return 1;
    }

    // TODO 1: open the file with std::ifstream. If it fails, print
    //         "error: cannot open <file>" to stderr and return 1.

    // TODO 2: read it line by line with std::getline.
    //         - skip lines that are empty after trimming
    //         - parse_double() every other line; keep the good values in a std::vector<double>
    //         - count the lines that failed to parse

    // TODO 3: compute_stats(). If there are no valid numbers, print
    //         "error: no numeric data" to stderr and return 1.

    // TODO 4: print the report exactly as shown in README.md, using format_stat_line().

    std::println("csvstat: not implemented yet");
    return 0;
}
