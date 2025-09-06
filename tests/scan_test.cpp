#include <gtest/gtest.h>
#include <print>

#include "scan.hpp"

TEST(ScanBasicTypes, IntegerWithDefaultPlaceholder) {
    auto result = stdx::scan<int>("123", "{}");
    ASSERT_TRUE(result.has_value());

    auto [value] = result->values();
    ASSERT_EQ(value, 123);
}

TEST(ScanBasicTypes, StringWithDefaultPlaceholder) {
    auto result = stdx::scan<std::string>("test", "{}");
    ASSERT_TRUE(result.has_value());
    
    auto [string_value] = result->values();
    ASSERT_EQ(string_value, "test");
}

TEST(ScanFormatSpecifiers, SignedIntegerWithPercentD) {
    auto result = stdx::scan<int>("-42", "{%d}");
    ASSERT_TRUE(result.has_value());
    
    auto [number] = result->values();
    ASSERT_EQ(number, -42);
}

TEST(ScanFormatSpecifiers, UnsignedIntegerWithPercentU) {
    auto result = stdx::scan<unsigned>("128", "{%u}");
    ASSERT_TRUE(result.has_value());
    
    auto [unsigned_number] = result->values();
    ASSERT_EQ(unsigned_number, 128u);
}

TEST(ScanFormatSpecifiers, DoubleWithPercentF) {
    auto result = stdx::scan<double>("1.618", "{%f}");
    ASSERT_TRUE(result.has_value());
    
    auto [double_value] = result->values();
    ASSERT_DOUBLE_EQ(double_value, 1.618);
}

TEST(ScanFormatSpecifiers, StringWithPercentS) {
    auto result = stdx::scan<std::string>("scanner", "{%s}");
    ASSERT_TRUE(result.has_value());
    
    auto [text] = result->values();
    ASSERT_EQ(text, "scanner");
}

TEST(ScanMultipleValues, ThreeDifferentTypesWithSpecifiers) {
    auto result = stdx::scan<int, std::string, double>("10 text 3.14", "{%d} {%s} {%f}");
    ASSERT_TRUE(result.has_value());
    
    auto [integer, str, floating] = result->values();
    ASSERT_EQ(integer, 10);
    ASSERT_EQ(str, "text");
    ASSERT_DOUBLE_EQ(floating, 3.14);
}

TEST(ScanMultipleValues, MixedDefaultAndExplicitSpecifiers) {
    auto result = stdx::scan<int, double>("8 9.99", "{} {%f}");
    ASSERT_TRUE(result.has_value());
    
    auto [int_val, double_val] = result->values();
    ASSERT_EQ(int_val, 8);
    ASSERT_DOUBLE_EQ(double_val, 9.99);
}

TEST(ScanWithLiterals, PrefixLiteralBeforePlaceholder) {
    auto result = stdx::scan<int>("number=777", "number={%d}");
    ASSERT_TRUE(result.has_value());
    
    auto [num] = result->values();
    ASSERT_EQ(num, 777);
}

TEST(ScanWithLiterals, SuffixLiteralAfterPlaceholder) {
    auto result = stdx::scan<long>("500ms", "{%d}ms");
    ASSERT_TRUE(result.has_value());
    
    auto [long_value] = result->values();
    ASSERT_EQ(long_value, 500L);
}

TEST(ScanErrorCases, MissingPercentSignInSpecifier) {
    auto result = stdx::scan<int>("5", "{x}");
    ASSERT_FALSE(result.has_value());
}

TEST(ScanErrorCases, OversizedFormatSpecifier) {
    auto result = stdx::scan<int>("2", "{%dx}");
    ASSERT_FALSE(result.has_value());
}

TEST(ScanErrorCases, NegativeValueForUnsignedType) {
    auto result = stdx::scan<unsigned>("-5", "{%u}");
    ASSERT_FALSE(result.has_value());
}

TEST(ScanErrorCases, LiteralTextMismatchInInput) {
    auto result = stdx::scan<int>("abc123xyz", "prefix {%d} suffix");
    ASSERT_FALSE(result.has_value());
}