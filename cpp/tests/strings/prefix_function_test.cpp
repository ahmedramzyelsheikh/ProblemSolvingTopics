#include <doctest/doctest.h>

#include <random>
#include <string>
#include <vector>

#include "strings/prefix_function.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

bool is_border(const std::string& s, std::size_t length) { return s.compare(0, length, s, s.size() - length, length) == 0; }

}

TEST_CASE("prefix function matches the definition") {
    CHECK(prefix_function("aabaaab") == std::vector<int>{0, 1, 0, 1, 2, 2, 3});
    CHECK(prefix_function("").empty());
    std::mt19937_64 rng(2001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string s = random_string(rng, rng() % 30, 2);
        const std::vector<int> pi = prefix_function(s);
        for (std::size_t i = 0; i < s.size(); ++i) {
            const std::string prefix = s.substr(0, i + 1);
            int expected = 0;
            for (std::size_t k = 1; k <= i; ++k) {
                if (is_border(prefix, k)) expected = static_cast<int>(k);
            }
            REQUIRE(pi[i] == expected);
        }
    }
}

TEST_CASE("KMP search, prefix occurrence counts, borders and periods") {
    CHECK(kmp_search("abababa", "aba") == std::vector<int>{0, 2, 4});
    CHECK(borders("abacaba") == std::vector<int>{1, 3});
    CHECK(shortest_period("abcabca") == 3);
    std::mt19937_64 rng(2002);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string text = random_string(rng, rng() % 40, 2);
        const std::string pattern = random_string(rng, 1 + rng() % 4, 2);
        std::vector<int> expected;
        for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i) {
            if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(static_cast<int>(i));
        }
        REQUIRE(kmp_search(text, pattern) == expected);

        const std::string s = random_string(rng, 1 + rng() % 20, 2);
        const std::vector<long long> count = count_prefix_occurrences(s);
        for (std::size_t len = 1; len <= s.size(); ++len) {
            long long occurrences = 0;
            for (std::size_t i = 0; i + len <= s.size(); ++i) occurrences += s.compare(i, len, s, 0, len) == 0;
            REQUIRE(count[len] == occurrences);
        }
        std::vector<int> expected_borders;
        for (std::size_t k = 1; k < s.size(); ++k) {
            if (is_border(s, k)) expected_borders.push_back(static_cast<int>(k));
        }
        REQUIRE(borders(s) == expected_borders);
        int period = static_cast<int>(s.size());
        for (int p = static_cast<int>(s.size()); p >= 1; --p) {
            bool ok = true;
            for (std::size_t i = 0; i + static_cast<std::size_t>(p) < s.size(); ++i) ok = ok && s[i] == s[i + static_cast<std::size_t>(p)];
            if (ok) period = p;
        }
        REQUIRE(shortest_period(s) == period);
    }
}

TEST_CASE("prefix automaton tracks the longest prefix that is a suffix of the text read") {
    std::mt19937_64 rng(2003);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const std::string pattern = random_string(rng, 1 + rng() % 6, 3);
        const std::string text = random_string(rng, rng() % 30, 3);
        const auto next = prefix_automaton(pattern, 3);
        int state = 0;
        for (std::size_t i = 0; i < text.size(); ++i) {
            state = next[state][text[i] - 'a'];
            const std::string read = text.substr(0, i + 1);
            int expected = 0;
            for (std::size_t k = 1; k <= std::min(pattern.size(), read.size()); ++k) {
                if (read.compare(read.size() - k, k, pattern, 0, k) == 0) expected = static_cast<int>(k);
            }
            REQUIRE(state == expected);
        }
    }
}
