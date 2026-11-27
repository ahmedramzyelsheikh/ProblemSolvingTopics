#pragma once

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::dp {

using trees::Adjacency;

inline long long max_weight_independent_set(const Adjacency& adjacency, const std::vector<long long>& weight) {
    const std::size_t n = adjacency.size();
    if (n == 0) return 0;
    if (weight.size() != n) throw std::invalid_argument("one weight per vertex");
    const auto tree = trees::root_tree(adjacency, 0);
    std::vector<long long> take(n, 0);
    std::vector<long long> skip(n, 0);
    for (std::size_t i = n; i-- > 0;) {
        const int v = tree.preorder[i];
        take[v] = weight[v];
        for (int c : adjacency[v]) {
            if (c == tree.parent[v]) continue;
            take[v] += skip[c];
            skip[v] += std::max(take[c], skip[c]);
        }
    }
    return std::max(take[0], skip[0]);
}

inline int max_matching(const Adjacency& adjacency) {
    const std::size_t n = adjacency.size();
    if (n == 0) return 0;
    const auto tree = trees::root_tree(adjacency, 0);
    std::vector<int> free(n, 0);
    std::vector<int> matched(n, 0);
    for (std::size_t i = n; i-- > 0;) {
        const int v = tree.preorder[i];
        int best_gain = -1;
        for (int c : adjacency[v]) {
            if (c == tree.parent[v]) continue;
            const int child_best = std::max(free[c], matched[c]);
            free[v] += child_best;
            best_gain = std::max(best_gain, free[c] + 1 - child_best);
        }
        matched[v] = best_gain < 0 ? 0 : free[v] + best_gain;
    }
    return std::max(free[0], matched[0]);
}

inline int min_vertex_cover(const Adjacency& adjacency) {
    const std::size_t n = adjacency.size();
    if (n == 0) return 0;
    const auto tree = trees::root_tree(adjacency, 0);
    std::vector<int> in(n, 1);
    std::vector<int> out(n, 0);
    for (std::size_t i = n; i-- > 0;) {
        const int v = tree.preorder[i];
        for (int c : adjacency[v]) {
            if (c == tree.parent[v]) continue;
            in[v] += std::min(in[c], out[c]);
            out[v] += in[c];
        }
    }
    return std::min(in[0], out[0]);
}

inline long long count_independent_sets(const Adjacency& adjacency, long long mod) {
    const std::size_t n = adjacency.size();
    if (n == 0) return 1 % mod;
    const auto tree = trees::root_tree(adjacency, 0);
    std::vector<long long> take(n, 1 % mod);
    std::vector<long long> skip(n, 1 % mod);
    for (std::size_t i = n; i-- > 0;) {
        const int v = tree.preorder[i];
        for (int c : adjacency[v]) {
            if (c == tree.parent[v]) continue;
            take[v] = take[v] * skip[c] % mod;
            skip[v] = skip[v] * ((take[c] + skip[c]) % mod) % mod;
        }
    }
    return (take[0] + skip[0]) % mod;
}

}
