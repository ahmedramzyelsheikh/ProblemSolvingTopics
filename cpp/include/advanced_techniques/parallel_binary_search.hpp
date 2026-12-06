#pragma once

#include <algorithm>
#include <tuple>
#include <vector>

namespace ps::advanced_techniques {

// Parallel binary search on a "meteors" problem:
// positions 0 .. m − 1, owner[p] = the member owning position p; updates[t] = (l, r, x) adds x to every position in
// [l, r]; need[i] = the total member i must collect. Returns, for each member, the smallest number of updates after which
// its total reaches need[i], or −1 if it never does.
// Every member's binary search runs in lock-step: one sweep over the updates per round answers all midpoints,
// O((m + k + q) log k log m) instead of O(q · k · m).
inline std::vector<int> earliest_completion(int m, const std::vector<int>& owner, const std::vector<std::tuple<int, int, long long>>& updates,
                                            const std::vector<long long>& need) {
    const int q = static_cast<int>(need.size());
    const int k = static_cast<int>(updates.size());
    std::vector<std::vector<int>> positions(need.size());
    for (int p = 0; p < m; ++p) positions[owner[p]].push_back(p);
    std::vector<int> low(need.size(), 1);
    std::vector<int> high(need.size(), k + 1);  // answer in [low, high]; k + 1 means "never"
    std::vector<long long> tree(static_cast<std::size_t>(m + 1));
    const auto range_add = [&](int l, int r, long long x) {  // Fenwick over differences: point value = prefix sum
        for (int i = l + 1; i <= m; i += i & -i) tree[i] += x;
        for (int i = r + 2; i <= m; i += i & -i) tree[i] -= x;
    };
    const auto point = [&](int p) {
        long long s = 0;
        for (int i = p + 1; i > 0; i -= i & -i) s += tree[i];
        return s;
    };
    while (true) {
        std::vector<std::vector<int>> at(static_cast<std::size_t>(k + 2));
        bool active = false;
        for (int i = 0; i < q; ++i) {
            if (low[i] < high[i]) {
                at[(low[i] + high[i]) / 2].push_back(i);
                active = true;
            }
        }
        if (!active) break;
        std::fill(tree.begin(), tree.end(), 0);
        for (int t = 1; t <= k; ++t) {
            const auto& [l, r, x] = updates[t - 1];
            range_add(l, r, x);
            for (int i : at[t]) {
                long long total = 0;
                for (int p : positions[i]) {
                    total += point(p);
                    if (total >= need[i]) break;  // avoid overflow on huge sums
                }
                if (total >= need[i]) high[i] = t;
                else low[i] = t + 1;
            }
        }
    }
    std::vector<int> answer(need.size());
    for (int i = 0; i < q; ++i) answer[i] = low[i] == k + 1 ? -1 : low[i];
    return answer;
}

}
