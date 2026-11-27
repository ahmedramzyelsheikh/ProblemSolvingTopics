#include <doctest/doctest.h>

#include <random>
#include <string>

#include "dynamic_programming/digit_dp.hpp"

using namespace ps::dp;

namespace {

int digit_sum(long long x) {
    int s = 0;
    for (; x > 0; x /= 10) s += static_cast<int>(x % 10);
    return s;
}

bool no_adjacent_equal(long long x) {
    const std::string s = std::to_string(x);
    for (std::size_t i = 1; i < s.size(); ++i) {
        if (s[i] == s[i - 1]) return false;
    }
    return true;
}

}

TEST_CASE("digit DP counts match direct enumeration") {
    CHECK(count_no_adjacent_equal(123, 321) == 171);
    CHECK(count_no_adjacent_equal(0, 0) == 1);
    CHECK(count_digit_sum(100, 1) == 3);
    CHECK(total_digit_sum(12) == 51);
    CHECK(count_no_adjacent_equal(0, 1'000'000'000'000'000'000LL) > 0);
    long long direct_ok = 0;
    long long direct_sum = 0;
    for (long long x = 0; x <= 3000; ++x) {
        direct_ok += no_adjacent_equal(x);
        direct_sum += digit_sum(x);
        REQUIRE(count_no_adjacent_equal(0, x) == direct_ok);
        REQUIRE(total_digit_sum(x) == direct_sum);
    }
    std::mt19937_64 rng(1003);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const long long lo = static_cast<long long>(rng() % 5000);
        const long long hi = lo + static_cast<long long>(rng() % 5000);
        const int s = static_cast<int>(rng() % 30);
        long long ok = 0;
        long long with_sum = 0;
        for (long long x = lo; x <= hi; ++x) ok += no_adjacent_equal(x);
        for (long long x = 0; x <= hi; ++x) with_sum += digit_sum(x) == s;
        REQUIRE(count_no_adjacent_equal(lo, hi) == ok);
        REQUIRE(count_digit_sum(hi, s) == with_sum);
    }
}
