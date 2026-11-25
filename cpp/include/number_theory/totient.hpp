#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "number_theory/factorization.hpp"

namespace ps::number_theory {

inline long long euler_phi(long long n) {
    if (n < 1) throw std::invalid_argument("n must be positive");
    long long result = n;
    for (const auto& [p, e] : factorize(n)) result -= result / p;
    return result;
}

inline std::vector<int> phi_up_to(int n) {
    std::vector<int> phi(static_cast<std::size_t>(n < 0 ? 0 : n) + 1);
    for (int i = 0; i <= n; ++i) phi[static_cast<std::size_t>(i)] = i;
    for (int p = 2; p <= n; ++p) {
        if (phi[static_cast<std::size_t>(p)] != p) continue;
        for (int multiple = p; multiple <= n; multiple += p) {
            phi[static_cast<std::size_t>(multiple)] -= phi[static_cast<std::size_t>(multiple)] / p;
        }
    }
    return phi;
}

inline long long gcd_sum(long long n) {
    long long total = 0;
    for (long long d : divisors(n)) total += d * euler_phi(n / d);
    return total;
}

}
