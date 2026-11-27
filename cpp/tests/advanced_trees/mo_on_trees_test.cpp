#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <set>
#include <vector>

#include "advanced_trees/mo_on_trees.hpp"

using namespace ps::advanced_trees;

namespace {

Adjacency random_tree(int n, std::mt19937_64& rng) {
    std::vector<int> label(static_cast<std::size_t>(n));
    std::iota(label.begin(), label.end(), 0);
    std::shuffle(label.begin(), label.end(), rng);
    Adjacency adjacency(static_cast<std::size_t>(n));
    for (int v = 1; v < n; ++v) {
        const int p = static_cast<int>(rng() % static_cast<unsigned>(v));
        adjacency[label[v]].push_back(label[p]);
        adjacency[label[p]].push_back(label[v]);
    }
    return adjacency;
}

}

TEST_CASE("entry and exit order lists every vertex twice") {
    const auto order = entry_exit_order(ps::trees::adjacency_from_edges(4, {{0, 1}, {1, 2}, {0, 3}}), 0);
    CHECK(order.flat == std::vector<int>{0, 1, 2, 2, 1, 3, 3, 0});
    CHECK(order.in == std::vector<int>{0, 1, 2, 5});
    CHECK(order.out == std::vector<int>{7, 4, 3, 6});
}

TEST_CASE("Mo on trees counts distinct colours on paths") {
    std::mt19937_64 rng(803);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 50);
        const auto adjacency = random_tree(n, rng);
        std::vector<int> colours(static_cast<std::size_t>(n));
        for (auto& c : colours) c = static_cast<int>(rng() % 8) * 100;
        const auto tree = ps::trees::root_tree(adjacency, 0);
        std::vector<std::pair<int, int>> queries;
        for (int q = 0; q < 60; ++q) {
            queries.push_back({static_cast<int>(rng() % static_cast<unsigned>(n)), static_cast<int>(rng() % static_cast<unsigned>(n))});
        }
        const auto got = path_distinct(adjacency, colours, queries);
        for (std::size_t q = 0; q < queries.size(); ++q) {
            auto [u, v] = queries[q];
            std::set<int> seen;
            while (u != v) {
                if (tree.depth[u] >= tree.depth[v]) {
                    seen.insert(colours[u]);
                    u = tree.parent[u];
                } else {
                    seen.insert(colours[v]);
                    v = tree.parent[v];
                }
            }
            seen.insert(colours[u]);
            REQUIRE(got[q] == static_cast<int>(seen.size()));
        }
    }
}
