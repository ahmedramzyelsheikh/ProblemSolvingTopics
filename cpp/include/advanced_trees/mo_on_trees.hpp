#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>
#include <vector>

#include "advanced_trees/lca.hpp"
#include "range_queries/mo.hpp"

namespace ps::advanced_trees {

struct EntryExitOrder {
    std::vector<int> flat;
    std::vector<int> in;
    std::vector<int> out;
};

inline EntryExitOrder entry_exit_order(const Adjacency& adjacency, int root) {
    const std::size_t n = adjacency.size();
    EntryExitOrder order{{}, std::vector<int>(n), std::vector<int>(n)};
    order.flat.reserve(2 * n);
    std::vector<int> parent(n, -1);
    std::vector<std::size_t> next_child(n, 0);
    std::vector<int> path{root};
    order.in[root] = 0;
    order.flat.push_back(root);
    while (!path.empty()) {
        const int u = path.back();
        const auto& neighbours = adjacency[u];
        auto& index = next_child[u];
        while (index < neighbours.size() && neighbours[index] == parent[u]) ++index;
        if (index == neighbours.size()) {
            order.out[u] = static_cast<int>(order.flat.size());
            order.flat.push_back(u);
            path.pop_back();
            continue;
        }
        const int v = neighbours[index++];
        parent[v] = u;
        order.in[v] = static_cast<int>(order.flat.size());
        order.flat.push_back(v);
        path.push_back(v);
    }
    return order;
}

inline std::vector<int> path_distinct(const Adjacency& adjacency, const std::vector<int>& colours, const std::vector<std::pair<int, int>>& queries) {
    const int n = static_cast<int>(adjacency.size());
    std::vector<int> sorted;
    const auto ids = range_queries::compress_values(colours, sorted);
    const auto order = entry_exit_order(adjacency, 0);
    const BinaryLifting lifting(adjacency, 0);
    std::vector<std::pair<int, int>> ranges;
    std::vector<int> extra;
    for (auto [u, v] : queries) {
        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("vertex out of range");
        if (order.in[u] > order.in[v]) std::swap(u, v);
        const int w = lifting.lca(u, v);
        if (w == u) {
            ranges.push_back({order.in[u], order.in[v] + 1});
            extra.push_back(-1);
        } else {
            ranges.push_back({order.out[u], order.in[v] + 1});
            extra.push_back(w);
        }
    }
    const int block = std::max(1, static_cast<int>(2 * n / std::max(1.0, std::sqrt(static_cast<double>(queries.size())))));
    std::vector<int> count(sorted.size(), 0);
    std::vector<char> inside(static_cast<std::size_t>(n), 0);
    int distinct = 0;
    const auto toggle = [&](int position) {
        const int v = order.flat[position];
        const int c = ids[v];
        inside[v] ^= 1;
        if (inside[v]) {
            if (count[c]++ == 0) ++distinct;
        } else if (--count[c] == 0) {
            --distinct;
        }
    };
    std::vector<int> answer(queries.size());
    int cur_l = 0;
    int cur_r = 0;
    for (int q : range_queries::mo_order(ranges, block)) {
        const auto [l, r] = ranges[q];
        while (cur_r < r) toggle(cur_r++);
        while (cur_l > l) toggle(--cur_l);
        while (cur_r > r) toggle(--cur_r);
        while (cur_l < l) toggle(cur_l++);
        const int w = extra[q];
        answer[q] = distinct + (w >= 0 && count[ids[w]] == 0 ? 1 : 0);
    }
    return answer;
}

}
