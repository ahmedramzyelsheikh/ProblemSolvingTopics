#pragma once

#include <climits>
#include <optional>
#include <vector>

#include "flows/dinic.hpp"
#include "flows/flow_network.hpp"

namespace ps::flows {

// Flows where every edge must carry between low and high units.
// Reduction: send low units on every edge for free, record the imbalance at each vertex, and ask a plain max flow
// from a new source S' to a new sink T' to repair it. The bounds are satisfiable exactly when that flow saturates S'.
class FlowWithDemands {
public:
    explicit FlowWithDemands(int n) : n_(n) {}

    int add_edge(int from, int to, long long low, long long high) {
        edges_.push_back({from, to, low, high});
        flow_.push_back(0);
        return static_cast<int>(edges_.size()) - 1;
    }

    // Flow on edge i (including its lower bound) after the last successful call.
    long long flow(int i) const { return flow_[i]; }

    // A circulation (conservation at every vertex) within the bounds, if one exists.
    bool feasible_circulation() { return solve(-1, -1, Goal::kFeasible).has_value(); }

    // The largest s → t flow within the bounds, or nullopt if no feasible flow (of value ≥ 0) exists.
    std::optional<long long> max_flow(int source, int sink) { return solve(source, sink, Goal::kMaximum); }

    // The smallest non-negative s → t flow within the bounds, or nullopt if no feasible flow exists.
    std::optional<long long> min_flow(int source, int sink) { return solve(source, sink, Goal::kMinimum); }

private:
    enum class Goal { kFeasible, kMaximum, kMinimum };

    struct Edge {
        int from;
        int to;
        long long low;
        long long high;
    };

    std::optional<long long> solve(int source, int sink, Goal goal) {
        const int super_source = n_;
        const int super_sink = n_ + 1;
        FlowNetwork g(n_ + 2);
        std::vector<long long> excess(static_cast<std::size_t>(n_), 0);
        std::vector<int> ids;
        long long infinity = 1;
        for (const Edge& e : edges_) {
            if (e.low > e.high) return std::nullopt;
            ids.push_back(g.add_edge(e.from, e.to, e.high - e.low));
            excess[e.to] += e.low;
            excess[e.from] -= e.low;
            infinity += e.high;
        }
        long long required = 0;
        for (int v = 0; v < n_; ++v) {
            if (excess[v] > 0) {
                g.add_edge(super_source, v, excess[v]);
                required += excess[v];
            } else if (excess[v] < 0) {
                g.add_edge(v, super_sink, -excess[v]);
            }
        }
        const int back = goal == Goal::kFeasible ? -1 : g.add_edge(sink, source, infinity);
        if (dinic(g, super_source, super_sink) != required) return std::nullopt;
        long long value = 0;
        if (back >= 0) {
            value = g.flow(back);
            // Drop the t → s edge: the edges now carry an s → t flow of that value.
            g.push(back, -value);
            if (goal == Goal::kMaximum) {
                value += dinic(g, source, sink);
            } else {
                g.push(back, g.capacity(back));  // saturate it so a t → s search cannot use it
                value -= Dinic(g).max_flow(sink, source, value);  // never below zero
            }
        }
        for (std::size_t i = 0; i < edges_.size(); ++i) flow_[i] = edges_[i].low + g.flow(ids[i]);
        return value;
    }

    int n_;
    std::vector<Edge> edges_;
    std::vector<long long> flow_;
};

}
