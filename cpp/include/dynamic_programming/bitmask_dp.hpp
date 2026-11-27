#pragma once

#include <algorithm>
#include <bit>
#include <climits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::dp {

inline long long tsp_min_cycle(const std::vector<std::vector<long long>>& dist) {
    const int n = static_cast<int>(dist.size());
    if (n == 0) throw std::invalid_argument("no cities");
    if (n == 1) return 0;
    const long long none = LLONG_MAX / 4;
    const int full = 1 << n;
    std::vector<std::vector<long long>> best(static_cast<std::size_t>(full), std::vector<long long>(static_cast<std::size_t>(n), none));
    best[1][0] = 0;
    for (int mask = 1; mask < full; mask += 2) {
        for (int v = 0; v < n; ++v) {
            if (best[mask][v] == none) continue;
            for (int w = 0; w < n; ++w) {
                if (mask >> w & 1 || dist[v][w] < 0) continue;
                long long& slot = best[mask | 1 << w][w];
                slot = std::min(slot, best[mask][v] + dist[v][w]);
            }
        }
    }
    long long answer = none;
    for (int v = 1; v < n; ++v) {
        if (best[full - 1][v] != none && dist[v][0] >= 0) answer = std::min(answer, best[full - 1][v] + dist[v][0]);
    }
    return answer == none ? -1 : answer;
}

inline long long count_hamiltonian_paths(const std::vector<std::vector<int>>& out, long long mod) {
    const int n = static_cast<int>(out.size());
    if (n == 0) return 0;
    const int full = 1 << n;
    std::vector<std::vector<long long>> ways(static_cast<std::size_t>(full), std::vector<long long>(static_cast<std::size_t>(n), 0));
    ways[1][0] = 1 % mod;
    for (int mask = 1; mask < full; mask += 2) {
        if ((mask >> (n - 1) & 1) && mask != full - 1) continue;
        for (int v = 0; v < n; ++v) {
            if (ways[mask][v] == 0) continue;
            for (int w : out[v]) {
                if (mask >> w & 1) continue;
                long long& slot = ways[mask | 1 << w][w];
                slot = (slot + ways[mask][v]) % mod;
            }
        }
    }
    return ways[full - 1][n - 1];
}

inline int min_rides(const std::vector<int>& weights, int capacity) {
    const int n = static_cast<int>(weights.size());
    for (int w : weights) {
        if (w > capacity) throw std::invalid_argument("a person is heavier than the capacity");
    }
    const int full = 1 << n;
    std::vector<std::pair<int, int>> best(static_cast<std::size_t>(full), {n + 1, 0});
    best[0] = {1, 0};
    for (int mask = 1; mask < full; ++mask) {
        for (int p = 0; p < n; ++p) {
            if (!(mask >> p & 1)) continue;
            auto option = best[mask ^ 1 << p];
            if (option.second + weights[p] <= capacity) {
                option.second += weights[p];
            } else {
                ++option.first;
                option.second = weights[p];
            }
            best[mask] = std::min(best[mask], option);
        }
    }
    return n == 0 ? 0 : best[full - 1].first;
}

inline long long min_assignment(const std::vector<std::vector<long long>>& cost) {
    const int n = static_cast<int>(cost.size());
    const int full = 1 << n;
    std::vector<long long> best(static_cast<std::size_t>(full), LLONG_MAX);
    best[0] = 0;
    for (int mask = 0; mask < full; ++mask) {
        if (best[mask] == LLONG_MAX) continue;
        const int row = std::popcount(static_cast<unsigned>(mask));
        if (row == n) continue;
        for (int column = 0; column < n; ++column) {
            if (mask >> column & 1) continue;
            best[mask | 1 << column] = std::min(best[mask | 1 << column], best[mask] + cost[row][column]);
        }
    }
    return best[full - 1];
}

}
