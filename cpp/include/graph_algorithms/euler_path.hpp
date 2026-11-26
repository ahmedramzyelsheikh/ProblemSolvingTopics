#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graph_algorithms {

inline std::optional<std::vector<int>> euler_path(int n, const graphs::EdgeList& edges, bool directed, int start = -1) {
    const auto size = static_cast<std::size_t>(n);
    std::vector<std::vector<std::pair<int, int>>> incident(size);
    std::vector<int> out_degree(size, 0);
    std::vector<int> in_degree(size, 0);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        const auto [u, v] = edges[id];
        graphs::check_vertex(n, u);
        graphs::check_vertex(n, v);
        incident[static_cast<std::size_t>(u)].push_back({v, static_cast<int>(id)});
        ++out_degree[static_cast<std::size_t>(u)];
        ++in_degree[static_cast<std::size_t>(v)];
        if (!directed) incident[static_cast<std::size_t>(v)].push_back({u, static_cast<int>(id)});
    }
    int first = -1;
    int odd = 0;
    int plus = 0;
    int minus = 0;
    for (int v = 0; v < n; ++v) {
        const auto sv = static_cast<std::size_t>(v);
        if (directed) {
            const int balance = out_degree[sv] - in_degree[sv];
            if (balance == 1) {
                ++plus;
                first = v;
            } else if (balance == -1) {
                ++minus;
            } else if (balance != 0) {
                return std::nullopt;
            }
        } else if ((out_degree[sv] + in_degree[sv]) % 2 == 1) {
            ++odd;
            if (first == -1) first = v;
        }
    }
    if (directed ? !((plus == 0 && minus == 0) || (plus == 1 && minus == 1)) : !(odd == 0 || odd == 2)) return std::nullopt;
    if (first == -1) {
        for (int v = 0; v < n && first == -1; ++v)
            if (!incident[static_cast<std::size_t>(v)].empty()) first = v;
    }
    if (start != -1) {
        graphs::check_vertex(n, start);
        const bool balanced = directed ? plus == 0 : odd == 0;
        const auto ss = static_cast<std::size_t>(start);
        const bool odd_start = (out_degree[ss] + in_degree[ss]) % 2 == 1;
        const bool allowed = balanced ? (edges.empty() || !incident[ss].empty()) : (directed ? start == first : odd_start);
        if (!allowed) return std::nullopt;
        first = start;
    }
    if (edges.empty()) {
        if (n == 0) return std::vector<int>{};
        return std::vector<int>{first == -1 ? 0 : first};
    }
    std::vector<bool> used(edges.size(), false);
    std::vector<std::size_t> next(size, 0);
    std::vector<int> stack{first};
    std::vector<int> path;
    while (!stack.empty()) {
        const int u = stack.back();
        auto& index = next[static_cast<std::size_t>(u)];
        const auto& list = incident[static_cast<std::size_t>(u)];
        while (index < list.size() && used[static_cast<std::size_t>(list[index].second)]) ++index;
        if (index == list.size()) {
            path.push_back(u);
            stack.pop_back();
            continue;
        }
        const auto [v, id] = list[index++];
        used[static_cast<std::size_t>(id)] = true;
        stack.push_back(v);
    }
    if (path.size() != edges.size() + 1) return std::nullopt;
    std::reverse(path.begin(), path.end());
    return path;
}

}
