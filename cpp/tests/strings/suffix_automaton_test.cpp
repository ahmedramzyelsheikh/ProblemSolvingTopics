#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <string>

#include "strings/suffix_automaton.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

}

TEST_CASE("suffix automaton of abcbc") {
    const SuffixAutomaton sam("abcbc");
    CHECK(sam.size() == 8);
    CHECK(sam.count_distinct_substrings() == 12);
    CHECK(sam.count_occurrences("bc") == 2);
    CHECK(sam.first_occurrence("cb") == 2);
    CHECK_FALSE(sam.contains("ca"));
}

TEST_CASE("suffix automaton queries match brute force") {
    std::mt19937_64 rng(7001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int alphabet = 1 + static_cast<int>(rng() % 3);
        const std::string s = random_string(rng, rng() % 30, alphabet);
        const SuffixAutomaton sam(s, alphabet);
        REQUIRE(sam.size() <= std::max<int>(2, 2 * static_cast<int>(s.size()) - 1));
        std::set<std::string> all;
        for (std::size_t i = 0; i < s.size(); ++i) {
            for (std::size_t len = 1; i + len <= s.size(); ++len) all.insert(s.substr(i, len));
        }
        REQUIRE(sam.count_distinct_substrings() == static_cast<long long>(all.size()));
        for (int query = 0; query < 20; ++query) {
            const std::string pattern = random_string(rng, 1 + rng() % 4, alphabet);
            long long occurrences = 0;
            int first = -1;
            for (std::size_t i = 0; i + pattern.size() <= s.size(); ++i) {
                if (s.compare(i, pattern.size(), pattern) == 0) {
                    ++occurrences;
                    if (first < 0) first = static_cast<int>(i);
                }
            }
            REQUIRE(sam.contains(pattern) == (occurrences > 0));
            REQUIRE(sam.count_occurrences(pattern) == occurrences);
            REQUIRE(sam.first_occurrence(pattern) == first);
        }
        const std::string t = random_string(rng, rng() % 30, alphabet);
        int best = 0;
        for (std::size_t i = 0; i < t.size(); ++i) {
            for (std::size_t len = 1; i + len <= t.size(); ++len) {
                if (all.count(t.substr(i, len))) best = std::max(best, static_cast<int>(len));
            }
        }
        REQUIRE(sam.longest_common_substring(t) == best);
    }
}
