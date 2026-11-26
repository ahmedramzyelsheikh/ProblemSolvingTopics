#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <vector>

#include "connectivity_test_support.hpp"
#include "graph_algorithms/biconnected_components.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("2-edge-connected and biconnected components") {
    const EdgeList edges{{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}, {4, 5}, {5, 3}, {5, 6}};
    const auto two_edge = two_edge_connected_components(7, edges);
    CHECK(two_edge.count == 3);
    CHECK(two_edge.id[0] == two_edge.id[2]);
    CHECK(two_edge.id[3] == two_edge.id[5]);
    CHECK(two_edge.id[1] != two_edge.id[3]);
    auto blocks = biconnected_components(7, edges);
    std::sort(blocks.begin(), blocks.end());
    CHECK(blocks == std::vector<std::vector<int>>{{0, 1, 2}, {3}, {4, 5, 6}, {7}});
    std::mt19937_64 rng(614);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 9);
        const auto random = testing::random_edge_list(n, static_cast<int>(rng() % 13), rng);
        const auto c = two_edge_connected_components(n, random);
        const auto base = testing::reach(n, random, false);
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                bool together = base[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)];
                for (int id = 0; id < static_cast<int>(random.size()) && together; ++id)
                    together = testing::reach(n, random, false, id)[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)];
                REQUIRE((c.id[static_cast<std::size_t>(u)] == c.id[static_cast<std::size_t>(v)]) == together);
            }
        const auto blocks = biconnected_components(n, random);
        std::vector<int> owner(random.size(), -1);
        for (std::size_t b = 0; b < blocks.size(); ++b)
            for (int id : blocks[b]) {
                REQUIRE(owner[static_cast<std::size_t>(id)] == -1);
                owner[static_cast<std::size_t>(id)] = static_cast<int>(b);
            }
        for (int o : owner) REQUIRE(o != -1);
        for (std::size_t e = 0; e < random.size(); ++e)
            for (std::size_t f = e + 1; f < random.size(); ++f) {
                if (random[e].first == random[e].second || random[f].first == random[f].second) {
                    REQUIRE(owner[e] != owner[f]);
                    continue;
                }
                std::set<int> ends{random[e].first, random[e].second, random[f].first, random[f].second};
                bool cycle = false;
                if (ends.size() <= 2) {
                    cycle = true;
                } else {
                    bool separated = false;
                    for (int v = 0; v < n && !separated; ++v) {
                        const auto r = testing::reach(n, random, false, -1, v);
                        const int a = random[e].first == v ? random[e].second : random[e].first;
                        const int b = random[f].first == v ? random[f].second : random[f].first;
                        if (a == v || b == v) continue;
                        if (!r[static_cast<std::size_t>(a)][static_cast<std::size_t>(b)]) separated = true;
                    }
                    const auto r = base;
                    cycle = !separated && r[static_cast<std::size_t>(random[e].first)][static_cast<std::size_t>(random[f].first)];
                }
                REQUIRE((owner[e] == owner[f]) == cycle);
            }
    }
}
