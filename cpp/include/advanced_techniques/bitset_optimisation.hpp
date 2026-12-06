#pragma once

#include <bit>
#include <cstdint>
#include <queue>
#include <utility>
#include <vector>

namespace ps::advanced_techniques {

// A fixed-size bitset whose size is chosen at run time: 64 booleans per machine word.
class DynamicBitset {
public:
    explicit DynamicBitset(int bits = 0) : bits_(bits), words_(static_cast<std::size_t>((bits + 63) / 64), 0) {}

    int size() const { return bits_; }
    bool test(int i) const { return (words_[static_cast<std::size_t>(i) >> 6] >> (i & 63)) & 1ULL; }
    void set(int i) { words_[static_cast<std::size_t>(i) >> 6] |= 1ULL << (i & 63); }

    int count() const {
        int total = 0;
        for (std::uint64_t w : words_) total += std::popcount(w);
        return total;
    }

    DynamicBitset& operator|=(const DynamicBitset& other) {
        for (std::size_t i = 0; i < words_.size(); ++i) words_[i] |= other.words_[i];
        return *this;
    }

    // Number of positions set in both: popcount(this & other) without building the AND.
    int and_count(const DynamicBitset& other) const {
        int total = 0;
        for (std::size_t i = 0; i < words_.size(); ++i) total += std::popcount(words_[i] & other.words_[i]);
        return total;
    }

    // this |= (this << shift), bits beyond size() are dropped — the subset-sum step.
    void or_shift_left(int shift) {
        if (shift <= 0) return;
        const int word_shift = shift >> 6;
        const int bit_shift = shift & 63;
        const int n = static_cast<int>(words_.size());
        for (int i = n - 1; i >= word_shift; --i) {
            std::uint64_t moved = words_[static_cast<std::size_t>(i - word_shift)] << bit_shift;
            if (bit_shift != 0 && i - word_shift - 1 >= 0) moved |= words_[static_cast<std::size_t>(i - word_shift - 1)] >> (64 - bit_shift);
            words_[static_cast<std::size_t>(i)] |= moved;
        }
        trim();
    }

private:
    void trim() {
        if (bits_ % 64 != 0 && !words_.empty()) words_.back() &= (1ULL << (bits_ % 64)) - 1;
    }

    int bits_;
    std::vector<std::uint64_t> words_;
};

// Which sums 0 .. limit can be formed from a subset of the weights? O(n · limit / 64).
inline DynamicBitset subset_sums(const std::vector<int>& weights, int limit) {
    DynamicBitset reachable(limit + 1);
    reachable.set(0);
    for (int w : weights) reachable.or_shift_left(w);
    return reachable;
}

// For every vertex of a DAG, the number of vertices reachable from it (itself included): OR the children's bitsets in
// reverse topological order, O(n · m / 64).
inline std::vector<int> reachable_counts(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<std::vector<int>> out(static_cast<std::size_t>(n));
    std::vector<int> indegree(static_cast<std::size_t>(n), 0);
    for (const auto& [u, v] : edges) {
        out[u].push_back(v);
        ++indegree[v];
    }
    std::vector<int> order;
    std::queue<int> queue;
    for (int v = 0; v < n; ++v) {
        if (indegree[v] == 0) queue.push(v);
    }
    while (!queue.empty()) {
        const int v = queue.front();
        queue.pop();
        order.push_back(v);
        for (int u : out[v]) {
            if (--indegree[u] == 0) queue.push(u);
        }
    }
    std::vector<DynamicBitset> reach(static_cast<std::size_t>(n), DynamicBitset(n));
    std::vector<int> counts(static_cast<std::size_t>(n));
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        const int v = *it;
        reach[v].set(v);
        for (int u : out[v]) reach[v] |= reach[u];
        counts[v] = reach[v].count();
    }
    return counts;
}

// Number of triangles in a simple undirected graph: Σ over edges (u, v) of |N(u) ∩ N(v)|, divided by 3.
inline long long count_triangles(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<DynamicBitset> adjacent(static_cast<std::size_t>(n), DynamicBitset(n));
    for (const auto& [u, v] : edges) {
        adjacent[u].set(v);
        adjacent[v].set(u);
    }
    long long total = 0;
    for (const auto& [u, v] : edges) total += adjacent[u].and_count(adjacent[v]);
    return total / 3;
}

}
