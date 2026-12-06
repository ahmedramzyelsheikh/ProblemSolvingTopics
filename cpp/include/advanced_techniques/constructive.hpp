#pragma once

#include <algorithm>
#include <map>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace ps::advanced_techniques {

// A permutation of 1..n with exactly k inversions (0 ≤ k ≤ n(n − 1)/2), O(n).
// Greedy Lehmer code: position i takes c_i = min(k_left, n − 1 − i) smaller values after it. The first positions take
// the largest values (full inversions), one position takes c + 1 from the remaining 1..m, the rest follow ascending.
inline std::vector<int> permutation_with_inversions(int n, long long k) {
    std::vector<int> result;
    result.reserve(static_cast<std::size_t>(n));
    int largest = n;
    int i = 0;
    while (i < n && k >= n - 1 - i && n - 1 - i > 0) {
        result.push_back(largest--);  // all remaining values are smaller: n − 1 − i inversions
        k -= n - 1 - i;
        ++i;
    }
    if (i < n) {
        // Remaining values are 1..largest; put value k + 1 first (k smaller values after it), then the rest ascending.
        const int pick = static_cast<int>(k) + 1;
        result.push_back(pick);
        for (int v = 1; v <= largest; ++v) {
            if (v != pick) result.push_back(v);
        }
    }
    return result;
}

// Havel–Hakimi: a simple undirected graph with the given degree sequence, or nullopt if none exists.
// Repeatedly connect the vertex with the largest remaining degree d to the d next-largest vertices.
inline std::optional<std::vector<std::pair<int, int>>> havel_hakimi(const std::vector<int>& degrees) {
    std::priority_queue<std::pair<int, int>> heap;  // (remaining degree, vertex)
    for (int v = 0; v < static_cast<int>(degrees.size()); ++v) {
        if (degrees[v] < 0) return std::nullopt;
        if (degrees[v] > 0) heap.emplace(degrees[v], v);
    }
    std::vector<std::pair<int, int>> edges;
    while (!heap.empty()) {
        const auto [d, v] = heap.top();
        heap.pop();
        if (static_cast<int>(heap.size()) < d) return std::nullopt;
        std::vector<std::pair<int, int>> taken;
        for (int j = 0; j < d; ++j) {
            taken.push_back(heap.top());
            heap.pop();
        }
        for (auto [du, u] : taken) {
            edges.emplace_back(v, u);
            if (du > 1) heap.emplace(du - 1, u);
        }
    }
    return edges;
}

// Rearrange so that no two adjacent values are equal, or return an empty vector if impossible
// (impossible exactly when some value occurs more than ⌈n / 2⌉ times). Fill even positions, then odd ones,
// taking values grouped by decreasing frequency.
inline std::vector<int> rearrange_no_adjacent_equal(const std::vector<int>& a) {
    std::map<int, int> frequency;
    for (int x : a) ++frequency[x];
    std::vector<std::pair<int, int>> groups;  // (count, value)
    for (const auto& [value, count] : frequency) groups.emplace_back(count, value);
    std::sort(groups.rbegin(), groups.rend());
    const int n = static_cast<int>(a.size());
    if (!groups.empty() && groups.front().first > (n + 1) / 2) return {};
    std::vector<int> result(a.size());
    int position = 0;
    for (const auto& [count, value] : groups) {
        for (int c = 0; c < count; ++c) {
            if (position >= n) position = 1;
            result[position] = value;
            position += 2;
        }
    }
    return result;
}

}
