#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <set>
#include <vector>

#include "advanced_trees/virtual_tree.hpp"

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

int brute_lca(const ps::trees::RootedTree& tree, int u, int v) {
    while (u != v) {
        if (tree.depth[u] >= tree.depth[v]) u = tree.parent[u];
        else v = tree.parent[v];
    }
    return u;
}

}

TEST_CASE("virtual tree keeps the keys and their pairwise LCAs") {
    const auto small = ps::trees::adjacency_from_edges(8, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {4, 5}, {2, 6}, {6, 7}});
    const VirtualTreeBuilder builder(small, 0);
    const auto tree = builder.build({3, 5, 7});
    CHECK(tree.vertices == std::vector<int>{0, 1, 3, 5, 7});
    CHECK(tree.parent == std::vector<int>{-1, 0, 1, 1, 0});
    CHECK(builder.steiner_edges({3, 5, 7}) == 7);
    std::mt19937_64 rng(813);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        const auto adjacency = random_tree(n, rng);
        const int root = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto rooted = ps::trees::root_tree(adjacency, root);
        const VirtualTreeBuilder vt(adjacency, root);
        for (int q = 0; q < 20; ++q) {
            std::vector<int> keys;
            const int k = 1 + static_cast<int>(rng() % static_cast<unsigned>(std::min(n, 8)));
            for (int i = 0; i < k; ++i) keys.push_back(static_cast<int>(rng() % static_cast<unsigned>(n)));
            std::set<int> expected(keys.begin(), keys.end());
            for (int a : keys) {
                for (int b : keys) expected.insert(brute_lca(rooted, a, b));
            }
            const auto got = vt.build(keys);
            REQUIRE(std::set<int>(got.vertices.begin(), got.vertices.end()) == expected);
            REQUIRE(got.vertices.size() == expected.size());
            for (std::size_t i = 0; i < got.vertices.size(); ++i) {
                int a = rooted.parent[got.vertices[i]];
                while (a >= 0 && !expected.count(a)) a = rooted.parent[a];
                REQUIRE((got.parent[i] < 0 ? -1 : got.vertices[got.parent[i]]) == a);
            }
            std::set<int> covered;
            int top = keys[0];
            for (int a : keys) top = brute_lca(rooted, top, a);
            for (int a : keys) {
                for (int x = a; x != top; x = rooted.parent[x]) covered.insert(x);
            }
            REQUIRE(vt.steiner_edges(keys) == static_cast<long long>(covered.size()));
        }
    }
}
