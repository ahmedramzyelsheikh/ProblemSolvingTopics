#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <optional>
#include <random>
#include <vector>

#include "flows/flow_with_demands.hpp"

using namespace ps::flows;

namespace {

struct Bounded {
    int from;
    int to;
    long long low;
    long long high;
};

// Every assignment of flows within the bounds; feasible ones conserve flow everywhere except source and sink.
// Returns {feasible?, minimum value, maximum value} (value = net flow into the sink).
struct BruteResult {
    bool feasible = false;
    long long minimum = LLONG_MAX;
    long long maximum = LLONG_MIN;
};

BruteResult brute(int n, const std::vector<Bounded>& edges, int source, int sink) {
    BruteResult result;
    std::vector<long long> value(edges.size());
    const auto search = [&](auto&& self, std::size_t i) -> void {
        if (i == edges.size()) {
            std::vector<long long> balance(static_cast<std::size_t>(n), 0);
            for (std::size_t k = 0; k < edges.size(); ++k) {
                balance[edges[k].from] -= value[k];
                balance[edges[k].to] += value[k];
            }
            for (int v = 0; v < n; ++v) {
                if (v != source && v != sink && balance[v] != 0) return;
            }
            const long long flow = sink >= 0 ? balance[sink] : 0;
            if (source >= 0 && sink >= 0 && balance[source] != -flow) return;
            if (source >= 0 && flow < 0) return;
            result.feasible = true;
            result.minimum = std::min(result.minimum, flow);
            result.maximum = std::max(result.maximum, flow);
            return;
        }
        for (long long x = edges[i].low; x <= edges[i].high; ++x) {
            value[i] = x;
            self(self, i + 1);
        }
    };
    search(search, 0);
    return result;
}

void check_flows(FlowWithDemands& f, int n, const std::vector<Bounded>& edges, int source, int sink, long long value) {
    std::vector<long long> balance(static_cast<std::size_t>(n), 0);
    for (std::size_t k = 0; k < edges.size(); ++k) {
        const long long x = f.flow(static_cast<int>(k));
        REQUIRE(x >= edges[k].low);
        REQUIRE(x <= edges[k].high);
        balance[edges[k].from] -= x;
        balance[edges[k].to] += x;
    }
    for (int v = 0; v < n; ++v) {
        if (v == sink) REQUIRE(balance[v] == value);
        else if (v == source) REQUIRE(balance[v] == -value);
        else REQUIRE(balance[v] == 0);
    }
}

}

TEST_CASE("feasible circulations, maximum and minimum flows with lower bounds match brute force") {
    std::mt19937_64 rng(11601);
    int feasible_seen = 0;
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int n = 2 + static_cast<int>(rng() % 3);
        const int m = static_cast<int>(rng() % 6);
        std::vector<Bounded> edges;
        for (int i = 0; i < m; ++i) {
            const long long low = static_cast<long long>(rng() % 3);
            edges.push_back({static_cast<int>(rng() % static_cast<unsigned>(n)), static_cast<int>(rng() % static_cast<unsigned>(n)), low,
                             low + static_cast<long long>(rng() % 3)});
        }
        const auto make = [&] {
            FlowWithDemands f(n);
            for (const auto& e : edges) f.add_edge(e.from, e.to, e.low, e.high);
            return f;
        };

        FlowWithDemands circulation = make();
        const BruteResult c = brute(n, edges, -1, -1);
        REQUIRE(circulation.feasible_circulation() == c.feasible);
        if (c.feasible) check_flows(circulation, n, edges, -1, -1, 0);

        const BruteResult st = brute(n, edges, 0, n - 1);
        FlowWithDemands maximum = make();
        const std::optional<long long> best = maximum.max_flow(0, n - 1);
        REQUIRE(best.has_value() == st.feasible);
        FlowWithDemands minimum = make();
        const std::optional<long long> least = minimum.min_flow(0, n - 1);
        REQUIRE(least.has_value() == st.feasible);
        if (st.feasible) {
            ++feasible_seen;
            REQUIRE(*best == st.maximum);
            REQUIRE(*least == std::max(0LL, st.minimum));
            check_flows(maximum, n, edges, 0, n - 1, *best);
            check_flows(minimum, n, edges, 0, n - 1, *least);
        }
    }
    CHECK(feasible_seen > 50);
}
