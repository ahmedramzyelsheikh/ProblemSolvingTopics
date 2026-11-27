#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::advanced_trees {

using trees::Adjacency;

template <class T, class Merge, class AddEdge, class AddVertex>
std::vector<T> reroot(const Adjacency& adjacency, const T& identity, Merge merge, AddEdge add_edge, AddVertex add_vertex) {
    const std::size_t n = adjacency.size();
    if (n == 0) return {};
    const auto tree = trees::root_tree(adjacency, 0);
    std::vector<T> down(n, identity);
    for (std::size_t i = n; i-- > 0;) {
        const int v = tree.preorder[i];
        T acc = identity;
        for (int c : adjacency[v]) {
            if (c != tree.parent[v]) acc = merge(acc, add_edge(down[c], c, v));
        }
        down[v] = add_vertex(acc, v);
    }
    std::vector<T> up(n, identity);
    std::vector<T> answer(n, identity);
    std::vector<T> parts;
    std::vector<T> suffix;
    for (const int v : tree.preorder) {
        const auto& neighbours = adjacency[v];
        parts.clear();
        for (int c : neighbours) parts.push_back(c == tree.parent[v] ? up[v] : add_edge(down[c], c, v));
        suffix.assign(parts.size() + 1, identity);
        for (std::size_t i = parts.size(); i-- > 0;) suffix[i] = merge(parts[i], suffix[i + 1]);
        answer[v] = add_vertex(suffix[0], v);
        T prefix = identity;
        for (std::size_t i = 0; i < parts.size(); ++i) {
            const int c = neighbours[i];
            if (c != tree.parent[v]) up[c] = add_edge(add_vertex(merge(prefix, suffix[i + 1]), v), v, c);
            prefix = merge(prefix, parts[i]);
        }
    }
    return answer;
}

inline std::vector<long long> sum_of_distances(const Adjacency& adjacency) {
    using Item = std::pair<long long, long long>;
    const auto result = reroot<Item>(
        adjacency, Item{0, 0},
        [](const Item& a, const Item& b) { return Item{a.first + b.first, a.second + b.second}; },
        [](const Item& child, int, int) { return Item{child.first, child.second + child.first}; },
        [](const Item& acc, int) { return Item{acc.first + 1, acc.second}; });
    std::vector<long long> sums;
    sums.reserve(result.size());
    for (const auto& item : result) sums.push_back(item.second);
    return sums;
}

inline std::vector<int> farthest_distances(const Adjacency& adjacency) {
    return reroot<int>(
        adjacency, 0, [](int a, int b) { return std::max(a, b); }, [](int height, int, int) { return height + 1; },
        [](int acc, int) { return acc; });
}

}
