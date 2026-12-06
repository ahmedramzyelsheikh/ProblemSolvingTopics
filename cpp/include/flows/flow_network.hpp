#pragma once

#include <vector>

namespace ps::flows {

// A directed network stored as paired residual edges: edge id and id ^ 1 are each other's reverse.
// Forward edges have even ids and are returned by add_edge.
class FlowNetwork {
public:
    struct Edge {
        int to;
        long long capacity;
        long long flow;
    };

    explicit FlowNetwork(int n) : adjacency_(static_cast<std::size_t>(n)) {}

    int size() const { return static_cast<int>(adjacency_.size()); }
    int edge_count() const { return static_cast<int>(edges_.size()); }

    int add_edge(int from, int to, long long capacity) {
        const int id = static_cast<int>(edges_.size());
        adjacency_[from].push_back(id);
        edges_.push_back({to, capacity, 0});
        adjacency_[to].push_back(id + 1);
        edges_.push_back({from, 0, 0});
        return id;
    }

    const std::vector<int>& out(int v) const { return adjacency_[v]; }
    const Edge& edge(int id) const { return edges_[id]; }
    int from(int id) const { return edges_[id ^ 1].to; }
    int to(int id) const { return edges_[id].to; }
    long long flow(int id) const { return edges_[id].flow; }
    long long capacity(int id) const { return edges_[id].capacity; }
    long long residual(int id) const { return edges_[id].capacity - edges_[id].flow; }

    void push(int id, long long amount) {
        edges_[id].flow += amount;
        edges_[id ^ 1].flow -= amount;
    }

    void reset_flow() {
        for (auto& e : edges_) e.flow = 0;
    }

private:
    std::vector<std::vector<int>> adjacency_;
    std::vector<Edge> edges_;
};

}
