#include <doctest/doctest.h>

#include <map>
#include <random>
#include <utility>
#include <vector>

#include "range_queries/segment_tree_merging.hpp"

using namespace ps::range_queries;

TEST_CASE("merging segment trees of value counts") {
    MergeableSegmentTrees forest(10);
    int a = forest.make(3);
    a = forest.insert(a, 7, 2);
    int b = forest.make(7);
    b = forest.insert(b, 1);
    const int merged = forest.merge(a, b);
    CHECK(forest.total(merged) == 5);
    CHECK(forest.count(merged, 0, 5) == 2);
    CHECK(forest.mode(merged) == std::pair<int, long long>{7, 3});
    std::mt19937_64 rng(726);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int universe = 1 + static_cast<int>(rng() % 30);
        MergeableSegmentTrees f(universe);
        std::vector<int> roots;
        std::vector<std::map<int, long long>> sets;
        for (int s = 0; s < 8; ++s) {
            int root = 0;
            std::map<int, long long> m;
            for (int k = 0; k < 6; ++k) {
                const int v = static_cast<int>(rng() % static_cast<unsigned>(universe));
                root = f.insert(root, v);
                ++m[v];
            }
            roots.push_back(root);
            sets.push_back(m);
        }
        while (roots.size() > 1) {
            const auto i = rng() % roots.size();
            auto j = rng() % roots.size();
            if (i == j) continue;
            roots[i] = f.merge(roots[i], roots[j]);
            for (const auto& [v, c] : sets[j]) sets[i][v] += c;
            roots.erase(roots.begin() + static_cast<long>(j));
            sets.erase(sets.begin() + static_cast<long>(j));
            for (std::size_t k = 0; k < roots.size(); ++k) {
                long long best = 0;
                int best_value = -1;
                long long total = 0;
                for (const auto& [v, c] : sets[k]) {
                    total += c;
                    if (c > best) {
                        best = c;
                        best_value = v;
                    }
                }
                REQUIRE(f.total(roots[k]) == total);
                REQUIRE(f.mode(roots[k]) == std::pair<int, long long>{best_value, best});
                const int lo = static_cast<int>(rng() % static_cast<unsigned>(universe + 1));
                const int hi = lo + static_cast<int>(rng() % static_cast<unsigned>(universe - lo + 1));
                long long inside = 0;
                for (const auto& [v, c] : sets[k])
                    if (lo <= v && v < hi) inside += c;
                REQUIRE(f.count(roots[k], lo, hi) == inside);
            }
        }
    }
}

TEST_CASE("most frequent colour in every subtree") {
    const auto adjacency = ps::trees::adjacency_from_edges(6, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}});
    const auto modes = subtree_modes(adjacency, {2, 1, 3, 1, 2, 3}, 0);
    CHECK(modes[0] == std::pair<int, long long>{1, 2});
    CHECK(modes[1] == std::pair<int, long long>{1, 2});
    CHECK(modes[2] == std::pair<int, long long>{3, 2});
    CHECK(modes[4] == std::pair<int, long long>{2, 1});
    std::mt19937_64 rng(727);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        std::vector<std::pair<int, int>> edges;
        for (int v = 1; v < n; ++v) edges.push_back({static_cast<int>(rng() % static_cast<unsigned>(v)), v});
        std::vector<int> colours(static_cast<std::size_t>(n));
        for (auto& c : colours) c = static_cast<int>(rng() % 5);
        const auto adj = ps::trees::adjacency_from_edges(n, edges);
        const auto got = subtree_modes(adj, colours, 0);
        const auto tree = ps::trees::root_tree(adj, 0);
        for (int v = 0; v < n; ++v) {
            std::map<int, long long> count;
            for (int u = 0; u < n; ++u) {
                int x = u;
                while (x != -1 && x != v) x = tree.parent[static_cast<std::size_t>(x)];
                if (x == v) ++count[colours[static_cast<std::size_t>(u)]];
            }
            std::pair<int, long long> best{-1, 0};
            for (const auto& [c, k] : count)
                if (k > best.second) best = {c, k};
            REQUIRE(got[static_cast<std::size_t>(v)] == best);
        }
    }
}
