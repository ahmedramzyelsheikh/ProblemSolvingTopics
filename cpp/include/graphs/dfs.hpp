#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graphs {

struct DfsResult {
    std::vector<int> parent;
    std::vector<int> tin;
    std::vector<int> tout;
    std::vector<int> preorder;
    std::vector<int> postorder;
};

inline DfsResult depth_first_search(const Graph& graph) {
    const std::size_t n = graph.size();
    DfsResult result{std::vector<int>(n, -1), std::vector<int>(n, -1), std::vector<int>(n, -1), {}, {}};
    std::vector<std::size_t> next(n, 0);
    int timer = 0;
    std::vector<int> path;
    for (std::size_t root = 0; root < n; ++root) {
        if (result.tin[root] != -1) continue;
        result.tin[root] = timer++;
        result.preorder.push_back(static_cast<int>(root));
        path.push_back(static_cast<int>(root));
        while (!path.empty()) {
            const int u = path.back();
            const auto su = static_cast<std::size_t>(u);
            if (next[su] < graph[su].size()) {
                const int v = graph[su][next[su]++];
                if (result.tin[static_cast<std::size_t>(v)] != -1) continue;
                result.parent[static_cast<std::size_t>(v)] = u;
                result.tin[static_cast<std::size_t>(v)] = timer++;
                result.preorder.push_back(v);
                path.push_back(v);
            } else {
                result.tout[su] = timer++;
                result.postorder.push_back(u);
                path.pop_back();
            }
        }
    }
    return result;
}

struct Components {
    int count;
    std::vector<int> id;
};

inline Components connected_components(const Graph& undirected) {
    const std::size_t n = undirected.size();
    Components result{0, std::vector<int>(n, -1)};
    std::vector<int> stack;
    for (std::size_t s = 0; s < n; ++s) {
        if (result.id[s] != -1) continue;
        result.id[s] = result.count;
        stack.push_back(static_cast<int>(s));
        while (!stack.empty()) {
            const int u = stack.back();
            stack.pop_back();
            for (int v : undirected[static_cast<std::size_t>(u)]) {
                if (result.id[static_cast<std::size_t>(v)] != -1) continue;
                result.id[static_cast<std::size_t>(v)] = result.count;
                stack.push_back(v);
            }
        }
        ++result.count;
    }
    return result;
}

}
