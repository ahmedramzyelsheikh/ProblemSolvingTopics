#pragma once

#include <algorithm>
#include <climits>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace ps::flows {

// Minimum-cost flow by successive shortest paths. Bellman–Ford sets the first potentials (negative edge costs are
// allowed, negative cycles are not); every later shortest path uses Dijkstra on reduced costs.
class MinCostFlow {
public:
    explicit MinCostFlow(int n) : adjacency_(static_cast<std::size_t>(n)) {}

    int size() const { return static_cast<int>(adjacency_.size()); }

    int add_edge(int from, int to, long long capacity, long long cost) {
        const int id = static_cast<int>(edges_.size());
        adjacency_[from].push_back(id);
        edges_.push_back({to, capacity, 0, cost});
        adjacency_[to].push_back(id + 1);
        edges_.push_back({from, 0, 0, -cost});
        return id;
    }

    long long flow(int id) const { return edges_[id].flow; }

    // Sends up to limit units from source to sink at minimum cost; returns {flow, cost}.
    std::pair<long long, long long> solve(int source, int sink, long long limit = LLONG_MAX) {
        const int n = size();
        constexpr long long kInfinity = LLONG_MAX / 4;
        std::vector<long long> potential(static_cast<std::size_t>(n), 0);
        {
            std::vector<long long> distance(static_cast<std::size_t>(n), kInfinity);
            distance[source] = 0;
            for (int round = 0; round < n; ++round) {
                bool changed = false;
                for (int v = 0; v < n; ++v) {
                    if (distance[v] == kInfinity) continue;
                    for (int id : adjacency_[v]) {
                        const Edge& e = edges_[id];
                        if (e.capacity - e.flow > 0 && distance[v] + e.cost < distance[e.to]) {
                            distance[e.to] = distance[v] + e.cost;
                            changed = true;
                        }
                    }
                }
                if (!changed) break;
            }
            for (int v = 0; v < n; ++v) potential[v] = distance[v] == kInfinity ? 0 : distance[v];
        }
        long long total_flow = 0;
        long long total_cost = 0;
        std::vector<long long> distance(static_cast<std::size_t>(n));
        std::vector<int> parent_edge(static_cast<std::size_t>(n));
        while (total_flow < limit) {
            std::fill(distance.begin(), distance.end(), kInfinity);
            std::fill(parent_edge.begin(), parent_edge.end(), -1);
            distance[source] = 0;
            std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<>> queue;
            queue.emplace(0, source);
            while (!queue.empty()) {
                const auto [d, v] = queue.top();
                queue.pop();
                if (d != distance[v]) continue;
                for (int id : adjacency_[v]) {
                    const Edge& e = edges_[id];
                    if (e.capacity - e.flow <= 0) continue;
                    const long long candidate = d + e.cost + potential[v] - potential[e.to];
                    if (candidate < distance[e.to]) {
                        distance[e.to] = candidate;
                        parent_edge[e.to] = id;
                        queue.emplace(candidate, e.to);
                    }
                }
            }
            if (distance[sink] == kInfinity) break;
            for (int v = 0; v < n; ++v) {
                if (distance[v] != kInfinity) potential[v] += distance[v];
            }
            long long push = limit - total_flow;
            for (int v = sink; v != source; v = edges_[parent_edge[v] ^ 1].to) {
                push = std::min(push, edges_[parent_edge[v]].capacity - edges_[parent_edge[v]].flow);
            }
            for (int v = sink; v != source; v = edges_[parent_edge[v] ^ 1].to) {
                edges_[parent_edge[v]].flow += push;
                edges_[parent_edge[v] ^ 1].flow -= push;
            }
            total_flow += push;
            total_cost += push * (potential[sink] - potential[source]);
        }
        return {total_flow, total_cost};
    }

private:
    struct Edge {
        int to;
        long long capacity;
        long long flow;
        long long cost;
    };

    std::vector<std::vector<int>> adjacency_;
    std::vector<Edge> edges_;
};

// Minimum-cost perfect assignment of n workers to n jobs via min-cost flow (cost[i][j] = worker i on job j).
inline long long assignment_by_flow(const std::vector<std::vector<long long>>& cost) {
    const int n = static_cast<int>(cost.size());
    MinCostFlow f(2 * n + 2);
    const int source = 2 * n;
    const int sink = 2 * n + 1;
    for (int i = 0; i < n; ++i) {
        f.add_edge(source, i, 1, 0);
        f.add_edge(n + i, sink, 1, 0);
        for (int j = 0; j < n; ++j) f.add_edge(i, n + j, 1, cost[i][j]);
    }
    return f.solve(source, sink).second;
}

}
