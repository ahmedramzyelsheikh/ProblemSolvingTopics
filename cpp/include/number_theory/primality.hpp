#pragma once

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

#include "number_theory/factorization.hpp"

namespace ps::number_theory {

namespace detail {

inline std::uint64_t mul_mod_u64(std::uint64_t a, std::uint64_t b, std::uint64_t m) {
    return static_cast<std::uint64_t>(static_cast<unsigned __int128>(a) * b % m);
}

inline std::uint64_t pow_mod_u64(std::uint64_t base, std::uint64_t exponent, std::uint64_t m) {
    std::uint64_t result = 1 % m;
    base %= m;
    while (exponent > 0) {
        if (exponent & 1) result = mul_mod_u64(result, base, m);
        base = mul_mod_u64(base, base, m);
        exponent >>= 1;
    }
    return result;
}

inline std::uint64_t gcd_u64(std::uint64_t a, std::uint64_t b) {
    while (b != 0) {
        const std::uint64_t r = a % b;
        a = b;
        b = r;
    }
    return a;
}

}

inline bool is_prime(long long value) {
    if (value < 2) return false;
    const auto n = static_cast<std::uint64_t>(value);
    for (std::uint64_t p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    std::uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    for (std::uint64_t a : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        std::uint64_t x = detail::pow_mod_u64(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool witness = true;
        for (int r = 1; r < s; ++r) {
            x = detail::mul_mod_u64(x, x, n);
            if (x == n - 1) {
                witness = false;
                break;
            }
        }
        if (witness) return false;
    }
    return true;
}

inline long long pollard_rho(long long value) {
    const auto n = static_cast<std::uint64_t>(value);
    if (n % 2 == 0) return 2;
    for (std::uint64_t c = 1;; ++c) {
        const auto f = [&](std::uint64_t x) { return (detail::mul_mod_u64(x, x, n) + c) % n; };
        std::uint64_t x = 2;
        std::uint64_t y = 2;
        std::uint64_t d = 1;
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            d = detail::gcd_u64(x > y ? x - y : y - x, n);
        }
        if (d != n) return static_cast<long long>(d);
    }
}

namespace detail {

inline void collect_prime_factors(long long n, std::vector<long long>& out) {
    if (n == 1) return;
    if (is_prime(n)) {
        out.push_back(n);
        return;
    }
    const long long d = pollard_rho(n);
    collect_prime_factors(d, out);
    collect_prime_factors(n / d, out);
}

}

inline Factorization factorize_large(long long n) {
    if (n < 1) throw std::invalid_argument("n must be positive");
    std::vector<long long> primes;
    for (long long p = 2; p < 1000 && p <= n; ++p) {
        while (n % p == 0) {
            primes.push_back(p);
            n /= p;
        }
    }
    detail::collect_prime_factors(n, primes);
    std::sort(primes.begin(), primes.end());
    Factorization factors;
    for (long long p : primes) {
        if (!factors.empty() && factors.back().first == p) {
            ++factors.back().second;
        } else {
            factors.emplace_back(p, 1);
        }
    }
    return factors;
}

}
