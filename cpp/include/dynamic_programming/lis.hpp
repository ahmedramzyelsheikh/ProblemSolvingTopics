#pragma once

#include <algorithm>
#include <utility>
#include <vector>

namespace ps::dp {

inline int lis_length(const std::vector<long long>& a, bool strict = true) {
    std::vector<long long> tails;
    for (long long x : a) {
        const auto it = strict ? std::lower_bound(tails.begin(), tails.end(), x) : std::upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return static_cast<int>(tails.size());
}

inline std::vector<int> lis_indices(const std::vector<long long>& a) {
    std::vector<int> tail_index;
    std::vector<int> previous(a.size(), -1);
    for (std::size_t i = 0; i < a.size(); ++i) {
        int lo = 0;
        int hi = static_cast<int>(tail_index.size());
        while (lo < hi) {
            const int mid = (lo + hi) / 2;
            if (a[tail_index[mid]] < a[i]) lo = mid + 1;
            else hi = mid;
        }
        if (lo > 0) previous[i] = tail_index[lo - 1];
        if (lo == static_cast<int>(tail_index.size())) tail_index.push_back(static_cast<int>(i));
        else tail_index[lo] = static_cast<int>(i);
    }
    std::vector<int> result;
    for (int i = tail_index.empty() ? -1 : tail_index.back(); i >= 0; i = previous[i]) result.push_back(i);
    std::reverse(result.begin(), result.end());
    return result;
}

inline std::pair<int, long long> count_lis(const std::vector<long long>& a, long long mod) {
    std::vector<long long> sorted = a;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    const std::size_t m = sorted.size();
    std::vector<std::pair<int, long long>> tree(m + 1, {0, 0});
    const auto combine = [mod](std::pair<int, long long>& into, const std::pair<int, long long>& from) {
        if (from.first > into.first) into = from;
        else if (from.first == into.first) into.second = (into.second + from.second) % mod;
    };
    for (long long x : a) {
        const std::size_t id = static_cast<std::size_t>(std::lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin());
        std::pair<int, long long> best{0, 0};
        for (std::size_t i = id; i > 0; i -= i & (~i + 1)) combine(best, tree[i]);
        const std::pair<int, long long> here = best.first == 0 ? std::pair<int, long long>{1, 1 % mod} : std::pair<int, long long>{best.first + 1, best.second};
        for (std::size_t i = id + 1; i <= m; i += i & (~i + 1)) combine(tree[i], here);
    }
    std::pair<int, long long> total{0, 0};
    for (std::size_t i = m; i > 0; i -= i & (~i + 1)) combine(total, tree[i]);
    return total;
}

}
