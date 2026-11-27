#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

#include "advanced_trees/lca.hpp"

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
    for (auto& list : adjacency) std::shuffle(list.begin(), list.end(), rng);
    return adjacency;
}

std::vector<int> path(const ps::trees::RootedTree& tree, int u, int v) {
    std::vector<int> left;
    std::vector<int> right;
    while (u != v) {
        if (tree.depth[u] >= tree.depth[v]) {
            left.push_back(u);
            u = tree.parent[u];
        } else {
            right.push_back(v);
            v = tree.parent[v];
        }
    }
    left.push_back(u);
    left.insert(left.end(), right.rbegin(), right.rend());
    return left;
}

}

TEST_CASE("binary lifting answers LCA, ancestors and path positions") {
    const Adjacency small = ps::trees::adjacency_from_edges(7, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {4, 5}, {2, 6}});
    const BinaryLifting lifting(small, 0);
    CHECK(lifting.lca(3, 5) == 1);
    CHECK(lifting.lca(5, 6) == 0);
    CHECK(lifting.kth_ancestor(5, 2) == 1);
    CHECK(lifting.kth_ancestor(5, 4) == -1);
    CHECK(lifting.distance(3, 6) == 4);
    CHECK(lifting.kth_on_path(3, 6, 3) == 2);
    std::mt19937_64 rng(801);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 70);
        const auto adjacency = random_tree(n, rng);
        const int root = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto tree = ps::trees::root_tree(adjacency, root);
        const BinaryLifting bl(adjacency, root);
        const EulerLca euler(adjacency, root);
        for (int q = 0; q < 60; ++q) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            const auto p = path(tree, u, v);
            const int w = *std::min_element(p.begin(), p.end(), [&](int a, int b) { return tree.depth[a] < tree.depth[b]; });
            REQUIRE(bl.lca(u, v) == w);
            REQUIRE(euler.lca(u, v) == w);
            REQUIRE(bl.distance(u, v) == static_cast<int>(p.size()) - 1);
            const int k = static_cast<int>(rng() % (p.size() + 1));
            REQUIRE(bl.kth_on_path(u, v, k) == (k < static_cast<int>(p.size()) ? p[k] : -1));
            int a = u;
            const int steps = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            for (int s = 0; s < steps && a >= 0; ++s) a = tree.parent[a];
            REQUIRE(bl.kth_ancestor(u, steps) == a);
        }
    }
}

TEST_CASE("successor lifting jumps in a functional graph") {
    std::mt19937_64 rng(802);
    for (int iteration = 0; iteration < 50; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        std::vector<int> next(static_cast<std::size_t>(n));
        for (auto& x : next) x = static_cast<int>(rng() % static_cast<unsigned>(n));
        const SuccessorLifting lifting(next, 1000);
        for (int q = 0; q < 40; ++q) {
            int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            const long long steps = static_cast<long long>(rng() % 1001);
            const int start = v;
            for (long long s = 0; s < steps; ++s) v = next[v];
            REQUIRE(lifting.jump(start, steps) == v);
        }
    }
    const SuccessorLifting big({1, 2, 0}, 1'000'000'000'000'000'000LL);
    CHECK(big.jump(0, 1'000'000'000'000'000'000LL) == 1);
    CHECK_THROWS(big.jump(0, -1));
}
