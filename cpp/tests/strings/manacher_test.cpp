#include <doctest/doctest.h>

#include <random>
#include <string>
#include <vector>

#include "strings/manacher.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

bool naive_palindrome(const std::string& s, int left, int right) {
    for (int i = left, j = right - 1; i < j; ++i, --j) {
        if (s[i] != s[j]) return false;
    }
    return true;
}

}

TEST_CASE("palindrome radii match the definition") {
    const PalindromeRadii radii = manacher("abacaba");
    CHECK(radii.odd == std::vector<int>{1, 2, 1, 4, 1, 2, 1});
    CHECK(radii.even == std::vector<int>{0, 0, 0, 0, 0, 0, 0});
    std::mt19937_64 rng(4001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 30, 2);
        const int n = static_cast<int>(s.size());
        const PalindromeRadii r = manacher(s);
        for (int i = 0; i < n; ++i) {
            int odd = 0;
            while (i - odd >= 0 && i + odd < n && naive_palindrome(s, i - odd, i + odd + 1)) ++odd;
            REQUIRE(r.odd[i] == odd);
            int even = 0;
            while (i - even - 1 >= 0 && i + even < n && naive_palindrome(s, i - even - 1, i + even + 1)) ++even;
            REQUIRE(r.even[i] == even);
        }
    }
}

TEST_CASE("longest palindrome, count and O(1) checks") {
    CHECK(longest_palindrome("babad") == std::pair<int, int>{0, 3});
    CHECK(longest_palindrome("cbbd") == std::pair<int, int>{1, 2});
    CHECK(count_palindromic_substrings("aaa") == 6);
    std::mt19937_64 rng(4002);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 25, 2 + static_cast<int>(rng() % 2));
        const int n = static_cast<int>(s.size());
        const PalindromeChecker checker(s);
        long long count = 0;
        std::pair<int, int> best{0, 0};
        for (int left = 0; left < n; ++left) {
            for (int right = left + 1; right <= n; ++right) {
                const bool palindrome = naive_palindrome(s, left, right);
                REQUIRE(checker.is_palindrome(left, right) == palindrome);
                if (palindrome) {
                    ++count;
                    if (right - left > best.second) best = {left, right - left};
                }
            }
        }
        REQUIRE(count_palindromic_substrings(s) == count);
        REQUIRE(longest_palindrome(s) == best);
    }
}
