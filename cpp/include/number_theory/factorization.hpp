#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::number_theory {

using Factorization = std::vector<std::pair<long long, int>>;

inline Factorization factorize(long long n) {
    if (n < 1) throw std::invalid_argument("n must be positive");
    Factorization factors;
    for (long long p = 2; p <= n / p; ++p) {
        if (n % p != 0) continue;
        int exponent = 0;
        while (n % p == 0) {
            n /= p;
            ++exponent;
        }
        factors.emplace_back(p, exponent);
    }
    if (n > 1) factors.emplace_back(n, 1);
    return factors;
}

inline Factorization factorize_with_spf(int n, const std::vector<int>& smallest_prime_factor) {
    if (n < 1 || static_cast<std::size_t>(n) >= smallest_prime_factor.size()) throw std::out_of_range("n outside the sieve");
    Factorization factors;
    while (n > 1) {
        const int p = smallest_prime_factor[static_cast<std::size_t>(n)];
        int exponent = 0;
        while (n % p == 0) {
            n /= p;
            ++exponent;
        }
        factors.emplace_back(p, exponent);
    }
    return factors;
}

inline long long count_divisors(const Factorization& factors) {
    long long count = 1;
    for (const auto& [p, e] : factors) count *= e + 1;
    return count;
}

inline long long sum_divisors(const Factorization& factors) {
    long long sum = 1;
    for (const auto& [p, e] : factors) {
        long long term = 1;
        long long power = 1;
        for (int k = 0; k < e; ++k) {
            power *= p;
            term += power;
        }
        sum *= term;
    }
    return sum;
}

inline std::vector<long long> divisors(long long n) {
    if (n < 1) throw std::invalid_argument("n must be positive");
    std::vector<long long> small;
    std::vector<long long> large;
    for (long long d = 1; d <= n / d; ++d) {
        if (n % d != 0) continue;
        small.push_back(d);
        if (d != n / d) large.push_back(n / d);
    }
    small.insert(small.end(), large.rbegin(), large.rend());
    return small;
}

inline std::vector<int> divisor_counts_up_to(int n) {
    std::vector<int> count(static_cast<std::size_t>(std::max(n, 0)) + 1, 0);
    for (int d = 1; d <= n; ++d) {
        for (int multiple = d; multiple <= n; multiple += d) ++count[static_cast<std::size_t>(multiple)];
    }
    return count;
}

}
