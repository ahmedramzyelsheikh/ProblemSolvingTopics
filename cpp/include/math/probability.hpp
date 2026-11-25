#pragma once

#include <cmath>
#include <stdexcept>

#include "number_theory/modular.hpp"

namespace ps::math {

inline long long fraction_mod(long long numerator, long long denominator, long long p) {
    numerator = ((numerator % p) + p) % p;
    return numerator * number_theory::mod_inverse_prime(((denominator % p) + p) % p, p) % p;
}

inline double coupon_collector_expected(int n) {
    if (n < 1) throw std::invalid_argument("n must be positive");
    double harmonic = 0;
    for (int k = 1; k <= n; ++k) harmonic += 1.0 / k;
    return n * harmonic;
}

inline long long coupon_collector_mod(int n, long long p) {
    if (n < 1) throw std::invalid_argument("n must be positive");
    long long harmonic = 0;
    for (int k = 1; k <= n; ++k) harmonic = (harmonic + number_theory::mod_inverse_prime(k, p)) % p;
    return harmonic * (n % p) % p;
}

inline double expected_maximum_of_dice(int faces, int dice) {
    if (faces < 1 || dice < 1) throw std::invalid_argument("need faces >= 1 and dice >= 1");
    double expected = 0;
    for (int m = 1; m <= faces; ++m) {
        const double at_most_m = std::pow(static_cast<double>(m) / faces, dice);
        const double at_most_previous = std::pow(static_cast<double>(m - 1) / faces, dice);
        expected += m * (at_most_m - at_most_previous);
    }
    return expected;
}

inline double expected_inversions(int n) {
    if (n < 0) throw std::invalid_argument("n must be non-negative");
    return static_cast<double>(n) * (n - 1) / 4.0;
}

}
