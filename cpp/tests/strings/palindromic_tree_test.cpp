#include <doctest/doctest.h>

#include <map>
#include <random>
#include <string>
#include <vector>

#include "strings/palindromic_tree.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

bool is_palindrome(const std::string& t) { return std::string(t.rbegin(), t.rend()) == t; }

}

TEST_CASE("palindromic tree of eertree") {
    PalindromicTree tree;
    for (char c : std::string("eertree")) tree.add(c);
    CHECK(tree.distinct_palindromes() == 7);
    CHECK(tree.longest_suffix_palindromes() == std::vector<int>{1, 2, 1, 1, 3, 5, 7});
}

TEST_CASE("distinct palindromes, occurrence counts and per-position counts match brute force") {
    std::mt19937_64 rng(8001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int alphabet = 1 + static_cast<int>(rng() % 3);
        const std::string s = random_string(rng, rng() % 30, alphabet);
        PalindromicTree tree(alphabet);
        int created = 0;
        for (char c : s) created += tree.add(c);
        std::map<std::string, long long> expected;
        std::vector<int> longest(s.size(), 0);
        std::vector<int> ending(s.size(), 0);
        for (std::size_t i = 0; i < s.size(); ++i) {
            for (std::size_t len = 1; i + len <= s.size(); ++len) {
                const std::string t = s.substr(i, len);
                if (!is_palindrome(t)) continue;
                ++expected[t];
                const std::size_t end = i + len - 1;
                longest[end] = std::max(longest[end], static_cast<int>(len));
                ++ending[end];
            }
        }
        REQUIRE(tree.distinct_palindromes() == static_cast<int>(expected.size()));
        REQUIRE(created == static_cast<int>(expected.size()));
        const std::vector<long long> occurrences = tree.occurrences();
        std::map<std::string, long long> actual;
        for (int node = 2; node < tree.size(); ++node) actual[tree.palindrome(node)] = occurrences[node];
        REQUIRE(actual == expected);
        REQUIRE(tree.longest_suffix_palindromes() == longest);
        REQUIRE(tree.palindromes_ending_at() == ending);
    }
}
