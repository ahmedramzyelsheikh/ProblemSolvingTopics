#pragma once

#include <cstddef>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace ps::trees {

class RollbackDsu {
public:
    explicit RollbackDsu(int n) : parent_(static_cast<std::size_t>(n)), size_(static_cast<std::size_t>(n), 1), components_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) const {
        while (parent_[static_cast<std::size_t>(x)] != x) x = parent_[static_cast<std::size_t>(x)];
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            history_.push_back(-1);
            return false;
        }
        if (size_[static_cast<std::size_t>(a)] < size_[static_cast<std::size_t>(b)]) std::swap(a, b);
        parent_[static_cast<std::size_t>(b)] = a;
        size_[static_cast<std::size_t>(a)] += size_[static_cast<std::size_t>(b)];
        --components_;
        history_.push_back(b);
        return true;
    }

    std::size_t snapshot() const { return history_.size(); }

    void rollback(std::size_t snapshot) {
        while (history_.size() > snapshot) {
            const int b = history_.back();
            history_.pop_back();
            if (b < 0) continue;
            const int a = parent_[static_cast<std::size_t>(b)];
            size_[static_cast<std::size_t>(a)] -= size_[static_cast<std::size_t>(b)];
            parent_[static_cast<std::size_t>(b)] = b;
            ++components_;
        }
    }

    bool same(int a, int b) const { return find(a) == find(b); }
    int size(int x) const { return size_[static_cast<std::size_t>(find(x))]; }
    int components() const { return components_; }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    std::vector<int> history_;
    int components_;
};

class WeightedDsu {
public:
    explicit WeightedDsu(int n) : parent_(static_cast<std::size_t>(n)), size_(static_cast<std::size_t>(n), 1), offset_(static_cast<std::size_t>(n), 0) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        std::vector<int> path;
        while (parent_[static_cast<std::size_t>(x)] != x) {
            path.push_back(x);
            x = parent_[static_cast<std::size_t>(x)];
        }
        for (auto it = path.rbegin(); it != path.rend(); ++it) {
            const int v = *it;
            const int p = parent_[static_cast<std::size_t>(v)];
            if (p != x) offset_[static_cast<std::size_t>(v)] += offset_[static_cast<std::size_t>(p)];
            parent_[static_cast<std::size_t>(v)] = x;
        }
        return x;
    }

    long long potential(int x) {
        find(x);
        return offset_[static_cast<std::size_t>(x)];
    }

    bool unite(int a, int b, long long difference) {
        const int ra = find(a);
        const int rb = find(b);
        const long long pa = offset_[static_cast<std::size_t>(a)];
        const long long pb = offset_[static_cast<std::size_t>(b)];
        if (ra == rb) return pb - pa == difference;
        const long long root_difference = difference + pa - pb;
        if (size_[static_cast<std::size_t>(ra)] >= size_[static_cast<std::size_t>(rb)]) {
            parent_[static_cast<std::size_t>(rb)] = ra;
            offset_[static_cast<std::size_t>(rb)] = root_difference;
            size_[static_cast<std::size_t>(ra)] += size_[static_cast<std::size_t>(rb)];
        } else {
            parent_[static_cast<std::size_t>(ra)] = rb;
            offset_[static_cast<std::size_t>(ra)] = -root_difference;
            size_[static_cast<std::size_t>(rb)] += size_[static_cast<std::size_t>(ra)];
        }
        return true;
    }

    std::optional<long long> difference(int a, int b) {
        if (find(a) != find(b)) return std::nullopt;
        return offset_[static_cast<std::size_t>(b)] - offset_[static_cast<std::size_t>(a)];
    }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    std::vector<long long> offset_;
};

class ParityDsu {
public:
    explicit ParityDsu(int n) : parent_(static_cast<std::size_t>(n)), size_(static_cast<std::size_t>(n), 1), parity_(static_cast<std::size_t>(n), 0) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        std::vector<int> path;
        while (parent_[static_cast<std::size_t>(x)] != x) {
            path.push_back(x);
            x = parent_[static_cast<std::size_t>(x)];
        }
        for (auto it = path.rbegin(); it != path.rend(); ++it) {
            const int v = *it;
            const int p = parent_[static_cast<std::size_t>(v)];
            if (p != x) parity_[static_cast<std::size_t>(v)] ^= parity_[static_cast<std::size_t>(p)];
            parent_[static_cast<std::size_t>(v)] = x;
        }
        return x;
    }

    bool unite(int a, int b, bool different) {
        const int ra = find(a);
        const int rb = find(b);
        const int relation = parity_[static_cast<std::size_t>(a)] ^ parity_[static_cast<std::size_t>(b)] ^ (different ? 1 : 0);
        if (ra == rb) return relation == 0;
        const int keep = size_[static_cast<std::size_t>(ra)] >= size_[static_cast<std::size_t>(rb)] ? ra : rb;
        const int attach = keep == ra ? rb : ra;
        parent_[static_cast<std::size_t>(attach)] = keep;
        parity_[static_cast<std::size_t>(attach)] = relation;
        size_[static_cast<std::size_t>(keep)] += size_[static_cast<std::size_t>(attach)];
        return true;
    }

    std::optional<bool> different(int a, int b) {
        if (find(a) != find(b)) return std::nullopt;
        return parity_[static_cast<std::size_t>(a)] != parity_[static_cast<std::size_t>(b)];
    }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    std::vector<int> parity_;
};

}
