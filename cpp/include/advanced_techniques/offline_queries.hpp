#pragma once

#include <algorithm>
#include <numeric>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace ps::advanced_techniques {

namespace detail {

struct Fenwick {
    std::vector<int> tree;
    explicit Fenwick(int n) : tree(static_cast<std::size_t>(n + 1), 0) {}
    void add(int i, int delta) {
        for (++i; i < static_cast<int>(tree.size()); i += i & -i) tree[i] += delta;
    }
    int prefix(int i) const {  // sum of [0, i)
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
};

struct Dsu {
    std::vector<int> parent;
    explicit Dsu(int n) : parent(static_cast<std::size_t>(n)) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int v) {
        while (parent[v] != v) v = parent[v] = parent[parent[v]];
        return v;
    }
    void unite(int a, int b) { parent[find(a)] = find(b); }
};

}

// Number of distinct values in a[l..r] (inclusive) for every query, offline in O((n + q) log n):
// sweep the right end; a Fenwick tree marks only the LAST occurrence of every value seen so far.
inline std::vector<int> distinct_in_ranges(const std::vector<int>& a, const std::vector<std::pair<int, int>>& queries) {
    const int n = static_cast<int>(a.size());
    std::vector<int> order(queries.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int x, int y) { return queries[x].second < queries[y].second; });
    detail::Fenwick marks(n);
    std::unordered_map<int, int> last;
    std::vector<int> answer(queries.size());
    int right = -1;
    for (int id : order) {
        const auto [l, r] = queries[id];
        while (right < r) {
            ++right;
            const auto it = last.find(a[right]);
            if (it != last.end()) marks.add(it->second, -1);
            marks.add(right, 1);
            last[a[right]] = right;
        }
        answer[id] = marks.prefix(r + 1) - marks.prefix(l);
    }
    return answer;
}

// For every query (u, v, limit): can u reach v using only edges of weight ≤ limit? Offline in
// O((m + q) log(m + q)): sort edges and queries by weight, add edges to a DSU as the limit grows.
inline std::vector<bool> threshold_connectivity(int n, std::vector<std::tuple<int, int, long long>> edges,
                                                const std::vector<std::tuple<int, int, long long>>& queries) {
    std::sort(edges.begin(), edges.end(), [](const auto& x, const auto& y) { return std::get<2>(x) < std::get<2>(y); });
    std::vector<int> order(queries.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int x, int y) { return std::get<2>(queries[x]) < std::get<2>(queries[y]); });
    detail::Dsu dsu(n);
    std::vector<bool> answer(queries.size());
    std::size_t next = 0;
    for (int id : order) {
        const auto& [u, v, limit] = queries[id];
        while (next < edges.size() && std::get<2>(edges[next]) <= limit) {
            dsu.unite(std::get<0>(edges[next]), std::get<1>(edges[next]));
            ++next;
        }
        answer[id] = dsu.find(u) == dsu.find(v);
    }
    return answer;
}

}
