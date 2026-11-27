#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "advanced_trees/link_cut_tree.hpp"

using namespace ps::advanced_trees;

namespace {

std::vector<int> brute_path(const std::vector<std::set<int>>& adjacency, int u, int v) {
    std::vector<int> parent(adjacency.size(), -2);
    std::vector<int> queue{u};
    parent[u] = -1;
    for (std::size_t i = 0; i < queue.size(); ++i) {
        for (int w : adjacency[queue[i]]) {
            if (parent[w] == -2) {
                parent[w] = queue[i];
                queue.push_back(w);
            }
        }
    }
    if (parent[v] == -2) return {};
    std::vector<int> path;
    for (int x = v; x != -1; x = parent[x]) path.push_back(x);
    std::reverse(path.begin(), path.end());
    return path;
}

}

TEST_CASE("link-cut tree maintains a dynamic forest") {
    LinkCutTree small({1, 2, 3, 4});
    CHECK(small.link(0, 1));
    CHECK(small.link(1, 2));
    CHECK(small.link(1, 3));
    CHECK_FALSE(small.link(2, 3));
    CHECK(small.path_sum(2, 3) == 9);
    CHECK(small.lca(0, 2, 3) == 1);
    CHECK(small.cut(1, 2));
    CHECK_FALSE(small.cut(0, 2));
    CHECK_FALSE(small.connected(0, 2));
    std::mt19937_64 rng(816);
    for (int iteration = 0; iteration < 60; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 30);
        std::vector<long long> value(static_cast<std::size_t>(n));
        for (auto& x : value) x = static_cast<long long>(rng() % 21) - 10;
        LinkCutTree tree(value);
        std::vector<std::set<int>> adjacency(static_cast<std::size_t>(n));
        for (int step = 0; step < 400; ++step) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            const auto path = brute_path(adjacency, u, v);
            REQUIRE(tree.connected(u, v) == !path.empty());
            switch (rng() % 5) {
                case 0: {
                    const bool can = path.empty();
                    REQUIRE(tree.link(u, v) == can);
                    if (can) {
                        adjacency[u].insert(v);
                        adjacency[v].insert(u);
                    }
                    break;
                }
                case 1: {
                    const bool edge = adjacency[u].count(v) == 1;
                    REQUIRE(tree.cut(u, v) == edge);
                    if (edge) {
                        adjacency[u].erase(v);
                        adjacency[v].erase(u);
                    }
                    break;
                }
                case 2:
                    value[u] = static_cast<long long>(rng() % 21) - 10;
                    tree.set(u, value[u]);
                    break;
                case 3:
                    if (!path.empty()) {
                        long long sum = 0;
                        for (int x : path) sum += value[x];
                        REQUIRE(tree.path_sum(u, v) == sum);
                    }
                    break;
                default:
                    if (!path.empty()) {
                        const int r = path[rng() % path.size()];
                        const auto to_u = brute_path(adjacency, r, u);
                        const auto to_v = brute_path(adjacency, r, v);
                        std::size_t common = 0;
                        while (common < to_u.size() && common < to_v.size() && to_u[common] == to_v[common]) ++common;
                        REQUIRE(tree.lca(r, u, v) == to_u[common - 1]);
                    }
            }
        }
    }
}
