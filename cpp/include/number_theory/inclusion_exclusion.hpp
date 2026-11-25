#pragma once

#include <bit>
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "number_theory/factorization.hpp"
#include "number_theory/gcd.hpp"

namespace ps::number_theory {

inline long long count_divisible_by_any(long long n, const std::vector<long long>& divisors) {
    if (divisors.size() > 25) throw std::invalid_argument("at most 25 divisors");
    for (long long d : divisors) {
        if (d <= 0) throw std::invalid_argument("divisors must be positive");
    }
    long long total = 0;
    const std::size_t k = divisors.size();
    for (std::size_t mask = 1; mask < (std::size_t{1} << k); ++mask) {
        __int128 l = 1;
        for (std::size_t i = 0; i < k && l <= n; ++i) {
            if (mask >> i & 1) {
                const long long d = divisors[i];
                l = l / gcd(static_cast<long long>(l), d) * d;
            }
        }
        if (l > n) continue;
        const long long count = n / static_cast<long long>(l);
        total += std::popcount(mask) % 2 == 1 ? count : -count;
    }
    return total;
}

inline long long count_coprime_up_to(long long n, long long x) {
    if (x < 1) throw std::invalid_argument("x must be positive");
    if (n < 1) return 0;
    std::vector<long long> primes;
    for (const auto& [p, e] : factorize(x)) primes.push_back(p);
    return n - count_divisible_by_any(n, primes);
}

inline long long derangements(int n) {
    if (n < 0 || n > 20) throw std::invalid_argument("need 0 <= n <= 20");
    long long factorial = 1;
    for (int i = 2; i <= n; ++i) factorial *= i;
    long long total = 0;
    long long term = factorial;
    for (int k = 0; k <= n; ++k) {
        total += k % 2 == 0 ? term : -term;
        if (k < n) term /= k + 1;
    }
    return total;
}

}
