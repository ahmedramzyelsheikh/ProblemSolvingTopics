#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "tree_test_support.hpp"
#include "trees/diameter.hpp"

using namespace ps::trees;

TEST_CASE("diameter, eccentricities and centres of small trees") {
    const auto adjacency = adjacency_from_edges(7, {{0, 1}, {1, 2}, {2, 3}, {1, 4}, {4, 5}, {5, 6}});
    const auto diameter = tree_diameter(unit_weights(adjacency));
    CHECK(diameter.length == 5);
    CHECK(diameter.path.size() == 6);
    CHECK(tree_centers(adjacency) == std::vector<int>{1, 4});
    CHECK(tree_centers(adjacency_from_edges(1, {})) == std::vector<int>{0});
    CHECK(tree_centers(adjacency_from_edges(2, {{0, 1}})) == std::vector<int>{0, 1});
    WeightedAdjacency weighted(4);
    auto add = [&](int u, int v, long long w) {
        weighted[static_cast<std::size_t>(u)].push_back({v, w});
        weighted[static_cast<std::size_t>(v)].push_back({u, w});
    };
    add(0, 1, 5);
    add(1, 2, 1);
    add(1, 3, 7);
    CHECK(tree_diameter(weighted).length == 12);
    CHECK(eccentricities(weighted) == std::vector<long long>{12, 7, 8, 12});
    weighted[0][0].second = -1;
    CHECK_THROWS_AS(tree_diameter(weighted), std::invalid_argument);
}

TEST_CASE("diameter and centres match all-pairs distances") {
    std::mt19937_64 rng(421);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        const auto adjacency = adjacency_from_edges(n, testing::random_tree_edges(n, rng));
        const auto distance = testing::all_pairs_distances(adjacency);
        int best = 0;
        std::vector<long long> eccentricity(static_cast<std::size_t>(n), 0);
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                best = std::max(best, distance[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)]);
                eccentricity[static_cast<std::size_t>(u)] = std::max<long long>(eccentricity[static_cast<std::size_t>(u)], distance[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)]);
            }
        const auto diameter = tree_diameter(unit_weights(adjacency));
        REQUIRE(diameter.length == best);
        REQUIRE(diameter.path.size() == static_cast<std::size_t>(best) + 1);
        for (std::size_t i = 1; i < diameter.path.size(); ++i)
            REQUIRE(distance[static_cast<std::size_t>(diameter.path[i - 1])][static_cast<std::size_t>(diameter.path[i])] == 1);
        REQUIRE(eccentricities(unit_weights(adjacency)) == eccentricity);
        const long long radius = *std::min_element(eccentricity.begin(), eccentricity.end());
        std::vector<int> centres;
        for (int v = 0; v < n; ++v)
            if (eccentricity[static_cast<std::size_t>(v)] == radius) centres.push_back(v);
        REQUIRE(tree_centers(adjacency) == centres);
    }
}
