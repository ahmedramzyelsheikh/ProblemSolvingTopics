#include <doctest/doctest.h>

#include <random>
#include <tuple>
#include <vector>

#include "advanced_techniques/parallel_binary_search.hpp"

using namespace ps::advanced_techniques;

TEST_CASE("parallel binary search matches simulating every update") {
    // Members 0 and 1 own alternating positions of 4 sectors.
    CHECK(earliest_completion(4, {0, 1, 0, 1}, {{0, 1, 2}, {2, 3, 1}, {0, 3, 5}}, {3, 9, 100}) == std::vector<int>{2, 3, -1});
    std::mt19937_64 rng(14201);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int m = 1 + static_cast<int>(rng() % 12);
        const int q = 1 + static_cast<int>(rng() % 5);
        std::vector<int> owner(static_cast<std::size_t>(m));
        for (auto& o : owner) o = static_cast<int>(rng() % static_cast<unsigned>(q));
        std::vector<std::tuple<int, int, long long>> updates(rng() % 15);
        for (auto& [l, r, x] : updates) {
            l = static_cast<int>(rng() % static_cast<unsigned>(m));
            r = l + static_cast<int>(rng() % static_cast<unsigned>(m - l));
            x = static_cast<long long>(rng() % 5);
        }
        std::vector<long long> need(static_cast<std::size_t>(q));
        for (auto& v : need) v = 1 + static_cast<long long>(rng() % 25);
        std::vector<int> expected(static_cast<std::size_t>(q), -1);
        std::vector<long long> value(static_cast<std::size_t>(m), 0);
        for (std::size_t t = 0; t < updates.size(); ++t) {
            const auto [l, r, x] = updates[t];
            for (int p = l; p <= r; ++p) value[p] += x;
            for (int i = 0; i < q; ++i) {
                if (expected[i] >= 0) continue;
                long long total = 0;
                for (int p = 0; p < m; ++p) {
                    if (owner[p] == i) total += value[p];
                }
                if (total >= need[i]) expected[i] = static_cast<int>(t) + 1;
            }
        }
        REQUIRE(earliest_completion(m, owner, updates, need) == expected);
    }
}
