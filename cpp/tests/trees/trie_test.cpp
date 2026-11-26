#include <doctest/doctest.h>

#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "trees/trie.hpp"

using namespace ps::trees;

TEST_CASE("trie counts words and prefixes") {
    Trie trie;
    for (const char* word : {"tea", "ten", "to", "inn", "tea"}) trie.insert(word);
    CHECK(trie.count("tea") == 2);
    CHECK(trie.count("te") == 0);
    CHECK(trie.count_prefix("te") == 3);
    CHECK(trie.count_prefix("") == 5);
    CHECK(trie.count_prefix("x") == 0);
    CHECK(trie.node_count() == 9);
    CHECK(trie.erase("tea"));
    CHECK(trie.count("tea") == 1);
    CHECK_FALSE(trie.erase("te"));
    CHECK_THROWS_AS(trie.insert("Tea"), std::invalid_argument);
    std::mt19937_64 rng(461);
    Trie random;
    std::map<std::string, int> words;
    for (int step = 0; step < 5000; ++step) {
        std::string s(rng() % 5, 'a');
        for (auto& c : s) c = static_cast<char>('a' + rng() % 3);
        if (rng() % 3 == 0) {
            const bool present = words[s] > 0;
            REQUIRE(random.erase(s) == present);
            if (present) --words[s];
        } else if (rng() % 2) {
            random.insert(s);
            ++words[s];
        } else {
            REQUIRE(random.count(s) == words[s]);
            int with_prefix = 0;
            for (const auto& [word, count] : words)
                if (word.compare(0, s.size(), s) == 0) with_prefix += count;
            REQUIRE(random.count_prefix(s) == with_prefix);
        }
    }
}
