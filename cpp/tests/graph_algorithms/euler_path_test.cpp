#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <random>
#include <utility>
#include <vector>

#include "connectivity_test_support.hpp"
#include "graph_algorithms/euler_path.hpp"

using namespace ps::graph_algorithms;

namespace {

bool uses_every_edge_once(const ps::graphs::EdgeList& edges, const std::vector<int>& path, bool directed) {
    if (path.size() != edges.size() + 1) return false;
    std::map<std::pair<int, int>, int> available;
    for (const auto& [u, v] : edges) ++available[directed ? std::pair{u, v} : std::pair{std::min(u, v), std::max(u, v)}];
    for (std::size_t i = 1; i < path.size(); ++i) {
        const int u = path[i - 1];
        const int v = path[i];
        auto& count = available[directed ? std::pair{u, v} : std::pair{std::min(u, v), std::max(u, v)}];
        if (count == 0) return false;
        --count;
    }
    return true;
}

bool brute_force(int n, const ps::graphs::EdgeList& edges, bool directed) {
    std::vector<bool> used(edges.size(), false);
    const auto extend = [&](auto&& self, int u, std::size_t depth) -> bool {
        if (depth == edges.size()) return true;
        for (std::size_t id = 0; id < edges.size(); ++id) {
            if (used[id]) continue;
            int next = -1;
            if (edges[id].first == u) next = edges[id].second;
            else if (!directed && edges[id].second == u) next = edges[id].first;
            if (next == -1) continue;
            used[id] = true;
            if (self(self, next, depth + 1)) return true;
            used[id] = false;
        }
        return false;
    };
    for (int s = 0; s < n; ++s)
        if (extend(extend, s, 0)) return true;
    return false;
}

}

TEST_CASE("Euler paths and circuits") {
    const ps::graphs::EdgeList edges{{0, 1}, {1, 2}, {2, 0}, {0, 3}};
    const auto path = euler_path(4, edges, false);
    REQUIRE(path.has_value());
    CHECK(uses_every_edge_once(edges, *path, false));
    CHECK((path->front() == 0 || path->front() == 3));
    CHECK(euler_path(4, edges, false, 3).value().front() == 3);
    CHECK_FALSE(euler_path(4, edges, false, 1).has_value());
    const auto circuit = euler_path(3, {{0, 1}, {1, 2}, {2, 0}}, true, 1);
    CHECK(circuit == std::vector<int>{1, 2, 0, 1});
    CHECK_FALSE(euler_path(4, {{0, 1}, {2, 3}}, true).has_value());
    CHECK(euler_path(3, {}, true) == std::vector<int>{0});
    std::mt19937_64 rng(615);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 5);
        const auto random = testing::random_edge_list(n, static_cast<int>(rng() % 7), rng);
        for (bool directed : {true, false}) {
            const auto got = euler_path(n, random, directed);
            REQUIRE(got.has_value() == brute_force(n, random, directed));
            if (got) REQUIRE(uses_every_edge_once(random, *got, directed));
        }
    }
}
