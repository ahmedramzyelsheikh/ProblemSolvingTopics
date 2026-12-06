#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "strings/lyndon.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

std::string as_string(const std::vector<int>& word) {
    std::string s;
    for (int x : word) s += static_cast<char>('a' + x);
    return s;
}

}

TEST_CASE("Lyndon factorisation of a classic example") {
    CHECK(is_lyndon("aab"));
    CHECK_FALSE(is_lyndon("abab"));
    CHECK(lyndon_factorization("abbaabbaab") == std::vector<std::string>{"abb", "aabb", "aab"});
    CHECK(lyndon_factorization("cbaba") == std::vector<std::string>{"c", "b", "ab", "a"});
}

TEST_CASE("Duval matches taking the longest Lyndon prefix greedily") {
    std::mt19937_64 rng(9001);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const std::string s = random_string(rng, rng() % 25, 1 + static_cast<int>(rng() % 3));
        std::vector<std::string> expected;
        for (std::size_t i = 0; i < s.size();) {
            std::size_t best = 1;
            for (std::size_t len = 1; i + len <= s.size(); ++len) {
                if (is_lyndon(std::string_view(s).substr(i, len))) best = len;
            }
            expected.push_back(s.substr(i, best));
            i += best;
        }
        const std::vector<std::string> factors = lyndon_factorization(s);
        REQUIRE(factors == expected);
        for (std::size_t i = 0; i + 1 < factors.size(); ++i) REQUIRE(factors[i] >= factors[i + 1]);
    }
}

TEST_CASE("Lyndon word generation and de Bruijn sequences") {
    for (int k = 1; k <= 3; ++k) {
        for (int n = 1; n <= 6; ++n) {
            std::vector<std::string> expected;
            std::vector<int> word;
            for (int length = 1; length <= n; ++length) {
                int total = 1;
                for (int i = 0; i < length; ++i) total *= k;
                for (int code = 0; code < total; ++code) {
                    word.assign(static_cast<std::size_t>(length), 0);
                    for (int i = length - 1, c = code; i >= 0; --i, c /= k) word[i] = c % k;
                    if (is_lyndon(as_string(word))) expected.push_back(as_string(word));
                }
            }
            std::sort(expected.begin(), expected.end());
            std::vector<std::string> actual;
            for (const auto& w : lyndon_words(k, n)) actual.push_back(as_string(w));
            REQUIRE(actual == expected);

            const std::vector<int> sequence = de_bruijn(k, n);
            int power = 1;
            for (int i = 0; i < n; ++i) power *= k;
            REQUIRE(static_cast<int>(sequence.size()) == power);
            std::set<std::vector<int>> windows;
            for (int start = 0; start < power; ++start) {
                std::vector<int> window;
                for (int i = 0; i < n; ++i) window.push_back(sequence[(start + i) % power]);
                windows.insert(window);
            }
            REQUIRE(static_cast<int>(windows.size()) == power);
        }
    }
}
