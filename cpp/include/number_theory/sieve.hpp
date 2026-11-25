#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace ps::number_theory {

inline bool is_prime_trial(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (long long d = 3; d <= n / d; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

inline std::vector<bool> sieve_of_eratosthenes(int n) {
    if (n < 0) throw std::invalid_argument("n must be non-negative");
    std::vector<bool> is_prime(static_cast<std::size_t>(n) + 1, true);
    is_prime[0] = false;
    if (n >= 1) is_prime[1] = false;
    for (long long p = 2; p * p <= n; ++p) {
        if (!is_prime[static_cast<std::size_t>(p)]) continue;
        for (long long multiple = p * p; multiple <= n; multiple += p) is_prime[static_cast<std::size_t>(multiple)] = false;
    }
    return is_prime;
}

inline std::vector<int> primes_up_to(int n) {
    const auto is_prime = sieve_of_eratosthenes(n);
    std::vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[static_cast<std::size_t>(i)]) primes.push_back(i);
    }
    return primes;
}

struct LinearSieve {
    std::vector<int> smallest_prime_factor;
    std::vector<int> primes;
};

inline LinearSieve linear_sieve(int n) {
    if (n < 0) throw std::invalid_argument("n must be non-negative");
    LinearSieve result{std::vector<int>(static_cast<std::size_t>(n) + 1, 0), {}};
    auto& spf = result.smallest_prime_factor;
    for (int i = 2; i <= n; ++i) {
        if (spf[static_cast<std::size_t>(i)] == 0) {
            spf[static_cast<std::size_t>(i)] = i;
            result.primes.push_back(i);
        }
        for (int p : result.primes) {
            if (p > spf[static_cast<std::size_t>(i)] || static_cast<long long>(p) * i > n) break;
            spf[static_cast<std::size_t>(p * i)] = p;
        }
    }
    return result;
}

inline std::vector<long long> segmented_primes(long long low, long long high) {
    if (low > high) return {};
    low = std::max(low, 2LL);
    if (low > high) return {};
    const auto limit = static_cast<int>(std::sqrt(static_cast<long double>(high)));
    int root = limit;
    while (static_cast<long long>(root + 1) * (root + 1) <= high) ++root;
    while (static_cast<long long>(root) * root > high) --root;
    std::vector<bool> composite(static_cast<std::size_t>(high - low + 1), false);
    for (int p : primes_up_to(root)) {
        long long start = std::max(static_cast<long long>(p) * p, (low + p - 1) / p * p);
        for (long long multiple = start; multiple <= high; multiple += p) composite[static_cast<std::size_t>(multiple - low)] = true;
    }
    std::vector<long long> primes;
    for (long long x = low; x <= high; ++x) {
        if (!composite[static_cast<std::size_t>(x - low)]) primes.push_back(x);
    }
    return primes;
}

}
