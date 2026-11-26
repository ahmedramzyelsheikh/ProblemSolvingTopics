#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graph_algorithms {

using graphs::Graph;

struct Condensation {
    int count;
    std::vector<int> component;
    std::vector<std::vector<int>> dag;
};

inline Condensation build_condensation(const Graph& graph, std::vector<int> component, int count) {
    Condensation result{count, std::move(component), std::vector<std::vector<int>>(static_cast<std::size_t>(count))};
    for (std::size_t u = 0; u < graph.size(); ++u) {
        for (int v : graph[u]) {
            const int a = result.component[u];
            const int b = result.component[static_cast<std::size_t>(v)];
            if (a != b) result.dag[static_cast<std::size_t>(a)].push_back(b);
        }
    }
    for (auto& list : result.dag) {
        std::sort(list.begin(), list.end());
        list.erase(std::unique(list.begin(), list.end()), list.end());
    }
    return result;
}

inline Condensation tarjan_scc(const Graph& graph) {
    const std::size_t n = graph.size();
    std::vector<int> index(n, -1);
    std::vector<int> low(n, 0);
    std::vector<bool> on_stack(n, false);
    std::vector<int> component(n, -1);
    std::vector<int> stack;
    std::vector<std::pair<int, std::size_t>> call;
    int timer = 0;
    int found = 0;
    for (std::size_t root = 0; root < n; ++root) {
        if (index[root] != -1) continue;
        call.push_back({static_cast<int>(root), 0});
        while (!call.empty()) {
            auto& [u, next] = call.back();
            const auto su = static_cast<std::size_t>(u);
            if (next == 0 && index[su] == -1) {
                index[su] = low[su] = timer++;
                stack.push_back(u);
                on_stack[su] = true;
            }
            if (next < graph[su].size()) {
                const int v = graph[su][next++];
                const auto sv = static_cast<std::size_t>(v);
                if (index[sv] == -1) {
                    call.push_back({v, 0});
                } else if (on_stack[sv]) {
                    low[su] = std::min(low[su], index[sv]);
                }
                continue;
            }
            if (low[su] == index[su]) {
                while (true) {
                    const int w = stack.back();
                    stack.pop_back();
                    on_stack[static_cast<std::size_t>(w)] = false;
                    component[static_cast<std::size_t>(w)] = found;
                    if (w == u) break;
                }
                ++found;
            }
            const int finished = u;
            call.pop_back();
            if (!call.empty()) {
                const auto parent = static_cast<std::size_t>(call.back().first);
                low[parent] = std::min(low[parent], low[static_cast<std::size_t>(finished)]);
            }
        }
    }
    for (auto& c : component) c = found - 1 - c;
    return build_condensation(graph, std::move(component), found);
}

inline Condensation kosaraju_scc(const Graph& graph) {
    const std::size_t n = graph.size();
    Graph reverse(n);
    for (std::size_t u = 0; u < n; ++u)
        for (int v : graph[u]) reverse[static_cast<std::size_t>(v)].push_back(static_cast<int>(u));
    std::vector<bool> seen(n, false);
    std::vector<int> finish;
    std::vector<std::pair<int, std::size_t>> path;
    for (std::size_t root = 0; root < n; ++root) {
        if (seen[root]) continue;
        seen[root] = true;
        path.push_back({static_cast<int>(root), 0});
        while (!path.empty()) {
            auto& [u, next] = path.back();
            const auto su = static_cast<std::size_t>(u);
            if (next < graph[su].size()) {
                const int v = graph[su][next++];
                if (!seen[static_cast<std::size_t>(v)]) {
                    seen[static_cast<std::size_t>(v)] = true;
                    path.push_back({v, 0});
                }
            } else {
                finish.push_back(u);
                path.pop_back();
            }
        }
    }
    std::vector<int> component(n, -1);
    int count = 0;
    std::vector<int> stack;
    for (auto it = finish.rbegin(); it != finish.rend(); ++it) {
        if (component[static_cast<std::size_t>(*it)] != -1) continue;
        component[static_cast<std::size_t>(*it)] = count;
        stack.push_back(*it);
        while (!stack.empty()) {
            const int u = stack.back();
            stack.pop_back();
            for (int v : reverse[static_cast<std::size_t>(u)]) {
                if (component[static_cast<std::size_t>(v)] != -1) continue;
                component[static_cast<std::size_t>(v)] = count;
                stack.push_back(v);
            }
        }
        ++count;
    }
    return build_condensation(graph, std::move(component), count);
}

}
