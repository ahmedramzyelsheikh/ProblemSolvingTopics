#include <doctest/doctest.h>

#include <algorithm>
#include <bit>
#include <climits>
#include <numeric>
#include <random>
#include <vector>

#include "advanced_trees/heavy_light.hpp"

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

std::vector<int> path(const ps::trees::RootedTree& tree, int u, int v) {
    std::vector<int> vertices;
    while (u != v) {
        if (tree.depth[u] >= tree.depth[v]) {
            vertices.push_back(u);
            u = tree.parent[u];
        } else {
            vertices.push_back(v);
            v = tree.parent[v];
        }
    }
    vertices.push_back(u);
    return vertices;
}

}

TEST_CASE("heavy-light decomposition covers paths with O(log n) chains") {
    std::mt19937_64 rng(807);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 80);
        const auto adjacency = random_tree(n, rng);
        const int root = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto tree = ps::trees::root_tree(adjacency, root);
        const HeavyLight hld(adjacency, root);
        for (int v = 0; v < n; ++v) {
            REQUIRE(hld.vertex_at(hld.position(v)) == v);
            const auto [l, r] = hld.subtree_range(v);
            for (int i = l; i < r; ++i) {
                int w = hld.vertex_at(i);
                while (w != -1 && w != v) w = tree.parent[w];
                REQUIRE(w == v);
            }
        }
        for (int q = 0; q < 50; ++q) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            auto expected = path(tree, u, v);
            const int w = *std::min_element(expected.begin(), expected.end(), [&](int a, int b) { return tree.depth[a] < tree.depth[b]; });
            REQUIRE(hld.lca(u, v) == w);
            for (const bool edges : {false, true}) {
                std::vector<int> covered;
                const auto segments = hld.path_segments(u, v, edges);
                int chains = 0;
                for (const auto& [l, r] : segments) {
                    ++chains;
                    for (int i = l; i < r; ++i) covered.push_back(hld.vertex_at(i));
                }
                REQUIRE(chains <= 2 * std::bit_width(static_cast<unsigned>(n)));
                auto want = expected;
                if (edges) want.erase(std::find(want.begin(), want.end(), w));
                std::sort(covered.begin(), covered.end());
                std::sort(want.begin(), want.end());
                REQUIRE(covered == want);
            }
        }
    }
}

TEST_CASE("path and subtree queries with point updates") {
    std::mt19937_64 rng(808);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        const auto adjacency = random_tree(n, rng);
        const auto tree = ps::trees::root_tree(adjacency, 0);
        std::vector<long long> value(static_cast<std::size_t>(n));
        for (auto& x : value) x = static_cast<long long>(rng() % 41) - 20;
        PathQueries queries(adjacency, value, 0);
        for (int step = 0; step < 80; ++step) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            if (rng() % 3 == 0) {
                value[u] = static_cast<long long>(rng() % 41) - 20;
                queries.set(u, value[u]);
            }
            long long sum = 0;
            long long best = LLONG_MIN;
            for (int x : path(tree, u, v)) {
                sum += value[x];
                best = std::max(best, value[x]);
            }
            REQUIRE(queries.path_sum(u, v) == sum);
            REQUIRE(queries.path_max(u, v) == best);
            long long sub = 0;
            for (int x = 0; x < n; ++x) {
                int w = x;
                while (w != -1 && w != u) w = tree.parent[w];
                if (w == u) sub += value[x];
            }
            REQUIRE(queries.subtree_sum(u) == sub);
        }
    }
}
