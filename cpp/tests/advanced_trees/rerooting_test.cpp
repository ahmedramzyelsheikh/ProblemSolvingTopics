#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

#include "advanced_trees/rerooting.hpp"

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

std::vector<int> distances_from(const Adjacency& adjacency, int source) {
    std::vector<int> dist(adjacency.size(), -1);
    std::queue<int> pending;
    dist[source] = 0;
    pending.push(source);
    while (!pending.empty()) {
        const int u = pending.front();
        pending.pop();
        for (int v : adjacency[u]) {
            if (dist[v] < 0) {
                dist[v] = dist[u] + 1;
                pending.push(v);
            }
        }
    }
    return dist;
}

}

TEST_CASE("rerooting computes sums of distances and eccentricities") {
    const auto star = ps::trees::adjacency_from_edges(6, {{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}});
    CHECK(sum_of_distances(star) == std::vector<long long>{8, 12, 6, 10, 10, 10});
    CHECK(farthest_distances(star) == std::vector<int>{2, 3, 2, 3, 3, 3});
    CHECK(sum_of_distances(Adjacency(1)) == std::vector<long long>{0});
    std::mt19937_64 rng(804);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        const auto adjacency = random_tree(n, rng);
        const auto sums = sum_of_distances(adjacency);
        const auto far = farthest_distances(adjacency);
        for (int v = 0; v < n; ++v) {
            const auto dist = distances_from(adjacency, v);
            REQUIRE(sums[v] == std::accumulate(dist.begin(), dist.end(), 0LL));
            REQUIRE(far[v] == *std::max_element(dist.begin(), dist.end()));
        }
    }
}

TEST_CASE("rerooting with a custom combination counts subtree sizes per root") {
    std::mt19937_64 rng(805);
    for (int iteration = 0; iteration < 50; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        const auto adjacency = random_tree(n, rng);
        const auto sizes = reroot<long long>(
            adjacency, 0LL, [](long long a, long long b) { return a + b; }, [](long long s, int, int) { return s; },
            [](long long acc, int) { return acc + 1; });
        for (int v = 0; v < n; ++v) REQUIRE(sizes[v] == n);
    }
}
