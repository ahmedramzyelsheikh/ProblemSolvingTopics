#include <doctest/doctest.h>

#include <random>
#include <string>
#include <vector>

#include "strings/z_function.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

int common_prefix(const std::string& a, const std::string& b) {
    int k = 0;
    while (k < static_cast<int>(a.size()) && k < static_cast<int>(b.size()) && a[k] == b[k]) ++k;
    return k;
}

}

TEST_CASE("z-function matches the definition") {
    CHECK(z_function(std::string("aaabaab")) == std::vector<int>{7, 2, 1, 0, 2, 1, 0});
    CHECK(z_function(std::string()).empty());
    std::mt19937_64 rng(3001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 40, 2);
        const std::vector<int> z = z_function(s);
        for (std::size_t i = 0; i < s.size(); ++i) REQUIRE(z[i] == common_prefix(s, s.substr(i)));
    }
}

TEST_CASE("z search, match lengths and full periods") {
    CHECK(z_search("abababa", "aba") == std::vector<int>{0, 2, 4});
    CHECK(smallest_full_period("abcabcabc") == 3);
    CHECK(smallest_full_period("abcabca") == 7);
    std::mt19937_64 rng(3002);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::string text = random_string(rng, rng() % 40, 2);
        const std::string pattern = random_string(rng, 1 + rng() % 4, 2);
        std::vector<int> expected;
        for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i) {
            if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(static_cast<int>(i));
        }
        REQUIRE(z_search(text, pattern) == expected);
        const std::vector<int> lengths = match_lengths(text, pattern);
        REQUIRE(lengths.size() == text.size());
        for (std::size_t i = 0; i < text.size(); ++i) REQUIRE(lengths[i] == common_prefix(pattern, text.substr(i)));

        const std::string block = random_string(rng, 1 + rng() % 4, 2);
        std::string s;
        const int copies = 1 + static_cast<int>(rng() % 4);
        for (int k = 0; k < copies; ++k) s += block;
        int expected_period = static_cast<int>(s.size());
        for (int p = static_cast<int>(s.size()); p >= 1; --p) {
            if (s.size() % static_cast<std::size_t>(p) != 0) continue;
            bool ok = true;
            for (std::size_t i = static_cast<std::size_t>(p); i < s.size(); ++i) ok = ok && s[i] == s[i - static_cast<std::size_t>(p)];
            if (ok) expected_period = p;
        }
        REQUIRE(smallest_full_period(s) == expected_period);
    }
}
