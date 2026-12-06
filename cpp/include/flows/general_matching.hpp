#pragma once

#include <algorithm>
#include <queue>
#include <vector>

namespace ps::flows {

// Edmonds' blossom algorithm: maximum matching in a general (not necessarily bipartite) graph, O(V³).
// Returns match[v] = partner of v, or −1.
inline std::vector<int> general_matching(int n, const std::vector<std::vector<int>>& adjacency) {
    std::vector<int> match(static_cast<std::size_t>(n), -1);
    std::vector<int> parent(static_cast<std::size_t>(n));
    std::vector<int> base(static_cast<std::size_t>(n));
    std::vector<char> used(static_cast<std::size_t>(n));
    std::vector<char> in_blossom(static_cast<std::size_t>(n));

    // Lowest common ancestor of a and b in the alternating tree, walking through blossom bases.
    const auto lca = [&](int a, int b) {
        std::vector<char> seen(static_cast<std::size_t>(n), 0);
        while (true) {
            a = base[a];
            seen[a] = 1;
            if (match[a] < 0) break;
            a = parent[match[a]];
        }
        while (true) {
            b = base[b];
            if (seen[b]) return b;
            b = parent[match[b]];
        }
    };
    const auto mark_path = [&](int v, int b, int child) {
        while (base[v] != b) {
            in_blossom[base[v]] = in_blossom[base[match[v]]] = 1;
            parent[v] = child;
            child = match[v];
            v = parent[match[v]];
        }
    };
    // BFS over alternating paths from root; returns a free vertex at the end of an augmenting path, or −1.
    const auto find_path = [&](int root) {
        std::fill(used.begin(), used.end(), 0);
        std::fill(parent.begin(), parent.end(), -1);
        for (int i = 0; i < n; ++i) base[i] = i;
        used[root] = 1;
        std::queue<int> queue;
        queue.push(root);
        while (!queue.empty()) {
            const int v = queue.front();
            queue.pop();
            for (int to : adjacency[v]) {
                if (base[v] == base[to] || match[v] == to) continue;
                if (to == root || (match[to] >= 0 && parent[match[to]] >= 0)) {
                    // Edge between two even vertices: an odd cycle (blossom) — contract it to its base.
                    const int current_base = lca(v, to);
                    std::fill(in_blossom.begin(), in_blossom.end(), 0);
                    mark_path(v, current_base, to);
                    mark_path(to, current_base, v);
                    for (int i = 0; i < n; ++i) {
                        if (in_blossom[base[i]]) {
                            base[i] = current_base;
                            if (!used[i]) {
                                used[i] = 1;
                                queue.push(i);
                            }
                        }
                    }
                } else if (parent[to] < 0) {
                    parent[to] = v;
                    if (match[to] < 0) return to;
                    used[match[to]] = 1;
                    queue.push(match[to]);
                }
            }
        }
        return -1;
    };
    for (int root = 0; root < n; ++root) {
        if (match[root] >= 0) continue;
        int v = find_path(root);
        while (v >= 0) {
            const int pv = parent[v];
            const int next = match[pv];
            match[v] = pv;
            match[pv] = v;
            v = next;
        }
    }
    return match;
}

inline int matching_size(const std::vector<int>& match) {
    int count = 0;
    for (int partner : match) count += partner >= 0;
    return count / 2;
}

}
