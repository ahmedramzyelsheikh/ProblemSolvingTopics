#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "foundations/integer_arithmetic.hpp"

namespace ps::core_techniques {

inline std::size_t lower_bound_index(const std::vector<long long>& a, long long x) {
    std::size_t lo = 0;
    std::size_t hi = a.size();
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2;
        if (a[mid] < x) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

inline std::size_t upper_bound_index(const std::vector<long long>& a, long long x) {
    std::size_t lo = 0;
    std::size_t hi = a.size();
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2;
        if (a[mid] <= x) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

template <class Predicate>
long long first_true(long long lo, long long hi, Predicate predicate) {
    long long answer = hi + 1;
    while (lo <= hi) {
        const long long mid = foundations::midpoint(lo, hi);
        if (predicate(mid)) {
            answer = mid;
            if (mid == lo) break;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return answer;
}

template <class Predicate>
long long last_true(long long lo, long long hi, Predicate predicate) {
    long long answer = lo - 1;
    while (lo <= hi) {
        const long long mid = foundations::midpoint(lo, hi);
        if (predicate(mid)) {
            answer = mid;
            if (mid == hi) break;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return answer;
}

template <class Predicate>
double bisect(double lo, double hi, Predicate predicate, int iterations = 100) {
    for (int i = 0; i < iterations; ++i) {
        const double mid = lo + (hi - lo) / 2;
        if (predicate(mid)) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    return hi;
}

inline long long isqrt(long long n) {
    if (n < 0) throw std::invalid_argument("negative input");
    return last_true(0, std::min(n, 3'037'000'499LL), [n](long long x) { return x * x <= n; });
}

inline long long factory_machines(const std::vector<long long>& machine_times, long long products) {
    if (machine_times.empty()) throw std::invalid_argument("no machines");
    const long long fastest = *std::min_element(machine_times.begin(), machine_times.end());
    const auto enough = [&](long long time) {
        long long made = 0;
        for (long long t : machine_times) {
            made += time / t;
            if (made >= products) return true;
        }
        return false;
    };
    return first_true(0, fastest * products, enough);
}

}
