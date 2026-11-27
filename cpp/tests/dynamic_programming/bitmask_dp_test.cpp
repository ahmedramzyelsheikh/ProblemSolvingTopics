#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <numeric>
#include <random>
#include <vector>

#include "dynamic_programming/bitmask_dp.hpp"

using namespace ps::dp;

TEST_CASE("bitmask DP over permutations and subsets") {
    CHECK(tsp_min_cycle({{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}}) == 80);
    CHECK(count_hamiltonian_paths({{1, 2}, {3}, {1, 3}, {}}, 1'000'000'007) == 1);
    CHECK(min_rides({2, 3, 3, 5, 6}, 10) == 2);
    CHECK(min_assignment({{9, 2, 7}, {6, 4, 3}, {5, 8, 1}}) == 9);
    std::mt19937_64 rng(1001);
    for (int iteration = 0; iteration < 150; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 7);
        std::vector<std::vector<long long>> dist(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n)));
        std::vector<std::vector<int>> out(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                dist[i][j] = i == j ? 0 : (rng() % 5 == 0 ? -1 : static_cast<long long>(rng() % 20));
                if (i != j && rng() % 2 == 0) out[i].push_back(j);
            }
        }
        std::vector<int> perm(static_cast<std::size_t>(n));
        std::iota(perm.begin(), perm.end(), 0);
        long long best_cycle = LLONG_MAX;
        long long paths = 0;
        do {
            if (perm[0] != 0) break;
            long long length = 0;
            bool ok = true;
            for (int i = 0; i < n && ok; ++i) {
                const long long d = dist[perm[i]][perm[(i + 1) % n]];
                if (d < 0) ok = false;
                else length += d;
            }
            if (ok) best_cycle = std::min(best_cycle, n == 1 ? 0 : length);
            if (perm[n - 1] == n - 1) {
                bool path = true;
                for (int i = 0; i + 1 < n && path; ++i) path = std::find(out[perm[i]].begin(), out[perm[i]].end(), perm[i + 1]) != out[perm[i]].end();
                if (path) ++paths;
            }
        } while (std::next_permutation(perm.begin(), perm.end()));
        REQUIRE(tsp_min_cycle(dist) == (best_cycle == LLONG_MAX ? -1 : best_cycle));
        REQUIRE(count_hamiltonian_paths(out, 1'000'000'007) == paths);
        std::vector<std::vector<long long>> cost(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n)));
        for (auto& row : cost) {
            for (auto& x : row) x = static_cast<long long>(rng() % 30);
        }
        std::iota(perm.begin(), perm.end(), 0);
        long long assignment = LLONG_MAX;
        do {
            long long total = 0;
            for (int i = 0; i < n; ++i) total += cost[i][perm[i]];
            assignment = std::min(assignment, total);
        } while (std::next_permutation(perm.begin(), perm.end()));
        REQUIRE(min_assignment(cost) == assignment);
        std::vector<int> weights(static_cast<std::size_t>(n));
        const int capacity = 5 + static_cast<int>(rng() % 10);
        for (auto& w : weights) w = 1 + static_cast<int>(rng() % static_cast<unsigned>(capacity));
        std::iota(perm.begin(), perm.end(), 0);
        int rides = INT_MAX;
        do {
            int count = 1;
            int load = 0;
            for (int p : perm) {
                if (load + weights[p] > capacity) {
                    ++count;
                    load = 0;
                }
                load += weights[p];
            }
            rides = std::min(rides, count);
        } while (std::next_permutation(perm.begin(), perm.end()));
        REQUIRE(min_rides(weights, capacity) == rides);
    }
}
