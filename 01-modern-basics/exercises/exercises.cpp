// Module 01: implement each function, replacing the TODO stubs.
// Build with Ctrl+B in Qt Creator, then run the tests (Alt+8 → Test Results).
// Remove [[maybe_unused]] from a parameter once you use it.

#include "exercises.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cmath>
#include <format>

namespace m01 {

// ───────────── Lesson 1 ─────────────

double convert_temperature([[maybe_unused]] double value, [[maybe_unused]] TempUnit from,
                           [[maybe_unused]] TempUnit to)
{
    // TODO
    return 0.0;
}

std::string_view unit_symbol([[maybe_unused]] TempUnit unit)
{
    // TODO: use a switch over the enum class
    return "";
}

// ───────────── Lesson 2 ─────────────

void to_upper_in_place([[maybe_unused]] std::string& text)
{
    // TODO
}

std::string_view trim([[maybe_unused]] std::string_view text)
{
    // TODO: hint: text.find_first_not_of(...) / find_last_not_of(...)
    return {};
}

std::size_t count_words([[maybe_unused]] std::string_view text)
{
    // TODO
    return 0;
}

// ───────────── Lesson 3 ─────────────

std::vector<int> keep_even([[maybe_unused]] const std::vector<int>& values)
{
    // TODO
    return {};
}

std::map<std::string, int> word_frequencies([[maybe_unused]] std::string_view text)
{
    // TODO
    return {};
}

std::pair<std::string, int> most_frequent_word([[maybe_unused]] const std::map<std::string, int>& freq)
{
    // TODO: use a range-for with structured bindings:  for (const auto& [word, count] : freq)
    return {};
}

// ───────────── Lesson 4 ─────────────

std::size_t count_greater_than([[maybe_unused]] const std::vector<int>& values,
                               [[maybe_unused]] int threshold)
{
    // TODO
    return 0;
}

std::optional<double> parse_double([[maybe_unused]] std::string_view text)
{
    // TODO
    return std::nullopt;
}

std::optional<Stats> compute_stats([[maybe_unused]] const std::vector<double>& values)
{
    // TODO
    return std::nullopt;
}

std::string format_stat_line([[maybe_unused]] std::string_view label, [[maybe_unused]] double value)
{
    // TODO
    return {};
}

} // namespace m01
