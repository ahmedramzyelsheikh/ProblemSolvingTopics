#pragma once

#include <algorithm>
#include <array>
#include <vector>

namespace ps::advanced_techniques {

// 3D dominance counting with CDQ divide and conquer, O(n log² n):
// result[i] = number of j ≠ i with a_j ≤ a_i, b_j ≤ b_i and c_j ≤ c_i.
// Sort by a; in each split, the left half can only dominate the right half. Count those pairs with a merge by b and a
// Fenwick tree over c, then recurse — one dimension per technique (sort, merge, Fenwick).
inline std::vector<long long> count_dominated(const std::vector<std::array<long long, 3>>& points) {
    const int n = static_cast<int>(points.size());
    std::vector<long long> result(points.size(), 0);
    if (n == 0) return result;

    // Merge identical points: a group of size w dominates each of its own members w − 1 times.
    std::vector<int> order(points.size());
    for (int i = 0; i < n; ++i) order[i] = i;
    std::sort(order.begin(), order.end(), [&](int x, int y) { return points[x] < points[y]; });
    struct Group {
        long long a, b, c;
        long long weight;
        long long below;
    };
    std::vector<Group> groups;
    std::vector<int> group_of(points.size());
    for (int id : order) {
        const auto& p = points[id];
        if (groups.empty() || groups.back().a != p[0] || groups.back().b != p[1] || groups.back().c != p[2]) {
            groups.push_back({p[0], p[1], p[2], 0, 0});
        }
        ++groups.back().weight;
        group_of[id] = static_cast<int>(groups.size()) - 1;
    }

    std::vector<long long> cs;
    for (const Group& g : groups) cs.push_back(g.c);
    std::sort(cs.begin(), cs.end());
    cs.erase(std::unique(cs.begin(), cs.end()), cs.end());
    std::vector<long long> tree(cs.size() + 1, 0);
    const auto rank = [&](long long c) { return static_cast<int>(std::lower_bound(cs.begin(), cs.end(), c) - cs.begin()) + 1; };
    const auto add = [&](int i, long long delta) {
        for (; i < static_cast<int>(tree.size()); i += i & -i) tree[i] += delta;
    };
    const auto prefix = [&](int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    };

    std::vector<int> index(groups.size());
    for (std::size_t i = 0; i < groups.size(); ++i) index[i] = static_cast<int>(i);
    std::vector<int> buffer(groups.size());
    const auto cdq = [&](auto&& self, int low, int high) -> void {
        if (high - low <= 1) return;
        const int mid = (low + high) / 2;
        self(self, low, mid);
        self(self, mid, high);
        // Both halves are now sorted by b. Sweep the right half by b, adding left points with b ≤ current b.
        int left = low;
        for (int right = mid; right < high; ++right) {
            Group& g = groups[index[right]];
            while (left < mid && groups[index[left]].b <= g.b) {
                add(rank(groups[index[left]].c), groups[index[left]].weight);
                ++left;
            }
            g.below += prefix(rank(g.c));
        }
        for (int i = low; i < left; ++i) add(rank(groups[index[i]].c), -groups[index[i]].weight);
        std::merge(index.begin() + low, index.begin() + mid, index.begin() + mid, index.begin() + high, buffer.begin(),
                   [&](int x, int y) { return groups[x].b < groups[y].b; });
        std::copy(buffer.begin(), buffer.begin() + (high - low), index.begin() + low);
    };
    cdq(cdq, 0, static_cast<int>(groups.size()));

    for (int i = 0; i < n; ++i) {
        const Group& g = groups[group_of[i]];
        result[i] = g.below + g.weight - 1;
    }
    return result;
}

}
