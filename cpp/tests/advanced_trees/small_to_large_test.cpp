#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <vector>

#include "advanced_trees/small_to_large.hpp"

using namespace ps::advanced_trees;

namespace {

Adjacency random_tree(int n, std::mt19937_64& rng, bool path_like) {
    std::vector<int> label(static_cast<std::size_t>(n));
    std::iota(label.begin(), label.end(), 0);
    std::shuffle(label.begin(), label.end(), rng);
    Adjacency adjacency(static_cast<std::size_t>(n));
    for (int v = 1; v < n; ++v) {
        const int p = path_like ? v - 1 - static_cast<int>(rng() % static_cast<unsigned>(std::min(v, 2))) : static_cast<int>(rng() % static_cast<unsigned>(v));
        adjacency[label[v]].push_back(label[p]);
        adjacency[label[p]].push_back(label[v]);
    }
    return adjacency;
}

}

TEST_CASE("small-to-large and sack match brute-force subtree statistics") {
    const auto small = ps::trees::adjacency_from_edges(5, {{0, 1}, {0, 2}, {2, 3}, {2, 4}});
    const std::vector<int> colours{1, 2, 3, 3, 2};
    CHECK(subtree_distinct_counts(small, colours, 0) == std::vector<int>{3, 1, 2, 1, 1});
    CHECK(subtree_mode_sums(small, colours, 0) == std::vector<long long>{5, 2, 3, 3, 2});
    std::mt19937_64 rng(806);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        const auto adjacency = random_tree(n, rng, iteration % 4 == 0);
        std::vector<int> c(static_cast<std::size_t>(n));
        for (auto& x : c) x = 1 + static_cast<int>(rng() % 6);
        const int root = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto tree = ps::trees::root_tree(adjacency, root);
        const auto distinct = subtree_distinct_counts(adjacency, c, root);
        const auto modes = subtree_mode_sums(adjacency, c, root);
        for (int v = 0; v < n; ++v) {
            std::map<int, int> count;
            for (int u = 0; u < n; ++u) {
                int w = u;
                while (w != -1 && w != v) w = tree.parent[w];
                if (w == v) ++count[c[u]];
            }
            int best = 0;
            for (const auto& [colour, k] : count) best = std::max(best, k);
            long long sum = 0;
            for (const auto& [colour, k] : count) {
                if (k == best) sum += colour;
            }
            REQUIRE(distinct[v] == static_cast<int>(count.size()));
            REQUIRE(modes[v] == sum);
        }
    }
}
