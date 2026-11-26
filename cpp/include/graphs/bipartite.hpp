#pragma once

#include <algorithm>
#include <cstddef>
#include <queue>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graphs {

struct BipartiteResult {
    bool bipartite;
    std::vector<int> colour;
    std::vector<int> odd_cycle;
};

inline BipartiteResult check_bipartite(const Graph& undirected) {
    const std::size_t n = undirected.size();
    BipartiteResult result{true, std::vector<int>(n, -1), {}};
    std::vector<int> parent(n, -1);
    for (std::size_t s = 0; s < n; ++s) {
        if (result.colour[s] != -1) continue;
        result.colour[s] = 0;
        std::queue<int> pending;
        pending.push(static_cast<int>(s));
        while (!pending.empty()) {
            const int u = pending.front();
            pending.pop();
            for (int v : undirected[static_cast<std::size_t>(u)]) {
                const auto sv = static_cast<std::size_t>(v);
                if (result.colour[sv] == -1) {
                    result.colour[sv] = 1 - result.colour[static_cast<std::size_t>(u)];
                    parent[sv] = u;
                    pending.push(v);
                    continue;
                }
                if (result.colour[sv] != result.colour[static_cast<std::size_t>(u)]) continue;
                std::vector<int> left{u};
                std::vector<int> right{v};
                int a = u;
                int b = v;
                while (a != b) {
                    a = parent[static_cast<std::size_t>(a)];
                    b = parent[static_cast<std::size_t>(b)];
                    left.push_back(a);
                    right.push_back(b);
                }
                right.pop_back();
                std::reverse(right.begin(), right.end());
                left.insert(left.end(), right.begin(), right.end());
                std::reverse(left.begin(), left.end());
                result.bipartite = false;
                result.odd_cycle = std::move(left);
                return result;
            }
        }
    }
    return result;
}

}
