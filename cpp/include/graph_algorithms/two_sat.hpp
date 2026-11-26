#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

#include "graph_algorithms/strongly_connected_components.hpp"

namespace ps::graph_algorithms {

class TwoSat {
public:
    explicit TwoSat(int variables) : n_(variables), implications_(static_cast<std::size_t>(2 * variables)) {}

    void add_clause(int a, bool a_value, int b, bool b_value) {
        check(a);
        check(b);
        implications_[static_cast<std::size_t>(literal(a, !a_value))].push_back(literal(b, b_value));
        implications_[static_cast<std::size_t>(literal(b, !b_value))].push_back(literal(a, a_value));
    }

    void force(int a, bool value) { add_clause(a, value, a, value); }

    void add_implication(int a, bool a_value, int b, bool b_value) { add_clause(a, !a_value, b, b_value); }

    void add_equal(int a, int b) {
        add_implication(a, true, b, true);
        add_implication(b, true, a, true);
    }

    void add_different(int a, int b) {
        add_clause(a, true, b, true);
        add_clause(a, false, b, false);
    }

    std::optional<std::vector<bool>> solve() const {
        const auto scc = tarjan_scc(implications_);
        std::vector<bool> value(static_cast<std::size_t>(n_));
        for (int a = 0; a < n_; ++a) {
            const int t = scc.component[static_cast<std::size_t>(literal(a, true))];
            const int f = scc.component[static_cast<std::size_t>(literal(a, false))];
            if (t == f) return std::nullopt;
            value[static_cast<std::size_t>(a)] = t > f;
        }
        return value;
    }

private:
    static int literal(int a, bool value) { return 2 * a + (value ? 0 : 1); }

    void check(int a) const {
        if (a < 0 || a >= n_) throw std::out_of_range("variable out of range");
    }

    int n_;
    Graph implications_;
};

}
