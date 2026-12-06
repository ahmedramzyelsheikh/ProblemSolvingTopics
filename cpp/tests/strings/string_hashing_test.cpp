#include <doctest/doctest.h>

#include <random>
#include <string>
#include <vector>

#include "strings/string_hashing.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

}

TEST_CASE("substring hashes are equal exactly when the substrings are equal") {
    std::mt19937_64 rng(1001);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 30, 2);
        const StringHash h(s);
        for (std::size_t l1 = 0; l1 < s.size(); ++l1) {
            for (std::size_t r1 = l1 + 1; r1 <= s.size(); ++r1) {
                const std::size_t l2 = rng() % (s.size() - (r1 - l1) + 1);
                const std::size_t r2 = l2 + (r1 - l1);
                REQUIRE((h.get(l1, r1) == h.get(l2, r2)) == (s.substr(l1, r1 - l1) == s.substr(l2, r2 - l2)));
            }
        }
    }
}

TEST_CASE("Rabin-Karp finds every occurrence") {
    CHECK(rabin_karp("abababa", "aba") == std::vector<std::size_t>{0, 2, 4});
    CHECK(rabin_karp("abc", "abcd").empty());
    std::mt19937_64 rng(1002);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string text = random_string(rng, rng() % 40, 2);
        const std::string pattern = random_string(rng, 1 + rng() % 4, 2);
        std::vector<std::size_t> expected;
        for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i) {
            if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(i);
        }
        REQUIRE(rabin_karp(text, pattern) == expected);
    }
}

TEST_CASE("longest common prefix and comparison of substrings") {
    std::mt19937_64 rng(1003);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 40, 2);
        const StringHash h(s);
        for (int query = 0; query < 30; ++query) {
            const std::size_t i = rng() % s.size();
            const std::size_t j = rng() % s.size();
            std::size_t expected = 0;
            while (std::max(i, j) + expected < s.size() && s[i + expected] == s[j + expected]) ++expected;
            REQUIRE(longest_common_prefix(h, i, j) == expected);
            const std::size_t r1 = i + 1 + rng() % (s.size() - i);
            const std::size_t r2 = j + 1 + rng() % (s.size() - j);
            const int naive = s.substr(i, r1 - i).compare(s.substr(j, r2 - j));
            REQUIRE(compare_substrings(h, s, i, r1, j, r2) == (naive < 0 ? -1 : (naive > 0 ? 1 : 0)));
        }
    }
}

TEST_CASE("longest repeated substring") {
    CHECK(longest_repeated_substring("banana") == 3);
    CHECK(longest_repeated_substring("abcd") == 0);
    CHECK(longest_repeated_substring("aaaa") == 3);
    std::mt19937_64 rng(1004);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const std::string s = random_string(rng, rng() % 25, 3);
        std::size_t expected = 0;
        for (std::size_t i = 0; i < s.size(); ++i) {
            for (std::size_t j = i + 1; j < s.size(); ++j) {
                std::size_t k = 0;
                while (j + k < s.size() && s[i + k] == s[j + k]) ++k;
                expected = std::max(expected, k);
            }
        }
        REQUIRE(longest_repeated_substring(s) == expected);
    }
}
