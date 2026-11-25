#pragma once

#include <optional>
#include <stdexcept>
#include <vector>

#include "number_theory/factorization.hpp"
#include "number_theory/gcd.hpp"
#include "number_theory/modular.hpp"
#include "number_theory/totient.hpp"

namespace ps::number_theory {

inline long long multiplicative_order(long long a, long long m) {
    if (m < 1) throw std::invalid_argument("modulus must be positive");
    a = ((a % m) + m) % m;
    if (gcd(a, m) != 1) throw std::domain_error("a must be coprime to m");
    long long order = euler_phi(m);
    for (const auto& [p, e] : factorize(order)) {
        for (int i = 0; i < e && order % p == 0 && mod_pow(a, order / p, m) == 1 % m; ++i) order /= p;
    }
    return order;
}

inline bool has_primitive_root(long long m) {
    if (m < 1) return false;
    if (m <= 4) return true;
    if (m % 4 == 0) return false;
    if (m % 2 == 0) m /= 2;
    const auto factors = factorize(m);
    return factors.size() == 1 && factors[0].first != 2;
}

inline std::optional<long long> primitive_root(long long m) {
    if (!has_primitive_root(m)) return std::nullopt;
    if (m <= 2) return m - 1;
    if (m == 4) return 3;
    const long long phi = euler_phi(m);
    std::vector<long long> primes;
    for (const auto& [p, e] : factorize(phi)) primes.push_back(p);
    for (long long g = 2; g < m; ++g) {
        if (gcd(g, m) != 1) continue;
        bool generator = true;
        for (long long p : primes) {
            if (mod_pow(g, phi / p, m) == 1) {
                generator = false;
                break;
            }
        }
        if (generator) return g;
    }
    return std::nullopt;
}

}
