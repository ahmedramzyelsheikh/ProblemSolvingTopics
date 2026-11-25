#pragma once

#include <cmath>
#include <optional>
#include <stdexcept>
#include <unordered_map>

#include "number_theory/gcd.hpp"
#include "number_theory/modular.hpp"

namespace ps::number_theory {

inline std::optional<long long> discrete_log(long long a, long long b, long long m) {
    if (m < 1) throw std::invalid_argument("modulus must be positive");
    a = ((a % m) + m) % m;
    b = ((b % m) + m) % m;
    if (m == 1) return 0;
    long long k = 1;
    long long shift = 0;
    for (long long g = gcd(a, m); g > 1; g = gcd(a, m)) {
        if (b == k) return shift;
        if (b % g != 0) return std::nullopt;
        b /= g;
        m /= g;
        ++shift;
        k = mul_mod(k, a / g, m);
    }
    if (b == k % m) return shift;
    const auto n = static_cast<long long>(std::sqrt(static_cast<long double>(m))) + 1;
    long long giant = 1;
    for (long long i = 0; i < n; ++i) giant = mul_mod(giant, a, m);
    std::unordered_map<long long, long long> baby;
    baby.reserve(static_cast<std::size_t>(n) * 2);
    for (long long q = 0, current = b; q <= n; ++q) {
        baby[current] = q;
        current = mul_mod(current, a, m);
    }
    for (long long p = 1, current = k % m; p <= n; ++p) {
        current = mul_mod(current, giant, m);
        const auto it = baby.find(current);
        if (it != baby.end()) return n * p - it->second + shift;
    }
    return std::nullopt;
}

}
