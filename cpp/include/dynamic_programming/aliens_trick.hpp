#pragma once

#include <cstdlib>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::dp {

struct PenalisedResult {
    long long value;
    int count;
};

inline PenalisedResult best_subarrays_with_penalty(const std::vector<long long>& a, long long penalty) {
    PenalisedResult outside{0, 0};
    PenalisedResult inside{0, 0};
    bool has_inside = false;
    const auto better = [](const PenalisedResult& x, const PenalisedResult& y) {
        return x.value > y.value || (x.value == y.value && x.count < y.count);
    };
    for (long long x : a) {
        PenalisedResult extend{inside.value + x, inside.count};
        PenalisedResult start{outside.value + x - penalty, outside.count + 1};
        PenalisedResult next_inside = start;
        if (has_inside && better(extend, start)) next_inside = extend;
        PenalisedResult next_outside = outside;
        if (has_inside && better(inside, outside)) next_outside = inside;
        inside = next_inside;
        outside = next_outside;
        has_inside = true;
    }
    return has_inside && better(inside, outside) ? inside : outside;
}

inline long long max_sum_at_most_k_subarrays(const std::vector<long long>& a, int k) {
    if (k < 0) throw std::invalid_argument("negative k");
    if (k == 0 || a.empty()) return 0;
    const auto free_best = best_subarrays_with_penalty(a, 0);
    if (free_best.count <= k) return free_best.value;
    long long total = 0;
    for (long long x : a) total += std::llabs(x);
    long long lo = 0;
    long long hi = total + 1;
    while (lo < hi) {
        const long long mid = lo + (hi - lo) / 2;
        if (best_subarrays_with_penalty(a, mid).count <= k) hi = mid;
        else lo = mid + 1;
    }
    return best_subarrays_with_penalty(a, lo).value + lo * k;
}

}
