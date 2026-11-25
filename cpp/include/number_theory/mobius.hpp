#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "number_theory/factorization.hpp"

namespace ps::number_theory {

inline std::vector<int> mobius_up_to(int n) {
    if (n < 0) throw std::invalid_argument("n must be non-negative");
    std::vector<int> mu(static_cast<std::size_t>(n) + 1, 0);
    std::vector<bool> composite(static_cast<std::size_t>(n) + 1, false);
    std::vector<int> primes;
    if (n >= 1) mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!composite[static_cast<std::size_t>(i)]) {
            primes.push_back(i);
            mu[static_cast<std::size_t>(i)] = -1;
        }
        for (int p : primes) {
            const long long product = static_cast<long long>(p) * i;
            if (product > n) break;
            composite[static_cast<std::size_t>(product)] = true;
            if (i % p == 0) {
                mu[static_cast<std::size_t>(product)] = 0;
                break;
            }
            mu[static_cast<std::size_t>(product)] = -mu[static_cast<std::size_t>(i)];
        }
    }
    return mu;
}

inline int mobius(long long n) {
    const auto factors = factorize(n);
    for (const auto& [p, e] : factors) {
        if (e > 1) return 0;
    }
    return factors.size() % 2 == 0 ? 1 : -1;
}

inline long long count_coprime_pairs(const std::vector<int>& values) {
    if (values.empty()) return 0;
    const int largest = *std::max_element(values.begin(), values.end());
    if (*std::min_element(values.begin(), values.end()) < 1) throw std::invalid_argument("values must be positive");
    std::vector<long long> count(static_cast<std::size_t>(largest) + 1, 0);
    for (int v : values) ++count[static_cast<std::size_t>(v)];
    const auto mu = mobius_up_to(largest);
    long long total = 0;
    for (int d = 1; d <= largest; ++d) {
        if (mu[static_cast<std::size_t>(d)] == 0) continue;
        long long multiples = 0;
        for (int k = d; k <= largest; k += d) multiples += count[static_cast<std::size_t>(k)];
        total += mu[static_cast<std::size_t>(d)] * (multiples * (multiples - 1) / 2);
    }
    return total;
}

inline long long count_coprime_ordered_pairs_up_to(int n) {
    const auto mu = mobius_up_to(n);
    long long total = 0;
    for (int d = 1; d <= n; ++d) {
        const long long q = n / d;
        total += mu[static_cast<std::size_t>(d)] * q * q;
    }
    return total;
}

}
