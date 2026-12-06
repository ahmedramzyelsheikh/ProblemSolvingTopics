#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "strings/aho_corasick.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

}

TEST_CASE("Aho-Corasick on the classic he / she / his / hers") {
    AhoCorasick ac;
    for (const char* p : {"he", "she", "his", "hers"}) ac.add(p);
    ac.build();
    CHECK(ac.count_occurrences("ushershishe") == std::vector<long long>{2, 2, 1, 1});
    auto found = ac.find_all("ushers");
    std::sort(found.begin(), found.end());
    CHECK(found == std::vector<std::pair<int, int>>{{1, 1}, {2, 0}, {2, 3}});
}

TEST_CASE("occurrence counts and positions match brute force") {
    std::mt19937_64 rng(5001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int alphabet = 2 + static_cast<int>(rng() % 2);
        AhoCorasick ac(alphabet);
        std::vector<std::string> patterns(1 + rng() % 8);
        for (auto& p : patterns) {
            p = random_string(rng, 1 + rng() % 4, alphabet);
            ac.add(p);
        }
        ac.build();
        const std::string text = random_string(rng, rng() % 50, alphabet);
        const std::vector<long long> counts = ac.count_occurrences(text);
        std::vector<std::pair<int, int>> expected;
        for (std::size_t id = 0; id < patterns.size(); ++id) {
            long long occurrences = 0;
            for (std::size_t i = 0; i + patterns[id].size() <= text.size(); ++i) {
                if (text.compare(i, patterns[id].size(), patterns[id]) == 0) {
                    ++occurrences;
                    expected.emplace_back(static_cast<int>(i), static_cast<int>(id));
                }
            }
            REQUIRE(counts[id] == occurrences);
        }
        auto found = ac.find_all(text);
        std::sort(found.begin(), found.end());
        std::sort(expected.begin(), expected.end());
        REQUIRE(found == expected);
    }
}

TEST_CASE("DP over the automaton counts strings that avoid every pattern") {
    std::mt19937_64 rng(5002);
    for (int iteration = 0; iteration < 100; ++iteration) {
        AhoCorasick ac(2);
        std::vector<std::string> patterns(1 + rng() % 3);
        for (auto& p : patterns) {
            p = random_string(rng, 1 + rng() % 4, 2);
            ac.add(p);
        }
        ac.build();
        const int length = static_cast<int>(rng() % 11);
        std::vector<long long> ways(static_cast<std::size_t>(ac.size()), 0);
        ways[0] = 1;
        for (int step = 0; step < length; ++step) {
            std::vector<long long> next(ways.size(), 0);
            for (int v = 0; v < ac.size(); ++v) {
                for (char c : {'a', 'b'}) {
                    const int u = ac.go(v, c);
                    if (ac.matches(u) == 0) next[u] += ways[v];
                }
            }
            ways.swap(next);
        }
        long long total = 0;
        for (long long w : ways) total += w;
        long long expected = 0;
        for (int mask = 0; mask < (1 << length); ++mask) {
            std::string s;
            for (int i = 0; i < length; ++i) s += (mask >> i & 1) ? 'b' : 'a';
            bool clean = true;
            for (const auto& p : patterns) clean = clean && s.find(p) == std::string::npos;
            expected += clean;
        }
        REQUIRE(total == expected);
    }
}
