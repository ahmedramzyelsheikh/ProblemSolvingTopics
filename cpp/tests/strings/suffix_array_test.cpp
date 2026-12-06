#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "strings/suffix_array.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

}

TEST_CASE("suffix array and LCP of banana") {
    CHECK(suffix_array("banana") == std::vector<int>{5, 3, 1, 0, 4, 2});
    CHECK(lcp_array(std::string("banana"), suffix_array("banana")) == std::vector<int>{1, 3, 0, 0, 2});
    CHECK(suffix_array("").empty());
    CHECK(count_distinct_substrings("banana") == 15);
}

TEST_CASE("suffix array, LCP and occurrence counts match sorting the suffixes") {
    std::mt19937_64 rng(6001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 40, 1 + static_cast<int>(rng() % 3));
        const int n = static_cast<int>(s.size());
        std::vector<int> expected(s.size());
        std::iota(expected.begin(), expected.end(), 0);
        std::sort(expected.begin(), expected.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
        const std::vector<int> sa = suffix_array(s);
        REQUIRE(sa == expected);
        const std::vector<int> lcp = lcp_array(s, sa);
        for (int i = 0; i + 1 < n; ++i) {
            int k = 0;
            while (sa[i] + k < n && sa[i + 1] + k < n && s[sa[i] + k] == s[sa[i + 1] + k]) ++k;
            REQUIRE(lcp[i] == k);
        }
        const std::string pattern = random_string(rng, 1 + rng() % 3, 2);
        int occurrences = 0;
        for (std::size_t i = 0; i + pattern.size() <= s.size(); ++i) occurrences += s.compare(i, pattern.size(), pattern) == 0;
        REQUIRE(count_occurrences(s, sa, pattern) == occurrences);
    }
}

TEST_CASE("distinct substrings, k-th substring and longest common substring") {
    std::mt19937_64 rng(6002);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 15, 2 + static_cast<int>(rng() % 2));
        std::set<std::string> all;
        for (std::size_t i = 0; i < s.size(); ++i) {
            for (std::size_t len = 1; i + len <= s.size(); ++len) all.insert(s.substr(i, len));
        }
        REQUIRE(count_distinct_substrings(s) == static_cast<long long>(all.size()));
        long long k = 1;
        for (const std::string& t : all) REQUIRE(kth_distinct_substring(s, k++) == t);
        REQUIRE(kth_distinct_substring(s, k).empty());

        const std::string a = random_string(rng, rng() % 15, 2);
        const std::string b = random_string(rng, rng() % 15, 2);
        int best = 0;
        for (std::size_t i = 0; i < a.size(); ++i) {
            for (std::size_t j = 0; j < b.size(); ++j) {
                int len = 0;
                while (i + static_cast<std::size_t>(len) < a.size() && j + static_cast<std::size_t>(len) < b.size() && a[i + len] == b[j + len]) ++len;
                best = std::max(best, len);
            }
        }
        REQUIRE(longest_common_substring(a, b) == best);
    }
}
