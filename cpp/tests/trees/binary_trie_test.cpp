#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

#include "trees/binary_trie.hpp"

using namespace ps::trees;

TEST_CASE("binary trie answers XOR queries") {
    BinaryTrie trie(4);
    for (std::uint64_t x : {3, 10, 5, 25 % 16}) trie.insert(x);
    CHECK(trie.max_xor(2) == 11);
    CHECK(trie.count_xor_less(2, 100) == 4);
    CHECK(trie.min_xor(2) == 1);
    CHECK(trie.count_xor_less(0, 6) == 2);
    CHECK(trie.erase(9));
    CHECK_FALSE(trie.erase(9));
    CHECK(trie.size() == 3);
    CHECK_THROWS_AS(trie.insert(16), std::out_of_range);
    BinaryTrie empty(4);
    CHECK_THROWS_AS(empty.max_xor(1), std::out_of_range);
    std::mt19937_64 rng(471);
    BinaryTrie random(10);
    std::vector<std::uint64_t> stored;
    for (int step = 0; step < 4000; ++step) {
        const std::uint64_t x = rng() % 1024;
        const auto op = rng() % 4;
        if (op == 0) {
            random.insert(x);
            stored.push_back(x);
        } else if (op == 1) {
            const auto it = std::find(stored.begin(), stored.end(), x);
            REQUIRE(random.erase(x) == (it != stored.end()));
            if (it != stored.end()) stored.erase(it);
        } else {
            REQUIRE(random.size() == stored.size());
            REQUIRE(random.contains(x) == (std::find(stored.begin(), stored.end(), x) != stored.end()));
            const std::uint64_t limit = rng() % 1100;
            std::size_t less = 0;
            for (auto y : stored) less += (x ^ y) < limit ? 1 : 0;
            REQUIRE(random.count_xor_less(x, limit) == less);
            if (stored.empty()) continue;
            std::uint64_t best = 0;
            std::uint64_t worst = UINT64_MAX;
            for (auto y : stored) {
                best = std::max(best, x ^ y);
                worst = std::min(worst, x ^ y);
            }
            REQUIRE(random.max_xor(x) == best);
            REQUIRE(random.min_xor(x) == worst);
        }
    }
}
