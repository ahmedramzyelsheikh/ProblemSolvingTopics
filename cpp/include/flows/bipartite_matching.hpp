#pragma once

#include <algorithm>
#include <queue>
#include <utility>
#include <vector>

namespace ps::flows {

// A matching between left vertices 0 .. L − 1 and right vertices 0 .. R − 1 (−1 = unmatched).
struct BipartiteMatching {
    int size = 0;
    std::vector<int> match_left;   // match_left[u]  = right partner of u
    std::vector<int> match_right;  // match_right[v] = left partner of v
};

// Kuhn's algorithm: one augmenting-path DFS per left vertex, O(V · E).
inline BipartiteMatching kuhn_matching(int left, int right, const std::vector<std::vector<int>>& adjacency) {
    BipartiteMatching m{0, std::vector<int>(static_cast<std::size_t>(left), -1), std::vector<int>(static_cast<std::size_t>(right), -1)};
    std::vector<int> visited(static_cast<std::size_t>(left), -1);
    const auto try_augment = [&](auto&& self, int u, int stamp) -> bool {
        if (visited[u] == stamp) return false;
        visited[u] = stamp;
        for (int v : adjacency[u]) {
            if (m.match_right[v] < 0 || self(self, m.match_right[v], stamp)) {
                m.match_left[u] = v;
                m.match_right[v] = u;
                return true;
            }
        }
        return false;
    };
    for (int u = 0; u < left; ++u) m.size += try_augment(try_augment, u, u);
    return m;
}

// Hopcroft–Karp: BFS layers from all free left vertices, then vertex-disjoint shortest augmenting paths, O(E √V).
inline BipartiteMatching hopcroft_karp(int left, int right, const std::vector<std::vector<int>>& adjacency) {
    BipartiteMatching m{0, std::vector<int>(static_cast<std::size_t>(left), -1), std::vector<int>(static_cast<std::size_t>(right), -1)};
    std::vector<int> layer(static_cast<std::size_t>(left));
    std::vector<int> next(static_cast<std::size_t>(left));
    const auto bfs = [&]() {
        std::queue<int> queue;
        bool found = false;
        for (int u = 0; u < left; ++u) {
            layer[u] = m.match_left[u] < 0 ? 0 : -1;
            if (layer[u] == 0) queue.push(u);
        }
        while (!queue.empty()) {
            const int u = queue.front();
            queue.pop();
            for (int v : adjacency[u]) {
                const int w = m.match_right[v];
                if (w < 0) found = true;
                else if (layer[w] < 0) {
                    layer[w] = layer[u] + 1;
                    queue.push(w);
                }
            }
        }
        return found;
    };
    const auto dfs = [&](auto&& self, int u) -> bool {
        for (int& i = next[u]; i < static_cast<int>(adjacency[u].size()); ++i) {
            const int v = adjacency[u][i];
            const int w = m.match_right[v];
            if (w < 0 || (layer[w] == layer[u] + 1 && self(self, w))) {
                m.match_left[u] = v;
                m.match_right[v] = u;
                return true;
            }
        }
        layer[u] = -1;
        return false;
    };
    while (bfs()) {
        std::fill(next.begin(), next.end(), 0);
        for (int u = 0; u < left; ++u) {
            if (m.match_left[u] < 0 && dfs(dfs, u)) ++m.size;
        }
    }
    return m;
}

// König's theorem: from a maximum matching, a minimum vertex cover of the same size.
// Z = vertices reachable from free left vertices by alternating paths; cover = (left \ Z) ∪ (right ∩ Z).
inline std::pair<std::vector<int>, std::vector<int>> minimum_vertex_cover(int left, int right, const std::vector<std::vector<int>>& adjacency,
                                                                           const BipartiteMatching& m) {
    std::vector<char> seen_left(static_cast<std::size_t>(left), 0);
    std::vector<char> seen_right(static_cast<std::size_t>(right), 0);
    std::queue<int> queue;
    for (int u = 0; u < left; ++u) {
        if (m.match_left[u] < 0) {
            seen_left[u] = 1;
            queue.push(u);
        }
    }
    while (!queue.empty()) {
        const int u = queue.front();
        queue.pop();
        for (int v : adjacency[u]) {
            if (seen_right[v] || m.match_left[u] == v) continue;
            seen_right[v] = 1;
            const int w = m.match_right[v];
            if (w >= 0 && !seen_left[w]) {
                seen_left[w] = 1;
                queue.push(w);
            }
        }
    }
    std::pair<std::vector<int>, std::vector<int>> cover;
    for (int u = 0; u < left; ++u) {
        if (!seen_left[u]) cover.first.push_back(u);
    }
    for (int v = 0; v < right; ++v) {
        if (seen_right[v]) cover.second.push_back(v);
    }
    return cover;
}

}
