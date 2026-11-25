#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

#include "number_theory/gcd.hpp"

namespace ps::number_theory {

inline long long mul_mod(long long a, long long b, long long m) {
    return static_cast<long long>(static_cast<__int128>(a) * b % m);
}

inline long long mod_pow(long long base, long long exponent, long long m) {
    if (m <= 0) throw std::invalid_argument("modulus must be positive");
    if (exponent < 0) throw std::invalid_argument("exponent must be non-negative");
    base %= m;
    if (base < 0) base += m;
    long long result = 1 % m;
    while (exponent > 0) {
        if (exponent & 1) result = mul_mod(result, base, m);
        base = mul_mod(base, base, m);
        exponent >>= 1;
    }
    return result;
}

inline std::optional<long long> mod_inverse(long long a, long long m) {
    if (m <= 0) throw std::invalid_argument("modulus must be positive");
    const auto [g, x, y] = extended_gcd(((a % m) + m) % m, m);
    if (g != 1) return std::nullopt;
    return ((x % m) + m) % m;
}

inline long long mod_inverse_prime(long long a, long long p) {
    if (a % p == 0) throw std::domain_error("zero has no inverse");
    return mod_pow(a, p - 2, p);
}

inline std::vector<long long> inverses_up_to(int n, long long p) {
    if (n < 1 || n >= p) throw std::invalid_argument("need 1 <= n < p");
    std::vector<long long> inverse(static_cast<std::size_t>(n) + 1, 0);
    inverse[1] = 1;
    for (int i = 2; i <= n; ++i) {
        inverse[static_cast<std::size_t>(i)] = (p - (p / i) * inverse[static_cast<std::size_t>(p % i)] % p) % p;
    }
    return inverse;
}

}
