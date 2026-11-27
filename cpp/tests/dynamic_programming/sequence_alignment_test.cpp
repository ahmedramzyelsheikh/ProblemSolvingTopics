#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <random>
#include <string>

#include "dynamic_programming/sequence_alignment.hpp"

using namespace ps::dp;

namespace {

bool is_subsequence(const std::string& small, const std::string& big) {
    std::size_t i = 0;
    for (char ch : big) {
        if (i < small.size() && small[i] == ch) ++i;
    }
    return i == small.size();
}

int brute_edit(const std::string& a, const std::string& b) {
    if (a.empty()) return static_cast<int>(b.size());
    if (b.empty()) return static_cast<int>(a.size());
    const std::string ra = a.substr(1);
    const std::string rb = b.substr(1);
    if (a[0] == b[0]) return brute_edit(ra, rb);
    return 1 + std::min({brute_edit(ra, rb), brute_edit(ra, b), brute_edit(a, rb)});
}

}

TEST_CASE("LCS and edit distance") {
    CHECK(lcs_length("ABCBDAB", "BDCABA") == 4);
    CHECK(lcs_string("AGGTAB", "GXTXAYB") == "GTAB");
    CHECK(edit_distance("LOVE", "MOVIE") == 2);
    CHECK(edit_distance("", "abc") == 3);
    CHECK(longest_palindromic_subsequence("bbbab") == 4);
    std::mt19937_64 rng(904);
    const auto random_string = [&](int max_length) {
        std::string s(rng() % static_cast<unsigned>(max_length + 1), 'a');
        for (auto& ch : s) ch = static_cast<char>('a' + rng() % 3);
        return s;
    };
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string a = random_string(8);
        const std::string b = random_string(8);
        int best = 0;
        for (unsigned mask = 0; mask < (1u << a.size()); ++mask) {
            std::string sub;
            for (std::size_t i = 0; i < a.size(); ++i) {
                if (mask >> i & 1u) sub.push_back(a[i]);
            }
            if (is_subsequence(sub, b)) best = std::max(best, static_cast<int>(sub.size()));
        }
        REQUIRE(lcs_length(a, b) == best);
        const auto common = lcs_string(a, b);
        REQUIRE(static_cast<int>(common.size()) == best);
        REQUIRE(is_subsequence(common, a));
        REQUIRE(is_subsequence(common, b));
        REQUIRE(edit_distance(a, b) == brute_edit(a, b));
    }
}
