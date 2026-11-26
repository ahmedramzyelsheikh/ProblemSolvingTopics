#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class LazySegmentTree {
public:
    struct Summary {
        long long sum;
        long long min;
        long long max;
    };

    explicit LazySegmentTree(const std::vector<long long>& values) : n_(static_cast<int>(values.size())) {
        const std::size_t nodes = 4 * std::max<std::size_t>(values.size(), 1);
        node_.assign(nodes, {0, 0, 0});
        length_.assign(nodes, 0);
        add_.assign(nodes, 0);
        assign_.assign(nodes, std::nullopt);
        if (n_ > 0) build(1, 0, n_, values);
    }

    void range_add(int left, int right, long long delta) {
        check(left, right);
        if (left < right) update(1, 0, n_, left, right, std::nullopt, delta);
    }

    void range_assign(int left, int right, long long value) {
        check(left, right);
        if (left < right) update(1, 0, n_, left, right, value, 0);
    }

    Summary query(int left, int right) {
        check(left, right);
        if (left == right) throw std::out_of_range("empty range");
        return query(1, 0, n_, left, right);
    }

    long long sum(int left, int right) { return query(left, right).sum; }
    long long min(int left, int right) { return query(left, right).min; }
    long long max(int left, int right) { return query(left, right).max; }

private:
    static Summary combine(const Summary& a, const Summary& b) { return {a.sum + b.sum, std::min(a.min, b.min), std::max(a.max, b.max)}; }

    void check(int left, int right) const {
        if (left < 0 || right > n_ || left > right) throw std::out_of_range("invalid range");
    }

    void build(std::size_t v, int lo, int hi, const std::vector<long long>& values) {
        length_[v] = hi - lo;
        if (hi - lo == 1) {
            const long long x = values[static_cast<std::size_t>(lo)];
            node_[v] = {x, x, x};
            return;
        }
        const int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, values);
        build(2 * v + 1, mid, hi, values);
        node_[v] = combine(node_[2 * v], node_[2 * v + 1]);
    }

    void apply(std::size_t v, std::optional<long long> assign, long long add) {
        if (assign) {
            node_[v] = {*assign * length_[v], *assign, *assign};
            assign_[v] = assign;
            add_[v] = 0;
        }
        if (add != 0) {
            node_[v].sum += add * length_[v];
            node_[v].min += add;
            node_[v].max += add;
            add_[v] += add;
        }
    }

    void push(std::size_t v) {
        if (!assign_[v] && add_[v] == 0) return;
        apply(2 * v, assign_[v], add_[v]);
        apply(2 * v + 1, assign_[v], add_[v]);
        assign_[v] = std::nullopt;
        add_[v] = 0;
    }

    void update(std::size_t v, int lo, int hi, int left, int right, std::optional<long long> assign, long long add) {
        if (right <= lo || hi <= left) return;
        if (left <= lo && hi <= right) {
            apply(v, assign, add);
            return;
        }
        push(v);
        const int mid = (lo + hi) / 2;
        update(2 * v, lo, mid, left, right, assign, add);
        update(2 * v + 1, mid, hi, left, right, assign, add);
        node_[v] = combine(node_[2 * v], node_[2 * v + 1]);
    }

    Summary query(std::size_t v, int lo, int hi, int left, int right) {
        if (left <= lo && hi <= right) return node_[v];
        push(v);
        const int mid = (lo + hi) / 2;
        if (right <= mid) return query(2 * v, lo, mid, left, right);
        if (left >= mid) return query(2 * v + 1, mid, hi, left, right);
        return combine(query(2 * v, lo, mid, left, right), query(2 * v + 1, mid, hi, left, right));
    }

    int n_;
    std::vector<Summary> node_;
    std::vector<long long> length_;
    std::vector<long long> add_;
    std::vector<std::optional<long long>> assign_;
};

}
