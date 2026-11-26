#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace ps::graph_algorithms {

class FunctionalGraph {
public:
    explicit FunctionalGraph(std::vector<int> next) : next_(std::move(next)) {
        const std::size_t n = next_.size();
        for (int x : next_)
            if (x < 0 || static_cast<std::size_t>(x) >= n) throw std::out_of_range("successor out of range");
        cycle_.assign(n, -1);
        position_.assign(n, -1);
        distance_.assign(n, 0);
        entry_.assign(n, -1);
        std::vector<int> state(n, 0);
        for (std::size_t s = 0; s < n; ++s) {
            if (state[s] != 0) continue;
            std::vector<int> walk;
            int v = static_cast<int>(s);
            while (state[static_cast<std::size_t>(v)] == 0) {
                state[static_cast<std::size_t>(v)] = 1;
                walk.push_back(v);
                v = next_[static_cast<std::size_t>(v)];
            }
            if (state[static_cast<std::size_t>(v)] == 1) {
                const int id = static_cast<int>(lengths_.size());
                int length = 0;
                int x = v;
                do {
                    cycle_[static_cast<std::size_t>(x)] = id;
                    position_[static_cast<std::size_t>(x)] = length++;
                    entry_[static_cast<std::size_t>(x)] = x;
                    x = next_[static_cast<std::size_t>(x)];
                } while (x != v);
                lengths_.push_back(length);
            }
            for (int w : walk) state[static_cast<std::size_t>(w)] = 2;
        }
        std::vector<std::vector<int>> children(n);
        for (std::size_t v = 0; v < n; ++v)
            if (position_[v] == -1) children[static_cast<std::size_t>(next_[v])].push_back(static_cast<int>(v));
        tin_.assign(n, 0);
        tout_.assign(n, 0);
        int timer = 0;
        std::vector<std::pair<int, std::size_t>> stack;
        for (std::size_t root = 0; root < n; ++root) {
            if (position_[root] == -1) continue;
            stack.push_back({static_cast<int>(root), 0});
            tin_[root] = timer++;
            while (!stack.empty()) {
                auto& [u, index] = stack.back();
                const auto su = static_cast<std::size_t>(u);
                if (index < children[su].size()) {
                    const int c = children[su][index++];
                    const auto sc = static_cast<std::size_t>(c);
                    distance_[sc] = distance_[su] + 1;
                    entry_[sc] = entry_[su];
                    cycle_[sc] = cycle_[su];
                    tin_[sc] = timer++;
                    stack.push_back({c, 0});
                } else {
                    tout_[su] = timer++;
                    stack.pop_back();
                }
            }
        }
    }

    int successor(int v) const { return next_[static_cast<std::size_t>(v)]; }
    int cycle_count() const { return static_cast<int>(lengths_.size()); }
    int cycle_id(int v) const { return cycle_[static_cast<std::size_t>(v)]; }
    int cycle_length(int v) const { return lengths_[static_cast<std::size_t>(cycle_id(v))]; }
    bool on_cycle(int v) const { return position_[static_cast<std::size_t>(v)] != -1; }
    int distance_to_cycle(int v) const { return distance_[static_cast<std::size_t>(v)]; }
    int cycle_entry(int v) const { return entry_[static_cast<std::size_t>(v)]; }

    std::optional<long long> steps(int from, int to) const {
        const auto f = static_cast<std::size_t>(from);
        const auto t = static_cast<std::size_t>(to);
        if (cycle_[f] != cycle_[t]) return std::nullopt;
        if (on_cycle(to)) {
            const int length = cycle_length(to);
            const int entry_position = position_[static_cast<std::size_t>(entry_[f])];
            return distance_[f] + ((position_[t] - entry_position) % length + length) % length;
        }
        if (tin_[t] <= tin_[f] && tout_[f] <= tout_[t]) return distance_[f] - distance_[t];
        return std::nullopt;
    }

private:
    std::vector<int> next_;
    std::vector<int> cycle_;
    std::vector<int> position_;
    std::vector<int> distance_;
    std::vector<int> entry_;
    std::vector<int> lengths_;
    std::vector<int> tin_;
    std::vector<int> tout_;
};

}
