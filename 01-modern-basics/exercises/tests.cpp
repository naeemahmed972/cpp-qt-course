// Module 01 tests. Read them, they show exactly what is expected.
// You shouldn't need to edit this file.

#include "exercises.hpp"

#include <gtest/gtest.h>

using namespace m01;   // fine in a .cpp test file, never in a header

// ───────────── Lesson 1 ─────────────

TEST(Lesson1, CelsiusToFahrenheit)
{
    EXPECT_DOUBLE_EQ(convert_temperature(100.0, TempUnit::Celsius, TempUnit::Fahrenheit), 212.0);
    EXPECT_DOUBLE_EQ(convert_temperature(-40.0, TempUnit::Celsius, TempUnit::Fahrenheit), -40.0);
}

TEST(Lesson1, FahrenheitAndKelvin)
{
    EXPECT_NEAR(convert_temperature(32.0, TempUnit::Fahrenheit, TempUnit::Kelvin), 273.15, 1e-9);
    EXPECT_NEAR(convert_temperature(0.0, TempUnit::Kelvin, TempUnit::Celsius), -273.15, 1e-9);
    EXPECT_NEAR(convert_temperature(300.0, TempUnit::Kelvin, TempUnit::Fahrenheit), 80.33, 1e-9);
}

TEST(Lesson1, SameUnitIsUnchanged)
{
    EXPECT_DOUBLE_EQ(convert_temperature(12.5, TempUnit::Kelvin, TempUnit::Kelvin), 12.5);
}

TEST(Lesson1, UnitSymbols)
{
    EXPECT_EQ(unit_symbol(TempUnit::Celsius), "°C");
    EXPECT_EQ(unit_symbol(TempUnit::Fahrenheit), "°F");
    EXPECT_EQ(unit_symbol(TempUnit::Kelvin), "K");
}

// ───────────── Lesson 2 ─────────────

TEST(Lesson2, ToUpperModifiesCallersString)
{
    std::string s{"Hello, Qt 6!"};
    to_upper_in_place(s);
    EXPECT_EQ(s, "HELLO, QT 6!");
}

TEST(Lesson2, Trim)
{
    EXPECT_EQ(trim("  hello  "), "hello");
    EXPECT_EQ(trim("\t\n x y \r\n"), "x y");
    EXPECT_EQ(trim("no-spaces"), "no-spaces");
    EXPECT_EQ(trim(""), "");
    EXPECT_EQ(trim("     "), "");
}

TEST(Lesson2, TrimReturnsViewIntoOriginal)
{
    const std::string original{"  abc  "};
    const std::string_view result = trim(original);
    ASSERT_EQ(result, "abc");
    EXPECT_EQ(result.data(), original.data() + 2) << "trim() must not copy the characters";
}

TEST(Lesson2, CountWords)
{
    EXPECT_EQ(count_words(""), 0u);
    EXPECT_EQ(count_words("   "), 0u);
    EXPECT_EQ(count_words("one"), 1u);
    EXPECT_EQ(count_words("  one  two\tthree\n"), 3u);
}

// ───────────── Lesson 3 ─────────────

TEST(Lesson3, KeepEven)
{
    EXPECT_EQ(keep_even({1, 2, 3, 4, -6, 7}), (std::vector<int>{2, 4, -6}));
    EXPECT_TRUE(keep_even({}).empty());
    EXPECT_TRUE(keep_even({1, 3, 5}).empty());
}

TEST(Lesson3, WordFrequencies)
{
    const std::map<std::string, int> expected{{"cat", 1}, {"hat", 1}, {"the", 2}};
    EXPECT_EQ(word_frequencies("The cat, the HAT!"), expected);
    EXPECT_TRUE(word_frequencies("  123 ... !!").empty());
}

TEST(Lesson3, MostFrequentWord)
{
    const auto [word, count] = most_frequent_word({{"apple", 2}, {"kiwi", 5}, {"pear", 1}});
    EXPECT_EQ(word, "kiwi");
    EXPECT_EQ(count, 5);
}

TEST(Lesson3, MostFrequentWordTieGoesToAlphabeticallyFirst)
{
    const auto result = most_frequent_word({{"zebra", 3}, {"ant", 3}, {"moose", 1}});
    EXPECT_EQ(result, (std::pair<std::string, int>{"ant", 3}));
}

// ───────────── Lesson 4 ─────────────

TEST(Lesson4, FactorialIsConstexpr)
{
    constexpr long long f5 = factorial(5);   // fails to COMPILE if factorial isn't constexpr
    EXPECT_EQ(f5, 120);
    EXPECT_EQ(factorial(0), 1);
    EXPECT_EQ(factorial(20), 2'432'902'008'176'640'000LL);
}

TEST(Lesson4, CountGreaterThan)
{
    EXPECT_EQ(count_greater_than({1, 5, 10, 15}, 5), 2u);
    EXPECT_EQ(count_greater_than({}, 0), 0u);
}

TEST(Lesson4, ParseDoubleValid)
{
    EXPECT_EQ(parse_double("3.14"), 3.14);
    EXPECT_EQ(parse_double("  -42 "), -42.0);
    EXPECT_EQ(parse_double("1e3"), 1000.0);
}

TEST(Lesson4, ParseDoubleInvalid)
{
    EXPECT_EQ(parse_double(""), std::nullopt);
    EXPECT_EQ(parse_double("abc"), std::nullopt);
    EXPECT_EQ(parse_double("1.5x"), std::nullopt);
    EXPECT_EQ(parse_double("1 2"), std::nullopt);
}

TEST(Lesson4, ComputeStats)
{
    const auto stats = compute_stats({2, 4, 4, 4, 5, 5, 7, 9});
    ASSERT_TRUE(stats.has_value());
    EXPECT_EQ(stats->count, 8u);
    EXPECT_DOUBLE_EQ(stats->min, 2.0);
    EXPECT_DOUBLE_EQ(stats->max, 9.0);
    EXPECT_DOUBLE_EQ(stats->mean, 5.0);
    EXPECT_DOUBLE_EQ(stats->stddev, 2.0);
}

TEST(Lesson4, ComputeStatsEmpty)
{
    EXPECT_FALSE(compute_stats({}).has_value());
}

TEST(Lesson4, FormatStatLine)
{
    EXPECT_EQ(format_stat_line("mean", 5.0), std::string{"mean    "} + "       5.000");
    EXPECT_EQ(format_stat_line("max", 1234.5678), std::string{"max     "} + "    1234.568");
}
