#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <tuple>
#include <vector>

#include "graph_algorithms/weighted.hpp"
#include "trees/dsu.hpp"

namespace ps::graph_algorithms {

struct SpanningForest {
    long long weight;
    std::vector<int> edges;
    int components;
};

inline SpanningForest kruskal(int n, const std::vector<WeightedEdge>& edges) {
    std::vector<int> order(edges.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        return std::tie(edges[static_cast<std::size_t>(a)].weight, a) < std::tie(edges[static_cast<std::size_t>(b)].weight, b);
    });
    trees::DisjointSetUnion dsu(n);
    SpanningForest forest{0, {}, n};
    for (int id : order) {
        const auto& e = edges[static_cast<std::size_t>(id)];
        if (!dsu.unite(e.from, e.to)) continue;
        forest.weight += e.weight;
        forest.edges.push_back(id);
    }
    forest.components = dsu.components();
    return forest;
}

inline SpanningForest prim(int n, const std::vector<WeightedEdge>& edges) {
    std::vector<std::vector<std::pair<int, int>>> incident(static_cast<std::size_t>(n));
    for (std::size_t id = 0; id < edges.size(); ++id) {
        incident[static_cast<std::size_t>(edges[id].from)].push_back({edges[id].to, static_cast<int>(id)});
        incident[static_cast<std::size_t>(edges[id].to)].push_back({edges[id].from, static_cast<int>(id)});
    }
    std::vector<bool> in_tree(static_cast<std::size_t>(n), false);
    SpanningForest forest{0, {}, 0};
    using Item = std::tuple<long long, int, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<>> heap;
    for (int root = 0; root < n; ++root) {
        if (in_tree[static_cast<std::size_t>(root)]) continue;
        ++forest.components;
        heap.push({0, -1, root});
        while (!heap.empty()) {
            const auto [w, id, v] = heap.top();
            heap.pop();
            if (in_tree[static_cast<std::size_t>(v)]) continue;
            in_tree[static_cast<std::size_t>(v)] = true;
            if (id >= 0) {
                forest.weight += w;
                forest.edges.push_back(id);
            }
            for (const auto& [to, edge] : incident[static_cast<std::size_t>(v)]) {
                if (!in_tree[static_cast<std::size_t>(to)]) heap.push({edges[static_cast<std::size_t>(edge)].weight, edge, to});
            }
        }
    }
    return forest;
}

inline std::optional<long long> prim_dense(const std::vector<std::vector<long long>>& weight) {
    const std::size_t n = weight.size();
    std::vector<long long> best(n, kUnreachable);
    std::vector<bool> in_tree(n, false);
    long long total = 0;
    if (n == 0) return 0;
    best[0] = 0;
    for (std::size_t round = 0; round < n; ++round) {
        std::size_t u = n;
        for (std::size_t v = 0; v < n; ++v)
            if (!in_tree[v] && (u == n || best[v] < best[u])) u = v;
        if (best[u] == kUnreachable) return std::nullopt;
        in_tree[u] = true;
        total += best[u];
        for (std::size_t v = 0; v < n; ++v)
            if (!in_tree[v] && weight[u][v] < best[v]) best[v] = weight[u][v];
    }
    return total;
}

inline SpanningForest boruvka(int n, const std::vector<WeightedEdge>& edges) {
    trees::DisjointSetUnion dsu(n);
    SpanningForest forest{0, {}, n};
    const auto better = [&](int a, int b) {
        if (b < 0) return true;
        return std::tie(edges[static_cast<std::size_t>(a)].weight, a) < std::tie(edges[static_cast<std::size_t>(b)].weight, b);
    };
    while (true) {
        std::vector<int> cheapest(static_cast<std::size_t>(n), -1);
        for (std::size_t id = 0; id < edges.size(); ++id) {
            const int a = dsu.find(edges[id].from);
            const int b = dsu.find(edges[id].to);
            if (a == b) continue;
            if (better(static_cast<int>(id), cheapest[static_cast<std::size_t>(a)])) cheapest[static_cast<std::size_t>(a)] = static_cast<int>(id);
            if (better(static_cast<int>(id), cheapest[static_cast<std::size_t>(b)])) cheapest[static_cast<std::size_t>(b)] = static_cast<int>(id);
        }
        bool merged = false;
        for (int id : cheapest) {
            if (id < 0) continue;
            const auto& e = edges[static_cast<std::size_t>(id)];
            if (!dsu.unite(e.from, e.to)) continue;
            forest.weight += e.weight;
            forest.edges.push_back(id);
            merged = true;
        }
        if (!merged) break;
    }
    forest.components = dsu.components();
    return forest;
}

}
