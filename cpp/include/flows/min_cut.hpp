#pragma once

#include <utility>
#include <vector>

#include "flows/dinic.hpp"
#include "flows/flow_network.hpp"

namespace ps::flows {

struct MinCut {
    long long value = 0;
    std::vector<char> source_side;  // vertices reachable from the source in the final residual network
    std::vector<int> edges;         // ids of the forward edges that cross from the source side to the sink side
};

// Minimum s–t cut: max flow, then the residual reachable set S; the cut is every edge S → V \ S.
inline MinCut min_cut(FlowNetwork& g, int source, int sink) {
    MinCut cut;
    Dinic solver(g);
    cut.value = solver.max_flow(source, sink);
    cut.source_side.assign(static_cast<std::size_t>(g.size()), 0);
    for (int v = 0; v < g.size(); ++v) cut.source_side[v] = solver.levels()[v] >= 0;
    for (int id = 0; id < g.edge_count(); id += 2) {
        if (cut.source_side[g.from(id)] && !cut.source_side[g.to(id)]) cut.edges.push_back(id);
    }
    return cut;
}

// Maximum-weight closure (project selection): choose a set of items with the largest total weight such that for
// every pair (a, b) in dependencies, choosing a forces choosing b. Returns the best total and the chosen set.
inline std::pair<long long, std::vector<char>> max_weight_closure(const std::vector<long long>& weight,
                                                                  const std::vector<std::pair<int, int>>& dependencies) {
    const int n = static_cast<int>(weight.size());
    const int source = n;
    const int sink = n + 1;
    FlowNetwork g(n + 2);
    long long positive = 0;
    long long infinity = 1;
    for (long long w : weight) infinity += w > 0 ? w : -w;
    for (int v = 0; v < n; ++v) {
        if (weight[v] > 0) {
            g.add_edge(source, v, weight[v]);
            positive += weight[v];
        } else if (weight[v] < 0) {
            g.add_edge(v, sink, -weight[v]);
        }
    }
    for (const auto& [a, b] : dependencies) g.add_edge(a, b, infinity);
    const MinCut cut = min_cut(g, source, sink);
    std::vector<char> chosen(cut.source_side.begin(), cut.source_side.begin() + n);
    return {positive - cut.value, chosen};
}

}
