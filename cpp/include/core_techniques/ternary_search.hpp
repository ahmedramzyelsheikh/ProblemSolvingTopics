#pragma once

#include <cmath>

#include "core_techniques/binary_search.hpp"

namespace ps::core_techniques {

template <class Function>
long long ternary_min_int(long long lo, long long hi, Function f) {
    if (lo >= hi) return lo;
    return first_true(lo, hi - 1, [&](long long x) { return f(x) <= f(x + 1); });
}

template <class Function>
long long ternary_min_int_thirds(long long lo, long long hi, Function f) {
    while (hi - lo > 2) {
        const long long m1 = lo + (hi - lo) / 3;
        const long long m2 = hi - (hi - lo) / 3;
        if (f(m1) <= f(m2)) {
            hi = m2 - 1;
        } else {
            lo = m1 + 1;
        }
    }
    long long best = lo;
    for (long long x = lo + 1; x <= hi; ++x) {
        if (f(x) < f(best)) best = x;
    }
    return best;
}

template <class Function>
double ternary_min_real(double lo, double hi, Function f, int iterations = 200) {
    for (int i = 0; i < iterations; ++i) {
        const double m1 = lo + (hi - lo) / 3;
        const double m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) {
            hi = m2;
        } else {
            lo = m1;
        }
    }
    return lo + (hi - lo) / 2;
}

template <class Function>
double golden_section_min(double lo, double hi, Function f, int iterations = 200) {
    const double inverse_phi = (std::sqrt(5.0) - 1) / 2;
    double m1 = hi - inverse_phi * (hi - lo);
    double m2 = lo + inverse_phi * (hi - lo);
    double f1 = f(m1);
    double f2 = f(m2);
    for (int i = 0; i < iterations; ++i) {
        if (f1 < f2) {
            hi = m2;
            m2 = m1;
            f2 = f1;
            m1 = hi - inverse_phi * (hi - lo);
            f1 = f(m1);
        } else {
            lo = m1;
            m1 = m2;
            f1 = f2;
            m2 = lo + inverse_phi * (hi - lo);
            f2 = f(m2);
        }
    }
    return lo + (hi - lo) / 2;
}

}
