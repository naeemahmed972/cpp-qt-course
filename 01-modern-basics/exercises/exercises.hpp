#pragma once
// Module 01 exercises. Read the matching lesson first, then implement the
// functions in exercises.cpp until every test in tests.cpp passes.
//
// Don't change this header. The tests depend on these exact signatures.

#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace m01 {

// ───────────── Lesson 1: auto, brace init, enum class ─────────────

enum class TempUnit { Celsius, Fahrenheit, Kelvin };

// Convert `value` from one unit to another.
// Hint: convert to Celsius first, then from Celsius to the target.
//   K = C + 273.15        F = C * 9/5 + 32
double convert_temperature(double value, TempUnit from, TempUnit to);

// "°C", "°F" or "K"
std::string_view unit_symbol(TempUnit unit);

// ───────────── Lesson 2: references, const, strings ─────────────

// Change every letter in `text` to upper case (modifies the caller's string).
void to_upper_in_place(std::string& text);

// Return `text` without leading/trailing whitespace (" \t\n\r\f\v").
// Returns a view INTO the original text, so nothing is copied.
std::string_view trim(std::string_view text);

// Number of whitespace-separated words. "  one  two\tthree\n" -> 3
std::size_t count_words(std::string_view text);

// ───────────── Lesson 3: containers, range-for, structured bindings ─────────────

// A new vector with only the even numbers, in the original order.
std::vector<int> keep_even(const std::vector<int>& values);

// Count words. A word is a run of letters (std::isalpha), stored in lower case.
// "The cat, the HAT!" -> { {"cat",1}, {"hat",1}, {"the",2} }
std::map<std::string, int> word_frequencies(std::string_view text);

// The {word, count} with the highest count. On a tie, the alphabetically first word wins.
// Precondition: `freq` is not empty.
std::pair<std::string, int> most_frequent_word(const std::map<std::string, int>& freq);

// ───────────── Lesson 4: constexpr, lambdas, optional, format ─────────────

// n! computed at COMPILE time when possible. factorial(0) == 1. Precondition: 0 <= n <= 20.
// (constexpr functions must be defined in the header. Implement this one right here.)
constexpr long long factorial([[maybe_unused]] int n)
{
    // TODO: replace this with a loop (and remove [[maybe_unused]]).
    return 0;
}

// How many values are strictly greater than `threshold`?
// Use std::ranges::count_if with a lambda, not a hand-written loop.
std::size_t count_greater_than(const std::vector<int>& values, int threshold);

// Parse a number such as "3.14" or "  -42 ". Surrounding whitespace is allowed.
// Return std::nullopt if the text is not exactly one valid number ("abc", "1.5x", "").
// Use std::from_chars (from <charconv>) and your trim() function.
std::optional<double> parse_double(std::string_view text);

struct Stats {
    std::size_t count{};
    double min{};
    double max{};
    double mean{};
    double stddev{};   // population standard deviation: sqrt( sum((x-mean)^2) / count )
};

// Statistics of `values`, or std::nullopt if `values` is empty.
std::optional<Stats> compute_stats(const std::vector<double>& values);

// Label left-aligned in 8 columns, value right-aligned in 12 columns, 3 decimals:
//   format_stat_line("mean", 5.0) == "mean           5.000"
// Use std::format.
std::string format_stat_line(std::string_view label, double value);

} // namespace m01
